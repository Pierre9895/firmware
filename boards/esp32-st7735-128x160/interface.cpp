#include "core/powerSave.h"
#include "hal/bright/bright.h"
#include "hal/device.h"
#include "hal/inputs/buttons.h"
#include <interface.h>

#define PREV_BTN 33
#define NEXT_BTN 32
#define SEL_BTN 0

static DeviceButtons buttonsCfg() { return DeviceButtons{PREV_BTN, NEXT_BTN, SEL_BTN}; }

void _setup_gpio() {
    bruceConfigPins.rotation = 1;
    bruceConfigPins.irTx = 12;
    bruceConfigPins.irRx = 34;
    bruceConfigPins.rfTx = 12;
    bruceConfigPins.rfRx = 34;
    bruceConfigPins.i2c_bus = {(gpio_num_t)GPIO_NUM_NC, (gpio_num_t)GPIO_NUM_NC};
    bruceConfigPins.uart_bus = {(gpio_num_t)3, (gpio_num_t)1};
    bruceConfigPins.gps_bus = {(gpio_num_t)3, (gpio_num_t)1};
    bruceConfigPins.badusb_bus = {(gpio_num_t)3, (gpio_num_t)1};
    bruceConfigPins.SDCARD_bus = {GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC};
    hal_buttons_init(buttonsCfg(), 3);
    bruceConfig.colorInverted = 0;
}

void _post_setup_gpio() {
#ifdef TFT_BL
    hal_bright_attach(TFT_BL);
    hal_bright_set(TFT_BL, 100);
#endif
}

void _setBrightness(uint8_t brightval) {
#ifdef TFT_BL
    hal_bright_set(TFT_BL, brightval);
#else
    (void)brightval;
#endif
}

void InputHandler(void) { hal_buttons_poll_3(buttonsCfg()); }

void powerOff() { esp_deep_sleep_start(); }

void checkReboot() {}
