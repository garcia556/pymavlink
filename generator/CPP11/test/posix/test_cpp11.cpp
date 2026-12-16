#include "all.hpp"

#include <iostream>

template<typename Message>
Message round_trip(const Message &input)
{
    mavlink::mavlink_message_t packet{};
    mavlink::MsgMap map(packet);
    input.serialize(map);
    map.reset();
    Message output{};
    output.deserialize(map);
    return output;
}

int main()
{
    mavlink::minimal::msg::HEARTBEAT heartbeat{};
    heartbeat.custom_mode = 0x12345678;
    const auto info = heartbeat.get_message_info();
    if (heartbeat.get_name() != "HEARTBEAT" || info.id != 0 || info.length != 9 ||
        round_trip(heartbeat).custom_mode != heartbeat.custom_mode) {
        std::cerr << "HEARTBEAT metadata or integer round-trip failed\n";
        return 1;
    }

    mavlink::common::msg::ATTITUDE attitude{};
    attitude.roll = -0.5f;
    if (round_trip(attitude).roll != attitude.roll) {
        std::cerr << "ATTITUDE float round-trip failed\n";
        return 1;
    }

    mavlink::common::msg::STATUSTEXT status{};
    status.text.front() = 'A';
    status.text.back() = 'Z';
    if (round_trip(status).text != status.text) {
        std::cerr << "STATUSTEXT array round-trip failed\n";
        return 1;
    }

    return 0;
}
