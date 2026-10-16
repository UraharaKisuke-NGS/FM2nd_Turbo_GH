//
// Created by tarnishedcoder on 10/15/26.
//

#ifndef INC_2DFM2ND_TURBO_BATTLETYPES_HPP
#define INC_2DFM2ND_TURBO_BATTLETYPES_HPP
#include <cstdint>

//Basically copied directly from FM2nd....Need to be modernized.
namespace FM2DT::Turbo::Battle {
#pragma pack(push, 1)
    typedef union kgtScriptStep {
        uint8_t cBytes[16];
        struct { uint8_t cType; short shXGravity; short shXMomentum; short shYMomentum; short shYGravity; uint8_t cFlags; } move;   /* 01 M: movement in script units; cFlags 1 adds, 2 / 4 / 8 / 0x10 keep x momentum / y momentum / x gravity / y gravity */
        struct { uint8_t cType; uint8_t cCondition; uint16_t wSkill; uint8_t cStep; } ds;                                                 /* 02 DS: register a branch taken on an event (cCondition 1-6) */
        struct { uint8_t cType; uint8_t cUnk01; uint16_t wSound; } sound;                                                              /* 03 S: play sound wSound of the owner */
        struct { uint8_t cType; uint8_t cFlags; uint16_t wSkill; uint8_t cStep; uint16_t wOutSkill; uint8_t cOutStep; short shX; short shY; uint8_t cMNumber; uint8_t cDepth; } obj; /* 04 O: create an object, see vjmpReadScript */
        struct { uint8_t cType; uint8_t cFlags; uint16_t wImage; short shX; short shY; } rc;                                           /* 07 RC: throw, place the opponent (wImage = common image) */
        struct { uint8_t cType; uint8_t cCount; uint16_t wSkill; uint8_t cStep; } loop;                                                   /* 09 SF: loop cCount times */
        struct { uint8_t cType; uint16_t wSkill; uint8_t cStep; } jump;                                                                /* 0A SG goto, 0B SC call, 24 command branch */
        struct { uint8_t cType; uint16_t wWait; uint16_t wImage; short shX; short shY; uint8_t bNoTurn; } image;                           /* 0C I: show an image for wWait frames (0 = forever) */
        struct { uint8_t cType; uint8_t cFlash; char cRed, cGreen, cBlue, cAlpha; uint16_t wDuration; uint8_t cFlags;
                 uint8_t cSwayX, cShakeX, cSwayXTime, cSwayY, cShakeY, cSwayYTime; } eb;                                        /* 0E EB: colour flash (cFlags 1 own, 2 opponent, 4 stage, 8 system) and screen sway / shake */
        struct { uint8_t cType; uint8_t cUnk01; uint16_t wSkill; uint8_t cStep; uint8_t cFlags; uint8_t cValue; char cAdd; } gs;                /* 10 GS: special stock check / use */
        struct { uint8_t cType; uint8_t cUnk01; uint16_t wSkill; uint8_t cStep; uint8_t cFlags; uint16_t wValue; } gl;                           /* 11 GL: life check */
        struct { uint8_t cType; uint8_t cFlags; uint8_t cHitJunction; uint8_t cUnk03; short shX; short shY; } rp;                        /* 14 RP: release the thrown opponent into hit junction cHitJunction */
        struct { uint8_t cType; uint8_t cUnk01; short shLife; short shSpecial; short shOppLife; short shOppSpecial; } gc;          /* 15 GC: change life / special gauge of self and opponent */
        struct { uint8_t cType; uint8_t cFlags; uint16_t wSkill; uint8_t cStep; uint8_t cUnk05[2]; uint8_t cCondition; } db;                    /* 16 DB: branch on stance or input */
        struct { uint8_t cType; short shX, shY, shW, shH; uint8_t cIndex; uint8_t cFlags; } box;                                      /* 18 FA attack box, 19 FD guard box (see kgtHitboxStep) */
        struct { uint8_t cType; uint8_t cSelf; uint8_t cOpp; } ps;                                                                    /* 1A PS: stop self / opponents for some frames */
        struct { uint8_t cType; uint8_t cBytes[6]; } cancel;                                                                            /* 1E C: cancel condition, uint8_ts 0-5 copied as a whole */
        struct { uint8_t cType; uint16_t wSkill; uint8_t cStep; uint8_t cVar; uint8_t cFlags; uint8_t cSrc; short shValue; short shCompare; } var; /* 1F V: variable operation and branch */
        struct { uint8_t cType; uint16_t wRange; uint16_t wThreshold; uint8_t cUnk05; uint16_t wSkill; uint8_t cStep; } rnd;                      /* 20 RANDOM: random branch */
        struct { uint8_t cType; uint8_t cBlend; char cRed, cGreen, cBlue, cAlpha; } col;                                          /* 23 COL OBJ: colour of the object */
        struct { uint8_t cType; uint8_t cUnk01[2]; uint8_t cLength; uint8_t cInterval; } ai;                                             /* 25 AI: after-image trail */
    } kgtScriptStep;

    struct CancelBlock{
        uint8_t CancelType{};
        enum class CancelFlags : uint8_t {
            FAIL = 0,
            HIT = 1,
            UNCOND = 2,
            SKILL_LEVEL = 8,
        }CancelFlags{CancelFlags::FAIL};
        uint8_t CancelLevelMin{};
        uint16_t CancelLevelIDX{};
        uint8_t CancelLevelMax{}; } ;
/* colour flash state (script command EB) of a character (kgt_character_struct.flash); the system and
   stage copies are the gi*Flash* globals below.  iType 1 smooth, 2 blinking, 3 random; iBase*: the
   colour to return to */
    typedef struct { int iType; int iRed, iGreen, iBlue, iAlpha; int iTimeLeft; int iBaseRed, iBaseGreen, iBaseBlue, iBaseAlpha; int iDuration; } kgtFlash;
#pragma pack(pop)
}
#endif //INC_2DFM2ND_TURBO_BATTLETYPES_HPP
