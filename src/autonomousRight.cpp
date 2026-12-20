#include "main.h"
#include "autonomous.hpp"
#include "robotConfigs.h"
#include "lift.h"
#include "scoring.h"
#include "toggles.h"
#include "scoringMacro.h"

void AutonCompRight() {
    // Point 1: start with the Sharpie mark lined up.
    chassis.setPose(0, 0, 0);

    togglesSpin();
    pros::delay(500);
    togglesStop();

    liftToPositionAsync(650, 4000);
    scoringClose();

    // Point 2: curve onto the goal 1 approach, then drive in.
    chassis.moveToPose(-0.25, 18.00, 90.25, 6000,
                       {.maxSpeed = 70, .minSpeed = 30, .earlyExitRange = 3}, false);
    chassis.moveToPoint(7.75, 18.00, 4000, {.maxSpeed = 50}, false);

    scoringStop();
    liftToPosition(315, 4000);
    scoringOpen();

    // Back clear of goal 1, then lower the lift during the curve to point 3.
    chassis.moveToPoint(0.75, 17.50, 3000,
                        {.forwards = false, .maxSpeed = 55,
                         .minSpeed = 25, .earlyExitRange = 1}, false);
    liftToPositionAsync(getNormalLiftPosition(), 4000);
    chassis.moveToPose(-8.25, 15.75, 44.50, 4000,
                       {.forwards = false, .maxSpeed = 55}, false);

    // Point 4: settle at the first stack before closing the claw.
    scoringOpen();
    chassis.moveToPose(9.25, 35.25, 44.50, 4000, {.maxSpeed = 40}, false);
    scoringClose();
    liftToPositionAsync(250, 4000);

    // Point 5: curve toward goal 2, raise the lift, and drive in.
    chassis.moveToPose(18.75, 36.25, 178.25, 6000,
                       {.maxSpeed = 80, .minSpeed = 25, .earlyExitRange = 3}, false);
    liftToPositionAsync(900, 4000);
    chassis.moveToPoint(19.00, 26.25, 4000, {.maxSpeed = 65}, false);

    scoringStop();
    liftToPosition(550, 4000);
    scoringOpen();

    // Back clear of goal 2, then lower the lift during the curve to point 6.
    chassis.moveToPoint(18.75, 35.25, 3000,
                        {.forwards = false, .maxSpeed = 55,
                         .minSpeed = 25, .earlyExitRange = 1}, false);
    liftToPositionAsync(getNormalLiftPosition(), 4000);
    chassis.moveToPose(17.00, 44.50, 132.50, 4000,
                       {.forwards = false, .maxSpeed = 55}, false);

    // Point 7: settle at the second stack before closing the claw.
    scoringOpen();
    chassis.moveToPose(35.00, 25.75, 132.50, 4000, {.maxSpeed = 40}, false);
    scoringClose();
    liftToPositionAsync(250, 4000);

    // Point 8: curve toward goal 3, raise the lift, and drive in.
    chassis.moveToPose(36.75, 17.75, 266.00, 6000,
                       {.maxSpeed = 70, .minSpeed = 30, .earlyExitRange = 3}, false);
    liftToPositionAsync(1300, 4000);
    chassis.moveToPoint(26.75, 17.00, 4000, {.maxSpeed = 50}, false);

    scoringStop();
    liftToPosition(1150, 4000);
    scoringOpen();
}