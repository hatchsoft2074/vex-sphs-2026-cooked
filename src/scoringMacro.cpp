
#include "scoringMacro.h"
#include "main.h"
#include "lift.h"

// lowering macro
bool scoringMacroEnabled = false;

void startScoringMacro() {
    cancelLiftAsync();
    cancelMatchLoad();

    // lower the cascade all the way
    scoringMacroEnabled = true;
    liftToPositionAsync(0, 5000);
}

void updateScoringMacro() {
    if (scoringMacroEnabled && !isLiftAsyncMoving()) {
        scoringMacroEnabled = false;
    }
}

bool isScoringMacroRunning() {
    return scoringMacroEnabled && isLiftAsyncMoving();
}

bool isScoringPositionActive() {
    return false;
}
