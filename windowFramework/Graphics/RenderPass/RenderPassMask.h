#pragma once
#include <stdint.h>


struct RenderMask {
    enum Layer : uint32_t {
        None = 0,
        Opaque = 1 << 0,
        Shadow = 1 << 1,
        UI = 1 << 2,
        Forward = 1 << 3
    };

    uint32_t flags = Opaque | Shadow;
};