#include "main.h"
#include "robotConfigs.h"
#include "opcontrol.h"
#include "lift.h"
#include "scoring.h"
#include "toggles.h"
#include "autonomous.hpp"
#include "mvlib/Optional/lemlib.hpp"
#include "robodash/core.h"
#include "liblvgl/lvgl.h"
#include "image.h"
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <string>

// auton selector
rd::Selector selector({
    {"Left Auton", AutonCompLeft},
    {"Right Auton", AutonCompRight},
    {"Skills Auton", AutonSkills}
});

// brain display
class OdomScreen {
private:
    rd_view_t* view;
    lv_obj_t* label;
    lv_obj_t* image;
    lv_obj_t* warnBar;
    std::string text;

public:
    explicit OdomScreen(const char* name) {
        view = rd_view_create(name);
        lv_obj_t* root = rd_view_obj(view);

        label = lv_label_create(root);
        lv_obj_set_style_text_font(label, &lv_font_montserrat_16, 0);
        lv_obj_set_style_text_color(label, lv_color_white(), 0);
        lv_obj_align(label, LV_ALIGN_TOP_LEFT, 10, 8);
        lv_label_set_text(label, "");

        image = lv_img_create(root);
        lv_img_set_src(image, &image_dsc);
        lv_obj_align(image, LV_ALIGN_BOTTOM_RIGHT, -10, -10);

        // overheating warning
        warnBar = lv_obj_create(root);
        lv_obj_set_size(warnBar, lv_pct(100), 30);
        lv_obj_align(warnBar, LV_ALIGN_TOP_MID, 0, 0);
        lv_obj_set_style_bg_color(warnBar, lv_color_hex(0xE01010), 0);
        lv_obj_set_style_bg_opa(warnBar, LV_OPA_COVER, 0);
        lv_obj_set_style_border_width(warnBar, 0, 0);
        lv_obj_set_style_radius(warnBar, 0, 0);
        lv_obj_set_style_pad_all(warnBar, 0, 0);
        lv_obj_clear_flag(warnBar, LV_OBJ_FLAG_SCROLLABLE);

        lv_obj_t* warnText = lv_label_create(warnBar);
        lv_obj_set_style_text_font(warnText, &lv_font_montserrat_20, 0);
        lv_obj_set_style_text_color(warnText, lv_color_white(), 0);
        lv_label_set_text(warnText, "Warning: Burnout!");
        lv_obj_center(warnText);

        lv_obj_add_flag(warnBar, LV_OBJ_FLAG_HIDDEN);
    }

    void showWarning(bool on) {
        if (on) {
            lv_obj_clear_flag(warnBar, LV_OBJ_FLAG_HIDDEN);
            lv_obj_move_foreground(warnBar);
            lv_obj_align(label, LV_ALIGN_TOP_LEFT, 10, 36);
        } else {
            lv_obj_add_flag(warnBar, LV_OBJ_FLAG_HIDDEN);
            lv_obj_align(label, LV_ALIGN_TOP_LEFT, 10, 8);
        }
    }

    void clear() {
        text.clear();
    }

    void println(const std::string& line) {
        text += line;
        text += '\n';
    }

    void render() {
        lv_label_set_text(label, text.c_str());
    }

    void focus() {
        rd_view_focus(view);
    }
};

OdomScreen odomScreen("Odometry");

std::atomic<bool> practiceAutonRunning(false);
std::atomic<bool> keepScreenFocus{false};

pros::Task* practiceAutonTask = nullptr;
bool practiceCancelHeld = false;
bool autonConfirmed = false;
std::string selectedAutonName = "Left Auton";

// stops everything
void stopPracticeAutonMotors() {
    chassis.cancelAllMotions();
    left_motor_group.move(0);
    right_motor_group.move(0);

    cancelMatchLoad();
    cancelLiftAsync();
    liftStop();
    scoringStop();
    togglesStop();
}

// removes old auton task
void clearFinishedPracticeTask() {
    if (practiceAutonTask != nullptr && !practiceAutonRunning.load()) {
        practiceAutonTask->remove();
        delete practiceAutonTask;
        practiceAutonTask = nullptr;
    }
}

void startPracticeAuton() {
    if (practiceAutonRunning.load() || !autonConfirmed) {
        return;
    }

    clearFinishedPracticeTask();
    stopPracticeAutonMotors();

    practiceAutonRunning.store(true);

    // run auton in a separate task
    practiceAutonTask = new pros::Task([]() {
        autonomous();
        stopPracticeAutonMotors();
        practiceAutonRunning.store(false);
    });

    controller.rumble(".");
}

