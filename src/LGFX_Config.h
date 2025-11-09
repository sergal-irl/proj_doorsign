#pragma once 

#define LGFX_USE_V1
#include <LovyanGFX.hpp>

class LGFX : public lgfx::LGFX_Device {
private:
    lgfx::Bus_SPI _bus;
    lgfx::Panel_ILI9341 _panel;
    lgfx::Light_PWM _light;
    lgfx::Touch_XPT2046 _touch;

public:
    LGFX(void) {
        // --- 1. BUS CONFIG (SCLK, MOSI, MISO, DC) ---
        {
            auto cfg = _bus.config();
            cfg.spi_host = VSPI_HOST;
            cfg.spi_mode = 0;
            cfg.freq_write = 40000000;
            cfg.freq_read = 20000000;
            
            // --- CONTROL PINS REMAINING ON BUS ---
            cfg.pin_dc = 2; // Data/Command (DC) pin stays here

            // --- SPI DATA PINS ---
            cfg.pin_miso = 12;
            cfg.pin_mosi = 13;
            cfg.pin_sclk = 14;
            
            // *** NOTE: pin_rst REMOVED from Bus_SPI config ***
            
            _bus.config(cfg);
            _panel.setBus(&_bus);
        }

        // --- 2. PANEL CONFIG (CS, RST, Resolution, Color) ---
        {
            auto cfg = _panel.config();
            
            // --- CONTROL PINS ON PANEL ---
            cfg.pin_cs = 15; // Chip Select (CS) pin remains on the Panel config
            cfg.pin_rst = -1; // <--- RST PIN MOVED BACK TO PANEL CONFIG (FIX)

            // --- Resolution ---
            cfg.panel_width = 240;
            cfg.panel_height = 320;
            
            // Ensure memory width/height match panel size
            cfg.memory_width  = 240;
            cfg.memory_height = 320;
            
            // --- Color Order ---
            cfg.invert = false;
            cfg.rgb_order = true; // BGR order is typical for ILI9341 modules
            
            _panel.config(cfg);
        }

        // --- 3. BACKLIGHT CONFIG ---
        {
            auto cfg = _light.config();
            cfg.pin_bl = 21;
            cfg.invert = false;
            cfg.pwm_channel = 7;
            _light.config(cfg);
            _panel.setLight(&_light);
        }

        // --- 4. TOUCH CONFIG ---
        {
            auto cfg = _touch.config();
            cfg.x_min = 200;
            cfg.x_max = 3800;
            cfg.y_min = 240;
            cfg.y_max = 3800;
            cfg.pin_cs = 33;
            cfg.spi_host = VSPI_HOST;
            cfg.freq = 2500000;
            cfg.bus_shared = true;
            _touch.config(cfg);
            _panel.setTouch(&_touch);
        }

        setPanel(&_panel);
    }
};