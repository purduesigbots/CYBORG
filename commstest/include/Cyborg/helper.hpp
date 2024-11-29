#pragma once

#include <tuple>
#include <cstring>
#include <algorithm>
#include <unistd.h>

namespace helper {

    template<class... Ts>
    constexpr size_t total_size_in_bytes = (sizeof(Ts) + ...);

    template<class... Ts>
    constexpr size_t number_of_parameters = sizeof...(Ts);


    template<class...Ts, class T, size_t N>
    constexpr void type_punning(Ts &... args, const std::array<T, N> &buffer) {
        static_assert(total_size_in_bytes<Ts...> == N,
                      "The total bytes size of args must be equal to the size of the buffer");

        constexpr size_t num_of_params = number_of_parameters<Ts...>;

        std::tuple<Ts &...> param_pack(args...);

        std::apply([&buffer](auto &... packedArgs) {
            size_t offset = 0;
            ([&] {
                memcpy(&packedArgs, buffer.data() + offset, sizeof(packedArgs));

                offset += sizeof(packedArgs);
            }(), ...);
        }, param_pack);
    }

    template <class T, size_t N>
    void get_data(std::shared_ptr<rtos::Queue<T>>q, std::array<T, N> &buffer) {
        for (size_t i = 0; i < q->get_length(); i++) {
            q->receive(&buffer[i]);
        }
    }
};



