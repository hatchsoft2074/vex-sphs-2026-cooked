
#include "scoring.h"
#include "main.h"

// claw motor
pros::Motor scoringMotor(14);

int scoringSpeed = 127;

void scoringSetup() {
    scoringMotor.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);
    scoringMotor.move(0);
}

void scoringClose() {
    scoringMotor.move(scoringSpeed);
}

void scoringOpen() {
    scoringMotor.move(-scoringSpeed);
}

void scoringStop() {
    scoringMotor.move(0);
}

// motor temp
double getScoringTemperature() {
    return scoringMotor.get_temperature();
}

// current in mA
double getScoringCurrent() {
    return scoringMotor.get_current_draw();
}
