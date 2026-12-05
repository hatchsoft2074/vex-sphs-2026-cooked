#include "main.h"
#include "toggles.h"
#include <cstdio>

pros::Motor togglesMotor(-13);
pros::Optical toggleOptical(12);

static bool redAlliance = true;

// optical detection settings
constexpr int TOGGLE_PROXIMITY = 80;

// automatic toggle speed in RPM
constexpr int AUTO_TOGGLE_SPEED = 130;

// setup toggles and optical sensor
void togglesSetup() {
    togglesMotor.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);

    // allow sensor to initialize
    pros::delay(250);

    toggleOptical.disable_gesture();
    toggleOptical.set_integration_time(50);

    // turn LED on at full brightness
    int result = toggleOptical.set_led_pwm(100);

    printf("Optical LED result: %d\n", result);
    printf("Optical LED brightness: %d\n",
           toggleOptical.get_led_pwm());
}

// full power manual control
void togglesSpin() {
    togglesMotor.move(127);
}

// stop toggle motor
void togglesStop() {
    togglesMotor.brake();
}

// motor temperature
double getTogglesTemperature() {
    return togglesMotor.get_temperature();
}

// alliance selection
void setToggleAlliance(bool red) {
    redAlliance = red;
}

bool getToggleAlliance() {
    return redAlliance;
}

// automatic color correction
void autoToggle() {
    double hue = toggleOptical.get_hue();
    int proximity = toggleOptical.get_proximity();

    // debug readings every 250ms
    static unsigned int lastDebug = 0;

    if (pros::millis() - lastDebug >= 250) {
        lastDebug = pros::millis();

        printf(
            "Hue: %.2f | Proximity: %d | LED: %d | "
            "RPM: %.1f | Torque: %.2f | Current: %d | "
            "Alliance: %s\n",
            hue,
            proximity,
            toggleOptical.get_led_pwm(),
            togglesMotor.get_actual_velocity(),
            togglesMotor.get_torque(),
            togglesMotor.get_current_draw(),
            redAlliance ? "RED" : "BLUE"
        );
    }

    // stop if no toggle is detected or sensor error
    if (proximity < TOGGLE_PROXIMITY ||
        proximity > 255 ||
        !(hue >= 0 && hue <= 360)) {

        togglesStop();
        return;
    }

    // detect red
    bool isRed = (hue >= 0 && hue <= 30) ||
                 (hue >= 330 && hue <= 360);

    // detect blue
    bool isBlue = hue >= 180 && hue <= 260;

    // check selected alliance
    bool correctColor = redAlliance ? isRed : isBlue;

    if (!correctColor) {
        // closed-loop velocity control
        // automatically increases power under resistance
        togglesMotor.move_velocity(AUTO_TOGGLE_SPEED);
    } else {
        togglesStop();
    }
}