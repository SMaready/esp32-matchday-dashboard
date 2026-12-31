#include <Arduino.h>
#include <lvgl.h>
#include "waveshare_lcd_port.h"

constexpr int kDrawWidth = EXAMPLE_LCD_WIDTH;
constexpr int kDrawHeight = EXAMPLE_LCD_HEIGHT;
constexpr int kDrawBufferRows = 40;
constexpr uint32_t kUnitedRed = 0xDA291C;

static esp_panel::drivers::LCD* lcd = nullptr;
static lv_color_t drawPixels[kDrawWidth * kDrawBufferRows];
static lv_disp_draw_buf_t drawBuffer;
static lv_disp_drv_t displayDriver;

void flushDisplay(lv_disp_drv_t* driver, const lv_area_t* area, lv_color_t* pixels);

void setup()
{
  // Setup code here. Runs once.

  // Initialize serial communication
  Serial.begin(115200);

  // Assign the LCD driver object
  lcd = waveshare_lcd_init();

  // Initialize LVGL
  lv_init();

  lv_disp_draw_buf_init(&drawBuffer, drawPixels, nullptr, kDrawWidth * kDrawBufferRows);

  lv_disp_drv_init(&displayDriver);

  displayDriver.hor_res = kDrawWidth;
  displayDriver.ver_res = kDrawHeight;
  displayDriver.flush_cb = flushDisplay;
  displayDriver.draw_buf = &drawBuffer;

  lv_disp_drv_register(&displayDriver);

  lv_obj_t* teamName = lv_label_create(lv_scr_act());
  lv_obj_set_style_text_color(teamName, lv_color_hex(kUnitedRed), 0);
  lv_obj_set_style_text_font(teamName, &lv_font_montserrat_28, 0);
  lv_label_set_text(teamName, "Manchester United");
  lv_obj_center(teamName);
}

void loop()
{
  // Main code here.

  lv_timer_handler();
  delay(5);
}

//-------------------------------------------------

// Function definitions here:
void flushDisplay(lv_disp_drv_t* driver, const lv_area_t* area, lv_color_t* pixels)
{
  const int32_t width = area->x2 - area->x1 + 1;
  const int32_t height = area->y2 - area->y1 + 1;

  lcd->drawBitmap(
    area->x1,
    area->y1,
    width,
    height,
    reinterpret_cast<const uint8_t*>(pixels) // doesn't change any underlying bits
  );

  lv_disp_flush_ready(driver);
}