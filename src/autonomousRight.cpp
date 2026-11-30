#include "main.h"
#include "autonomous.hpp"
#include "robotConfigs.h"
#include "lift.h"
#include "scoring.h"
#include "toggles.h"
#include "scoringMacro.h"

void AutonCompRight() {
chassis.setPose(63.628, 5.417, 270);
togglesSpin();
pros::delay(350);

togglesStop();
liftToPositionAsync(650, 4000);

scoringClose();
chassis.moveToPoint(46.687, 5.417, 4000, {.forwards = true, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(0, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
chassis.moveToPoint(46.687, 18.422, 4000, {.forwards = true, .maxSpeed = 60, .minSpeed = 0}, false);
scoringStop();
liftToPosition(315, 4000);
scoringOpen();
chassis.moveToPoint(45.63, 6.222, 4000, {.forwards = false, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(305.538, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPosition(30, 4000);
liftToPosition(getNormalLiftPosition());
scoringStop();
chassis.moveToPoint(32.558, 13.602, 4000, {.forwards = true, .maxSpeed = 127, .minSpeed = 1}, false);
chassis.turnToHeading(315, 2000, {.maxSpeed = 127, .minSpeed = 1}, false);
scoringClose();
chassis.moveToPoint(22.422, 21.669, 6000, {.forwards = true, .maxSpeed = 30, .minSpeed = 0}, false);

liftToPosition(250, 4000);
chassis.turnToHeading(86.309, 2000, {.maxSpeed = 60, .minSpeed = 0}, false);
liftToPositionAsync(900, 4000);

chassis.moveToPoint(41.877, 23.566, 4000, {.forwards = true, .maxSpeed = 60, .minSpeed = 0}, false);
scoringStop();
liftToPosition(550, 4000);
scoringOpen();
chassis.moveToPoint(25.284, 24.198, 4000, {.forwards = false, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(41.348, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPosition(30, 4000);
liftToPosition(getNormalLiftPosition());
scoringStop();
chassis.moveToPoint(31.275, 31.168, 4000, {.forwards = true, .maxSpeed = 127, .minSpeed = 1}, false);
chassis.turnToHeading(45, 2000, {.maxSpeed = 127, .minSpeed = 1}, false);
scoringClose();
chassis.moveToPoint(44.669, 47.27, 6000, {.forwards = true, .maxSpeed = 30, .minSpeed = 0}, false);

liftToPosition(250, 4000);
chassis.turnToHeading(182.121, 2000, {.maxSpeed = 60, .minSpeed = 0}, false);
liftToPositionAsync(1300, 4000);

chassis.moveToPose(46.974, 27.667, 179.943, 4000, {.forwards = true, .lead = 0.6, .maxSpeed = 60, .minSpeed = 0}, false);
scoringStop();
liftToPosition(1250, 4000);
scoringOpen();
}