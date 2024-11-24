#pragma once

#include <memory>
#include <unordered_map>
#include <unistd.h>
#include <queue>

#include "pros/serial.hpp"
#include "pros/adi.hpp"

#include "commands.hpp"
#include "command_config.hpp"
#include "rtos_queue.hpp"

namespace cyborg {
    using namespace command_config;

    class Cyborg {
    public:

        explicit Cyborg(int serialPort);

        void task();

        void add_command(commands::Cmd_id cmd_id, std::shared_ptr<rtos::Queue<uint8_t>> q);

        void add_command(const Command_t &cmd_config, std::shared_ptr<rtos::Queue<uint8_t>>);

        [[deprecated("This method send raw data. Can only be use for testing.")]] void send(uint8_t *c);

    private:

        friend class Command_t;

        struct Pack {
            std::shared_ptr<Command_t> cmd;
            std::shared_ptr<rtos::Queue<uint8_t>> q;
        };

    private:

        inline bool check_ACK(uint8_t ack) const;

        void push_command(const Pack &pack);

        int run_command(const Pack &pack);

    private:

        std::unique_ptr<pros::Serial> serial;
        std::deque<Pack> cmd_queue;
        pros::Mutex mutex;
    };

} // Cyborg

