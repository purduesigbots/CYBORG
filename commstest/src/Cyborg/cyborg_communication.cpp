//
// Created by Rocky Chen on 2024/3/6.
//

#include "Cyborg/cyborg_communication.hpp"

namespace cyborg {
    Cyborg::Cyborg(int serialPort) : serial(std::make_unique<pros::Serial>(serialPort, 115200)) {
//        this->task();
        mutex.give();
    }

    bool Cyborg::check_ACK(uint8_t ack) const {
//        printf("%x\n", ack);
        return ack == ACK_CODE;
    }

    int Cyborg::run_command(const Pack& pack) { //not async
//        serial->flush();
        auto cmd = pack.cmd;
        serial->write(&cmd->start, sizeof cmd->start);
        serial->write(&cmd->cmd_id, 1);
//        printf("sent cmd\n");
        serial->write(&cmd->data_len, 1);
//        printf("sent datalen\n");

        while (serial->get_read_avail() <= 0) {
//            auto start = pros::micros();
//            while (pros::micros() - start <= 5) {} //stupid shit
            pros::delay(0);
        }

        uint8_t ACK;
        serial->read(&ACK, sizeof ACK);
        if (!this->check_ACK(ACK)) {
//            printf("ACK check not passed\n");
            return -1;
        }
//        printf("ACK check passed\n");

        if (cmd->data_len > 0) {
//            printf("Sending..\n");

            serial->write(cmd->data_to_send.data(), cmd->data_len);
        }

//        printf("after write\n");
        printf("%d\n", cmd->return_data_len);
        if (cmd->return_data_len > 0) {
            while (serial->get_read_avail() < cmd->return_data_len) {
                pros::delay(0);
            }
//            printf("GOT it\n");
            serial->read(cmd->returned_data.data(), cmd->return_data_len);

//            printf("%.*s\n", cmd->return_data_len, cmd->returned_data.data());
        }
        cmd.reset();//release ownership
//        printf("pointer released\n");
        return 1;
    }

    void Cyborg::task() {
        pros::Task running_t([&] {
            while (true) {
                this->mutex.take();
                if (!this->cmd_queue.empty()) {
//                    printf("running command\n");
                    auto pack = this->cmd_queue.front();
                    auto msg_queue = pack.q;
//                    printf("ready to enter process\n");
                    int validate = this->run_command(pack);
                    if (validate == 1) {
//                        printf("success\n");
                    } else {
//                        printf("failed\n");
                        this->mutex.give();
                        pros::delay(0);
                        continue;
                    }
                    uint8_t* data_send = pack.cmd->returned_data.data();
                    // slightly concerning about not returning data, but we can still return the start of the vector
                    // this basically works as a mutex
                    // so ig its fine
//                    printf("sending data\n");
                    for(size_t i = 0; i < pack.cmd->return_data_len; i++) {
                        msg_queue->send(&data_send[i]);
                    }

                    msg_queue.reset(); // this reset release the shared pointer

//                    printf("%p\n", &cmd);
//                    printf("%.*s\n", pack.cmd->return_data_len, pack.cmd->returned_data.data());
                    this->cmd_queue.pop_front();
                }
                mutex.give();
                pros::delay(0);
            }
        }, TASK_PRIORITY_MIN + 2); // same as lvgl task
    }

    void Cyborg::push_command(const cyborg::Cyborg::Pack& cmd) {
        mutex.take();
//        printf("%p\n", &cmd.);
        this->cmd_queue.push_back(cmd);
//        printf("pushed\n");
        mutex.give();
    }

    void Cyborg::add_command(const Command_t& cmd_config, std::shared_ptr<rtos::Queue<uint8_t>> q) {
        auto command = std::make_shared<Command_t>(cmd_config);
        this->push_command({std::move(command), std::move(q)});
    }

    void Cyborg::add_command(commands::Cmd_id cmd_id, std::shared_ptr<rtos::Queue<uint8_t>> q) {
        auto command = std::make_shared<Command_t>(commands::commands_map.at(cmd_id));
//        printf("added command\n");
        this->push_command({std::move(command), std::move(q)}); // copy into struct and move into queue
    }

    void Cyborg::send(uint8_t *c) {
        serial->write(c, sizeof(*c));
    }


} // Cyborg

