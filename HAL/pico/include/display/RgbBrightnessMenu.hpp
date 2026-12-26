#ifndef _DISPLAY_RGBBRIGHTNESSMENU_HPP
#define _DISPLAY_RGBBRIGHTNESSMENU_HPP

#include "display/DisplayMode.hpp"

class RgbBrightnessMenu : public DisplayMode {
  public:
    RgbBrightnessMenu(Config &config);
    DisplayModeId GetId();
    void HandleControls(
        IntegratedDisplay *instance,
        const DisplayControls &controls,
        Button button
    );
    void UpdateDisplay(IntegratedDisplay *instance, Adafruit_GFX &display);

    // The menu runs on the second core. Call this from the first one, which does all the saves.
    void SaveIfRequested();

  private:
    Config &_config;
    bool _changed = false;
    volatile bool _save_requested = false;
};

#endif