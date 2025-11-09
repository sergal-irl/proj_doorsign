#include <Arduino.h>
#include <lvgl.h>
#define LGFX_AUTODETECT
#include <LovyanGFX.h>

LGFX tft;
static const uint16_t screenWidth  = 320;
static const uint16_t screenHeight = 240;

#define BUF_SIZE (screenWidth * screenHeight / 10)
static lv_color_t *buf1 = (lv_color_t*)heap_caps_malloc(BUF_SIZE * sizeof(lv_color_t), MALLOC_CAP_DMA);
static lv_color_t *buf2 = (lv_color_t*)heap_caps_malloc(BUF_SIZE * sizeof(lv_color_t), MALLOC_CAP_DMA);

void my_disp_flush(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map) {
    if (tft.getStartCount() == 0) {
        tft.startWrite();
    }
    
    tft.pushImageDMA(area->x1, area->y1, 
                     lv_area_get_width(area), lv_area_get_height(area), 
                     (uint16_t*)px_map); 
    
    lv_display_flush_ready(disp); 
}

//LVGL v9 Touch Read Callback
void my_touchpad_read(lv_indev_t *indev, lv_indev_data_t *data) {
    uint16_t touchX, touchY;
    bool touched = tft.getTouch(&touchX, &touchY);

    if (!touched) {
        data->state = LV_INDEV_STATE_REL;
    } else {
        data->state = LV_INDEV_STATE_PR;
        data->point.x = touchX;
        data->point.y = touchY;
    }
}

// GlobalTick count for LVGL
static uint32_t my_tick_get_cb(void) { return millis(); }

void setup() {
    Serial.begin(115200);
    // --- Hardware Init ---
    tft.begin();
    tft.setRotation(1);
    tft.setBrightness(128);

    lv_init();

    lv_tick_set_cb(my_tick_get_cb);

    lv_display_t *disp = lv_display_create(screenWidth, screenHeight);
    lv_display_set_flush_cb(disp, my_disp_flush);
    lv_display_set_buffers(disp, buf1, buf2, BUF_SIZE * sizeof(lv_color_t), LV_DISPLAY_RENDER_MODE_PARTIAL);

    lv_indev_t *indev = lv_indev_create();
    lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(indev, my_touchpad_read);

    lv_obj_t *label = lv_label_create(lv_screen_active());
    lv_obj_set_style_text_font(label, &lv_font_montserrat_20, 0);
    lv_label_set_text(label, "Hello LVGL v9!");
    lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);
}

void loop() {
    lv_timer_handler();
    delay(5);
}