void cancelPracticeAuton() {
    if (!practiceAutonRunning.load()) {
        return;
    }

    if (practiceAutonTask != nullptr) {
        practiceAutonTask->remove();
        delete practiceAutonTask;
        practiceAutonTask = nullptr;
    }

    stopPracticeAutonMotors();
    practiceAutonRunning.store(false);
    keepScreenFocus.store(false);
    controller.rumble("..");
}

// gets highest motor temp in the group
double hottestInGroup(pros::MotorGroup& group) {
    double hottest = 0;

    for (double t : group.get_temperature_all()) {
        if (t > hottest) {
            hottest = t;
        }
    }

    return hottest;
}

constexpr double TEMP_BURNOUT = 55.0;

// updates brain screen
void updateScreenTask() {
    double peakClawCurrent = 0;
    unsigned int lastScreenUpdate = pros::millis() - 250;

    while (true) {
        double clawCurrent = getScoringCurrent();

        if (clawCurrent >= 0 && clawCurrent <= 10000) {
            peakClawCurrent = std::max(
                peakClawCurrent,
                clawCurrent
            );
        }

        if (autonConfirmed &&
            pros::millis() - lastScreenUpdate >= 250) {

            lastScreenUpdate = pros::millis();

            auto pose = chassis.getPose();
            char line[96];

            if (keepScreenFocus.load()) {
                odomScreen.focus();
            }

            odomScreen.clear();

            double dtTemp = std::max(
                hottestInGroup(left_motor_group),
                hottestInGroup(right_motor_group)
            );

            double liftTemp = getLiftTemperature();
            double clawTemp = getScoringTemperature();
            double togglesTemp = getTogglesTemperature();

            odomScreen.showWarning(
                std::max({
                    dtTemp,
                    liftTemp,
                    clawTemp,
                    togglesTemp
                }) >= TEMP_BURNOUT
            );

            std::snprintf(
                line, sizeof(line),
                "X: %.2f Y: %.2f",
                pose.x, pose.y
            );
            odomScreen.println(line);

            std::snprintf(
                line, sizeof(line),
                "Theta: %.2f",
                pose.theta
            );
            odomScreen.println(line);

            std::snprintf(
                line, sizeof(line),
                "Casc Height: %.0f",
                getLiftPosition()
            );
            odomScreen.println(line);

            // motor temps
            std::snprintf(
                line, sizeof(line),
                "Temp - DT: %.0f Lift: %.0f Claw: %.0f Tog: %.0f",
                dtTemp, liftTemp, clawTemp, togglesTemp
            );
            odomScreen.println(line);

            // current and highest current recorded
            if (clawCurrent >= 0 && clawCurrent <= 10000) {
                std::snprintf(
                    line, sizeof(line),
                    "Claw: %.0f mA  Peak: %.0f mA",
                    clawCurrent, peakClawCurrent
                );
            } else {
                std::snprintf(
                    line, sizeof(line),
                    "Claw: Error  Peak: %.0f mA",
                    peakClawCurrent
                );
            }

            odomScreen.println(line);

            odomScreen.println(
                driverMode == COMPETITION ? "Mode: Competition" :
                driverMode == SKILLS ? "Mode: Skills" :
                "Mode: Practice"
            );

            if (driverMode != SKILLS) {
                odomScreen.println("Auton: " + selectedAutonName);
            }

            // selected alliance color
            odomScreen.println(
                getToggleAlliance() ?
                "Alliance: RED" :
                "Alliance: BLUE"
            );

            odomScreen.render();
        }

        pros::delay(20);
    }
}

// wait until screen isnt being held
void waitForTouchRelease() {
    while (true) {
        auto touch = pros::screen::touch_status();

        if (touch.touch_status != pros::E_TOUCH_PRESSED &&
            touch.touch_status != pros::E_TOUCH_HELD) {
            break;
        }

        pros::delay(20);
    }
}

