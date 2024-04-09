#include "main.h"
//#include "pros/apix.h"
#include "CyborgCommunication.hpp"
#include "Command.h"
#include "pros/serial.h"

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
void initialize() {
    pros::lcd::initialize();
    pros::lcd::set_text(1, "Hello PROS User!");

    pros::lcd::register_btn1_cb(on_center_button);
    pros::lcd::clear_line(1);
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
//cy::Cyborg cyborg(21);


class CyborgTest {
#define ODOM_TOTAL_BYTE 28
private:
    uint8_t count = 0;
    uint8_t i = 0;
    std::unique_ptr<pros::Serial> serial;
//    std::queue<std::shared_ptr<Command_t>> cmdQueue;
    float *buf;
    pros::Mutex mutex;
public:
    float pos_x = 0;
    float pos_y = 0;
    float zangle = 0;
    float xangle = 0;
    float yangle = 0;
    float w_z = 0;

    union {
        uint8_t date[ODOM_TOTAL_BYTE];
        float ActVal[6];
    } posture;

    CyborgTest(int serialPort) : serial(std::make_unique<pros::Serial>(serialPort, 115200)) {
        pros::Task t([this] {
            readOdom();
        }, TASK_PRIORITY_MIN + 2);
    }

    void readOdom() {
        printf("TASK RUNNING\n");
        while (true) {

            while (serial->get_read_avail() <= 0) {
                printf("WAITING");
                pros::delay(0);
            }
            uint8_t ch = serial->read_byte();
            printf("\nGot it: %c", ch);

            switch (count) {
                case 0:
                    if (ch == 0x0d) {
                        count++;
                        //Serial.print("\n0!");
                    } else
                        count = 0;
                    break;
                case 1:
                    if (ch == 0x0a) {
                        i = 0;
                        count++;
                        ///Serial.print("-1!");
                    } else if (ch == 0x0d);
                    else
                        count = 0;
                    break;
                case 2:
                    posture.date[i] = ch;
                    i++;
                    if (i >= 24) {
                        i = 0;
                        count++;
                    }
                    break;
                case 3:
                    if (ch == 0x0a) {
                        count++;
                        //Serial.print("-2!");
                    } else
                        count = 0;
                    break;
                case 4:
                    if (ch == 0x0d) {
                        zangle = posture.ActVal[0];
                        xangle = posture.ActVal[1];
                        yangle = posture.ActVal[2];
                        pos_x = posture.ActVal[3];
                        pos_y = posture.ActVal[4];
                        w_z = posture.ActVal[5];
                    }
                    count = 0;
                    break;
                default:
                    count = 0;
                    break;
            }
        }
    }

    auto getPose() {
        struct pos {
            float x = 0, y = 0, theta = 0;
        };
        return pos(isnanf(pos_x) ? 0 : pos_x, isnanf(pos_y) ? 0 : pos_y, isnanf(zangle) ? 0 : zangle);
    }
};



cyborg::Cyborg cyborg1(16);
//pros::Serial serial(16, 512000);

float x;
float y;
float theta;
pros::adi::DigitalIn b('A');

void opcontrol() {
    printf("op\n");
    pros::delay(10);
    auto cmd = cyborg1.addCommand(commands::Command::TEST);
    cmd->waitUntilProcessed();
    printf("%p\n", &cmd);
    printf("%d\n", cmd->returnedDataLen);
    printf("%s\n", cmd->returnedData);
//    printf("%s\n", commands::commandsMap.at(commands::TEST).returnedData);
    while (true) {
//
            auto cmd1 = cyborg1.addCommand(commands::Command::ODOM_GET_POS);
            cmd1->waitUntilProcessed();
            printf("%s\n", cmd1->returnedData);

            memcpy(&x, cmd1->returnedData, 4);
            memcpy(&y, cmd1->returnedData + 4, 4);
            memcpy(&theta, cmd1->returnedData + 8, 4);
            printf("X: %f\tY: %f\tT:%f\n", x, y, theta);
            pros::lcd::print(1, "%f", x);
            pros::lcd::print(2, "%f", y);
            pros::lcd::print(3, "%f", theta);
//
        if(b.get_new_press()) {
            cyborg1.addCommand(commands::Command::ODOM_RESET);
        }

//        printf("working");
//        printf("%s", TEST_CMD.returnedData);
//        uint8_t s = START_CHAR;
//        cyborg1.send(&s);
        pros::delay(100);
    }
}