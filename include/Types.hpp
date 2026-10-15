//
// Created by tarnishedcoder on 10/4/26.
//

#ifndef INC_2DFM2ND_TURBO_TYPES_HPP
#define INC_2DFM2ND_TURBO_TYPES_HPP
#include <cstdint>
#include <iostream>
#include <map>
#include <string>
#include <vector>

#include <memory>
#include "SDL_Types_Interface.hpp"
#include "fpm/fixed.hpp"

namespace FM2DT::Turbo{
    using GAMETICK = uint64_t; // Should give players plenty of time to come back from crying
    using FIXED = fpm::fixed_16_16; // Figured I'd bring in the big guns or something idk
    enum class GameModes {
        STORY = 0,
        VS_SINGLE,
        VS_TEAM,
        VS_TAG, //Marvel vs style 2v2 (or 3v3)
        TRAINING,
        SURVIVAL,
    };
    enum class SkillType : uint8_t {
        EMPTY = 0, //0x00 empty/start of skill
        M = 1, //0x01
        DS = 2, //0x02
        S = 3, //0x03
        O = 4, //0x04
        E = 5, //0x05, also 0x29. End skill
        RC = 7, //0x07
        SF = 9, //0x09
        SG = 10, //0x0a
        SC = 11, //0x0b
        I = 12, //0x0c
        EB = 14, //0x0e
        GS = 16, //0x10
        GL = 17, //0x11
        RP = 20, //0x14
        GC = 21, //0x15
        DB = 22,//0x16
        R = 23, //0x17
        FA = 24, //0x18
        FD = 25, //0x19
        PS = 26, //0x1a
        C = 30, //0x1e
        V = 31, //0x1f
        RND = 32, //0x20
        COLMOD = 35,//0x23
        COM = 36, //0x24
        AI = 37, //0x25
    };
}
#pragma pack(push,1)
namespace FM2DT::Turbo::FileRecord {
    struct SkillHeader {
        std::string name;
        uint16_t startIdx{0};
        uint8_t pad;
        uint32_t flags{0};
    };
    struct Palette {
        uint8_t r{0};
        uint8_t g{0};
        uint8_t b{0};
        uint8_t a {1}; //ignore for legacy files
    };
}
#pragma pack(pop)

namespace FM2DT::Turbo::Runtime {
    struct ImageHeader;
    //struct Sound;
    using Sound = uint32_t;
    struct Skill {
        SkillType skill_type{SkillType::EMPTY};
        uint16_t param1{0}; //Wait time for Images, else X Cursor position
        uint16_t param2{0}; //Y Cursor position
        uint8_t param3{0}; // x step between ui marks
        uint8_t param4{0}; // y step between ui marks
        uint8_t stepPadding[9]{}; // command dependent rest of step
    };
    struct Core {
        std::string signature;
        std::string name;
        std::vector<FileRecord::SkillHeader> skill_headers;
        std::vector<Skill> skill_steps;
        std::vector<ImageHeader> image_headers;
        /*
         * color_palettes should consist of 8x256entry palettes and 1x64entry palette.
         * This could change later based on desire/need
         */
        std::vector<std::vector<FileRecord::Palette>> color_palettes;
        std::vector<uint32_t> sounds; //TODO Implement Sound struct properly
        uint32_t sound_bank_index;
        bool isLoaded{false};
        uint32_t actionsCount{0};
        uint32_t imageCount{0};
        uint32_t soundCount{0};
    };

    struct EngineObject {
        int32_t idx;

    };
    struct RGBA_Pixel {
        uint8_t r;
        uint8_t g;
        uint8_t b;
        uint8_t a; // Set to 1 for legacy palettes
    };
    struct ImageHeader {
        std::vector<RGBA_Pixel> pixels;
        uint32_t iWidth{0};
        uint32_t iHeight{0};
        uint32_t iFlags{0};
        uint32_t legacySourceSize{0}; 
        static bool CheckLegacyImageDims(const int32_t& w, const int32_t& h) {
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
    struct Character {
        using SkillIndex = uint16_t;
        Core _core;
        uint8_t padding[10]{};
        //cpu commands (100)
        //character commands (100)
        //hit junctions (200)
        //common images (200)
        SkillIndex standing{};
        SkillIndex Forward{};
        SkillIndex Backward{};
        SkillIndex JumpUp{};
        SkillIndex JumpFwd{};
        SkillIndex JumpBack{};
        SkillIndex Falling{};
        SkillIndex M_Crouch{};
        SkillIndex Crouching{};
        SkillIndex StandUp{};
        SkillIndex CrouchAdv{};
        SkillIndex CrouchRetr{};
        SkillIndex TurnStanding{};
        SkillIndex TurnCrouching{};
        SkillIndex GuardStand{};
        SkillIndex GuardCrouch{};
        SkillIndex GuardAir{};
        SkillIndex RoundStart{};
        SkillIndex Victory{};
        SkillIndex Loss{};
        SkillIndex Draw{};
        SkillIndex CharSelPic{};
        SkillIndex StageFacePic{};
        SkillIndex SHD{}; //R1
        uint8_t pad_a[38]{};
        uint16_t Age{};
        uint8_t pad_b[2]{};
        uint8_t Gender{};
        uint8_t pad_c[1727]{};
        int32_t unknownA{};
        uint8_t pad_d[9]{};
        uint16_t SideHP_YPos{};
        uint16_t NearDist{};
        int8_t ShaveRatio{};
        
    };
}
#endif //INC_2DFM2ND_TURBO_TYPES_HPP
