#pragma once

#include "command_config.hpp"

#ifndef FEED_IN_AFTERWARDS
#define FEED_IN_AFTERWARDS
#endif

namespace commands {
    using namespace command_config;
    enum class Cmd_id {
        TEST = 0x99,
        /**
         * ODOM commands
         */
        ODOM_CALIBRATE = 0x01,
        ODOM_RESET = 0x02,

        ODOM_GET_POS = 0x10,
        ODOM_SET_POS = 0x11,
        /**
         * Sparkfun odom commands
         */
         SPARKFUN_IMU_CALIBRATE = 0x20,
         SPARKFUN_REQUEST_POS_VEL_ACC = 0x21
    };


    inline const std::unordered_map<Cmd_id, Command_t> commands_map = {
            {Cmd_id::TEST, Command_t(Cmd_id::TEST, "HELLO", 3)},
            {Cmd_id::SPARKFUN_IMU_CALIBRATE, Command_t(Cmd_id::SPARKFUN_IMU_CALIBRATE/**errno**/)},
            {Cmd_id::SPARKFUN_REQUEST_POS_VEL_ACC, Command_t(Cmd_id::SPARKFUN_REQUEST_POS_VEL_ACC, 36)}
    };
}
