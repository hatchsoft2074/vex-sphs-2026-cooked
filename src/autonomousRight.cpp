#include "main.h"
#include "autonomous.hpp"
#include "robotConfigs.h"
#include "lift.h"
#include "scoring.h"
#include "toggles.h"
#include "scoringMacro.h"

void AutonCompRight() {
chassis.setPose(63, 8.5, 270);
togglesSpin();
pros::delay(430);

togglesStop();
scoringClose();
liftToPositionAsync(650, 4000);

chassis.moveToPoint(46.5, 8.5, 1200, {.forwards = true, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(0, 1400, {.maxSpeed = 127, .minSpeed = 0}, false);
chassis.moveToPoint(46.5, 18, 1000, {.forwards = true, .maxSpeed = 127, .minSpeed = 0}, false);
scoringStop();
liftToPosition(80, 1000);
pros::delay(250);

scoringOpen();
pros::delay(500);

chassis.moveToPoint(46, 3.5, 1000, {.forwards = false, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(310, 900, {.maxSpeed = 127, .minSpeed = 0}, false);
scoringStop();
liftToPosition(30, 500);
liftToPosition(getNormalLiftPosition(), 500);
chassis.moveToPoint(34.5, 11.75, 1300, {.forwards = true, .maxSpeed = 127, .minSpeed = 1}, false);
chassis.turnToHeading(305, 500, {.maxSpeed = 127, .minSpeed = 1}, false);
scoringClose();
chassis.moveToPoint(20, 23.75, 2000, {.forwards = true, .maxSpeed = 35, .minSpeed = 0}, false);

liftToPositionAsync(250, 4000);
liftToPositionAsync(900, 4000);

chassis.moveToPoint(41.5, 23.5, 2650, {.forwards = true, .maxSpeed = 60, .minSpeed = 0}, false);
scoringStop();
liftToPosition(550, 750);
scoringOpen();
pros::delay(500);

chassis.moveToPoint(21.25, 23.75, 1100, {.forwards = false, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(35, 900, {.maxSpeed = 127, .minSpeed = 0}, false);
scoringStop();
liftToPosition(30, 1000);
liftToPosition(getNormalLiftPosition(), 500);
chassis.moveToPoint(31.5, 36.5, 1100, {.forwards = true, .maxSpeed = 127, .minSpeed = 1}, false);
chassis.turnToHeading(40, 350, {.maxSpeed = 127, .minSpeed = 1}, false);
scoringClose();
chassis.moveToPoint(42.75, 51, 1800, {.forwards = true, .maxSpeed = 35, .minSpeed = 0}, false);

liftToPositionAsync(250, 4000);
chassis.turnToHeading(180, 1300, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPositionAsync(1200, 4000);

chassis.moveToPoint(46.5, 28, 2000, {.forwards = true, .maxSpeed = 55, .minSpeed = 0}, false);
scoringStop();
liftToPosition(1050, 1000);
scoringOpen();
pros::delay(500);

chassis.moveToPoint(46.75, 64, 1500, {.forwards = false, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(90, 1300, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPosition(30,1500);
liftToPosition(getNormalLiftPosition(), 500);
scoringClose();
chassis.moveToPoint(56.5, 64, 1300, {.forwards = true, .maxSpeed = 30, .minSpeed = 0}, false);
liftToPositionAsync(300, 4000);

chassis.moveToPoint(46.75, 63.5, 1000, {.forwards = false, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(180, 950, {.maxSpeed = 127, .minSpeed = 0}, false);
scoringClose();
liftToPositionAsync(1675, 4000);

chassis.moveToPoint(46, 26.5, 2300, {.forwards = true, .maxSpeed = 65, .minSpeed = 0}, false);
chassis.turnToHeading(180, 350, {.maxSpeed = 65, .minSpeed = 0}, false);
scoringStop();
liftToPosition(1550, 850);
scoringOpen();
chassis.moveToPoint(46.75, 63.25, 1500, {.forwards = false, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(90, 950, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPosition(30,2000);
liftToPosition(getNormalLiftPosition(), 500);
}