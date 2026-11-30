/*
 * IS31FL3731 driver for the candle's 9 x 16 matrix.
 *
 * Register summary (ISSI IS31FL3731 datasheet):
 *   0xFD                 command register: selects page 0..7 (frames) or 0x0B (function)
 *   Function page 0x0B:
 *     0x00               configuration: mode (0 = picture mode)
 *     0x01               picture display: which frame is shown
 *     0x0A               shutdown: 0 = software shutdown, 1 = normal
 *   Frame pages 0..7:
 *     0x00..0x11         LED on/off, 18 bytes, one bit per LED
 *     0x12..0x23         blink control, 18 bytes
 *     0x24..0xB3         PWM duty, 144 bytes, one per LED
 *
 * The candle uses frames 0 and 1 as a double buffer: each new picture goes to
 * the frame that is not on screen, then the picture-display register flips.
 */
#include "candle_display.h"

#include <math.h>
#include <string.h>

#include "esp_check.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "sdkconfig.h"

#include "candle_board.h"

static const char *TAG = "candle_display";

#define REG_COMMAND      0xFD
#define PAGE_FUNCTION    0x0B
#define FN_CONFIG        0x00
#define FN_PICTURE_FRAME 0x01
#define FN_SHUTDOWN      0x0A
#define FRAME_LED_ONOFF  0x00
#define FRAME_PWM        0x24
#define IS31_LEDS        144
#define I2C_TIMEOUT_MS   50

#ifndef CONFIG_CANDLE_I2C_FREQ_HZ
#define CONFIG_CANDLE_I2C_FREQ_HZ 100000
#endif

static i2c_master_bus_handle_t s_bus;
static i2c_master_dev_handle_t s_dev;
static uint8_t s_shown_frame;
static uint8_t s_brightness = 255;
static uint8_t s_lightness[256];
static bool s_ready;

/*
 * The matrix is the IS31FL3731's standard 16 x 9 charlieplex grid (matrix A
 * plus matrix B) turned on its side to stand portrait. Grid position (gx, gy)
 * is LED index gx + 16 * gy, with gx = 15 - y and gy = x.
 */
int candle_display_led_index(int x, int y)
{
    if (x < 0 || x >= CANDLE_W || y < 0 || y >= CANDLE_H) {
        return -1;
    }
    return (15 - y) + 16 * x;
}

/* CIE 1931 lightness: input is L* scaled to 0..255, output is linear duty. */
static void build_lightness_table(void)
{
    for (int i = 0; i < 256; i++) {
        float l = i * (100.0f / 255.0f);
        float y = (l <= 8.0f) ? l / 903.3f : powf((l + 16.0f) / 116.0f, 3.0f);
        int v = (int)lrintf(y * 255.0f);
        if (i > 0 && v == 0) {
            v = 1; /* keep the dimmest non-zero level visible */
        }
        s_lightness[i] = (uint8_t)(v > 255 ? 255 : v);
    }
}

static esp_err_t write_reg(uint8_t reg, uint8_t val)
{
    uint8_t buf[2] = {reg, val};
    return i2c_master_transmit(s_dev, buf, sizeof(buf), I2C_TIMEOUT_MS);
}

static esp_err_t select_page(uint8_t page)
{
    return write_reg(REG_COMMAND, page);
}

static esp_err_t write_function(uint8_t reg, uint8_t val)
{
    ESP_RETURN_ON_ERROR(select_page(PAGE_FUNCTION), TAG, "select function page");
    return write_reg(reg, val);
}

