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
#include "../../../include/SDL_Types_Interface.hpp"
#include "fpm/fixed.hpp"
#include "../battle/BattleTypes.hpp"

namespace FM2DT::Turbo{
    using GAMETICK = uint64_t; // Should give players plenty of time to come back from crying
    using FIXED = fpm::fixed_16_16; // Figured I'd bring in the big guns or something idk
    using SkillIndex = uint16_t;
    using GameVar = int16_t;
    enum class GameMode {
        STORY = 0,
        VS_SINGLE,
        VS_TEAM,
        VS_TAG, //Marvel vs style 2v2 (or 3v3)
        TRAINING,
        SURVIVAL,
    };
    enum class ObjectType : int8_t{
        PLAYER = 0,
        STORY,
        SYSTEM,
        DEMO,
        STAGE,
        CHARACTER,
        ENGINE_OBJ_TYPES_SIGNED = -1,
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
        uint8_t Direction{};
        uint16_t CmdIdx{};
        uint16_t Timing{};
    };
    struct CPUCommand {
        std::string name;
        enum class AirBitMask : uint8_t{
            NONE = 0,
            SELF = 1 << 0, //the cpu character
            OTHER = 1 << 1, // the enemy
        }air_bit_mask{AirBitMask::NONE};
        uint8_t Probability{};
        uint16_t IntervalMin{};
        uint16_t IntervalMax{};
        FileRecord::CPUCommandSkill steps[10];
    };
    struct CharCommand {
        char _name[30];                                               /* 0x0000 */ /* command name *//* 0x001e */ /* unknown */
        uint16_t shCommandTime;                                           /* 0x0020 */ /* frames allowed for the whole input (unsigned); above 29 the input buffer is cleared once it is entered */
        uint16_t shAirCommandSet;                                         /* 0x0022 */ /* skill started in the air (0 = none) */
        uint16_t shStandNearCommandSet;                                   /* 0x0024 */ /* skill started standing within kgt_character_struct.shNearDistance of the enemy */
        uint16_t shStandFarCommandSet;                                    /* 0x0026 */ /* skill started standing farther away */
        uint16_t shCrouchedCommandSet;                                    /* 0x0028 */ /* skill started crouching */
        uint16_t shCommandInputs[10];                                     /* 0x002a */ /* Byte 1: Right digit: Arrow - 0 for 'free', 1 for dot, 09 for up right, 0A-0D for multi-arrows starting at left.   Leftt-digit: Buttons A through D are stored in the left digit, bitmask-style. Byte 2: Left-digit -  Continue to next input = +0x30 End at this input = +0x20 No repeat/hold/black button = +0x00 Repeat = +0x40 Hold = +0x80 Black = +0xC0  Right-digit: Buttons E (binary 1) and F (binary 2) */
        uint16_t shCommandInputTimings[10];
    };
    struct HitJunction {
        uint16_t shAllotmentIdx;                                          /* 0x0000 */ /* skill the hit junction jumps to */
        uint16_t shSparkIdx;
    };

    struct SystemHitJunction {
        char name[30];
        enum class Flags : uint8_t {
            Guarded = 1 << 1,
        }doingFlag;
    };
    struct CommonImage {
        uint16_t Number;                                               /* 0x0000 */ /* image number */
        int16_t xOffs;                                             /* 0x0002 */ /* x offset */
        int16_t yOffs;
    };
    struct CPUStoryEntry {
        uint32_t bitmask{0};
        uint8_t CharIDX{0};
        uint8_t CPU_Level{0};
        uint8_t EnemyBitmask{0}; // Enemies of this CPU (1 = player). Bit n = enemy n
        uint16_t StartPos{};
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
        enum class OptionsFlags : uint8_t{
            NONE = 0,
            SHOW_ROUND_NUM = 1 << 0,
            SHOW_HP = 1 << 1,
            ENABLE_WALLS = 1 << 2
        }options{OptionsFlags::NONE};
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
        CPUStoryEntry CPU_Opponents[7];
    };


}
#pragma pack(pop)

