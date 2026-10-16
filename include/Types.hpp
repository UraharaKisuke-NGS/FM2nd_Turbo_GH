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
#include "BattleTypes.hpp"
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
    struct CPUCommandSkill {
        //Skip 1 Byte
        // uint8_t pad1{0};
        uint8_t Direction{};
        // Skip 1 Byte
        //uint8_t ContinueFlag{};
        uint16_t CmdIdx{};
        uint16_t Timing{};
    };
    struct CPUCommand {
        std::string name;
        // Skip 2 bytes
        // uint8_t pad1[2]{};
        enum class AirBitMask : uint8_t{
            NONE = 0,
            SELF = 1 << 0, //the cpu character
            OTHER = 1 << 1, // the enemy
        }air_bit_mask{AirBitMask::NONE};
        uint8_t Probability{};
        uint16_t IntervalMin{};
        uint16_t IntervalMax{};
        // Skip 3 Bytes
        // uint8_t pad2[3]{};
        FileRecord::CPUCommandSkill steps[10];
    };
    struct CharCommand{};
    struct HitJunction{};
    struct CommonImage{};
    struct CPUStoryEntry {
        uint32_t bitmask{0};
        uint8_t CharIDX{0};
        uint8_t CPU_Level{0};
        uint8_t EnemyBitmask{0}; // Enemies of this CPU (1 = player). Bit n = enemy n
        uint16_t StartPos{};
        //skip 2 bytes
        //uint8_t pad[2];
        uint8_t AppearanceTime{};
        uint8_t AppearanceTimeRand{};
        uint8_t LifeTarget{0}; // Target Character for Life check for appearance 0 = player
        uint8_t TargetLifeThresh{}; // Target character's life goes below this...do the thing
        uint8_t VictoryPtsAwarded{}; // Defeating this CPU gives this many victory points
        uint8_t LifeIncreaseAmt{}; // Defeating this CPU increases the target character's life by this amount
        uint8_t SpecialIncreaseAmt{}; // Defeating this CPU increases target special by this amount
        uint8_t VictoryPtsTarget{}; //Who gets the points
        uint8_t TimeOverTarget{}; // Who Gets points on Time Over
        uint8_t TimeOverPtsAwarded{};
        //skip 5 bytes
        //uint8_t pad2[5];
    };
    struct StoryEntry {
        enum class EntryType  : uint8_t{
            FIGHT = 1,
            DEMO,
            DIVERGE,
            END
        }StoryEntryType{};
        uint8_t StageIDX{}; // Stage to load for this entry.
        uint8_t DemoIDX{}; // NOT IN LEGACY STRUCT! Demo to load for this entry.
        enum class DivergeCondition : uint8_t{
            UNCONDITIONAL = 0,
            FRONT_STAGE,
            LIFE_GAUGE,
            WON_ALL_FIGHTS
        }divCond{}; // NOT IN LEGACY STRUCT!
        uint8_t RoundsAmount{};
        uint32_t LifeThresh{}; // NOT IN LEGACY STRUCT! Used for divCond == LIFE_GAUGE (char type in legacy)
        bool LifeCarryOver{false};
        uint8_t LifeRecoverAmt{}; // Life recovered before the fight (percentage)
        uint8_t DivergenceJumpCount{}; // Number of story entries to jump
        enum class FightResult : uint8_t{
            GAME_OVER = 1,
            CARRY_OVER
        }fight_result{}; //NOT IN LEGACY STRUCT
        uint16_t RoundTime{};
        uint16_t PlayerStartPosX{};
        // Skip 2 bytes
        //uint8_t pad1[2];
        enum class OptionsFlags : uint8_t{
            NONE = 0,
            SHOW_ROUND_NUM = 1 << 0,
            SHOW_HP = 1 << 1,
            ENABLE_WALLS = 1 << 2
        }options{OptionsFlags::NONE};
        // Skip 3 bytes
        //uint8_t pad2[3];
        uint8_t TimeOverTarget{};
        uint8_t TimeOverPoints{};
        enum class POINT_TARGET_ON_DEFEAT : uint8_t {
            CHAR_HIT_LAST = 0,
            PLAYER = 1,
            CPU1,
            CPU2,
            CPU3,
            CPU4,
            CPU5,
            CPU6,
            CPU7,
        }Points_CPU_WINS_Target{}; // Enemy that gets points when player defeated by CPU
        uint8_t CPU_WINS_Points{};
        // Skip 4 bytes
        //uint8_t pad3[4];
        CPUStoryEntry CPU_Opponents[7];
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
        //skip 10 bytes
        //uint8_t padding[10]{};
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
        //skip 38 bytes
        //uint8_t pad_a[38]{};
        uint16_t Age{};
        //skip 2 bytes
        //uint8_t pad_b[2]{};
        uint8_t Gender{};
        //Skip 1727 bytes
        //uint8_t pad_c[1727]{};
        //skip 4 bytes
        //int32_t unknownA{};
        //Skip 9 bytes
        //uint8_t pad_d[9]{};
        uint16_t SideHP_YPos{};
        uint16_t NearDist{};
        int8_t ShaveRatio{};
        int8_t LifeRevThresh{};
        int8_t LifeRevCorrect{};
        int8_t CharRevision{};
        int8_t GuardButton{};
        uint32_t LifeGaugeMax{};
        uint32_t SpecialGaugeMax{}; // amount of gauge that represents 1 stock
        uint32_t SpecialStockMax{};
        enum class OptionFlags : uint32_t {
            NONE = 0,
            AUTOGUARD_NEUTRAL = 1,
            AIR_GUARD = 1 << 1,
            BUTTON_GUARD = 1 << 3,
        }iOptionFlags{OptionFlags::NONE};
        // skip 4 bytes (padding)
        //uint8_t pad_e[4]{};
        int16_t SpecialGaugeIncreaseOnATK{};
        int16_t SpecialGaugeIncreaseOnHIT{};
        uint8_t StartingStock{};
        //skip 2 bytes
        //uint8_t pad_f[2]{};
        //skip 4 bytes
        //uint8_t storyEntrySectionStart[4]{};
        // Size mismatch vs Legacy due to removal of padding and rework of internal types. Route data accordingly during loading.
        FileRecord::StoryEntry StoryEntries[100]{};
        // Skip 1 Byte
        // uint8_t sectionI{};
        // Skip 0x1191 bytes for some reason...
        // uint8_t pad_g[0x1191]{};
        // Skip 8
        // uint8_t pad_h; //1
        // uint8_t pad_i[3]; //3
        // int32_t unkn1{};//4
        // Skip 0xb
        // uint8_t pad_j[0xb]{};
        // Skip 4
        // int32_t unkn2{};
        // Skip 3
        // uint8_t pad_k[3]{};
        uint32_t Wins{};
        uint32_t Losses{};
        EngineObject* playerEngineObject{nullptr};
        EngineObject* lastOpponent{nullptr};
        EngineObject* LastAttacker{nullptr}; // Int in legacy struct / code
        uint32_t ComboCount{};
        uint32_t Health{};
        uint32_t LifeFraction{}; // 1/1000 of LifeMax, computed at time over to determine winner.
        bool showLifeBarOnPlayer{false};
        uint32_t LifeMax{1};
        uint32_t SpecialTokens{};
        uint32_t SpecialGuage{}; // Fractional fill of current Stock
        uint32_t SpecialMax{}; // Size of one Stock in battle, Copy of SpecialGaugeMax
        uint32_t RedDamage{};
        uint32_t RedDamageDelay{}; // Time threshold to display red damage
        enum class HitFlags {
            NONE = 0,
            PLAYER_ATK_HIT = 1,
            PLAYER_THROW = 2,
        }hit_flags{HitFlags::NONE};
        uint32_t HitsRecv{}; // Hits received this frame
        //skip 4 bytes (no spawn trigger int....)
        //uint32_t SpawnTriggered{}; // Set to 20 when player spawns. For some reason.
        // Skip 1 byte
        // uint8_t pad_l{};
        // Skip 4 bytes
        // int32_t unkn3{};
        // Skip 1 Byte
        // uint8_t pad_m{};
        // Skip 2 Bytes
        // uint16_t unkn4{};
        int32_t CurrentX{};
        int32_t CurrentY{};
        int32_t PushBackX{};
        int32_t Facing{};
        int32_t TargetFacing{};
        uint32_t lastCMD_IDX{}; //1-based for some reason I guess
        // Skip 4 bytes
        // uint8_t pad_n[4]{};
        bool isCPU{false};
        uint32_t CPU_Level{};
        uint32_t CPU_Mode{}; // Test play cpu setting. 1 = normal
        EngineObject* NearestEnemy{nullptr};
        // Skip 8 bytes
        /*int32_t spawnClear1{};
        int32_t spawnClear2{};*/
        uint32_t CPU_CMD_IDX{};
        uint32_t CPU_STEP_Delay{};
        uint32_t CPU_CMD_Timer{};
        uint32_t CPU_Step_IDX{};
        // Skip 8 bytes (online data stuff)
        uint32_t iOnlineLag{};
        uint32_t iInputBufferPos{};
        Battle::CancelBlock currCancelBlock{};
        /*uint8_t CancelType{};
        enum class CancelFlags : uint8_t {
            FAIL = 0,
            HIT = 1,
            UNCOND = 2,
            SKILL_LEVEL = 8,
        }CancelFlags{CancelFlags::FAIL};
        uint8_t CancelLevelMin{};
        uint16_t CancelLevelIDX{};
        uint8_t CancelLevelMax{};*/

    };
}
#endif //INC_2DFM2ND_TURBO_TYPES_HPP
