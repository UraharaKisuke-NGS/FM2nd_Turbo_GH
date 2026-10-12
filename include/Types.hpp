//
// Created by tarnishedcoder on 10/4/26.
//

#ifndef INC_2DFM2ND_TURBO_TYPES_HPP
#define INC_2DFM2ND_TURBO_TYPES_HPP
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

#include <memory>
#include "SDL_Types_Interface.hpp"
#include "fpm/fixed.hpp"

namespace FM2DT::Turbo{
    using GAMETICK = uint64_t; // Should give players plenty of time to come back from crying
    using FIXED = fpm::fixed_16_16; // Figured I'd bring in the big guns or something idk
}
#pragma pack(push,1)
namespace FM2DT::Turbo::FileRecord{}
#pragma pack(pop)

namespace FM2DT::Turbo::Runtime {
    struct EngineObject {
        int32_t idx;

    };
    struct RGBA_Pixel {
        uint8_t r;
        uint8_t g;
        uint8_t b;
        uint8_t a;
    };
    struct ImageHeader {
        std::vector<RGBA_Pixel> pixels;
        uint32_t iWidth{0};
        uint32_t iHeight{0};
        uint32_t iFlags{0};
        uint32_t legacySourceSize{0}; 
        bool CheckLegacyImageDims(const int32_t& w, const int32_t& h) {
            return (w >= 0 && h >= 0);
        }
        [[nodiscard]] uint32_t GetSize() const {
            return (pixels.size() * sizeof(RGBA_Pixel));
        }
        ImageHeader(const int32_t& wdth, const int32_t& hght) {
            if (!CheckLegacyImageDims(wdth, hght)) {
                std::error_code ec;
                throw std::system_error(ec, "Invalid image dimensions");
            }
            iWidth = wdth;
            iHeight = hght;
        }
        ImageHeader() = default;
    };
    struct DrawNode {
        std::shared_ptr<EngineObject> object;
        std::shared_ptr<DrawNode> next;
    };
    struct DrawLayer {
        std::shared_ptr<DrawNode> head;
        std::shared_ptr<DrawNode> tail;
    };

}
#endif //INC_2DFM2ND_TURBO_TYPES_HPP