namespace FM2DT::Turbo::Runtime {
    struct ImageHeader;
    struct WavObj {
        std::vector<uint8_t> waveData;
        uint32_t waveSize{};
        uint32_t numBuffers{};
        uint32_t currentBufferIdx{};
        std::vector<SDL_AudioStream> buffers; //numBuffers size
    };
    struct Sound {
        std::vector<uint8_t> Alloc{}; //Sound data from file
        char name[32]{};
        uint32_t soundSize{};
        WavObj* soundObj{nullptr}; //Replace with sound object from file.
        enum class Flags : uint8_t {
            BLANK = 0,
            WAV,
            MIDI,
            OTHER,
            LOOP = 1 << 4,
            TEST = 0xf
        }flags{};

    };
    constexpr Turbo::Runtime::Sound::Flags operator&(Turbo::Runtime::Sound::Flags a, Turbo::Runtime::Sound::Flags b) {
            return static_cast<Turbo::Runtime::Sound::Flags>(static_cast<uint8_t>(a) & static_cast<uint8_t>(b));
        }
    struct Skill {
        Battle::ScriptStep::type skill_type{Battle::ScriptStep::type::EMPTY};
        uint16_t param1{0}; //Wait time for Images, else X Cursor position
        uint16_t param2{0}; //Y Cursor position
        uint8_t param3{0}; // x step between ui marks
        uint8_t param4{0}; // y step between ui marks
        uint8_t stepPadding[9]{}; // command dependent rest of step
    };
    struct Core {
        std::string signature;
        std::string name;
        std::vector<Turbo::FileRecord::SkillHeader> skill_headers;
        std::vector<Turbo::Runtime::Skill> skill_steps;
        std::vector<Turbo::Runtime::ImageHeader> image_headers;
        /*
         * color_palettes should consist of 8x256entry palettes and 1x64entry palette.
         * This could change later based on desire/need
         */
        std::vector<std::vector<Turbo::FileRecord::Palette>> color_palettes; //Basically a map of palettes
        std::vector<Turbo::Runtime::Sound> sounds;
        uint32_t sound_bank_index;
        bool isLoaded{false};
        uint32_t actionsCount{0};
        uint32_t imageCount{0};
        uint32_t soundCount{0};
    };

