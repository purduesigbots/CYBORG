#include "main.h"
// #include "pros/apix.h"
#include "Cyborg/cyborg_communication.hpp"
#include "Cyborg/command_config.hpp"
#include "Cyborg/commands.hpp"
#include "pros/serial.h"
#include <cstring>
#include "sensor/sparkfun_odom.hpp"

/**
 * A callback function for LLEMU's center button.
 *
 * When this callback is fired, it will toggle line 2 of the LCD text between
 * "I was pressed!" and nothing.
 */
void on_center_button() {
    static bool pressed = false;
    pressed = !pressed;
    if (pressed) {
        pros::lcd::set_text(2, "I was pressed!");
    } else {
        pros::lcd::clear_line(2);
    }
}

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
// auto board = std::make_shared<cyborg::Cyborg>(14);
// auto odom = std::make_shared<Sparkfun_odom>(board);
pros::Serial serial(1, 115200);

void initialize() {
    pros::lcd::initialize();
}

/**
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */
void disabled() {}

/**
 * Runs after initialize(), and before autonomous when connected to the Field
 * Management System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */
void competition_initialize() {}

/**
 * Runs the user autonomous code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the autonomous
 * mode. Alternatively, this function may be called in initialize or opcontrol
 * for non-competition testing purposes.
 *
 * If the robot is disabled or communications is lost, the autonomous task
 * will be stopped. Re-enabling the robot will restart the task, not re-start it
 * from where it left off.
 */
void autonomous() {}

/**
 * Runs the operator control code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the operator
 * control mode.
 *
 * If no competition control is connected, this function will run immediately
 * following initialize().
 *
 * If the robot is disabled or communications is lost, the
 * operator control task will be stopped. Re-enabling the robot will restart the
 * task, not resume it from where it left off.
 */

auto q = std::make_shared<rtos::Queue<char>>(12);
pros::Mutex mtx;
void comm_task() {
    enum State { STARTING_1, STARTING_2, DATAS, ENDING_1, ENDING_2 } current_state = STARTING_1;

    pros::Task([&current_state] {
        std::array<char, 12> data_buffer = {0};
        constexpr char START_1 = 0x0a;
        constexpr char START_2 = 0x05;

        constexpr char END_1 = 0x04;
        constexpr char END_2 = 0x00;
        char redundant = 0xff;
        while (true) {
            mtx.take();
            while (std::cin.rdbuf()->in_avail() <= 0) {
                mtx.give();
                pros::delay(0);
                mtx.take();
            }

            if (current_state == STARTING_1 || current_state == STARTING_2 || current_state == ENDING_1 ||
                current_state == ENDING_2) {
                std::cin.read(&redundant, 1);
                if (redundant == START_1 && current_state == ENDING_2) {
                    current_state = STARTING_1;
                } else if (redundant == START_2 && current_state == STARTING_1) {
                    current_state = STARTING_2;
                } else if (redundant == END_1 && current_state == DATAS) {
                    current_state = ENDING_1;
                } else if (redundant == END_2 && current_state == ENDING_1) {
                    current_state = ENDING_2;
                } else {
                    current_state = STARTING_1;
                }
            } else {
                current_state = DATAS;
                std::cin.read(data_buffer.data(), 12);
                for(auto c : data_buffer) {
                    q->send(&c);
                }
            }
            mtx.give();
            pros::delay(5);
        }
    });
}


auto get_pose() {
    struct Pose {
            float x;
            float y;
            float heading;
    } cur_pose = {};
    mtx.take();
    std::array<char, 12> buffer = {0};
    helper::get_data(q, buffer);
    helper::type_punning<Pose>(cur_pose, buffer);
    mtx.give();
    return cur_pose;
}

void sparkfun_calibrate() {
    constexpr char calibrate_cmd = 0x21;
    fputc(calibrate_cmd, stdout);
}



void opcontrol() {
    printf("op\n");
    pros::delay(100);
    comm_task();
    while (true) { pros::delay(50); }
}