
#include "lift.h"
#include "main.h"
#include <algorithm>
#include <atomic>

// winch motors
// left 21, top right 15, bottom right 19
pros::Motor liftMotor1(21);
pros::Motor liftMotor2(-15);
pros::Motor liftMotor3(-19);

int liftSpeed = 127;

// cascade heights
double matchLoadPosition = 0;
double normalLiftPosition = 0;
double maxLiftPosition = 2690;

double liftPositionTolerance = 20;

bool matchLoadMoving = false;
double matchLoadTarget = 0;

// async movement stuff
std::atomic<bool> liftAsyncMoving(false);
std::atomic<double> liftAsyncTarget(0);
std::atomic<unsigned int> liftAsyncStart(0);
std::atomic<unsigned int> liftAsyncTimeout(3000);

// moves all 3 motors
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

    // cascade needs to start all the way down
    liftMotor1.tare_position();
    liftMotor2.tare_position();
    liftMotor3.tare_position();

    matchLoadMoving = false;
    liftAsyncMoving = false;
    liftStop();

    // runs in the background for async movement
    static pros::Task liftTask([] {
        while (true) {
            if (liftAsyncMoving.load()) {
                double target = liftAsyncTarget.load();
                unsigned int start = liftAsyncStart.load();
                unsigned int timeout = liftAsyncTimeout.load();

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

// gets the hottest cascade motor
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

// manual up
void liftUp() {
    liftAsyncMoving = false;
    cancelMatchLoad();

    if (getLiftPosition() >= maxLiftPosition) {
        liftStop();
        return;
    }

    moveAllLiftMotors(liftSpeed);
}

// manual down
void liftDown() {
    liftAsyncMoving = false;
    cancelMatchLoad();

    if (getLiftPosition() <= 0) {
        liftStop();
        return;
    }

    moveAllLiftMotors(-liftSpeed);
}

// moves towards the target
bool moveLiftToPosition(double targetPosition) {
    targetPosition = std::clamp(
        targetPosition,
        0.0,
        maxLiftPosition
    );

    double error = targetPosition - getLiftPosition();

    if (error > liftPositionTolerance) {
        moveAllLiftMotors(liftSpeed);
        return false;
    }

    if (error < -liftPositionTolerance) {
        moveAllLiftMotors(-liftSpeed);
        return false;
    }

    liftStop();
    return true;
}

// waits for the cascade to finish
void liftToPosition(double targetPosition, int timeout) {
    cancelLiftAsync();
    cancelMatchLoad();

    unsigned int start = pros::millis();

    while (
        pros::millis() - start <
        static_cast<unsigned int>(std::max(0, timeout))
    ) {
        if (moveLiftToPosition(targetPosition)) {
            break;
        }

        pros::delay(20);
    }

    liftStop();
}

// moves without waiting
void liftToPositionAsync(double targetPosition, int timeout) {
    cancelMatchLoad();

    liftAsyncMoving = false;
    liftAsyncTarget = std::clamp(
        targetPosition,
        0.0,
        maxLiftPosition
    );
    liftAsyncTimeout =
        static_cast<unsigned int>(std::max(0, timeout));
    liftAsyncStart = pros::millis();
    liftAsyncMoving = true;
}

// lowers to 0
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
