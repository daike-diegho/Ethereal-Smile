#ifndef CONFIG_H
#define CONFIG_H

// ==================================== \\
// ============== DHD-XS ============== \\
// ==================================== \\

// --------------------
// GPIO
// --------------------

#define LED_PWM_PIN        6

#define I2C_SDA_PIN        0
#define I2C_SCL_PIN        1

#define SPEAKER_PWM_PIN    2

// --------------------
// LED PWM
// --------------------

#define LED_PWM_WRAP       255

// --------------------
// Interaction range
// --------------------

#define DISTANCE_MIN_MM    50
#define DISTANCE_MAX_MM    500
#define DISTANCE_OFF_MM    600

// --------------------
// Audio
// --------------------

#define AUDIO_MIN_HZ       50
#define AUDIO_MAX_HZ       256

#endif
