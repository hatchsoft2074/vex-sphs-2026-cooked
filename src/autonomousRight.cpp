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
liftToPositionAsync(650, 4000);

chassis.moveToPoint(46.5, 8.5, 900, {.forwards = true, .maxSpeed = 127, .minSpeed = 7}, false);
chassis.turnToHeading(0, 1200, {.maxSpeed = 127, .minSpeed = 7}, false);
chassis.moveToPoint(46.5, 18, 800, {.forwards = true, .maxSpeed = 127, .minSpeed = 0}, false);
liftToPosition(320, 800);
pros::delay(250);

scoringOpen();
pros::delay(500);

chassis.moveToPoint(46, 3.5, 820, {.forwards = false, .maxSpeed = 127, .minSpeed = 5}, false);
chassis.turnToHeading(310, 750, {.maxSpeed = 127, .minSpeed = 5}, false);
scoringStop();
liftToPosition(30, 500);
liftToPosition(getNormalLiftPosition(), 500);
chassis.moveToPoint(34.5, 11.75, 1100, {.forwards = true, .maxSpeed = 127, .minSpeed = 5}, false);
chassis.turnToHeading(305, 450, {.maxSpeed = 127, .minSpeed = 5}, false);
scoringClose();
chassis.moveToPoint(20, 23.75, 1900, {.forwards = true, .maxSpeed = 35, .minSpeed = 0}, false);

liftToPositionAsync(250, 4000);
chassis.turnToHeading(90, 1000, {.maxSpeed = 35, .minSpeed = 5}, false);
liftToPositionAsync(900, 4000);

chassis.moveToPoint(41.5, 23.5, 1500, {.forwards = true, .maxSpeed = 75, .minSpeed = 0}, false);
scoringStop();
liftToPosition(550, 650);
scoringOpen();
pros::delay(500);

chassis.moveToPoint(21.25, 23.75, 1000, {.forwards = false, .maxSpeed = 127, .minSpeed = 5}, false);
chassis.turnToHeading(35, 800, {.maxSpeed = 127, .minSpeed = 5}, false);
scoringStop();
liftToPosition(30, 1000);
liftToPosition(getNormalLiftPosition(), 500);
chassis.moveToPoint(31.5, 36.5, 900, {.forwards = true, .maxSpeed = 127, .minSpeed = 5}, false);
chassis.turnToHeading(40, 350, {.maxSpeed = 127, .minSpeed = 5}, false);
scoringClose();
chassis.moveToPoint(44, 49.75, 1500, {.forwards = true, .maxSpeed = 35, .minSpeed = 0}, false);

liftToPositionAsync(250, 4000);
chassis.turnToHeading(180, 900, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPositionAsync(1200, 4000);

chassis.moveToPoint(46.5, 28, 2300, {.forwards = true, .maxSpeed = 55, .minSpeed = 0}, false);
scoringStop();
liftToPosition(1050, 900);
scoringOpen();
pros::delay(500);

chassis.moveToPoint(46.75, 64, 1400, {.forwards = false, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(90, 1300, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPosition(30,1500);
liftToPosition(getNormalLiftPosition(), 500);
scoringClose();
chassis.moveToPoint(56.75, 63.75, 1800, {.forwards = true, .maxSpeed = 30, .minSpeed = 0}, false);
liftToPositionAsync(300, 4000);

chassis.moveToPoint(46.75, 63.5, 900, {.forwards = false, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(180, 900, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPositionAsync(1675, 4000);

chassis.moveToPoint(46, 26.5, 1950, {.forwards = true, .maxSpeed = 60, .minSpeed = 0}, false);
chassis.turnToHeading(180, 300, {.maxSpeed = 60, .minSpeed = 0}, false);
scoringStop();
liftToPosition(1450, 850);
scoringOpen();
chassis.moveToPoint(46.75, 63.75, 1400, {.forwards = false, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(90, 1000, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPosition(30,1800);
liftToPosition(getNormalLiftPosition(), 500);
scoringClose();
chassis.moveToPoint(56.75, 64.5, 1800, {.forwards = true, .maxSpeed = 127, .minSpeed = 0}, false);
liftToPositionAsync(300, 4000);

chassis.moveToPoint(46.75, 63.5, 900, {.forwards = false, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(180, 900, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPositionAsync(2080, 4000);

chassis.moveToPoint(46.5, 27.25, 2300, {.forwards = true, .maxSpeed = 45, .minSpeed = 0}, false);
chassis.turnToHeading(180, 300, {.maxSpeed = 45, .minSpeed = 0}, false);
scoringStop();
liftToPosition(1850, 850);
scoringOpen();
chassis.moveToPoint(46.25, 47.75, 1400, {.forwards = false, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(220, 1300, {.maxSpeed = 127, .minSpeed = 0}, false);
liftToPosition(30, 2000);
liftToPosition(getNormalLiftPosition(), 500);
chassis.moveToPoint(10.5, 9.75, 4000, {.forwards = true, .maxSpeed = 127, .minSpeed = 0}, false);
chassis.turnToHeading(225, 2000, {.maxSpeed = 127, .minSpeed = 0}, false);
}