    struct EngineObject {
        int32_t idx{};
        uint32_t depth{};
        int32_t PosX{};
        int32_t PosY{};
        enum class DrawFlag: int32_t {
            SYS_IMG = -1,
            NOTHING = 0,
        } DrawFlag{DrawFlag::NOTHING};
        enum class Line: uint8_t {
            plane = 1 << 0, //which plane it's on.
            line_switch_in_progress = 1 << 1,
        }line{};
        int32_t xMov{};
        int32_t yMov{};
        int32_t xGrav{};
        int32_t yGrav{};
        enum class Flags: uint32_t {
            PARENT = 0x20000000,
            NOT_ABSOLUTE = 0x40000000,
            NO_R1 = 0x80000000,
        } flags{};
        uint16_t CurrentScriptStepIDX{};
        uint16_t CurrentSkillIDX{};
        uint16_t HitJunctionIDX{};
        uint16_t WaitFramesRemaining{};
        uint16_t HitStop{};
        uint8_t ColorR{};
        uint8_t ColorG{};
        uint8_t ColorB{};
        uint8_t ColorA{};
        enum class BlendType: uint8_t {
            normal = 0,
            half,
            additive,
            subtractive,
            alpha
        } blendType{BlendType::normal};
        int32_t yGround{};
        bool FacingLeft{};
        uint32_t ParentEngineObjIDX{};
        uint32_t DS_LandingSkillIDX{};
        uint32_t DS_GuardedSkillIDX{};
        uint32_t DS_AttackHitSkillIDX{};
        uint32_t DS_WallHitSkillIDX{};
        uint32_t DS_InOffsetSkillIDX{};
        uint32_t DS_ThrowSkillIDX{};
        uint8_t LoopCount{};
        uint32_t LoopTargetSkill{};
        uint32_t LoopContinueSkill{};
        uint32_t LoopReturnSkill{};
        Skill *FA_BOXES[20]{};
        Skill *FD_BOXES[20]{};
        Skill *ActiveHitJunction{};
        int16_t ParentOffsetX{};
        int16_t ParentOffsetY{};
        int16_t VarA{};
        int16_t VarB{};
        int16_t VarC{};
        int16_t VarD{};
        int16_t VarE{};
        int16_t VarF{};
        int16_t VarG{};
        int16_t VarH{};
        int32_t VarI{};
        int32_t VarJ{};
        int32_t VarK{};
        int32_t VarL{};
        int32_t VarM{};
        int32_t VarN{};
        int32_t VarO{};
        int32_t VarP{};
        uint8_t AfterImage_IDX{};
        int32_t ProcessStep{};
        uint32_t PlayerIDX{};
        ObjectType objType{};
        EngineObject* parent{nullptr};
    };
    struct RGBA_Pixel {
        uint8_t r;
        uint8_t g;
        uint8_t b;
        uint8_t a; // Set to 1 for legacy palettes
    };
    struct ImageHeader {
        std::vector<uint8_t> imgData;
        uint32_t iWidth{0};
        uint32_t iHeight{0};
        uint32_t iFlags{0};
        uint32_t legacySourceSize{0}; 
        static bool CheckLegacyImageDims(const int32_t& w, const int32_t& h) {
            return (w >= 0 && h >= 0);
        }
        [[nodiscard]] uint32_t GetSize() const {
            return (imgData.size() * sizeof(uint8_t));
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

        // Data that is not unique to each player. Accessed via Pointer to const
        struct ImmutableData {
            Core _core;

            //TODO : Change these to std::vector and update loading code

            // CPU Commands (100)
            Turbo::FileRecord::CPUCommand cpuCommands[100]{};
            //Character Commands (100)
            Turbo::FileRecord::CharCommand characterCommands[100]{};
            //hit junctions (200)
            Turbo::FileRecord::HitJunction hitJunctions[200]{};
            //common images (200)
            Turbo::FileRecord::CommonImage commonImages[200]{};

            SkillIndex Standing{};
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
            SkillIndex BtnGuardStand{};
            SkillIndex BtnGuardCrouch{};
            SkillIndex BtnGuardAir{};
            SkillIndex RoundStart{};
            SkillIndex Victory{};
            SkillIndex Loss{};
            SkillIndex Draw{};
            SkillIndex CharSelPic{};
            SkillIndex StageFacePic{};
            SkillIndex SHD{}; //R1
            uint16_t Age{};
            enum class Gender : uint8_t {
                MALE,
                FEMALE,
                OTHER
            } gender{};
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
            int16_t SpecialGaugeIncreaseOnATK{};
            int16_t SpecialGaugeIncreaseOnHIT{};
            uint8_t StartingStock{};
            // TODO : change to std::vector and adjust loading code.
            FileRecord::StoryEntry StoryEntries[100]{};
        }Immutable_Data;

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
        uint32_t SpecialGauge{}; // Fractional fill of current Stock
        uint32_t SpecialMax{}; // Size of one Stock in battle, Copy of SpecialGaugeMax
        uint32_t RedDamage{};
        uint32_t RedDamageDelay{}; // Time threshold to display red damage
        enum class HitFlags : uint32_t {
            NONE = 0,
            PLAYER_ATK_HIT = 1,
            PLAYER_THROW = 2,
        }hit_flags{HitFlags::NONE};
        uint32_t HitsRecv{}; // Hits received this frame
        int32_t CurrentX{};
        int32_t CurrentY{};
        int32_t PushBackX{};
        int32_t Facing{};
        int32_t TargetFacing{};
        uint32_t lastCMD_IDX{}; //1-based for some reason I guess
        bool isCPU{false};
        uint32_t CPU_Level{};
        uint32_t CPU_Mode{}; // Test play cpu setting. 1 = normal
        EngineObject* NearestEnemy{nullptr};
        uint32_t CPU_CMD_IDX{};
        uint32_t CPU_STEP_Delay{};
        uint32_t CPU_CMD_Timer{};
        uint32_t CPU_Step_IDX{};
        uint32_t CurrentActionCancellableFlag{};
        Battle::CancelBlock currCancelBlock{};

        GameVar VarA;                                                  /* 0xdf97 */ /* player variable A (script command V) */
        GameVar VarB;                                                  /* 0xdf99 */ /* player variable B */
        GameVar VarC;                                                  /* 0xdf9b */ /* player variable C */
        GameVar VarD;                                                  /* 0xdf9d */ /* player variable D */
        GameVar VarE;                                                  /* 0xdf9f */ /* player variable E */
        GameVar VarF;                                                  /* 0xdfa1 */ /* player variable F */
        GameVar VarG;                                                  /* 0xdfa3 */ /* player variable G */
        GameVar VarH;                                                  /* 0xdfa5 */ /* player variable H */
        GameVar VarI;                                                  /* 0xdfa7 */ /* player variable I */
        GameVar VarJ;                                                  /* 0xdfa9 */ /* player variable J */
        GameVar VarK;                                                  /* 0xdfab */ /* player variable K */
        GameVar VarL;                                                  /* 0xdfad */ /* player variable L */
        GameVar VarM;                                                  /* 0xdfaf */ /* player variable M */
        GameVar VarN;                                                  /* 0xdfb1 */ /* player variable N */
        GameVar VarO;                                                  /* 0xdfb3 */ /* player variable O */
        GameVar VarP;
        std::vector<GameVar> CustomVariables;
        enum class enemyBitmask : uint8_t {
            NONE = 0,
            ENEMY_1 = 1 << 0,
            ENEMY_2 = 1 << 1,
            ENEMY_3 = 1 << 2,
            ENEMY_4 = 1 << 3,
            ENEMY_5 = 1 << 4,
            ENEMY_6 = 1 << 5,
            ENEMY_7 = 1 << 6,
            ENEMY_8 = 1 << 7,
        }enemy_bitmask{enemyBitmask::NONE};
        int32_t WinPoints{}; //Story Mode Win points
        std::vector<EngineObject*> mNumberObjects;
        bool hasCrouchAdvance{};
        bool hasCrouchRetreat{};
        enum class ThrowFlags : uint32_t {
            EDGE_PUSH = 1 << 4,
            THROW_IN_PROGRESS = 1 << 5
        } RC_Flags;
        int32_t ThrowOffsX{};
        int32_t ThrowOffsY{};
        bool useStoredInput{};
        uint32_t StoredInput{};
        enum class RoundResult : uint8_t {
            UNDECIDED = 0,
            WIN = 1,
            LOSE_KO = 2,
            TIME_OVER = 3
        }iRoundResult{RoundResult::UNDECIDED};
        int32_t chosenPalette{};
        bool imageShown{};
        Turbo::Battle::ColorFlashState flash{};
    };
    struct Stage {
        Core _core;
        uint16_t bgmIDX{};
    };
    struct Demo {
        Core _core;
        uint16_t bgmIDX{};
        bool skipWithInput{};
        uint32_t iTime{};
    };
    struct System {
        Core _core;
        std::vector<std::string> CharacterNames;
        std::vector<FileRecord::SystemHitJunction> HitJunctions;
        std::vector<std::string> StageNames;
        std::vector<std::string> DemoNames;
        std::vector<std::string> CommonImageNames;
        uint8_t cStiffTimeHit;                                            /* 0x7059 */ /* hit stop frames on hit (unsigned) */
        uint8_t cStiffTimeGuard;                                          /* 0x705a */ /* hit stop frames on guard */
        uint8_t cStiffTimeOffset;
        uint16_t cTitleDemoIdx;                                            /* 0x1065c */ /* demo of the title screen */
        uint16_t cStoryModeDemoIdx;                                        /* 0x1065d */ /* demo before story mode */
        uint16_t cVsSingleDemoIdx;                                         /* 0x1065e */ /* demo before a single versus game */
        uint16_t cVsTeamDemoIdx;                                           /* 0x1065f */ /* demo before a team versus game */
        uint16_t cGameOverDemoIdx;                                         /* 0x10660 */ /* demo of the game over screen */
        uint16_t cOpeningDemoIdx;
        enum class SystemBitmask : uint8_t {
            LOCKED = 1 << 0,
            OFFSET_ENABLED = 1 << 1,
            STORY = 1 << 2,
            VS = 1 << 3,
            VS_TEAM = 1 << 4,
            SHOW_LIFE_VAL = 1 << 5,
            CURSOR_STAY = 1 << 6,
        }system_bitmask{};
        SkillIndex shSkillIdxNone;                                          /* 0x11f68 */ /* system skill: unused */
        SkillIndex shSkillIdxHitLetterHit;                                  /* 0x11f6a */ /* system skill: 'hit' letters of the combo counter */
        SkillIndex shSkillIdxHitNumber0;                                    /* 0x11f6c */ /* system skill: combo counter digit 0 */
        SkillIndex shSkillIdxHitNumber1;                                    /* 0x11f6e */ /* system skill: combo counter digit 1 */
        SkillIndex shSkillIdxHitNumber2;                                    /* 0x11f70 */ /* system skill: combo counter digit 2 */
        SkillIndex shSkillIdxHitNumber3;                                    /* 0x11f72 */ /* system skill: combo counter digit 3 */
        SkillIndex shSkillIdxHitNumber4;                                    /* 0x11f74 */ /* system skill: combo counter digit 4 */
        SkillIndex shSkillIdxHitNumber5;                                    /* 0x11f76 */ /* system skill: combo counter digit 5 */
        SkillIndex shSkillIdxHitNumber6;                                    /* 0x11f78 */ /* system skill: combo counter digit 6 */
        SkillIndex shSkillIdxHitNumber7;                                    /* 0x11f7a */ /* system skill: combo counter digit 7 */
        SkillIndex shSkillIdxHitNumber8;                                    /* 0x11f7c */ /* system skill: combo counter digit 8 */
        SkillIndex shSkillIdxHitNumber9;                                    /* 0x11f7e */ /* system skill: combo counter digit 9 */
        SkillIndex shSkillIdxOffsetHitMark;                                 /* 0x11f80 */ /* system skill: mark shown when two attacks cancel out */
        SkillIndex shSkillIdxRoundAniStartTime;                             /* 0x11f82 */ /* system skill: round animation start */
        SkillIndex shSkillIdxRoundAniEndTime;                               /* 0x11f84 */ /* system skill: round animation end */
        SkillIndex shSkillIdxRound1;                                        /* 0x11f86 */ /* system skill: 'round 1' */
        SkillIndex shSkillIdxRound2;                                        /* 0x11f88 */ /* system skill: 'round 2' */
        SkillIndex shSkillIdxRound3;                                        /* 0x11f8a */ /* system skill: 'round 3' */
        SkillIndex shSkillIdxRound4;                                        /* 0x11f8c */ /* system skill: 'round 4' */
        SkillIndex shSkillIdxRound5;                                        /* 0x11f8e */ /* system skill: 'round 5' */
        SkillIndex shSkillIdxRound6;                                        /* 0x11f90 */ /* system skill: 'round 6' */
        SkillIndex shSkillIdxRound7;                                        /* 0x11f92 */ /* system skill: 'round 7' */
        SkillIndex shSkillIdxRound8;                                        /* 0x11f94 */ /* system skill: 'round 8' */
        SkillIndex shSkillIdxRound9;                                        /* 0x11f96 */ /* system skill: 'round 9' */
        SkillIndex shSkillIdxRoundFinal;                                    /* 0x11f98 */ /* system skill: 'final round' */
        SkillIndex shSkillIdxSpirits;                                       /* 0x11f9a */ /* system skill: fighting spirit ('fight') */
        SkillIndex shSkillIdxKO;                                            /* 0x11f9c */ /* system skill: 'KO' */
        SkillIndex shSkillIdxPerfect;                                       /* 0x11f9e */ /* system skill: 'perfect' */
        SkillIndex shSkillIdxYouWin;                                        /* 0x11fa0 */ /* system skill: 'you win' */
        SkillIndex shSkillIdxYouLose;                                       /* 0x11fa2 */ /* system skill: 'you lose' */
        SkillIndex shSkillIdx1pWins;                                        /* 0x11fa4 */ /* system skill: '1P wins' */
        SkillIndex shSkillIdx2pWins;                                        /* 0x11fa6 */ /* system skill: '2P wins' */
        SkillIndex shSkillIdxDraw;                                          /* 0x11fa8 */ /* system skill: 'draw' */
        SkillIndex shSkillIdxDoubleKO;                                      /* 0x11faa */ /* system skill: 'double KO' */
        SkillIndex shSkillIdxUnlimitedSign;                                 /* 0x11fac */ /* system skill: infinite time sign */
        SkillIndex shSkillIdxTimeNumber0;                                   /* 0x11fae */ /* system skill: timer digit 0 (indexed from shSkillIdxTimeNumber0) */
        SkillIndex shSkillIdxTimeNumber1;                                   /* 0x11fb0 */ /* system skill: timer digit 1 */
        SkillIndex shSkillIdxTimeNumber2;                                   /* 0x11fb2 */ /* system skill: timer digit 2 */
        SkillIndex shSkillIdxTimeNumber3;                                   /* 0x11fb4 */ /* system skill: timer digit 3 */
        SkillIndex shSkillIdxTimeNumber4;                                   /* 0x11fb6 */ /* system skill: timer digit 4 */
        SkillIndex shSkillIdxTimeNumber5;                                   /* 0x11fb8 */ /* system skill: timer digit 5 */
        SkillIndex shSkillIdxTimeNumber6;                                   /* 0x11fba */ /* system skill: timer digit 6 */
        SkillIndex shSkillIdxTimeNumber7;                                   /* 0x11fbc */ /* system skill: timer digit 7 */
        SkillIndex shSkillIdxTimeNumber8;                                   /* 0x11fbe */ /* system skill: timer digit 8 */
        SkillIndex shSkillIdxTimeNumber9;                                   /* 0x11fc0 */ /* system skill: timer digit 9 */
        SkillIndex shSkillIdxSpecialStockNumber0;                           /* 0x11fc2 */ /* system skill: stock count digit 0 (indexed from here) */
        SkillIndex shSkillIdxSpecialStockNumber1;                           /* 0x11fc4 */ /* system skill: stock count digit 1 */
        SkillIndex shSkillIdxSpecialStockNumber2;                           /* 0x11fc6 */ /* system skill: stock count digit 2 */
        SkillIndex shSkillIdxSpecialStockNumber3;                           /* 0x11fc8 */ /* system skill: stock count digit 3 */
        SkillIndex shSkillIdxSpecialStockNumber4;                           /* 0x11fca */ /* system skill: stock count digit 4 */
        SkillIndex shSkillIdxSpecialStockNumber5;                           /* 0x11fcc */ /* system skill: stock count digit 5 */
        SkillIndex shSkillIdxSpecialStockNumber6;                           /* 0x11fce */ /* system skill: stock count digit 6 */
        SkillIndex shSkillIdxSpecialStockNumber7;                           /* 0x11fd0 */ /* system skill: stock count digit 7 */
        SkillIndex shSkillIdxSpecialStockNumber8;                           /* 0x11fd2 */ /* system skill: stock count digit 8 */
        SkillIndex shSkillIdxSpecialStockNumber9;                           /* 0x11fd4 */ /* system skill: stock count digit 9 */
        SkillIndex shSkillIdxVictoryMarkOn;                                 /* 0x11fd6 */ /* system skill: victory mark, won */
        SkillIndex shSkillIdxVictoryMarkOff;                                /* 0x11fd8 */ /* system skill: victory mark, not won */
        SkillIndex shSkillIdxStageLayout1;                                  /* 0x11fda */ /* system skill: battle UI layout 1 */
        SkillIndex shSkillIdxStageLayout2;                                  /* 0x11fdc */ /* system skill: battle UI layout 2 */
        SkillIndex shSkillIdxStageLayout3;                                  /* 0x11fde */ /* system skill: battle UI layout 3 */
        SkillIndex shSkillIdxStageLayout4;                                  /* 0x11fe0 */ /* system skill: battle UI layout 4 */
        SkillIndex shSkillIdxStageLayout5;                                  /* 0x11fe2 */ /* system skill: battle UI layout 5 */
        SkillIndex shSkillIdxStageLayout6;                                  /* 0x11fe4 */ /* system skill: battle UI layout 6 */
        SkillIndex shSkillIdxStageLayout7;                                  /* 0x11fe6 */ /* system skill: battle UI layout 7 */
        SkillIndex shSkillIdxStageLayout8;                                  /* 0x11fe8 */ /* system skill: battle UI layout 8 */
        SkillIndex shSkillIdxStageLayout9;                                  /* 0x11fea */ /* system skill: battle UI layout 9 */
        SkillIndex shSkillIdxStageLayout10;                                 /* 0x11fec */ /* system skill: battle UI layout 10 */
        SkillIndex shSkillIdx1pLifeGauge;                                   /* 0x11fee */ /* system skill: 1P life gauge */
        SkillIndex shSkillIdx2pLifeGauge;                                   /* 0x11ff0 */ /* system skill: 2P life gauge */
        SkillIndex shSkillIdx1pSpecialGauge;                                /* 0x11ff2 */ /* system skill: 1P special gauge */
        SkillIndex shSkillIdx2pSpecialGauge;                                /* 0x11ff4 */ /* system skill: 2P special gauge */
        SkillIndex shSkillIdxPositionTimer;                                 /* 0x11ff6 */ /* system skill: timer position */
        SkillIndex shSkillIdxPos1pFace;                                     /* 0x11ff8 */ /* system skill: 1P face position */
        SkillIndex shSkillIdxPos2pFace;                                     /* 0x11ffa */ /* system skill: 2P face position */
        SkillIndex shSkillIdxPosSpecialStock1p;                             /* 0x11ffc */ /* system skill: 1P stock count position */
        SkillIndex shSkillIdxPosSpecialStock2p;                             /* 0x11ffe */ /* system skill: 2P stock count position */
        SkillIndex shSkillIdxPosVictoryMark1p;                              /* 0x12000 */ /* system skill: 1P victory marks position */
        SkillIndex shSkillIdxPosVictoryMark2p;                              /* 0x12002 */ /* system skill: 2P victory marks position */
        SkillIndex shSkillIdxTitleCursor;                                   /* 0x12004 */ /* system skill: title menu cursor */
        SkillIndex shSkillIdxPositionForStoryMode;                          /* 0x12006 */ /* system skill: menu position of 'story mode' */
        SkillIndex shSkillIdxPositionForVsMode;                             /* 0x12008 */ /* system skill: menu position of 'vs mode' */
        SkillIndex shSkillIdxContinueCursor;                                /* 0x1200a */ /* system skill: continue screen cursor */
        SkillIndex shSkillIdxPositionCursorItDoes;                          /* 0x1200c */ /* system skill: continue: 'yes' position */
        SkillIndex shSkillIdxPositionCursorItDoesNot;                       /* 0x1200e */ /* system skill: continue: 'no' position */
        SkillIndex shSkillIdx1pVsScreenCursor;                              /* 0x12010 */ /* system skill: 1P character select cursor */
        SkillIndex shSkillIdx2pVsScreenCursor;                              /* 0x12012 */ /* system skill: 2P character select cursor */
        SkillIndex shSkillIdx1pVsCursorAfterInput;                          /* 0x12014 */ /* system skill: 1P cursor after choosing */
        SkillIndex shSkillIdx2pVsCursorAfterInput;                          /* 0x12016 */ /* system skill: 2P cursor after choosing */
        SkillIndex shSkillIdxPosCursorForTeamBattle;                        /* 0x12018 */ /* system skill: team battle cursor */
        SkillIndex shSkillIdxPause;                                         /* 0x1201a */ /* system skill: pause */
        SkillIndex shSkillIdxSpare6;                                        /* 0x1201c */ /* not a built-in skill; not used by the code */
        SkillIndex shSkillIdxSpare7;                                        /* 0x1201e */ /* not used by the code */
        SkillIndex shSkillIdxSpare8;                                        /* 0x12020 */ /* not used by the code */
        SkillIndex shSkillIdxSpare9;                                        /* 0x12022 */ /* not used by the code */
        SkillIndex shSkillIdxSpare10;                                       /* 0x12024 */ /* not used by the code */
        SkillIndex shSkillIdxSpare11;                                       /* 0x12026 */ /* not used by the code */
        SkillIndex shSkillIdxSpare12;                                       /* 0x12028 */ /* not used by the code */
        SkillIndex shSkillIdxSpare13;                                       /* 0x1202a */ /* not used by the code */
        SkillIndex shSkillIdxSpare14;                                       /* 0x1202c */ /* not used by the code */
        SkillIndex shSkillIdxSpare15;                                       /* 0x1202e */ /* not used by the code */
        SkillIndex shSkillIdxSpare16;                                       /* 0x12030 */ /* not used by the code */
        SkillIndex shSkillIdxSpare17;                                       /* 0x12032 */ /* not used by the code */
        SkillIndex shSkillIdxSpare18;                                       /* 0x12034 */ /* not used by the code */
        SkillIndex shSkillIdxSpare19;                                       /* 0x12036 */ /* not used by the code */

