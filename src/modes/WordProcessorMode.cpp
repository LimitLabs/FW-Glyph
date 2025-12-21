#include "pico/time.h"
#include "modes/WordProcessorMode.hpp"
#include "comms/IntegratedDisplay.hpp"
#include "core/state.hpp"
#include <map>
#include <config.pb.h>
#include "display/Font4x7Fixed.h"
#include "LittleFS.h"

namespace {
    const char CURSOR_LEFT = 1;
    const char CURSOR_RIGHT = 2;
    const char BACKSPACE = 8;





    
    const std::map<Button, char> button_to_char_map = {
        {BTN_LF1, 't'}, {BTN_LF2, 's'}, {BTN_LF3, 'r'}, {BTN_LF4, 'a'}, {BTN_LF5, 'c'}, {BTN_LF7, 'g'}, {BTN_LF8, 'f'},
        
        {BTN_LF6, 'x'}, {BTN_LF9, 'x'}, {BTN_LF10, 'x'}, {BTN_LF11, 'x'}, {BTN_LF12, 'x'}, {BTN_LF13, 'x'}, {BTN_LF14, 'x'}, {BTN_LF15, 'x'}, {BTN_LF16, 'x'}, 
        {BTN_LT7, 'x'}, {BTN_LT8, 'x'},
        {BTN_RT6, 'x'}, {BTN_RT7, 'x'}, {BTN_RT8, 'x'},
        //{BTN_MB1, 'x'}, {BTN_MB2, 'x'}, {BTN_MB3, 'x'}, {BTN_MB4, 'x'}, {BTN_MB5, 'x'}, {BTN_MB6, 'x'}, {BTN_MB7, 'x'}, {BTN_MB8, 'x'}, {BTN_MB9, 'x'}, {BTN_MB10, 'x'}, {BTN_MB11, 'x'}, {BTN_MB12, 'x'}, 
        {BTN_UNSPECIFIED, 'x'},


        {BTN_RF1, 'n'}, {BTN_RF2, 'e'}, {BTN_RF3, 'i'}, {BTN_RF4, 'o'}, {BTN_RF5, 'd'}, {BTN_RF6, 'u'}, {BTN_RF7, 'y'}, {BTN_RF8, 'p'},
        {BTN_RF9, 'm'}, {BTN_RF10, 'j'}, {BTN_RF11, 'k'}, {BTN_RF12, 'h'}, {BTN_RF13, 'q'}, {BTN_RF14, 'v'}, {BTN_RF15, 'w'}, {BTN_RF16, 'b'},

        {BTN_LT1, ' '}, {BTN_LT2, '?'}, {BTN_LT3, '!'}, {BTN_LT4, 'z'}, {BTN_LT5, CURSOR_LEFT}, {BTN_LT6, '.'}, 
        
        {BTN_RT1, BACKSPACE}, {BTN_RT2, '-'}, {BTN_RT3, '\''}, {BTN_RT4, 'x'}, {BTN_RT5, CURSOR_RIGHT}, 
        
        
    };
}

WordProcessorMode::WordProcessorMode() : _cursor_pos(0), _cursor_last_blink(0), _file_index(1) {memset(_text_buffer, 0, sizeof(_text_buffer));}

void WordProcessorMode::save_file() {
    char filename[32];
    sprintf(filename, "/wp/file%d.txt", _file_index);
    File file = LittleFS.open(filename, "w");
    if (file) {
        file.write((uint8_t*)_text_buffer, strlen(_text_buffer));
        file.close();
    }
}

void WordProcessorMode::load_file(uint8_t file_index) {
    _file_index = file_index;
    memset(_text_buffer, 0, sizeof(_text_buffer));
    _cursor_pos = 0;

    char new_path[32];
    sprintf(new_path, "/wp/file%d.txt", _file_index);
    File file = LittleFS.open(new_path, "r");
    if (file) {
        size_t size = file.size();
        if (size > 0) file.readBytes(_text_buffer, size);
        file.close();
        _cursor_pos = (int)strlen(_text_buffer);
    }
}

DisplayModeId WordProcessorMode::GetId() {return DISPLAY_MODE_WORD_PROCESSOR;}

void WordProcessorMode::HandleControls(IntegratedDisplay *instance, const DisplayControls &controls, Button button) {
    if (button == BTN_MB1) {
        save_file();
        instance->SetDisplayMode(DISPLAY_MODE_CONFIG);
        return;
    }

    if (button >= BTN_MB2 && button <= BTN_MB7) {
        save_file(); sleep_ms(100);
        load_file(button - BTN_MB2 + 1);
        return;
    }

    auto it = button_to_char_map.find(button);
    if (it != button_to_char_map.end()) {
        char action = it->second;
        if (action == CURSOR_LEFT){ if (_cursor_pos > 0) _cursor_pos--;}
        else if (action == CURSOR_RIGHT){ if (static_cast<size_t>(_cursor_pos) < strlen(_text_buffer)) _cursor_pos++;}
        else if (action == BACKSPACE) {
            if (_cursor_pos > 0) {
                memmove(&_text_buffer[_cursor_pos - 1], &_text_buffer[_cursor_pos], strlen(_text_buffer) - _cursor_pos + 1);
                _cursor_pos--;
            }
        } else {
            if (strlen(_text_buffer) < sizeof(_text_buffer) - 1) {
                memmove(&_text_buffer[_cursor_pos + 1], &_text_buffer[_cursor_pos], strlen(_text_buffer) - _cursor_pos + 1);
                _text_buffer[_cursor_pos] = toupper(action);
                _cursor_pos++;
            }
        }
    }
}

void WordProcessorMode::UpdateDisplay(IntegratedDisplay *instance, Adafruit_GFX &display) {
    static bool fs_initialized = false;
    if (!fs_initialized) {
        LittleFS.begin();
        LittleFS.mkdir("/wp");
        fs_initialized = true;
        load_file(1);
    }
    
    // Use classic built-in fixed-width font for consistent spacing.
    display.setFont(NULL);
    display.setTextWrap(true);
    display.setTextColor(1);
    display.setCursor(0, 10);
    
    int16_t cursor_x = 0;
    int16_t cursor_y = 0;

    for (size_t i = 0; i < strlen(_text_buffer); ++i) {
        if (i == (size_t)_cursor_pos) {
            cursor_x = display.getCursorX();
            cursor_y = display.getCursorY();
        }
        display.write(_text_buffer[i]);
    }
    if ((size_t)_cursor_pos == strlen(_text_buffer)) {
        cursor_x = display.getCursorX();
        cursor_y = display.getCursorY();
    }
    
    uint32_t now = time_us_32();
    if (now - _cursor_last_blink > 500000) _cursor_last_blink = now;
    
    if (now - _cursor_last_blink < 250000) {
        int16_t x, y;
        uint16_t w, h;
        display.getTextBounds("M", 0, 0, &x, &y, &w, &h);
        // For GFX fonts, y may be negative (baseline). Align to top by adding y offset.
        display.fillRect(cursor_x, cursor_y + y, 2, h, 1);
    }

    display.setCursor(0, 0);
    display.print("FILE ");
    display.print(_file_index);
} 