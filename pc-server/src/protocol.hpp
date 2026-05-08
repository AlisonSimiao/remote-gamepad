#pragma once
#include <cstdint>

#pragma pack(push, 1)
struct InputPacket {
    uint8_t type;
    uint8_t code;
    int16_t value;
};
#pragma pack(pop)

// Types
enum InputType : uint8_t {
    INPUT_BUTTON = 1,
    INPUT_AXIS = 2,
    INPUT_DPAD = 3
};
