#include "main.h"
#include "autonomous.hpp"
#include "robotConfigs.h"
#include "lift.h"
#include "scoring.h"
#include "toggles.h"
#include "scoringMacro.h"

void AutonCompRight() {
chassis.setPose(61, 10, 310);
togglesSpin();
pros::delay(500);

togglesStop();
liftToPosition(650);
chassis.moveToPose(46, 24, 315, 4000, {.forwards = true, .lead = 0.453, .maxSpeed = 127, .minSpeed = 1}, false);
chassis.turnToHeading(315, 2000, {.maxSpeed = 127, .minSpeed = 1}, false);
liftToPosition(315);
scoringOpen();
chassis.moveToPoint(60.5, 10, 4000, {.forwards = false, .maxSpeed = 127, .minSpeed = 0}, false);
liftToPosition(getNormalLiftPosition());
scoringStop();
chassis.moveToPose(34, 17, 300, 4000, {.forwards = true, .lead = 0.183, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(300, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
scoringClose();
chassis.moveToPose(28.5, 20.5, 305, 4000, {.forwards = true, .lead = 0, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(305, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPositionAsync(900);

chassis.moveToPose(42, 23.5, 90, 4000, {.forwards = true, .lead = 0.619, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(90, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPosition(550);
scoringOpen();
chassis.moveToPoint(32, 30, 4000, {.forwards = false, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(45, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
scoringStop();
liftToPositionAsync(100);

chassis.moveToPoint(38, 38, 4000, {.forwards = true, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(45, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPosition(getNormalLiftPosition());
scoringClose();
chassis.moveToPoint(43, 42, 4000, {.forwards = true, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(40, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPositionAsync(1300);

chassis.moveToPose(46.5, 27, 180, 4000, {.forwards = true, .lead = 0.427, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(180, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPosition(1100);
scoringOpen();
chassis.moveToPoint(46.5, 47, 4000, {.forwards = false, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(90, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
scoringStop();
liftToPosition(getNormalLiftPosition());
}