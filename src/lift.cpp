#include "lift.h"
#include "main.h"
#include <algorithm>
#include <atomic>

// Winch motors: left 21, top right 15, bottom right 19.
pros::Motor liftMotor1(21);
pros::Motor liftMotor2(-15);
pros::Motor liftMotor3(-19);

int liftSpeed = 127;

double matchLoadPosition = 0;
double normalLiftPosition = 0;
double maxLiftPosition = 3130;
double liftPositionTolerance = 20;

bool matchLoadMoving = false;
double matchLoadTarget = 0;

std::atomic<bool> liftAsyncMoving(false);
std::atomic<double> liftAsyncTarget(0);
std::atomic<unsigned int> liftAsyncStart(0);
std::atomic<unsigned int> liftAsyncTimeout(3000);

static void moveAllLiftMotors(int speed) {
    liftMotor1.move(speed);
    liftMotor2.move(speed);
    liftMotor3.move(speed);
}

void liftStop() {
    moveAllLiftMotors(0);
}

void cancelLiftAsync() {
    liftAsyncMoving = false;
    liftStop();
}

bool isLiftAsyncMoving() {
    return liftAsyncMoving.load();
}

void liftSetup() {
    liftMotor1.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    liftMotor2.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    liftMotor3.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);

    // Start with the cascade fully lowered.
    liftMotor1.tare_position();
    liftMotor2.tare_position();
    liftMotor3.tare_position();

    matchLoadMoving = false;
    liftAsyncMoving = false;
    liftStop();

    static pros::Task liftTask([] {
        while (true) {
            if (liftAsyncMoving.load()) {
                const double target = liftAsyncTarget.load();
                const unsigned int start = liftAsyncStart.load();
                const unsigned int timeout = liftAsyncTimeout.load();

                if (moveLiftToPosition(target) ||
                    pros::millis() - start >= timeout) {
                    liftAsyncMoving = false;
                    liftStop();
                }
            }

            pros::delay(20);
        }
    });
}

double getLiftPosition() {
    return liftMotor1.get_position();
}

double getLiftTemperature() {
    return std::max({
        liftMotor1.get_temperature(),
        liftMotor2.get_temperature(),
        liftMotor3.get_temperature()
    });
}

double getNormalLiftPosition() {
    return normalLiftPosition;
}

double getMatchLoadPosition() {
    return matchLoadPosition;
}

double getMaxLiftPosition() {
    return maxLiftPosition;
}

void liftUp() {
    liftAsyncMoving = false;
    cancelMatchLoad();

    if (getLiftPosition() >= maxLiftPosition) {
        liftStop();
        return;
    }

    moveAllLiftMotors(liftSpeed);
}

void liftDown() {
    constexpr int manualDownPower = 80;

    liftAsyncMoving = false;
    cancelMatchLoad();

    if (getLiftPosition() <= 0) {
        liftStop();
        return;
    }

    moveAllLiftMotors(-manualDownPower);
}

static bool moveLiftToPositionWithDownPower(double targetPosition, int downPower) {
    targetPosition = std::clamp(targetPosition, 0.0, maxLiftPosition);
    const double error = targetPosition - getLiftPosition();

    if (error > liftPositionTolerance) {
        moveAllLiftMotors(liftSpeed);
        return false;
    }

    if (error < -liftPositionTolerance) {
        moveAllLiftMotors(-downPower);
        return false;
    }

    liftStop();
    return true;
}

bool moveLiftToPosition(double targetPosition) {
    return moveLiftToPositionWithDownPower(targetPosition, liftSpeed);
}

void liftToPosition(double targetPosition, int timeout) {
    liftToPosition(targetPosition, timeout, liftSpeed);
}

void liftToPosition(double targetPosition, int timeout, int downPower) {
    cancelLiftAsync();
    cancelMatchLoad();

    const int power = std::clamp(downPower, 1, 127);
    const auto start = pros::millis();
    const auto duration = static_cast<unsigned int>(std::max(0, timeout));

    while (pros::millis() - start < duration) {
        if (moveLiftToPositionWithDownPower(targetPosition, power)) {
            break;
        }

        pros::delay(20);
    }

    liftStop();
}

void liftToPositionAsync(double targetPosition, int timeout) {
    cancelMatchLoad();

    liftAsyncMoving = false;
    liftAsyncTarget = std::clamp(targetPosition, 0.0, maxLiftPosition);
    liftAsyncTimeout = static_cast<unsigned int>(std::max(0, timeout));
    liftAsyncStart = pros::millis();
    liftAsyncMoving = true;
}

void toggleMatchLoad() {
    cancelLiftAsync();

    matchLoadTarget = 0;
    matchLoadMoving = true;
}

void updateMatchLoad() {
    if (!matchLoadMoving) {
        return;
    }

    if (moveLiftToPosition(matchLoadTarget)) {
        matchLoadMoving = false;
    }
}

void cancelMatchLoad() {
    matchLoadMoving = false;
}

bool isMatchLoadMoving() {
    return matchLoadMoving;
}