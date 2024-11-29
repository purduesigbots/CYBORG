#pragma once

#include <type_traits>
#include "pros/apix.h"

template<class T>
concept copyable = std::copyable<T>;

namespace rtos {
    template<copyable T>
    class Queue {
    private:
        pros::c::queue_t queue;
        size_t length;
    public:
        explicit Queue<T>(uint32_t length) : queue(pros::c::queue_create(length, sizeof(T))), length(length) {};

        Queue() = delete;

        Queue(const Queue &) = default;

        Queue(Queue &&) = delete;

        Queue &operator=(const Queue &) = default;

        Queue &operator=(Queue &&) = delete;

        ~Queue() {
            pros::c::queue_delete(queue);
        }

        bool prepend(T *item, uint32_t timeout = TIMEOUT_MAX) {
            return pros::c::queue_prepend(queue, item, timeout);
        }

        bool append(T *item, uint32_t timeout = TIMEOUT_MAX) {
            return pros::c::queue_append(queue, item, timeout);
        }

        bool send(T *item, uint32_t timeout = TIMEOUT_MAX) {
            return pros::c::queue_append(queue, item, timeout); // same as append
        }

        bool peek(T *buffer, uint32_t timeout = TIMEOUT_MAX) {
            return pros::c::queue_peek(queue, buffer, timeout);
        }

        bool receive(T *buffer, uint32_t timeout = TIMEOUT_MAX) {
            return pros::c::queue_recv(queue, buffer, timeout);
        }

        uint32_t get_waiting() {
            return pros::c::queue_get_waiting(queue);
        }

        uint32_t get_available() {
            return pros::c::queue_get_available(queue);
        }

        void reset() {
            pros::c::queue_reset(queue);
        }

        constexpr size_t get_length() const {
            return length;
        }

    };
};
