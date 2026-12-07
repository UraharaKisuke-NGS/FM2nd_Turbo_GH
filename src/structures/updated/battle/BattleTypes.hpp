//
// Created by tarnishedcoder on 10/15/26.
//

#ifndef INC_2DFM2ND_TURBO_BATTLETYPES_HPP
#define INC_2DFM2ND_TURBO_BATTLETYPES_HPP
#include <cstdint>

//Basically copied directly from FM2nd....Need to be modernized.
namespace FM2DT::Turbo::Battle {
#pragma pack(push, 1)
    //union oldScriptStep {
        //uint8_t cBytes[16];
        /*struct { uint8_t cType; short shXGravity; short shXMomentum; short shYMomentum; short shYGravity; uint8_t cFlags; } move;*/   /* 01 M: movement in script units; cFlags 1 adds, 2 / 4 / 8 / 0x10 keep x momentum / y momentum / x gravity / y gravity */
        /*struct { uint8_t cType; uint8_t cCondition; uint16_t wSkill; uint8_t cStep; } ds;*/                                                 /* 02 DS: register a branch taken on an event (cCondition 1-6) */
        /*struct { uint8_t cType; uint8_t cUnk01; uint16_t wSound; } sound;*/                                                              /* 03 S: play sound wSound of the owner */
        //struct { uint8_t cType; uint8_t cFlags; uint16_t wSkill; uint8_t cStep; uint16_t wOutSkill; uint8_t cOutStep; short shX; short shY; uint8_t cMNumber; uint8_t cDepth; } obj; /* 04 O: create an object, see vjmpReadScript */
        //struct { uint8_t cType; uint8_t cFlags; uint16_t wImage; short shX; short shY; } rc;                                           /* 07 RC: throw, place the opponent (wImage = common image) */
        //struct { uint8_t cType; uint8_t cCount; uint16_t wSkill; uint8_t cStep; } loop;                                                   /* 09 SF: loop cCount times */
        //struct { uint8_t cType; uint16_t wSkill; uint8_t cStep; } jump;                                                                /* 0A SG goto, 0B SC call, 24 command branch */
        //struct { uint8_t cType; uint16_t wWait; uint16_t wImage; short shX; short shY; uint8_t bNoTurn; } image;                           /* 0C I: show an image for wWait frames (0 = forever) */
        //struct { uint8_t cType; uint8_t cFlash; char cRed, cGreen, cBlue, cAlpha; uint16_t wDuration; uint8_t cFlags;
        //    uint8_t cSwayX, cShakeX, cSwayXTime, cSwayY, cShakeY, cSwayYTime; } eb;                                        /* 0E EB: colour flash (cFlags 1 own, 2 opponent, 4 stage, 8 system) and screen sway / shake */
        //struct { uint8_t cType; uint8_t cUnk01; uint16_t wSkill; uint8_t cStep; uint8_t cFlags; uint8_t cValue; char cAdd; } gs;                /* 10 GS: special stock check / use */
        //struct { uint8_t cType; uint8_t cUnk01; uint16_t wSkill; uint8_t cStep; uint8_t cFlags; uint16_t wValue; } gl;                           /* 11 GL: life check */
        //struct { uint8_t cType; uint8_t cFlags; uint8_t cHitJunction; uint8_t cUnk03; short shX; short shY; } rp;                        /* 14 RP: release the thrown opponent into hit junction cHitJunction */
        //struct { uint8_t cType; uint8_t cUnk01; short shLife; short shSpecial; short shOppLife; short shOppSpecial; } gc;          /* 15 GC: change life / special gauge of self and opponent */
        //struct { uint8_t cType; uint8_t cFlags; uint16_t wSkill; uint8_t cStep; uint8_t cUnk05[2]; uint8_t cCondition; } db;                    /* 16 DB: branch on stance or input */
        //struct { uint8_t cType; short shX, shY, shW, shH; uint8_t cIndex; uint8_t cFlags; } box;                                      /* 18 FA attack box, 19 FD guard box (see kgtHitboxStep) */
        //struct { uint8_t cType; uint8_t cSelf; uint8_t cOpp; } ps;                                                                    /* 1A PS: stop self / opponents for some frames */
        //struct { uint8_t cType; uint8_t cBytes[6]; } cancel;                                                                            /* 1E C: cancel condition, uint8_ts 0-5 copied as a whole */
        //struct { uint8_t cType; uint16_t wSkill; uint8_t cStep; uint8_t cVar; uint8_t cFlags; uint8_t cSrc; short shValue; short shCompare; } var; /* 1F V: variable operation and branch */
        //struct { uint8_t cType; uint16_t wRange; uint16_t wThreshold; uint8_t cUnk05; uint16_t wSkill; uint8_t cStep; } rnd;                      /* 20 RANDOM: random branch */
        //struct { uint8_t cType; uint8_t cBlend; char cRed, cGreen, cBlue, cAlpha; } col;                                          /* 23 COL OBJ: colour of the object */
        //struct { uint8_t cType; uint8_t cUnk01[2]; uint8_t cLength; uint8_t cInterval; } ai;                                             /* 25 AI: after-image trail */
    //};
    struct ScriptStep {
        // Add new block types here as well
        enum class type : uint8_t { //TODO verify the order of these from the original code -- otherwise reading files in will be pain
            EMPTY = 0,
            M,
            DS,
            S,
            O,
            E,
            RC = 7,
            SF = 9,
            SG,
            SC,
            I,
            EB = 14,
            GS = 16,
            GL,
            RP = 20,
            GC,
            DB,
            R,
            FA,
            FD,
            PS,
            C = 30,
            V,
            RND,
            CM = 35, //Color Mod
            COM,
            AI
        };
    };
    struct Move: ScriptStep {
        ScriptStep::type type{ScriptStep::type::M};
        int16_t XGrav{};
        int16_t XMov{};
        int16_t YMov{};
        int16_t YGrav{};
        enum class Flags : uint8_t {
            ADD = 1 << 0, // If 0, Replace/Set
            X_STOP = 1 << 1,
            Y_STOP = 1 << 2,
            X_GRAV_STOP = 1 << 3,
            Y_GRAV_STOP = 1 << 4,
        }flags{};
    };
    struct DetectSkill: ScriptStep {
        ScriptStep::type type{ScriptStep::type::DS};
        enum class Condition: uint8_t {
            NOT = 0,
            LANDING,
            ATK_HIT,
            DEFENDING,
            HIT_WALL,
            IN_OFFSET,
            WHILE_THROW_DO
        }Condition{Condition::NOT};
        uint16_t SkillID{}; // Skill to redirect to, 0 == ignore/disabled
        uint8_t StepIDX{}; // Location of redirect step, 0 == ignore/disabled
    };
    struct SND: ScriptStep {
        ScriptStep::type type{ScriptStep::type::S};
        //1 Byte smaller due to eliminated unused field -- skip 1 byte after reading in "type"
        uint16_t sound{};

    };
    struct Obj: ScriptStep{
        ScriptStep::type type{ScriptStep::type::O};
        enum class Flags : uint8_t{
            OUT = 1 << 0,
            POINT = 1 << 1,
            UNCOND = 1 << 2,
            SHADOW = 1 << 3,
            PARENT = 1 << 5,
            PICXY = 1 << 6,
        }Flags{};
        uint16_t Skill{};
        uint8_t Step{};
        uint16_t OutSkill{};
        uint8_t OutStep{};
        int16_t X{};
        int16_t Y{};
        uint8_t MNumber{};
        uint8_t Depth{};
    };
    struct End: ScriptStep {
        ScriptStep::type type{ScriptStep::type::E};
    };
    struct ChangeShapeCondition : ScriptStep {
        ScriptStep::type type{ScriptStep::type::RC};
        enum class Flags : uint8_t {
            DEPTH_IN = 1 << 0, //if 0, Depth == Out
            TURN_X = 1 << 1,
            TURN_Y = 1 << 2,
            SAME = 1 << 3,
        }flags{};
        uint16_t CommonImage{};
        uint16_t X{};
        uint16_t Y{};
    };
    struct ForLoop : ScriptStep {
        ScriptStep::type type{ScriptStep::type::SF};
        uint8_t Frequency{};
        uint16_t SkillID{};
        uint8_t SkillStepID{};
    };
    struct GoToSkill : ScriptStep {
        ScriptStep::type type{ScriptStep::type::SG};
        uint16_t SkillID{};
        uint8_t SkillStepID{};
    };
    struct Image : ScriptStep {
        ScriptStep::type type{ScriptStep::type::I};
        uint16_t Wait{};
        uint16_t ImgID{};
        int16_t X_Offset{};
        int16_t Y_Offset{};
        enum class Flags : uint8_t {
            FLIP_X = 1 << 0,
            FLIP_Y = 1 << 1,
            IGNORE_DIR = 1 << 2,
        } flags{};
    };
    struct SpecialEffect: ScriptStep {
        ScriptStep::type type{ScriptStep::type::EB};
        enum class Flash : uint8_t {
            NONE = 0,
            SMOOTH,
            FLICKER, //CHIKACHIKA
            RANDOM
        } FlashStyle{};
        int8_t Red{}, Green{}, Blue{};
        uint8_t Alpha{};
        uint16_t Duration{};
        enum class Flags : uint8_t {
            SELF = 1 << 0,
            OPPONENTS = 1 << 1,
            BG = 1 << 2,
            SYSTEM = 1 << 3,
        } TargetFlags{0}; // What this effect will show on
        enum class SwayType : uint8_t {
            NONE = 0,
            FADE_OUT,
            FADE_IN,
            FIXED,
            RANDOM
        };
        SwayType SwayX{};
        SwayType SwayY{};
        uint8_t ShakeX{}, SwayXDuration{}, ShakeY{}, SwayYDuration{};
    };
    struct SpecialGaugeCheck : ScriptStep {
        ScriptStep::type type{ScriptStep::type::GS};
        //Unknown 1 Byte
        uint16_t SkillIDX{};
        uint8_t SkillStepIDX{};
        enum class Flags: uint8_t {
            WHEN_LESS = 0,
            WHEN_MORE = 1
        }flags{};
        uint8_t FromStock{};
        int8_t AddToAdvance{};
    };
    struct LifeGaugeCheck: ScriptStep {
        ScriptStep::type type{ScriptStep::type::GL};
        //Unknown 1 Byte
        uint16_t SkillIDX{};
        uint8_t SkillStepIDX{};
        enum class Flags: uint8_t {
            WHEN_LESS = 0,
            WHEN_MORE = 1
        }flags{};
        uint16_t FromValue{};
    };
    struct PartnerSkill: ScriptStep {
        ScriptStep::type type{ScriptStep::type::RP};
        enum class Flags: uint8_t {
            IN = 1 << 0, //if 0, OUT
            TURN_X = 1 << 2
        }flags{};
        uint16_t SkillIDX{};
        int16_t X{},Y{};
    };
    struct ChangeGaugeVal: ScriptStep {
        ScriptStep::type type{ScriptStep::type::GC};
        // 1 unknown Byte
        int16_t SelfHP{};
        int16_t SelfSP{};
        int16_t OppHP{};
        int16_t OppSP{};
    };
    struct BasicDivergence: ScriptStep {
        ScriptStep::type type{ScriptStep::type::DB};
        bool Failed{false};
        uint16_t SkillIDX{};
        uint8_t SkillStep{};
        //2 unknown Bytes
        enum class Flags: uint8_t {
            NONE = 0,
            GUARD,
            STANDING,
            CROUCHING,
            FWD_INPUT,
            BACK_INPUT,
            UP_INPUT,
            DOWN_INPUT
        }flags{};
    };
    struct Box : ScriptStep {
        int16_t X{},Y{},W{},H{};
        uint8_t M_Num{};
    };
    struct AttackBox: Box {
        ScriptStep::type type{ScriptStep::type::FA};
        enum class Flags: uint8_t {
            CANCEL = 1<<0,
            CONT_HIT = 1<<1,
            SHAVES = 1<<2,
            WHILE_GUARD = 1<<3,
            NO_DECISION = 1<<4,
            NO_SKY_DECISION = 1<<5,
            GUARD_FAIL = 1<<6,
            WHILE_RECEIVING = 1<<7,
        }flags{};
        //1 Byte unknown
        uint8_t AtkPower{};
    };
    struct GuardBox: Box {
        ScriptStep::type type{ScriptStep::type::FD};
        enum class Flags: uint8_t {
            SOLID = 1 << 0,
            DOING = 1 << 1,
            THROWING = 1 << 2,
        }flags{};
        uint8_t DmgRatio{};
    };
    struct PlayerStop : ScriptStep {
        ScriptStep::type type{ScriptStep::type::PS};
        uint8_t SelfStop{};
        uint8_t OppStop{};
    };
    struct CancelBlock : ScriptStep{
        ScriptStep::type type{ScriptStep::type::C};
        enum class CancelTypes : uint8_t {
            FAIL = 0,
            HIT = 1,
            UNCOND = 2,
            SKILL = 1 << 3, //if unset/0 then use skill level
        }cancel_types{CancelTypes::FAIL};
        uint8_t CancelLevelMin{};
        uint16_t CancelSkillIDX{}; // if CancelTypes::SKILL bit is 0, use CancelLevelIDX
        uint8_t CancelLevelMax{};
    };
    struct Variable: ScriptStep {
        ScriptStep::type type{ScriptStep::type::V};
        uint16_t BranchSkillIDX{};
        uint8_t SkillStepIDX{};
        uint8_t VarIDX{}; //LHS
        enum class OperationFlags: uint8_t {
            ADD = 1 << 0,
            REPLACE = 1 << 1,
            // NO_CALC = ADD and REPLACE both set to same val
            ABOVE = 1 << 2,
            BELOW = 1 << 3,
            // Set ABOVE and BELOW to 0 for NO_COND. Set both to 1 for SAME
            USE_THIS = 1 << 7
        }OperationFlags{};
        uint8_t UseThisVarIDX{}; // RHS
        int16_t CalcValue{};
        int16_t BranchCompare{};
    };
    struct Random: ScriptStep {
        ScriptStep::type type{ScriptStep::type::RND};
        uint16_t Range{};
        uint16_t Threshold{};
        //1 byte unknown
        uint16_t SkillID{};
        uint8_t SkillStepIDX{};
    };
    struct ColMod: ScriptStep {
        ScriptStep::type type{ScriptStep::type::CM};
        enum class BlendType:uint8_t {
            ZERO_TRANSP = 0,
            HALF_TRANSP,
            ADDITIVE,
            SUBTRACTIVE,
            CUSTOM_ALPHA
        } Blend{};
        int8_t Red{};
        int8_t Green{};
        int8_t Blue{};
        uint8_t Alpha{};
        uint8_t Duration{};
    };
    struct AfterImage: ScriptStep {
        ScriptStep::type type{ScriptStep::type::AI};
        //2 bytes unknown
        uint8_t Quantity{};
        uint8_t Interval{};
    };
    struct ColorFlashState {
        enum class FlashType: uint8_t {
            SMOOTH = 1,
            BLINKING,
            RANDOM
        }flashType{};
        uint32_t Red{};
        uint32_t Green{};
        uint32_t Blue{};
        uint32_t Alpha{};
        uint32_t TimeRemaining{};
        uint32_t baseRed{};
        uint32_t baseGreen{};
        uint32_t baseBlue{};
        uint32_t baseAlpha{};
        uint32_t Duration{};
    };
/* colour flash state (script command EB) of a character (kgt_character_struct.flash); the system and
   stage copies are the gi*Flash* globals below.  iType 1 smooth, 2 blinking, 3 random; iBase*: the
   colour to return to */
    //typedef struct { int iType; int iRed, iGreen, iBlue, iAlpha; int iTimeLeft; int iBaseRed, iBaseGreen, iBaseBlue, iBaseAlpha; int iDuration; } kgtFlash;
#pragma pack(pop)
}
#endif //INC_2DFM2ND_TURBO_BATTLETYPES_HPP
