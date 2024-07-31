#include <config.pb.h>
#include <FastLED.h>

//MB1 6.3%

//LF4 6.2%
//LF3 13.4%
//LF2 21.2%
//LF1 28.4%
//LF5 20.0%
//LF6 42.1%
//LF7 35.6%
//LF8 27.9%

//LT1 30.3%
//LT2 36.1%
//LT3 36.7%
//LT4 31.0%
//LT5 24.6%
//LT6 45.4%

//RF1 71.6%
//RF2 78.8%
//RF3 86.6%
//RF4 93.8%
//RF5 71.6%
//RF6 78.8%
//RF7 86.6%
//RF8 93.8%
//RF9 78.0%
//RF10 48.7%
//RF11 55.8%
//RF12 63.7%
//RF13 48.7%
//RF14 55.8%
//RF15 63.7%
//RF16 55.1%

//RT1 69.7%
//RT2 63.9%
//RT3 63.3%
//RT4 69.0%
//RT5 75.4%

typedef struct _ButtonToColorMappingHSV {
    Button button; /* The button to apply the LED color to. */
    CHSV color; /* The RGB color value to apply. */
} ButtonToColorMappingHSV;

ButtonToColorMappingHSV RGB_Wave_StarterHSV[36] = {
    { .button = BTN_MB1, .color = CHSV((0.063 * 255), 255, 255) },

    { .button = BTN_LF4, .color = CHSV((0.062 * 255), 255, 255) },
    { .button = BTN_LF3, .color = CHSV((0.134 * 255), 255, 255) },
    { .button = BTN_LF2, .color = CHSV((0.212 * 255), 255, 255) },
    { .button = BTN_LF1, .color = CHSV((0.284 * 255), 255, 255) },
    { .button = BTN_LF5, .color = CHSV((0.200 * 255), 255, 255) },
    { .button = BTN_LF6, .color = CHSV((0.421 * 255), 255, 255) },
    { .button = BTN_LF7, .color = CHSV((0.356 * 255), 255, 255) },
    { .button = BTN_LF8, .color = CHSV((0.279 * 255), 255, 255) },

    { .button = BTN_LT1, .color = CHSV((0.303 * 255), 255, 255) },
    { .button = BTN_LT2, .color = CHSV((0.361 * 255), 255, 255) },
    { .button = BTN_LT3, .color = CHSV((0.367 * 255), 255, 255) },
    { .button = BTN_LT4, .color = CHSV((0.310 * 255), 255, 255) },
    { .button = BTN_LT5, .color = CHSV((0.246 * 255), 255, 255) },
    { .button = BTN_LT6, .color = CHSV((0.454 * 255), 255, 255) },

    { .button = BTN_RF1, .color = CHSV((0.716 * 255), 255, 255) },
    { .button = BTN_RF2, .color = CHSV((0.788 * 255), 255, 255) },
    { .button = BTN_RF3, .color = CHSV((0.866 * 255), 255, 255) },
    { .button = BTN_RF4, .color = CHSV((0.938 * 255), 255, 255) },
    { .button = BTN_RF5, .color = CHSV((0.716 * 255), 255, 255) },
    { .button = BTN_RF6, .color = CHSV((0.788 * 255), 255, 255) },
    { .button = BTN_RF7, .color = CHSV((0.866 * 255), 255, 255) },
    { .button = BTN_RF8, .color = CHSV((0.938 * 255), 255, 255) },
    { .button = BTN_RF9, .color = CHSV((0.780 * 255), 255, 255) },

    { .button = BTN_RF10, .color = CHSV((0.487 * 255), 255, 255) },
    { .button = BTN_RF11, .color = CHSV((0.558 * 255), 255, 255) },
    { .button = BTN_RF12, .color = CHSV((0.637 * 255), 255, 255) },
    { .button = BTN_RF13, .color = CHSV((0.487 * 255), 255, 255) },
    { .button = BTN_RF14, .color = CHSV((0.558 * 255), 255, 255) },
    { .button = BTN_RF15, .color = CHSV((0.637 * 255), 255, 255) },
    { .button = BTN_RF16, .color = CHSV((0.551 * 255), 255, 255) },

    { .button = BTN_RT1, .color = CHSV((0.697 * 255), 255, 255) },
    { .button = BTN_RT2, .color = CHSV((0.639 * 255), 255, 255) },
    { .button = BTN_RT3, .color = CHSV((0.633 * 255), 255, 255) },
    { .button = BTN_RT4, .color = CHSV((0.690 * 255), 255, 255) },
    { .button = BTN_RT5, .color = CHSV((0.754 * 255), 255, 255) },

};



ButtonToColorMapping RGB_Wave_Starter[36] = {
    { .button = BTN_MB1, .color = 0xFF6000 },

    { .button = BTN_LF4, .color = 0xFF5F00 },
    { .button = BTN_LF3, .color = 0xFFCC00 },
    { .button = BTN_LF2, .color = 0xBAFF00 },
    { .button = BTN_LF1, .color = 0x4BFF00 },
    { .button = BTN_LF5, .color = 0x86FF00 },
    { .button = BTN_LF6, .color = 0x00FF86 },
    { .button = BTN_LF7, .color = 0x00FF23 },
    { .button = BTN_LF8, .color = 0x53FF00 },

    { .button = BTN_LT1, .color = 0x2EFF00 },
    { .button = BTN_LT2, .color = 0x00FF2A },
    { .button = BTN_LT3, .color = 0x00FF34 },
    { .button = BTN_LT4, .color = 0x24FF00 },
    { .button = BTN_LT5, .color = 0x86FF00 },
    { .button = BTN_LT6, .color = 0x00FFB9 },

    { .button = BTN_RF1, .color = 0x4B00FF },
    { .button = BTN_RF2, .color = 0xBA00FF },
    { .button = BTN_RF3, .color = 0xFF00CD },
    { .button = BTN_RF4, .color = 0xFF005F },
    { .button = BTN_RF5, .color = 0x4B00FF },
    { .button = BTN_RF6, .color = 0xBA00FF },
    { .button = BTN_RF7, .color = 0xFF00CD },
    { .button = BTN_RF8, .color = 0xFF005F },
    { .button = BTN_RF9, .color = 0xAD00FF },

    { .button = BTN_RF10, .color = 0x00FFEB },
    { .button = BTN_RF11, .color = 0x00A6FF },
    { .button = BTN_RF12, .color = 0x002DFF },
    { .button = BTN_RF13, .color = 0x00FFEB },
    { .button = BTN_RF14, .color = 0x00A6FF },
    { .button = BTN_RF15, .color = 0x002DFF },
    { .button = BTN_RF16, .color = 0x00B1FF },

    { .button = BTN_RT1, .color = 0x2E00FF },
    { .button = BTN_RT2, .color = 0x002AFF },
    { .button = BTN_RT3, .color = 0x0034FF },
    { .button = BTN_RT4, .color = 0x2400FF },
    { .button = BTN_RT5, .color = 0x8600FF },
};