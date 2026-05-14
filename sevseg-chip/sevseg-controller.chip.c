#include "wokwi-api.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  pin_t segment_pins[7];
} chip_state_t;

const uint8_t font[] = {
  ['0'] = 0b11000000,
  ['1'] = 0b11111001,
  ['2'] = 0b10100100,
  ['3'] = 0b10110000,
  ['4'] = 0b10011001,
  ['5'] = 0b10010010,
  ['6'] = 0b10000010,
  ['7'] = 0b11111000,
  ['8'] = 0b10000000,
  ['9'] = 0b10010000,
  ['A'] = 0b10001000,
  ['B'] = 0b10000011,
  ['C'] = 0b11000110,
  ['D'] = 0b10100001,
  ['E'] = 0b10000110,
  ['F'] = 0b10001110,
};

static void on_uart_rx_data(void *user_data, uint8_t byte) {
  chip_state_t *chip = user_data;
  uint8_t font_char = font[byte];
  if (font_char) {
    for (int bit = 0; bit < 7; bit++) {
      uint8_t bit_value = font_char & (1 << bit);
      pin_write(chip->segment_pins[bit], bit_value ? HIGH : LOW);
    }
  }
}
void chip_init() {
  chip_state_t *chip = malloc(sizeof(chip_state_t));
// 1. Init all SEG_x pins as output
  chip->segment_pins[0] = pin_init("SEG_A", OUTPUT_HIGH);
  chip->segment_pins[1] = pin_init("SEG_B", OUTPUT_HIGH);
  chip->segment_pins[2] = pin_init("SEG_C", OUTPUT_HIGH);
  chip->segment_pins[3] = pin_init("SEG_D", OUTPUT_HIGH);
  chip->segment_pins[4] = pin_init("SEG_E", OUTPUT_HIGH);
  chip->segment_pins[5] = pin_init("SEG_F", OUTPUT_HIGH);
  chip->segment_pins[6] = pin_init("SEG_G", OUTPUT_HIGH);

// 2. Listen for UART data on RX
const uart_config_t uart_config = {
  .tx = NO_PIN,
  .rx = pin_init("RX", INPUT),
  .baud_rate = 115200,
  .rx_data = on_uart_rx_data,
  .user_data = chip,
};
uart_init(&uart_config);

}


