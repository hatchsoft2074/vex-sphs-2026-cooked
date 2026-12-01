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
pros::delay(500);

togglesStop();
liftToPositionAsync(650, 1000);

scoringClose();
chassis.moveToPoint(46.687, 5.417, 1300, {.forwards = true, .maxSpeed = 127, .minSpeed = 1, .earlyExitRange = 2}, false);
chassis.turnToHeading(0, 1200, {.maxSpeed = 127, .minSpeed = 1, .earlyExitRange = 3}, false);
chassis.moveToPoint(46.687, 18.422, 1200, {.forwards = true, .maxSpeed = 60, .minSpeed = 1, .earlyExitRange = 1}, false);
scoringStop();
liftToPosition(315, 800);
scoringOpen();
chassis.moveToPoint(45.63, 6.222, 1200, {.forwards = false, .maxSpeed = 127, .minSpeed = 1, .earlyExitRange = 2}, false);
chassis.turnToHeading(305.538, 1200, {.maxSpeed = 127, .minSpeed = 1, .earlyExitRange = 3}, false);
liftToPosition(30, 1000);
liftToPosition(getNormalLiftPosition(), 500);
scoringStop();
chassis.moveToPoint(32.558, 13.602, 1300, {.forwards = true, .maxSpeed = 127, .minSpeed = 1, .earlyExitRange = .5}, false);
chassis.turnToHeading(315, 600, {.maxSpeed = 127, .minSpeed = 1}, false);
scoringClose();
chassis.moveToPoint(22.422, 21.669, 1800, {.forwards = true, .maxSpeed = 30, .minSpeed = 1}, false);

liftToPositionAsync(250, 1500);
chassis.turnToHeading(86.309, 1700, {.maxSpeed = 60, .minSpeed = 20, .earlyExitRange = 3}, false);
liftToPositionAsync(900, 1500);

chassis.moveToPoint(41.877, 23.566, 1600, {.forwards = true, .maxSpeed = 60, .minSpeed = 1, .earlyExitRange = 1}, false);
scoringStop();
liftToPosition(550, 800);
scoringOpen();
chassis.moveToPoint(25.284, 24.198, 1300, {.forwards = false, .maxSpeed = 127, .minSpeed = 1, .earlyExitRange = 2}, false);
chassis.turnToHeading(41.348, 1200, {.maxSpeed = 127, .minSpeed = 1, .earlyExitRange = 3}, false);
liftToPosition(30, 1500);
liftToPosition(getNormalLiftPosition(), 500);
scoringStop();
chassis.moveToPoint(31.275, 31.168, 1500, {.forwards = true, .maxSpeed = 127, .minSpeed = 1, .earlyExitRange = .5}, false);
chassis.turnToHeading(45, 600, {.maxSpeed = 127, .minSpeed = 1}, false);
scoringClose();
chassis.moveToPoint(44.669, 47.27, 2000, {.forwards = true, .maxSpeed = 30, .minSpeed = 1}, false);

liftToPositionAsync(250, 1500);
chassis.turnToHeading(182.121, 1900, {.maxSpeed = 60, .minSpeed = 20, .earlyExitRange = 3}, false);
liftToPositionAsync(1300, 2000);

chassis.moveToPoint(46.5, 27.5, 2000, {.forwards = true, .maxSpeed = 45, .minSpeed = 1, .earlyExitRange = 1}, false);
scoringStop();
liftToPosition(1250, 800);
scoringOpen();
chassis.moveToPoint(48, 33.75, 600, {.forwards = false, .maxSpeed = 127, .minSpeed = 1, .earlyExitRange = .5}, false);
chassis.turnToHeading(185, 500, {.maxSpeed = 127, .minSpeed = 1, .earlyExitRange = 2}, false);
scoringStop();
liftToPosition(getNormalLiftPosition(), 1800);
}