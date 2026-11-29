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

chassis.moveToPoint(46.687, 5.417, 4000, {.forwards = true, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(0, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
chassis.moveToPoint(46.687, 18.422, 4000, {.forwards = true, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(0, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPosition(315, 4000);
scoringOpen();
chassis.moveToPoint(45.63, 6.222, 4000, {.forwards = false, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(305.538, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPosition(getNormalLiftPosition());
scoringStop();
chassis.moveToPoint(32.198, 14.716, 4000, {.forwards = true, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(315, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
scoringClose();
chassis.moveToPoint(24.296, 22.617, 4000, {.forwards = true, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(86.309, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPositionAsync(900, 4000);

scoringStop();
chassis.moveToPoint(41.877, 23.012, 4000, {.forwards = true, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(87.397, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPosition(550, 4000);
scoringOpen();
chassis.moveToPoint(25.284, 24.198, 4000, {.forwards = false, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(41.348, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPosition(getNormalLiftPosition());
scoringStop();
chassis.moveToPoint(37.728, 37.63, 4000, {.forwards = true, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(45, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
scoringClose();
chassis.moveToPoint(45.827, 45.728, 4000, {.forwards = true, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(182.121, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPositionAsync(1300, 4000);

scoringStop();
chassis.moveToPoint(46.815, 28.543, 4000, {.forwards = true, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(180, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPosition(1100, 4000);
scoringOpen();
chassis.moveToPoint(46.617, 37.432, 4000, {.forwards = false, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(90, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPosition(getNormalLiftPosition());
chassis.moveToPoint(58.864, 37.235, 4000, {.forwards = true, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(90, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
}