esp_err_t candle_display_init(void)
{
    if (s_ready) {
        return ESP_OK;
    }
    build_lightness_table();

    i2c_master_bus_config_t bus_cfg = {
        .i2c_port = -1, /* any free port */
        .sda_io_num = CANDLE_PIN_I2C_SDA,
        .scl_io_num = CANDLE_PIN_I2C_SCL,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true, /* the board also has 4.7 k pull-ups */
    };
    ESP_RETURN_ON_ERROR(i2c_new_master_bus(&bus_cfg, &s_bus), TAG, "create I2C bus");

    esp_err_t err = i2c_master_probe(s_bus, CANDLE_IS31_ADDR, I2C_TIMEOUT_MS);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "no IS31FL3731 at 0x%02X on SDA=%d SCL=%d (%s)", CANDLE_IS31_ADDR,
                 CANDLE_PIN_I2C_SDA, CANDLE_PIN_I2C_SCL, esp_err_to_name(err));
        return err;
    }

    i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = CANDLE_IS31_ADDR,
        .scl_speed_hz = CONFIG_CANDLE_I2C_FREQ_HZ,
    };
    ESP_RETURN_ON_ERROR(i2c_master_bus_add_device(s_bus, &dev_cfg, &s_dev), TAG, "add IS31FL3731");

    /*
     * Stay in software shutdown until both frames hold zeros. PWM memory is
     * not reliably clear at power-up, and waking first shows a full-matrix
     * flash.
     */
    ESP_RETURN_ON_ERROR(write_function(FN_SHUTDOWN, 0x00), TAG, "enter shutdown");
    vTaskDelay(pdMS_TO_TICKS(10));
    ESP_RETURN_ON_ERROR(write_reg(FN_CONFIG, 0x00), TAG, "picture mode");
    ESP_RETURN_ON_ERROR(write_reg(FN_PICTURE_FRAME, 0x00), TAG, "show frame 0");

    /* One auto-incrementing write per frame: all LEDs on, no blink, PWM 0. */
    uint8_t buf[1 + 18 + 18 + IS31_LEDS];
    memset(buf, 0, sizeof(buf));
    buf[0] = FRAME_LED_ONOFF;
    memset(buf + 1, 0xFF, 18);
    for (uint8_t frame = 0; frame < 2; frame++) {
        ESP_RETURN_ON_ERROR(select_page(frame), TAG, "select frame %d", frame);
        ESP_RETURN_ON_ERROR(i2c_master_transmit(s_dev, buf, sizeof(buf), I2C_TIMEOUT_MS), TAG,
                            "clear frame %d", frame);
    }
    s_shown_frame = 0;

    ESP_RETURN_ON_ERROR(write_function(FN_SHUTDOWN, 0x01), TAG, "leave shutdown");
    s_ready = true;
    ESP_LOGI(TAG, "IS31FL3731 ready at 0x%02X, I2C %d Hz", CANDLE_IS31_ADDR, CONFIG_CANDLE_I2C_FREQ_HZ);
    return ESP_OK;
}

/* Write 144 duty values (already in LED index order) and flip to them. */
static esp_err_t present(const uint8_t duty[IS31_LEDS])
{
    if (!s_ready) {
        return ESP_ERR_INVALID_STATE;
    }
    uint8_t hidden = s_shown_frame ^ 1;
    uint8_t buf[1 + IS31_LEDS];
    buf[0] = FRAME_PWM;
    memcpy(buf + 1, duty, IS31_LEDS);

    ESP_RETURN_ON_ERROR(select_page(hidden), TAG, "select frame");
    ESP_RETURN_ON_ERROR(i2c_master_transmit(s_dev, buf, sizeof(buf), I2C_TIMEOUT_MS), TAG, "write PWM");
    ESP_RETURN_ON_ERROR(write_function(FN_PICTURE_FRAME, hidden), TAG, "flip frame");
    s_shown_frame = hidden;
    return ESP_OK;
}

esp_err_t candle_display_show(const candle_canvas_t *canvas)
{
    uint8_t duty[IS31_LEDS] = {0};
    const uint32_t gain = s_brightness + 1; /* 1..256 */
    for (int y = 0; y < CANDLE_H; y++) {
        for (int x = 0; x < CANDLE_W; x++) {
            uint32_t v = s_lightness[canvas->px[y][x]];
            duty[candle_display_led_index(x, y)] = (uint8_t)((v * gain) >> 8);
        }
    }
    return present(duty);
}

esp_err_t candle_display_show_raw(const uint8_t pwm[CANDLE_H][CANDLE_W])
{
    uint8_t duty[IS31_LEDS] = {0};
    for (int y = 0; y < CANDLE_H; y++) {
        for (int x = 0; x < CANDLE_W; x++) {
            duty[candle_display_led_index(x, y)] = pwm[y][x];
        }
    }
    return present(duty);
}

void candle_display_set_brightness(uint8_t level)
{
    s_brightness = level;
}

uint8_t candle_display_get_brightness(void)
{
    return s_brightness;
}

esp_err_t candle_display_enable(bool on)
{
    if (!s_ready) {
        return ESP_ERR_INVALID_STATE;
    }
    return write_function(FN_SHUTDOWN, on ? 0x01 : 0x00);
}

i2c_master_bus_handle_t candle_i2c_bus(void)
{
    return s_bus;
}