// driver mode menu
void selectDriverMode() {
    pros::screen::erase();

    pros::screen::print(
        pros::E_TEXT_MEDIUM, 20, 20, "DRIVER MODE"
    );

    pros::screen::fill_rect(40, 50, 440, 100);
    pros::screen::print(
        pros::E_TEXT_MEDIUM, 150, 65, "COMPETITION"
    );

    pros::screen::fill_rect(40, 115, 440, 165);
    pros::screen::print(
        pros::E_TEXT_MEDIUM, 190, 130, "SKILLS"
    );

    pros::screen::fill_rect(40, 180, 440, 230);
    pros::screen::print(
        pros::E_TEXT_MEDIUM, 185, 195, "PRACTICE"
    );

    waitForTouchRelease();

    while (true) {
        auto touch = pros::screen::touch_status();

        // check where the screen was pressed
        if (touch.touch_status == pros::E_TOUCH_PRESSED &&
            touch.x >= 40 && touch.x <= 440) {

            if (touch.y >= 50 && touch.y <= 100) {
                driverMode = COMPETITION;
                break;
            }

            if (touch.y >= 115 && touch.y <= 165) {
                driverMode = SKILLS;
                break;
            }

            if (touch.y >= 180 && touch.y <= 230) {
                driverMode = PRACTICE;
                break;
            }
        }

        pros::delay(20);
    }
}

// alliance color menu
void selectAlliance() {
    waitForTouchRelease();

    pros::screen::set_eraser(0x000000);
    pros::screen::erase();

    pros::screen::set_pen(0xFFFFFF);
    pros::screen::print(
        pros::E_TEXT_MEDIUM, 150, 20,
        "SELECT ALLIANCE"
    );

    // red button
    pros::screen::set_pen(0xCC0000);
    pros::screen::fill_rect(30, 60, 225, 210);

    pros::screen::set_pen(0xFFFFFF);
    pros::screen::print(
        pros::E_TEXT_LARGE, 95, 120, "RED"
    );

    // blue button
    pros::screen::set_pen(0x0044DD);
    pros::screen::fill_rect(255, 60, 450, 210);

    pros::screen::set_pen(0xFFFFFF);
    pros::screen::print(
        pros::E_TEXT_LARGE, 310, 120, "BLUE"
    );

    while (true) {
        auto touch = pros::screen::touch_status();

        if (touch.touch_status == pros::E_TOUCH_PRESSED &&
            touch.y >= 60 && touch.y <= 210) {

            // red alliance selected
            if (touch.x >= 30 && touch.x <= 225) {
                setToggleAlliance(true);
                break;
            }

            // blue alliance selected
            if (touch.x >= 255 && touch.x <= 450) {
                setToggleAlliance(false);
                break;
            }
        }

        pros::delay(20);
    }

    controller.rumble(".");
    waitForTouchRelease();

    pros::screen::set_pen(0xFFFFFF);
    pros::screen::erase();
}

// choose auton and press a to confirm
void selectAutonomous() {
    selector.focus();

    while (controller.get_digital(pros::E_CONTROLLER_DIGITAL_A)) {
        pros::delay(20);
    }

    while (true) {
        auto chosen = selector.get_auton();

        if (chosen.has_value() &&
            controller.get_digital_new_press(
                pros::E_CONTROLLER_DIGITAL_A
            )) {

            selectedAutonName = chosen->name;
            autonConfirmed = true;
            controller.rumble(".");
            break;
        }

        pros::delay(20);
    }
}

void confirmSkills() {
    odomScreen.focus();
    odomScreen.clear();
    odomScreen.println("Skills ready - press A");

    odomScreen.println(
        getToggleAlliance() ?
        "Alliance: RED" :
        "Alliance: BLUE"
    );

    odomScreen.render();

    while (controller.get_digital(pros::E_CONTROLLER_DIGITAL_A)) {
        pros::delay(20);
    }

    while (!controller.get_digital_new_press(
        pros::E_CONTROLLER_DIGITAL_A
    )) {
        pros::delay(20);
    }

    autonConfirmed = true;
    controller.rumble(".");
}

