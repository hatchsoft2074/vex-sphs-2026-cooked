#include "main.h"
#include "opcontrol.h"
#include "robotConfigs.h"
#include "lift.h"
#include "scoring.h"
#include "scoringMacro.h"
#include "toggles.h"
#include <algorithm>

lemlib::ExpoDriveCurve throttle_curve(3, 10, 1.019);
lemlib::ExpoDriveCurve steer_curve(3, 10, 1.019);

// driver expo settings
double anshSteerExpo = 1.019;
double anshThrottleExpo = 1.019;
double evaSteerExpo = 1.019;
double evaThrottleExpo = 1.019;

pros::Controller controller(pros::E_CONTROLLER_MASTER);

DriverMode driverMode = PRACTICE;
bool practiceSkills = false;

// automatic toggle settings
bool autoTogglesEnabled = true;

// auto raise settings
double autoRaiseCurrent = 9999999; // was 1800 b4
double autoRaiseAmount = 300;
unsigned int autoRaiseDetectionTime = 35;
int autoRaiseTimeout = 1000;

bool autoRaiseTriggered = false;
bool highCurrentDetected = false;
unsigned int highCurrentStart = 0;

void resetAutoRaise() {
    autoRaiseTriggered = false;
    highCurrentDetected = false;
    highCurrentStart = 0;
}

// raises the cascade when the claw grabs something
void updateAutoRaise(bool intakeHeld, bool manualLiftHeld) {
    // reset when intake is released
    if (!intakeHeld) {
        resetAutoRaise();
        return;
    }

    // manual controls have priority
    if (manualLiftHeld ||
        isScoringMacroRunning() ||
        isMatchLoadMoving()) {
        autoRaiseTriggered = true;
        highCurrentDetected = false;
        return;
    }

    // only raise once per press
    if (autoRaiseTriggered) {
        return;
    }

    if (isLiftAsyncMoving()) {
        highCurrentDetected = false;
        return;
    }

    double current = getScoringCurrent();

    // check the claw current
    if (current >= autoRaiseCurrent && current <= 10000) {
        if (!highCurrentDetected) {
            highCurrentDetected = true;
            highCurrentStart = pros::millis();
        }

        // check how long current has been high
        if (pros::millis() - highCurrentStart >=
            autoRaiseDetectionTime) {

            autoRaiseTriggered = true;
            highCurrentDetected = false;

            double currentPosition = getLiftPosition();

            if (currentPosition >= 0 &&
                currentPosition < getMaxLiftPosition()) {

                double targetPosition = std::min(
                    currentPosition + autoRaiseAmount,
                    getMaxLiftPosition()
                );

                liftToPositionAsync(
                    targetPosition,
                    autoRaiseTimeout
                );
            }
        }
    } else {
        highCurrentDetected = false;
        highCurrentStart = 0;
    }
}

// hold y and use dpad to change expo
void updateDriverCurves(double &steerExpo, double &throttleExpo) {
    if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_Y)) {
        if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_LEFT))
            steerExpo -= 0.001;

        if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_RIGHT))
            steerExpo += 0.001;

        if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_DOWN))
            throttleExpo -= 0.001;

        if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_UP))
            throttleExpo += 0.001;
    }

    steerExpo = std::max(1.000, steerExpo);
    throttleExpo = std::max(1.000, throttleExpo);

    controller.print(2, 0, "S:%.3f T:%.3f", steerExpo, throttleExpo);
}

void drive(double steerExpo, double throttleExpo) {
    int leftY = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
    int rightX = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);

    lemlib::ExpoDriveCurve throttleCurve(3, 10, throttleExpo);
    lemlib::ExpoDriveCurve steerCurve(3, 10, steerExpo);

    chassis.arcade(
        throttleCurve.curve(leftY),
        steerCurve.curve(rightX),
        true
    );
}

// down arrow lowers cascade
void updateCascadeMacroButton() {
    if (!controller.get_digital(pros::E_CONTROLLER_DIGITAL_Y) &&
        controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_DOWN)) {
        startScoringMacro();
    }

    updateScoringMacro();
}

