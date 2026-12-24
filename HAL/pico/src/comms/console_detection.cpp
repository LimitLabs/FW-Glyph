#include "comms/console_detection.hpp"

#include "core/pinout.hpp"

#include <config.pb.h>
#include <gamecube_definitions.h>
#include <hardware/structs/usb.h>
#include <joybus.h>
#include <n64_definitions.h>

// How long to keep looking for a console or USB host after the first 500 ms.
static constexpr uint32_t extended_detection_ms = 5000;

static bool usb_connected() {
    return usb_hw->sie_status & USB_SIE_STATUS_CONNECTED_BITS;
}

uint latch_pulses = 0;
uint clock_pulses = 0;

void latch_irq_handler() {
    latch_pulses++;
}

void clock_irq_handler() {
    clock_pulses++;
}

/* GameCube and N64 ask for the controller type with the same command, and ignore a controller that
 * gives the wrong one. Take turns answering as each, until the console sends a command that only it
 * uses. Also stop when a USB host connects, which can take a slow PC more than 500 ms. Runs from RAM
 * like the joybus library, because the replies are time-critical. */
static CommunicationBackendId __no_inline_not_in_flash_func(detect_joybus)(uint pin) {
    // Same timings as GamecubeConsole and N64Console.
    static constexpr uint reply_delay_us = 4;
    static constexpr uint command_end_us = 130;

    CommunicationBackendId result = COMMS_BACKEND_UNSPECIFIED;
    absolute_time_t end = make_timeout_time_ms(extended_detection_ms);
    bool as_n64 = false;
    uint8_t attempts = 0;

    joybus_port_t port;
    joybus_port_init(&port, pin, pio0, -1, -1);

    while (result == COMMS_BACKEND_UNSPECIFIED && !time_reached(end)) {
        if (usb_connected()) {
            result = COMMS_BACKEND_XINPUT;
            break;
        }

        if (attempts++ == (as_n64 ? 60 : 10)) {
            as_n64 = !as_n64;
            attempts = 1;
        }

        uint8_t command;
        if (joybus_receive_bytes(&port, &command, 1, as_n64 ? 20'000 : 10'000, true) != 1) {
            continue;
        }

        switch (command) {
            case (uint8_t)GamecubeCommand::PROBE:
            case (uint8_t)GamecubeCommand::RESET:
                busy_wait_us(reply_delay_us);
                if (as_n64) {
                    joybus_send_bytes(&port, (uint8_t *)&default_n64_status, sizeof(n64_status_t));
                } else {
                    joybus_send_bytes(&port, (uint8_t *)&default_gc_status, sizeof(gc_status_t));
                }
                break;
            case (uint8_t)GamecubeCommand::ORIGIN:
            case (uint8_t)GamecubeCommand::RECALIBRATE:
                result = COMMS_BACKEND_GAMECUBE;
                break;
            case (uint8_t)GamecubeCommand::POLL:
                busy_wait_us(command_end_us);
                result = COMMS_BACKEND_GAMECUBE;
                break;
            case (uint8_t)N64Command::POLL:
                busy_wait_us(reply_delay_us);
                joybus_send_bytes(&port, (uint8_t *)&default_n64_report, sizeof(n64_report_t));
                // Don't cut off the report while it is being sent.
                busy_wait_us(40 * sizeof(n64_report_t));
                result = COMMS_BACKEND_N64;
                break;
            default:
                // Wait for the rest of an unknown command, then start over.
                busy_wait_us(command_end_us);
                joybus_port_reset(&port);
        }
    }

    joybus_port_terminate(&port);
    return result;
}

CommunicationBackendId detect_console(const Pinout &pinout) {
    if (pinout.nes_latch > -1 && pinout.nes_clock > -1) {
        attachInterrupt(pinout.nes_latch, &latch_irq_handler, PinStatus::RISING);
        attachInterrupt(pinout.nes_clock, &clock_irq_handler, PinStatus::FALLING);
    }

    delay(500);
    bool is_usb = usb_connected();

    if (pinout.nes_latch > -1 && pinout.nes_clock > -1) {
        detachInterrupt(pinout.nes_latch);
        detachInterrupt(pinout.nes_clock);
    }

    CommunicationBackendId result = COMMS_BACKEND_UNSPECIFIED;

    if (is_usb) {
        result = COMMS_BACKEND_XINPUT;
    } else if (latch_pulses && (clock_pulses / latch_pulses) > 8) {
        result = COMMS_BACKEND_SNES;
    } else if (latch_pulses && (clock_pulses / latch_pulses) > 1) {
        result = COMMS_BACKEND_NES;
    } else {
        result = detect_joybus(pinout.joybus_data);
    }

    detachInterrupt(pinout.nes_latch);
    detachInterrupt(pinout.nes_clock);

    return result;
}