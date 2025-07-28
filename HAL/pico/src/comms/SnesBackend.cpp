#include "comms/SnesBackend.hpp"
#include "tempfix.h"

SnesBackend::SnesBackend(
    InputState &inputs,
    InputSource **input_sources,
    size_t input_source_count,
    uint data_pin,
    uint clock_pin,
    uint latch_pin
)
    : CommunicationBackend(inputs, input_sources, input_source_count) {
        _data_pin = data_pin;
        _clock_pin = clock_pin;
        _latch_pin = latch_pin;
    
        gpio_init(_latch_pin);
        gpio_init(_clock_pin);
        gpio_init(_data_pin);
        gpio_set_dir(_latch_pin, GPIO_IN);
        gpio_set_dir(_clock_pin, GPIO_IN);
        gpio_set_dir(_data_pin, GPIO_OUT);

        gpio_put(_data_pin, 1);
}

CommunicationBackendId SnesBackend::BackendId() {
    return COMMS_BACKEND_SNES;
}

void SnesBackend::SendReport() {
    ScanInputs();

    // Run gamemode logic
    UpdateOutputs();

    // Wait until latch is high
    while (!gpio_get(_latch_pin));

    // Temporary fix to prevent a deadlock that happens when changing modes
    // When changing modes using core1, calling persistence.SaveConfig will idle core0.
    // That command combined with this command will cause both cores to idle.
    if (!stopIdling)
        rp2040.idleOtherCore();

    // Wait till latch is no longer high
    while (gpio_get(_latch_pin));
    
    // B button
    gpio_put(_data_pin, !_outputs.b);
    waitForClock();
    
    // Y Button
    gpio_put(_data_pin, !_outputs.y);
    waitForClock();
    
    // Select button
    gpio_put(_data_pin, !_outputs.select);
    waitForClock();
    
    // Start Button
    gpio_put(_data_pin, !_outputs.start);
    waitForClock();

    // Up button
    gpio_put(_data_pin, !_outputs.dpadUp);
    waitForClock();
    
    // Down Button
    gpio_put(_data_pin, !_outputs.dpadDown);
    waitForClock();
    
    // Left button
    gpio_put(_data_pin, !_outputs.dpadLeft);
    waitForClock();
    
    // Right Button
    gpio_put(_data_pin, !_outputs.dpadRight);
    waitForClock();
    
    // A button
    gpio_put(_data_pin, !_outputs.a);
    waitForClock();
    
    // X Button
    gpio_put(_data_pin, !_outputs.x);
    waitForClock();
    
    // L Button
    gpio_put(_data_pin, !_outputs.buttonL);
    waitForClock();

    // R Button
    gpio_put(_data_pin, !_outputs.buttonR);
    waitForClock();

    gpio_put(_data_pin, 1);

    rp2040.resumeOtherCore();
}

void SnesBackend::waitForClock() {
    while (gpio_get(_clock_pin));
    while (!gpio_get(_clock_pin));
}

// PIO implementation, sometimes off by a clock pulse leading to incorrect inputs.
// Until this is resolved, falling back to brute forced comms protocol.

// SnesBackend::SnesBackend(
//     InputState &inputs,
//     InputSource **input_sources,
//     size_t input_source_count,
//     uint data_pin,
//     uint clock_pin,
//     uint latch_pin,
//     PIO pio,
//     int sm,
//     int offset
// )
//     : CommunicationBackend(inputs, input_sources, input_source_count),
//       _snes(data_pin, clock_pin, latch_pin, pio, sm, offset) {}

// CommunicationBackendId SnesBackend::BackendId() {
//     return COMMS_BACKEND_SNES;
// }

// void SnesBackend::SendReport() {
//     ScanInputs();

//     // Run gamemode logic
//     UpdateOutputs();

//     // Digital outputs
//     _report.a = _outputs.a;
//     _report.b = _outputs.b;
//     _report.x = _outputs.x;
//     _report.y = _outputs.y;
//     _report.l = _outputs.buttonL;
//     _report.r = _outputs.buttonR;
//     _report.select = _outputs.select;
//     _report.start = _outputs.start;
//     _report.dpad_left = _outputs.dpadLeft || _outputs.leftStickX < 128;
//     _report.dpad_right = _outputs.dpadRight || _outputs.leftStickX > 128;
//     _report.dpad_down = _outputs.dpadDown || _outputs.leftStickY < 128;
//     _report.dpad_up = _outputs.dpadUp || _outputs.leftStickY > 128;

//     _snes.SendReport(_report);
// }

// int SnesBackend::GetOffset() {
//     return _snes.GetOffset();
// }