#pragma once

#include <atomic>

#include "Cyborg/cyborg_communication.hpp"
#include "Cyborg/command_config.hpp"
#include "Cyborg/rtos_queue.hpp"
#include "pros/rtos.hpp"
#include "Cyborg/helper.hpp"

struct AtomicPose;
struct Pose {
    double x;
    double y;
    std::optional<double> theta = std::nullopt;
};

struct AtomicPose_f {
    float x;
    float y;
    float theta;
};


struct AtomicPose {
    std::atomic<double> x;
    std::atomic<double> y;
    std::atomic<double> theta;

    void operator=(const Pose &pose) {
        x = pose.x;
        y = pose.y;
        if (pose.theta.has_value()) {
            theta = pose.theta.value();
        } else {
            theta = NAN;
        }
    }

    void operator=(const AtomicPose_f &pose) {
        x = static_cast<double>(pose.x);
        y = static_cast<double>(pose.y);
        theta = static_cast<double>(pose.theta);
    }

    void operator=(const AtomicPose &pose) {
        x = pose.x.load();
        y = pose.y.load();
        theta = pose.theta.load();
    }
};


class Sparkfun_odom {
public:

    explicit Sparkfun_odom(std::shared_ptr<cyborg::Cyborg> board);

    void calibrate();

    void task();

    Pose get_pos() const;

    Pose get_vel() const;

private:

    void request_pos_vel_acc();

    void update();

private:
    std::shared_ptr<cyborg::Cyborg> board;
    std::shared_ptr<rtos::Queue<uint8_t>> q_for_calibrate = std::make_shared<rtos::Queue<uint8_t>>(1);
    std::shared_ptr<rtos::Queue<uint8_t>> q_for_request = std::make_shared<rtos::Queue<uint8_t>>(36);
    std::array<uint8_t, 36> data_buffer = {0};
    pros::Mutex m;
    AtomicPose pos;
    AtomicPose vel;
    AtomicPose acc;
};

