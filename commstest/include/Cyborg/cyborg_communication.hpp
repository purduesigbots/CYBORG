#pragma once

#include <memory>
#include <unordered_map>
#include <memory>
#include "pros/serial.hpp"
#include "pros/adi.hpp"
#include "commands.hpp"
#include "command_config.hpp"
#include <unistd.h>
#include <queue>
#include "rtos_queue.hpp"

namespace cyborg {
    using namespace command_config;

    class Cyborg {
    private:
        friend class Command_t;
        struct Pack {
            std::shared_ptr<Command_t> cmd;
            std::shared_ptr<rtos::Queue<uint8_t>> q;
        };

    public:
        void send(uint8_t *c);

        explicit Cyborg(int serialPort);

        void task();

        void add_command(commands::Cmd_id cmd_id, std::shared_ptr<rtos::Queue<uint8_t>> q);

        void add_command(const Command_t& cmd_config, std::shared_ptr<rtos::Queue<uint8_t>>);

    private:

        std::unique_ptr<pros::Serial> serial;
        std::deque<Pack> cmd_queue;
        pros::Mutex mutex;

        inline bool check_ACK(uint8_t ack) const;

        void push_command(const Pack& pack);

        int run_command(const Pack& pack);

    };

} // Cyborg

