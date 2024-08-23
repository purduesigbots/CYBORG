#pragma once

#include "command_config.hpp"

#ifndef FEED_IN_AFTERWARDS
#define FEED_IN_AFTERWARDS
#endif

namespace commands {
    using namespace command_config;
    enum class Cmd_id {
        TEST = 0x99,
        ODOM_CALIBRATE = 0x01,
        ODOM_RESET = 0x02,

        ODOM_GET_POS = 0x10,
        ODOM_SET_POS = 0x11
    };


    static std::unordered_map<Cmd_id, Command_t> commands_map = {
            {Cmd_id::TEST, Command_t(Cmd_id::TEST, "HELLO", 2)},
            {Cmd_id::TEST, Command_t(Cmd_id::ODOM_CALIBRATE, FEED_IN_AFTERWARDS 5)}
    };
}
