#include "modes/64.hpp"

#define ANALOG_STICK_MIN 28
#define ANALOG_STICK_NEUTRAL 128
#define ANALOG_STICK_MAX 228

Smash64::Smash64() : ControllerMode() {
}

void Smash64::SetConfig(GameModeConfig &config) {
    InputMode::SetConfig(config);
}

void Smash64::HandleSocd(InputState &inputs) {
    InputMode::HandleSocd(inputs);
}

void Smash64::UpdateDigitalOutputs(const InputState &inputs, OutputState &outputs) {
    outputs.a = inputs.rt1;
    outputs.b = inputs.rf1;
    outputs.x = inputs.rf2;
    outputs.y = inputs.rf6;
    outputs.triggerRDigital = inputs.rf3; //R

    outputs.buttonR = inputs.rf5; //Z

    outputs.start = inputs.mb7;
    outputs.select = inputs.mb6;
    outputs.home = inputs.mb5;
    outputs.capture = inputs.mb4;

    outputs.triggerLDigital = inputs.rf9; //L

    outputs.leftStickLeft = inputs.lf3;
    outputs.leftStickRight = inputs.lf1;
    outputs.leftStickDown = inputs.lf2;
    outputs.leftStickUp = inputs.rf4;

    outputs.rightStickLeft = inputs.rt3;
    outputs.rightStickRight = inputs.rt5;
    outputs.rightStickDown = inputs.rt2;
    outputs.rightStickUp = inputs.rt4;

    outputs.dpadLeft = inputs.lf3;
    outputs.dpadRight = inputs.lf1;
    outputs.dpadDown = inputs.lf2;
    outputs.dpadUp = inputs.lt1;
}

void Smash64::UpdateAnalogOutputs(const InputState &inputs, OutputState &outputs) {
    OutputState outputBuffer = OutputState();

    // Coordinate calculations to make modifier handling simpler.
    UpdateDirections(
        inputs.lf3, // Left
        inputs.lf1, // Right
        inputs.lf2, // Down
        inputs.rf4, // Up
        false, // C-Left
        false, // C-Right
        false, // C-Down
        false, // C-Up
        ANALOG_STICK_MIN,
        ANALOG_STICK_NEUTRAL,
        ANALOG_STICK_MAX,
        outputBuffer
    );

    outputs.leftStickX = outputBuffer.leftStickX;
    outputs.leftStickY = outputBuffer.leftStickY;
    outputs.rightStickX = outputBuffer.rightStickX;
    outputs.rightStickY = outputBuffer.rightStickY;
    outputs.triggerLAnalog = outputBuffer.triggerLAnalog;
    outputs.triggerRAnalog = outputBuffer.triggerRAnalog;
}
