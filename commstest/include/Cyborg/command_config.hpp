#pragma once

//#include "CyborgCommunication.hpp"
#include <shared_mutex>
#include <vector>
#include <array>
#include <algorithm>
#include "cyborg_communication.hpp"


#define MAKE_CMD(x) (static_cast<uint8_t>(x))
#define START_CHAR 0x41

#define ACK_CODE 0x01


//forward declaration
namespace cyborg {
    class Cyborg;
};

namespace commands {
    enum class Cmd_id;
};

namespace command_config {

    class Command_t {
    public:

        explicit Command_t(commands::Cmd_id id, size_t return_len = 0)
                : cmd_id(MAKE_CMD(id)), data_len(0), return_data_len(return_len) {
            if (return_len > 0) {
                this->returned_data.resize(return_data_len);
            }
        }

        template<size_t send_len>
        constexpr explicit Command_t(commands::Cmd_id id, const char (&data)[send_len], size_t return_len = 0)
                : cmd_id(MAKE_CMD(id)), data_len(send_len - 1), return_data_len(return_len) {
            this->data_to_send.resize(this->data_len);
            std::copy_n(data, this->data_len, this->data_to_send.begin());
            if (return_len > 0) {
                this->returned_data.resize(return_data_len);
            }
        }

        Command_t(const Command_t &) = default;

        Command_t(Command_t &&) = default;

        Command_t &operator=(const Command_t &) = default;

        Command_t &operator=(Command_t &&) = default;

        template<size_t send_len>
        void set_send_data(const char (&data)[send_len]) {
            this->data_len = send_len - 1;
            this->data_to_send.resize(this->data_len);
            std::copy_n(data, this->data_len, this->data_to_send.begin());
        }

        std::vector<uint8_t> get_returned_data() {
            return this->returned_data;
        }

        size_t get_return_len() const {
            return this->return_data_len;
        }

    private:
        friend class cyborg::Cyborg;

        uint8_t start = START_CHAR;
        uint8_t cmd_id;
        uint8_t data_len;
        std::vector<uint8_t> data_to_send = std::vector<uint8_t>();
        size_t return_data_len;
        std::vector<uint8_t> returned_data = std::vector<uint8_t>();
    };
};
