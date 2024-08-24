#include "main.h"
//#include "pros/apix.h"
#include "Cyborg/cyborg_communication.hpp"
#include "Cyborg/command_config.hpp"
#include "Cyborg/commands.hpp"
#include "pros/serial.h"
#include <cstring>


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
cyborg::Cyborg board(21);

void initialize() {
    pros::delay(300);
    board.task();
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


void task() {
    auto msg_q = std::make_shared<rtos::Queue<uint8_t>>(2);
//    board.add_command(commands::Cmd_id::TEST, msg_q);
    pros::Task([msg_q] {
                   while (true) {
                       board.add_command(commands::Cmd_id::TEST, msg_q);
                       printf("command send\n");
                       std::array<uint8_t, 2> buffer{};
                       printf("waiting\n");
                       for (size_t i = 0; i < msg_q->get_length(); i++) {
                           msg_q->receive(&buffer[i]);
                       }

                       printf("received\n");
                       printf("%.*s\n", msg_q->get_length() * sizeof(char), buffer.data());
                       pros::delay(1);
                   }
               }
    );
}


void opcontrol() {

    printf("op\n");
    pros::delay(10);
    task();
    while (true) {
//        printf("working");
//        printf("%s", TEST_CMD.returnedData);
//        uint8_t s = START_CHAR;
//        cyborg1.send(&s);
        pros::delay(100);
    }
}