// x enables/disables automatic toggles
// b manually spins the toggles
void updateToggles() {
    static bool waitForRelease = false;
    static bool xWasHeld = false;
    static bool xUsedForCombo = false;

    bool bHeld = controller.get_digital(
        pros::E_CONTROLLER_DIGITAL_B
    );

    bool xHeld = controller.get_digital(
        pros::E_CONTROLLER_DIGITAL_X
    );

    bool aHeld = controller.get_digital(
        pros::E_CONTROLLER_DIGITAL_A
    );

    // protect practice driver switching combos
    if (driverMode == PRACTICE && xHeld) {
        if (aHeld || bHeld) {
            xUsedForCombo = true;
        }

        if (bHeld) {
            waitForRelease = true;
        }
    }

    // toggle automatic mode when x is released
    if (!xHeld && xWasHeld) {
        if (!xUsedForCombo) {
            autoTogglesEnabled = !autoTogglesEnabled;

            if (autoTogglesEnabled) {
                controller.rumble(".");
            } else {
                controller.rumble("..");
            }
        }

        xUsedForCombo = false;
    }

    xWasHeld = xHeld;

    // wait until b is released after switching drivers
    if (!bHeld) {
        waitForRelease = false;
    }

    // dont move toggles during driver switching
    if (waitForRelease ||
        (driverMode == PRACTICE &&
         xHeld && xUsedForCombo)) {

        togglesStop();

    } else if (bHeld) {
        // manual override
        togglesSpin();

    } else if (autoTogglesEnabled) {
        // automatically correct field toggles
        autoToggle();

    } else {
        // automatic toggles disabled
        togglesStop();
    }
}

// ansh controls
void competitionDriver() {
    updateDriverCurves(anshSteerExpo, anshThrottleExpo);
    drive(anshSteerExpo, anshThrottleExpo);

    updateCascadeMacroButton();
    updateToggles();

    bool liftUpHeld = controller.get_digital(
        pros::E_CONTROLLER_DIGITAL_R1
    );

    bool liftDownHeld = controller.get_digital(
        pros::E_CONTROLLER_DIGITAL_L1
    );

    bool intakeHeld = controller.get_digital(
        pros::E_CONTROLLER_DIGITAL_R2
    );

    bool outtakeHeld = controller.get_digital(
        pros::E_CONTROLLER_DIGITAL_L2
    );

    if (liftUpHeld) {
        liftUp();
    } else if (liftDownHeld) {
        liftDown();
    } else if (!isScoringMacroRunning() &&
               !isLiftAsyncMoving() &&
               !isMatchLoadMoving()) {
        liftStop();
    }

    updateMatchLoad();

    // claw
    if (intakeHeld) {
        scoringClose();
    } else if (outtakeHeld) {
        scoringOpen();
    } else {
        scoringStop();
    }

    updateAutoRaise(
        intakeHeld,
        liftUpHeld || liftDownHeld
    );

    pros::delay(25);
}

// eva controls
void skillsDriver() {
    updateDriverCurves(evaSteerExpo, evaThrottleExpo);
    drive(evaSteerExpo, evaThrottleExpo);

    updateCascadeMacroButton();
    updateToggles();

    bool liftUpHeld = controller.get_digital(
        pros::E_CONTROLLER_DIGITAL_L1
    );

    bool liftDownHeld = controller.get_digital(
        pros::E_CONTROLLER_DIGITAL_L2
    );

    bool intakeHeld = controller.get_digital(
        pros::E_CONTROLLER_DIGITAL_R1
    );

    bool outtakeHeld = controller.get_digital(
        pros::E_CONTROLLER_DIGITAL_R2
    );

    if (liftUpHeld) {
        liftUp();
    } else if (liftDownHeld) {
        liftDown();
    } else if (!isScoringMacroRunning() &&
               !isLiftAsyncMoving() &&
               !isMatchLoadMoving()) {
        liftStop();
    }

    updateMatchLoad();

    // claw
    if (intakeHeld) {
        scoringClose();
    } else if (outtakeHeld) {
        scoringOpen();
    } else {
        scoringStop();
    }

    updateAutoRaise(
        intakeHeld,
        liftUpHeld || liftDownHeld
    );

    pros::delay(25);
}

// x+a for ansh, x+b for eva
void practiceDriver() {
    if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_X) &&
        controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_A)) {

        // register combo before switching drivers
        updateToggles();
        togglesStop();

        resetAutoRaise();
        practiceSkills = false;
        controller.rumble(".-");
        pros::delay(500);
    }

    if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_X) &&
        controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_B)) {

        // register combo before switching drivers
        updateToggles();
        togglesStop();

        resetAutoRaise();
        practiceSkills = true;
        controller.rumble("-...");
        pros::delay(500);
    }

    if (practiceSkills) {
        skillsDriver();
    } else {
        competitionDriver();
    }
}