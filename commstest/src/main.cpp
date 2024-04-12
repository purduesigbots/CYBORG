#include "main.h"
//#include "pros/apix.h"
#include "CyborgCommunication.hpp"
#include "Command.h"
#include "pros/serial.h"
#include "VOSS/api.hpp"
#include <cstring>

auto cyborg1 = std::make_shared<cyborg::Cyborg>(16);
namespace voss {
    class CyborgLocalizer : public voss::localizer::AbstractLocalizer {
    public:
        CyborgLocalizer(std::shared_ptr<cyborg::Cyborg> cyborg) : mainCyborg(cyborg) {
            this->tare_pose();
        };

        void update() override {
            float odom_x, odom_y, odom_theta;
            auto cmd1 = mainCyborg->addCommand(commands::Command::ODOM_GET_POS);
            cmd1->waitUntilProcessed();
            memcpy(&odom_x, cmd1->returnedData, 4);
            memcpy(&odom_y, cmd1->returnedData + 4, 4);
            memcpy(&odom_theta, cmd1->returnedData + 8, 4);
            odom_x = mm_to_inch(odom_x);
            odom_y = mm_to_inch(odom_y);
            odom_theta = voss::norm(voss::to_radians(odom_theta));
            this->realPose = AtomicPose{odom_x, odom_y, odom_theta};


            double new_theta = voss::norm(odom_theta + this->theta_offset);
            double x_new = x_offset + odom_x * cos(this->theta_offset) - odom_y * sin(this->theta_offset);
            double y_new = y_offset + odom_x * sin(this->theta_offset) + odom_y * cos(this->theta_offset);

            this->pose = voss::AtomicPose{x_new, y_new, new_theta};

            pros::delay(5);
        }

        void set_pose(Pose pose) override {
            float delta_x, delta_y, delta_theta;
            delta_theta = voss::to_radians(pose.theta.value()) - realPose.theta;
            delta_x = (float)pose.x - realPose.x * cos(delta_theta) + realPose.y * sin(delta_theta);//in
            delta_y = (float)pose.y - realPose.y * cos(delta_theta) - realPose.x * sin(delta_theta);//in
            printf("%f, %f, %f\n", delta_x, delta_y, delta_theta);

            this->AbstractLocalizer::set_pose(pose);

            this->theta_offset = voss::norm(delta_theta);
            this->x_offset = delta_x;
            this->y_offset = delta_y;
        }

        void set_pose(double x, double y, double theta) override {
            this->set_pose({x, y, theta});
        }

        void tare_pose() {
            auto cmd = mainCyborg->addCommand(commands::Command::ODOM_RESET);
        }

        void set_pose_cyborg(Pose pose) {
            auto command = commands::commandsMap.at(commands::Command::ODOM_SET_POS);

            float x = (float)(pose.x);
            float y = (float)(pose.y);
            float theta = (float)(pose.theta.value());

            memcpy(command.data, &x, sizeof(float));
            memcpy(command.data + 4, &y, sizeof(float));
            memcpy(command.data + 8, &theta, sizeof(float));
            auto cmd = mainCyborg->addCommand(command);
        }

        void calibrate() {};

        constexpr float mm_to_inch(double mm) {
            return (float)(mm / 25.4);
        }
    private:
        std::atomic<float> theta_offset = 0;
        std::atomic<float> x_offset = 0;
        std::atomic<float> y_offset = 0;
        AtomicPose realPose;

        std::shared_ptr<cyborg::Cyborg> mainCyborg;
    };
};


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
auto odom = std::make_shared<voss::CyborgLocalizer>(cyborg1);

void initialize() {
    pros::lcd::initialize();
    pros::lcd::set_text(1, "Hello PROS User!");

    pros::lcd::register_btn1_cb(on_center_button);
    pros::lcd::clear_line(1);
    odom->begin_localization();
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







pros::adi::DigitalIn b('A');

void opcontrol() {

    printf("op\n");
    pros::delay(10);
    auto cmd = cyborg1->addCommand(commands::Command::TEST);
    cmd->waitUntilProcessed();
    printf("%p\n", &cmd);
    printf("%d\n", cmd->returnedDataLen);
    printf("%s\n", cmd->returnedData);
//    printf("%s\n", commands::commandsMap.at(commands::TEST).returnedData);
    while (true) {
        auto p = odom->get_pose();
        pros::lcd::print(1, "%lf", p.x);
        pros::lcd::print(2, "%lf", p.y);
        pros::lcd::print(3, "%lf", odom->get_orientation_deg());

        if (b.get_new_press()) {
            odom->set_pose(100, 100, 10);
//            odom->tare_pose();
        }

//        printf("working");
//        printf("%s", TEST_CMD.returnedData);
//        uint8_t s = START_CHAR;
//        cyborg1.send(&s);
        pros::delay(100);
    }
}