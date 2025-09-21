#include "comms/IntegratedDisplay.hpp"

#include "core/Persistence.hpp"
#include "core/config_utils.hpp"
#include "util/state_util.hpp"

#include "../../config/glyph-config/glyph_protoB/include/matrix_definition.hpp"
#include <map>

namespace {
    struct KeyState {
        bool latched = false;
        bool repeating = false;
        absolute_time_t next_event_deadline = 0;
    };
    static std::map<Button, KeyState> word_processor_button_states;
    static constexpr uint32_t key_repeat_delay_ms = 250;   // snappier initial delay
    static constexpr uint32_t key_repeat_interval_ms = 30; // ~33 cps
    static bool wp_seed_pending = false;
}

IntegratedDisplay::IntegratedDisplay(
    InputState &inputs,
    Adafruit_GFX &display,
    void (*clear_display)(),
    void (*update_display)(),
    const DisplayControls controls,
    DisplayMode **display_modes,
    size_t display_modes_count,
    const Button *matrix,
    size_t matrix_rows,
    size_t matrix_cols
)
    : CommunicationBackend(inputs, nullptr, 0),
      _display(display),
      _clear_display(clear_display),
      _update_display(update_display),
      _controls(controls),
      _controls_array{ controls.back, controls.down, controls.up, controls.enter },
      _display_modes(display_modes),
      _display_modes_count(display_modes_count),
      _matrix(matrix),
      _matrix_rows(matrix_rows),
      _matrix_cols(matrix_cols) {
    _display.setTextSize(1);
    _display.setTextColor(default_color);
}

IntegratedDisplay::~IntegratedDisplay() {
    _clear_display();
    _update_display();
}

void IntegratedDisplay::SendReport() {
    DisplayMode *active_mode = GetActiveDisplayMode();
    if (active_mode == nullptr) {
        return;
    }

    _clear_display();
    active_mode->UpdateDisplay(this, _display);
    _update_display();    



    // This is done *after* display update so any side effects of HandleControls are not shown
    // without active_mode also being up-to-date.
    HandleControls(active_mode);
}

void IntegratedDisplay::ShowSplashScreen(unsigned char* bmp) {
    _display.drawBitmap(0, 0, bmp, 128, 64, 1);
}



void IntegratedDisplay::HandleControls(DisplayMode *active_mode) {
    static bool mb1Enabled = true;
    static bool mb4Enabled = true;

    bool is_word_processor = (active_mode->GetId() == DISPLAY_MODE_WORD_PROCESSOR);

    // Apply global cooldown only for non-word-processor modes.
    if (!is_word_processor) {
        if (!time_reached(_button_cooldown_end)) {
            return;
        }
    }

    if (is_word_processor) {
        // On first frame after entering WP, seed current pressed keys to latched to avoid carried-over presses.
        if (wp_seed_pending) {
            for (size_t r = 0; r < _matrix_rows; r++) {
                for (size_t c = 0; c < _matrix_cols; c++) {
                    Button button = _matrix[r * _matrix_cols + c];
                    if (button == NA) continue;
                    KeyState &state = word_processor_button_states[button];
                    bool pressed = get_button(_inputs.buttons, button);
                    state.latched = pressed;
                    state.repeating = false;
                    state.next_event_deadline = make_timeout_time_ms(key_repeat_delay_ms);
                }
            }
            wp_seed_pending = false;
            return;
        }
        bool action_fired = false;
        for (size_t r = 0; r < _matrix_rows; r++) {
            for (size_t c = 0; c < _matrix_cols; c++) {
                Button button = _matrix[r * _matrix_cols + c];
                if (button == NA) continue;

                bool pressed = get_button(_inputs.buttons, button);
                KeyState &state = word_processor_button_states[button];

                // BTN_MB1 should always act as back in WP mode
                Button effectiveButton = (button == BTN_MB1) ? _controls.back : button;

                // Disable auto-repeat for back/menu file buttons
                bool should_repeat = true;
                if (effectiveButton == _controls.back) should_repeat = false;
                if (button >= BTN_MB2 && button <= BTN_MB7) should_repeat = false;

                if (pressed) {
                    if (!state.latched) {
                        // Rising edge: emit immediately
                        state.latched = true;
                        state.repeating = false;
                        state.next_event_deadline = make_timeout_time_ms(key_repeat_delay_ms);
                        if (!action_fired) {
                            active_mode->HandleControls(this, _controls, effectiveButton);
                            action_fired = true;
                        }
                    } else if (should_repeat) {
                        // Held: handle repeats
                        if (!state.repeating) {
                            if (time_reached(state.next_event_deadline)) {
                                state.repeating = true;
                                state.next_event_deadline = make_timeout_time_ms(key_repeat_interval_ms);
                                if (!action_fired) {
                                    active_mode->HandleControls(this, _controls, effectiveButton);
                                    action_fired = true;
                                }
                            }
                        } else {
                            if (time_reached(state.next_event_deadline)) {
                                state.next_event_deadline = make_timeout_time_ms(key_repeat_interval_ms);
                                if (!action_fired) {
                                    active_mode->HandleControls(this, _controls, effectiveButton);
                                    action_fired = true;
                                }
                            }
                        }
                    }
                } else {
                    // Release: clear latch and repeat state
                    state.latched = false;
                    state.repeating = false;
                }
            }
        }
        return;
    }

    //ScanInputs();

    for (uint8_t i = 0; i < controls_count; i++) {
        Button button = _controls_array[i];
        if (get_button(_inputs.buttons, button)) {
            if(button == BTN_MB1) {
                if(!mb1Enabled) continue;
                mb1Enabled = false;
            }
            if(button == BTN_MB4) {
                if(!mb4Enabled) continue;
                mb4Enabled = false;
            }
            _button_cooldown_end = make_timeout_time_ms(button_cooldown_ms);
            active_mode->HandleControls(this, _controls, button);
            return;
        } else {
            if(button == BTN_MB1) mb1Enabled = true;
            if(button == BTN_MB4) mb4Enabled = true;
        }
    }
}

void IntegratedDisplay::SetDisplayMode(DisplayModeId display_mode) {
    // Clear WP latched/repeat states and set entry grace when switching into WP.
    if (display_mode == DISPLAY_MODE_WORD_PROCESSOR) {
        word_processor_button_states.clear();
        wp_seed_pending = true;
    }
    // Also clear when leaving WP.
    if (_display_mode == DISPLAY_MODE_WORD_PROCESSOR && display_mode != DISPLAY_MODE_WORD_PROCESSOR) {
        word_processor_button_states.clear();
    }
    _display_mode = display_mode;
}

void IntegratedDisplay::Clear() {
    _clear_display();
}

void IntegratedDisplay::UpdateDisplay() {
    _update_display();
}


DisplayMode *IntegratedDisplay::GetActiveDisplayMode() {
    for (size_t i = 0; i < _display_modes_count; i++) {
        if (_display_modes[i]->GetId() == _display_mode) {
            return _display_modes[i];
        }
    }
    return nullptr;
}