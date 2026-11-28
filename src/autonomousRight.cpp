#include "main.h"
#include "autonomous.hpp"
#include "robotConfigs.h"
#include "lift.h"
#include "scoring.h"
#include "toggles.h"
#include "scoringMacro.h"

void AutonCompRight() {
chassis.setPose(61, 8, 310);
togglesSpin();
pros::delay(500);

togglesStop();
liftToPosition(650);
chassis.moveToPoint(50.5, 19, 4000, {.forwards = true, .maxSpeed = 80, .minSpeed = 0}, false);
chassis.turnToHeading(320, 2000, {.maxSpeed = 80, .minSpeed = 0}, false);
liftToPosition(315);
scoringOpen();
chassis.moveToPoint(56, 5.5, 4000, {.forwards = false, .maxSpeed = 80, .minSpeed = 0}, false);
chassis.turnToHeading(295, 2000, {.maxSpeed = 80, .minSpeed = 0}, false);
liftToPosition(getNormalLiftPosition());
scoringStop();
scoringClose();
chassis.moveToPose(33.5, 16, 300, 4000, {.forwards = true, .lead = 0.447, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.moveToPose(28, 19, 305, 4000, {.forwards = true, .lead = 0, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(305, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPositionAsync(900);

chassis.moveToPose(43, 24, 90, 4000, {.forwards = true, .lead = 0.586, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(90, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPosition(550);
scoringOpen();
chassis.moveToPoint(27.5, 27, 4000, {.forwards = false, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(45, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
scoringStop();
liftToPositionAsync(100);

scoringClose();
chassis.moveToPoint(38, 38, 4000, {.forwards = true, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(45, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPosition(getNormalLiftPosition());
chassis.moveToPoint(42, 41, 4000, {.forwards = true, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(40, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPositionAsync(1300);

chassis.moveToPose(46.5, 26, 180, 4000, {.forwards = true, .lead = 0.705, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(180, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPosition(1100);
scoringOpen();
chassis.moveToPoint(46.5, 47, 4000, {.forwards = false, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(90, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
scoringStop();
liftToPosition(getNormalLiftPosition());
}