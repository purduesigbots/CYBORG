
#include "../include/Sensor/sparkfun_odom.hpp"

Sparkfun_odom::Sparkfun_odom(std::shared_ptr<cyborg::Cyborg> board) : board(std::move(board)) {
    m.give();
}

void Sparkfun_odom::calibrate() {
    m.take();
    board->add_command(commands::Cmd_id::SPARKFUN_IMU_CALIBRATE, this->q_for_calibrate);
//    uint8_t err;
//    this->q_for_calibrate->receive(&err);
    m.give();
}

void Sparkfun_odom::task() {
    pros::Task([this] {
        while (true) {
//            printf("loop\n");
            this->m.take();

            this->request_pos_vel_acc();

            this->update();
            this->m.give();
            pros::delay(5);
        }
    });
}

void Sparkfun_odom::request_pos_vel_acc() {
    board->add_command(commands::Cmd_id::SPARKFUN_REQUEST_POS_VEL_ACC, this->q_for_request);
    printf("req sent\n");
    for (size_t i = 0; i < this->q_for_request->get_length(); i++) {
        this->q_for_request->receive(&this->data_buffer[i]);
    }
}

void Sparkfun_odom::update() {
    float x, y, theta;
    memcpy(&x, this->data_buffer.data(), 4);
    memcpy(&y, this->data_buffer.data() + 4, 4);
    memcpy(&theta, this->data_buffer.data() + 8, 4);
    this->pos = AtomicPose{(double )x, (double)y, (double)theta};

    memcpy(&x, this->data_buffer.data() + 12, 4);
    memcpy(&y, this->data_buffer.data() + 16, 4);
    memcpy(&theta, this->data_buffer.data() + 20, 4);
    this->vel = AtomicPose{x, y, theta};

    memcpy(&x, this->data_buffer.data() + 24, 4);
    memcpy(&y, this->data_buffer.data() + 28, 4);
    memcpy(&theta, this->data_buffer.data() + 32, 4);
    this->acc = AtomicPose{x, y, theta};

    std::fill(this->data_buffer.begin(), this->data_buffer.end(), 0);
    pros::lcd::print(0, "x: %.2f, y: %.2f, h: %.2f", this->pos.x.load(), this->pos.y.load(), this->pos.theta.load());
}

Pose Sparkfun_odom::get_pos() const {
    Pose pose = {this->pos.x.load(), this->pos.y.load(), this->pos.theta.load()};
    return pose;
}

Pose Sparkfun_odom::get_vel() const {
    Pose vel = {this->vel.x.load(), this->vel.y.load(), this->vel.theta.load()};
    return vel;
}




