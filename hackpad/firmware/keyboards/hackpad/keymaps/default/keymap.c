#include QMK_KEYBOARD_H

// SW1..SW4 = the 2x2 keys, last one = push button on the encoder.
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT(
        KC_MPRV, KC_MPLY,
        KC_MNXT, KC_MSTP,
        KC_MUTE
    )
};

// Turning the dial changes the volume.
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [0] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU) }
};
