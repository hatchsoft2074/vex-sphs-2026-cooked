#include "main.h"
#include "autonomous.hpp"
#include "robotConfigs.h"
#include "lift.h"
#include "scoring.h"
#include "toggles.h"
#include "scoringMacro.h"

void AutonCompRight() {
    constexpr int scoringDownPower = 80;

    // Point 1: start with the Sharpie mark lined up.
    chassis.setPose(0, 0, 0);

    togglesSpin();
    pros::delay(500);
    togglesStop();

    liftToPositionAsync(650, 4000);
    scoringClose();

    // Point 2: drive upfield, turn toward goal 1, and drive in.
    chassis.moveToPoint(0.00, 10.25, 1800,
                        {.maxSpeed = 95, .minSpeed = 25, .earlyExitRange = 0.75},
                        false);
    chassis.turnToPoint(8.75, 18.00, 1000,
                        {.maxSpeed = 75, .minSpeed = 20, .earlyExitRange = 5},
                        false);
    chassis.moveToPoint(8.75, 18.00, 1500, {.maxSpeed = 50}, false);

    scoringStop();
    liftToPosition(315, 4000, scoringDownPower);
    scoringOpen();

    // Back clear of goal 1 and lower the lift during the curve to point 3.
    chassis.moveToPoint(0.75, 17.50, 3000,
                        {.forwards = false, .maxSpeed = 75,
                         .minSpeed = 25, .earlyExitRange = 1}, false);
    liftToPositionAsync(getNormalLiftPosition(), 4000);
    chassis.moveToPose(-8.25, 15.75, 44.50, 1350,
                       {.forwards = false, .maxSpeed = 75,
                        .minSpeed = 15, .earlyExitRange = 0.25}, false);

    // Point 4: drive into the first stack.
    scoringOpen();
    chassis.moveToPose(13.99, 39.01, 44.50, 4000,
                       {.maxSpeed = 60, .minSpeed = 15, .earlyExitRange = 0}, false);
    scoringClose();
    liftToPositionAsync(250, 4000);

    // Point 5: reach the lineup, raise the lift, and aim into goal 2.
    chassis.moveToPoint(18.75, 36.25, 2000, {.maxSpeed = 70}, false);
    liftToPositionAsync(900, 4000);
    chassis.turnToPoint(19.00, 25.25, 1000,
                        {.maxSpeed = 65, .minSpeed = 15, .earlyExitRange = 3},
                        false);
    chassis.moveToPoint(19.00, 25.25, 4000, {.maxSpeed = 85}, false);

    scoringStop();
    liftToPosition(550, 4000, scoringDownPower);
    scoringOpen();

    // Back clear of goal 2 and lower the lift during the curve to point 6.
    chassis.moveToPoint(18.75, 35.25, 3000,
                        {.forwards = false, .maxSpeed = 75,
                         .minSpeed = 25, .earlyExitRange = 1}, false);
    liftToPositionAsync(getNormalLiftPosition(), 4000);
    chassis.moveToPose(17.00, 44.50, 132.50, 1450,
                       {.forwards = false, .maxSpeed = 75,
                        .minSpeed = 15, .earlyExitRange = 0.25}, false);

    // Point 7: drive into the second stack at the adjusted target.
    scoringOpen();
    chassis.moveToPose(40.58, 20.01, 132.50, 4000,
                       {.maxSpeed = 60, .minSpeed = 15, .earlyExitRange = 0}, false);
    scoringClose();

    // Point 8: raise the lift during the lineup, then aim into goal 3.
    liftToPositionAsync(1300, 4000);
    chassis.moveToPoint(36.75, 17.75, 1800, {.maxSpeed = 65}, false);
    chassis.turnToPoint(26.75, 17.00, 1000,
                        {.maxSpeed = 65, .minSpeed = 15, .earlyExitRange = 3},
                        false);
    chassis.moveToPoint(26.75, 17.00, 2500, {.maxSpeed = 70}, false);

    scoringStop();
    liftToPosition(1150, 4000, scoringDownPower);
    scoringOpen();

    // Back clear of goal 3 while the claw opens.
    chassis.moveToPoint(34.75, 17.75, 3000,
                        {.forwards = false, .maxSpeed = 45}, false);
    scoringStop();

    // Point 9: lower the cascade while reversing into the matchloader lineup.
    liftToPositionAsync(30, 4000);
    chassis.moveToPose(55.84, 20.48, 178.25, 6000,
                       {.forwards = false, .maxSpeed = 80}, false);
    liftToPositionAsync(getNormalLiftPosition(), 500);
}