// mvlib logging stuff
void setupWatches(mvlib::Logger& logger) {
    logger.watch(
        "Cascade Height",
        LogLevel::INFO,
        WatchMode::onInterval,
        150_mvMs,
        []() { return getLiftPosition(); }
    );

    logger.watch(
        "Cascade Temp",
        LogLevel::INFO,
        WatchMode::onInterval,
        2_mvS,
        []() { return getLiftTemperature(); },
        mvlib::LevelOverride<double>{
            .elevatedLevel = LogLevel::WARN,
            .predicate = mvlib::asPredicate<double>(
                [](const double& t) {
                    return t > 50.0;
                }
            ),
            .label = "Cascade Temp HOT"
        }
    );

    logger.watch(
        "Claw Temp",
        LogLevel::INFO,
        WatchMode::onInterval,
        2_mvS,
        []() { return getScoringTemperature(); },
        mvlib::LevelOverride<double>{
            .elevatedLevel = LogLevel::WARN,
            .predicate = mvlib::asPredicate<double>(
                [](const double& t) {
                    return t > 50.0;
                }
            ),
            .label = "Claw Temp HOT"
        }
    );

    logger.watch(
        "Toggles Temp",
        LogLevel::INFO,
        WatchMode::onInterval,
        2_mvS,
        []() { return getTogglesTemperature(); },
        mvlib::LevelOverride<double>{
            .elevatedLevel = LogLevel::WARN,
            .predicate = mvlib::asPredicate<double>(
                [](const double& t) {
                    return t > 50.0;
                }
            ),
            .label = "Toggles Temp HOT"
        }
    );

    logger.watch(
        "Match Load Moving",
        LogLevel::INFO,
        WatchMode::onChange,
        100_mvMs,
        []() { return isMatchLoadMoving(); }
    );

    logger.watch(
        "Practice Auton Run",
        LogLevel::INFO,
        WatchMode::onChange,
        100_mvMs,
        []() { return practiceAutonRunning.load(); }
    );

    logger.watch(
        "Driver Mode",
        LogLevel::INFO,
        WatchMode::onChange,
        250_mvMs,
        []() {
            return static_cast<int>(driverMode);
        }
    );
}

// runs when robot starts
void initialize() {
    // Capture the countdown state before IMU calibration.
    const bool autonomousCountdown =
        pros::competition::is_connected() &&
        pros::competition::is_disabled() &&
        pros::competition::is_autonomous();

    auto& logger = mvlib::Logger::getInstance();

    logger.setRobot({
        .leftDrivetrain = &left_motor_group,
        .rightDrivetrain = &right_motor_group
    });

    chassis.calibrate();
    mvlib::setOdom(&chassis);

    setupWatches(logger);
    logger.start();

    liftSetup();
    scoringSetup();
    togglesSetup();

    if (autonomousCountdown) {
        driverMode = COMPETITION;
        selectedAutonName = "Right Auton";
        autonConfirmed = true;
        setToggleAlliance(true);
    } else {
        selectDriverMode();
        selectAlliance();

        if (driverMode == COMPETITION || driverMode == PRACTICE) {
            selectAutonomous();
        } else {
            confirmSkills();
        }
    }

    odomScreen.focus();
    pros::Task screen_task(updateScreenTask);
}

void disabled() {
    if (practiceAutonRunning.load()) {
        cancelPracticeAuton();
    }

    scoringStop();
    togglesStop();
}

void competition_initialize() {
}

// runs whichever auton was selected
void autonomous() {
    if (selectedAutonName == "Left Auton") {
        AutonCompLeft();
    } else if (selectedAutonName == "Right Auton") {
        AutonCompRight();
    } else if (selectedAutonName == "Skills Auton") {
        AutonSkills();
    }

    stopPracticeAutonMotors();
}

void opcontrol() {
    keepScreenFocus.store(false);
    odomScreen.focus();

    while (true) {
        if (driverMode == PRACTICE) {
            bool yPressed = controller.get_digital_new_press(
                pros::E_CONTROLLER_DIGITAL_Y
            );

            bool rightHeld = controller.get_digital(
                pros::E_CONTROLLER_DIGITAL_RIGHT
            );

            // right arrow cancels practice auton
            if (rightHeld &&
                !practiceCancelHeld &&
                practiceAutonRunning.load()) {
                cancelPracticeAuton();
            }

            practiceCancelHeld = rightHeld;

            // dont run driver controls during auton
            if (practiceAutonRunning.load()) {
                pros::delay(10);
                continue;
            }

            clearFinishedPracticeTask();

            // y starts practice auton
            if (yPressed && !rightHeld) {
                startPracticeAuton();
                pros::delay(10);
                continue;
            }
        }

        // run controls for selected mode
        if (driverMode == COMPETITION) {
            competitionDriver();
        } else if (driverMode == SKILLS) {
            skillsDriver();
        } else {
            practiceDriver();
        }

        pros::delay(10);
    }
}