        int32_t CharSelStartX;
        int32_t CharSelStartY;
        uint32_t shDistanceBetweenCharactersX;                            /* 0x12074 */ /* cell width */
        uint32_t shDistanceBetweenCharactersY;                            /* 0x12076 */ /* cell height */
        uint32_t shColumnsInSelectScreen;                                 /* 0x12078 */ /* columns */
        uint32_t shRowsInSelectScreen;                                    /* 0x1207a */ /* rows */
        int32_t shPlayerOneCursorX;                                      /* 0x1207c */ /* 1P start cursor column */
        int32_t shPlayerOneCursorY;                                      /* 0x1207e */ /* 1P start cursor row */
        uint32_t shPlayerOneSelectionWidth;                               /* 0x12080 */ /* 1P selection area width */
        uint32_t shPlayerOneSelectionHeight;                              /* 0x12082 */ /* 1P selection area height */
        int32_t shPlayerTwoCursorX;                                      /* 0x12084 */ /* 2P start cursor column */
        int32_t shPlayerTwoCursorY;                                      /* 0x12086 */ /* 2P start cursor row */
        uint32_t shPlayerTwoSelectionWidth;                               /* 0x12088 */ /* 2P selection area width */
        uint32_t shPlayerTwoSelectionHeight;
        enum class charModeFlag : uint8_t {
            Story = 1 << 0,
            VS = 1 << 1,
        };
        std::vector<charModeFlag> charModeFlags; //One per character, per Game
    };

    using CharacterBank = std::vector<Character>;
    using DemoBank = std::vector<Demo>;
    using StageBank = std::vector<Stage>;
}
#endif //INC_2DFM2ND_TURBO_TYPES_HPP
