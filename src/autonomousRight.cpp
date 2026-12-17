#include "main.h"
#include "autonomous.hpp"
#include "robotConfigs.h"
#include "lift.h"
#include "scoring.h"
#include "toggles.h"
#include "scoringMacro.h"

void AutonCompRight() {
chassis.setPose(63, 5, 270);
togglesSpin();
pros::delay(500);

togglesStop();
liftToPositionAsync(650, 4000);

scoringClose();
chassis.moveToPoint(46.5, 5, 4000, {.forwards = true, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(0, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
chassis.moveToPoint(46.5, 18, 4000, {.forwards = true, .maxSpeed = 127, .minSpeed = 0}, false);
scoringStop();
liftToPosition(315, 4000);
scoringOpen();
chassis.moveToPoint(46.5, 5, 4000, {.forwards = false, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(310, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPosition(30, 4000);
liftToPosition(getNormalLiftPosition(), 500);
scoringStop();
chassis.moveToPoint(34.75, 14.25, 4000, {.forwards = true, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(310, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
scoringOpen();
chassis.moveToPoint(23.5, 23.5, 4000, {.forwards = true, .maxSpeed = 127, .minSpeed = 0}, false);

liftToPositionAsync(250, 4000);
chassis.turnToHeading(90, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPositionAsync(900, 4000);

scoringClose();
chassis.moveToPose(41.5, 23.5, 90, 4000, {.forwards = true, .lead = 0, .maxSpeed = 127, .minSpeed = 0}, false);
scoringStop();
liftToPosition(550, 4000);
scoringOpen();
chassis.moveToPoint(23.5, 23.5, 4000, {.forwards = false, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(40, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPosition(30, 4000);
liftToPosition(getNormalLiftPosition(), 500);
scoringStop();
chassis.moveToPoint(35.25, 35.25, 4000, {.forwards = true, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(45, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
scoringOpen();
chassis.moveToPoint(46.75, 46.75, 4000, {.forwards = true, .maxSpeed = 127, .minSpeed = 0}, false);

liftToPositionAsync(250, 4000);
chassis.turnToHeading(180, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPositionAsync(1300, 4000);

scoringClose();
chassis.moveToPoint(46.75, 28.75, 4000, {.forwards = true, .maxSpeed = 127, .minSpeed = 0}, false);
scoringStop();
liftToPosition(1300, 4000);
scoringOpen();
}