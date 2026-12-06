//
// Created by tarnishedcoder on 10/12/26.
//

#ifndef INC_2DFM2ND_TURBO_FILELOADER_HPP
#define INC_2DFM2ND_TURBO_FILELOADER_HPP
#include "Types.hpp"
#include "LegacyTypes.hpp"
#include <map>
#include <string>
#include <vector>
#include <memory>
#include <fstream>

#include "SDL3/SDL_messagebox.h"

namespace FM2DT::Turbo {
    class FileLoader {
        // Loads game files. Make sure to convert all Legacy files to new format.
    private:
        //Legacy::Runtime::kgtSystem legacySystem;
        //std::vector<Turbo::Runtime::Character> CharacterBank; //Be sure to initialize prior to adding stuff
        //std::vector<Turbo::Runtime::Stage> StageBank;
        //std::vector<Turbo::Runtime::Demo> DemoBank;
        /*std::vector<Legacy::Runtime::kgt_character_struct> legacyCharacters;
        std::vector<Legacy::Runtime::kgt_stage> legacyStages;
        std::vector<Legacy::Runtime::kgt_demo_file> legacyDemos;*/

        bool Cleanup(){return false;}
    public:
        // Load legacy KGT file using LegacyTypes


        static bool LoadLegacyPlayerFile(Turbo::Runtime::CharacterBank& _fighters,uint32_t arr_idx, const std::string& filename) {
            // Load a character file into the provided index in legacyCharacters.
            const int32_t sigSize = 16;
            constexpr int32_t max_story_entries = 100;
            constexpr int32_t max_cpu_commands = 100;
            constexpr int32_t max_char_commands = 100;
            constexpr int32_t max_hit_junctions = 200;
            constexpr int32_t max_common_images = 200;
            constexpr int32_t max_cpu_story_entries = 7;
            int32_t iCount=0;
            Turbo::Runtime::Character temp;

            /*std::ifstream file(filename, std::ios::binary);
            if (!file.is_open()) {
                std::cerr << "Failed to open file: " << filename << std::endl;
                return false;
            }
            file.seekg(0, std::ios::beg);*/
            std::ifstream file;
            if(!LoadLegacyDataFile(file,filename)) {
                std::cerr << "Failed to open file: " << filename << std::endl;
                file.close();
                return false;
            }
            std::array<char, sigSize> sig{}; //temporary buffer needed for cSignature parsing.
            if(!file.read(&sig[0],sigSize)) {
                std::cerr << "Failed to read from file: " << filename << std::endl;
                file.close();
                return false;
            }
            if (strlen(sig.data()) == 0) {
                std::cerr << "Invalid signature" << std::endl;
                file.close();
                return false;
            }
            temp.Immutable_Data._core.signature.resize(strlen(sig.data()));
            temp.Immutable_Data._core.signature = sig.data();

            if (!LoadLegacyKGTCore(temp.Immutable_Data._core,file)) {
                const std::string errMsg = "Failed to load KGT Core Info for " + filename + "\n";
                SpawnErrorMessage(errMsg.c_str());
                std::cerr << "Load Failure: KGT Core Info for " << filename << std::endl;
                file.close();
                return false;
            }
            //Read in character commands
            if (!LoadCharacterCommands(file,temp)) {
                std::cerr << "Load Failure: Character Commands for " << filename << std::endl;
                file.close();
                return false;
            }

            // Read in Hit Junctions
            iCount = 0;
            if (!file.read(reinterpret_cast<char*>(&iCount),4)) {
                SpawnErrorMessage("Failed to read Hit Junction Count from File");
                std::cerr << "Failed to read Hit Junction Count from File" << std::endl;
                file.close();
                return false;
            }
            if (iCount < 0) {
                SpawnErrorMessage("Hit Junction Count is negative");
                std::cerr << "Hit Junction Count is negative" << std::endl;
                file.close();
                return false;
            }
            if (iCount > max_hit_junctions) {
                SpawnErrorMessage("Hit Junction Count is too large");
                std::cerr << "Hit Junction Count is too large" << std::endl;
                file.close();
                return false;
            }
            if (!file.read(reinterpret_cast<char*>(temp.Immutable_Data.hitJunctions),iCount * sizeof(Turbo::FileRecord::HitJunction))) {
                SpawnErrorMessage("Failed to read Hit Junctions from File");
                std::cerr << "Failed to read Hit Junctions from File" << std::endl;
                file.close();
                return false;
            }

            // Read in Common Images
            iCount = 0;
            if (!file.read(reinterpret_cast<char*>(&iCount),4)) {
                SpawnErrorMessage("Failed to Read Common Image count from file");
                std::cerr << "Failed to Read Common Image count from file" << std::endl;
                file.close();
                return false;
            }
            if (iCount < 0 || iCount > max_common_images) {
                SpawnErrorMessage("Common Image Count out of range");
                std::cerr << "Common Image Count out of range" << std::endl;
                file.close();
                return false;
            }
            if (!file.read(reinterpret_cast<char*>(temp.Immutable_Data.commonImages),iCount * sizeof(Turbo::FileRecord::CommonImage))) {
                SpawnErrorMessage("Failed to Read Common Images from file");
                std::cerr << "Failed to Read Common Images from file" << std::endl;
                file.close();
                return false;
            }

            Legacy::FileRecord::kgtCharacter tChar{}; //temporary legacy character struct to read data into
            if (!file.read(reinterpret_cast<char*>(&tChar.pad_223c),0x2b66)) {
                SpawnErrorMessage("Failed to read character data from file");
                std::cerr << "Failed to read character data from file" << std::endl;
                file.close();
                return false;
            }
            if (!file.read(reinterpret_cast<char*>(&tChar.shSkillIdxStanding),0x74b)) {
                SpawnErrorMessage("Failed to set standing skill idx from file");
                std::cerr << "Failed to set standing skill idx from file" << std::endl;
                file.close();
                return false;
            }
            if (!file.read(reinterpret_cast<char*>(&tChar.cStorySectionStart),0x507c)) {
                SpawnErrorMessage("Failed to read Story Start Data from file");
                std::cerr << "Failed to read Story Start Data from file" << std::endl;
                file.close();
                return false;
            }
            if (!file.read(reinterpret_cast<char*>(&tChar.cSectionI),0x11ac)) {
                SpawnErrorMessage("Failed to set cSectionI from File");
                std::cerr << "Failed to set cSectionI from File" << std::endl;
                file.close();
                return false;
            }
            // Move needed data from tChar into Temp
            {
                temp.Immutable_Data.Standing = tChar.shSkillIdxStanding;
                temp.Immutable_Data.Forward = tChar.shSkillIdxForward;
                temp.Immutable_Data.Backward = tChar.shSkillIdxBackward;
                temp.Immutable_Data.JumpUp = tChar.shSkillIdxJumpUp;
                temp.Immutable_Data.JumpFwd = tChar.shSkillIdxFrontJump;
                temp.Immutable_Data.JumpBack = tChar.shSkillIdxBackJump;
                temp.Immutable_Data.Falling = tChar.shSkillIdxFalling;
                temp.Immutable_Data.M_Crouch = tChar.shSkillIdxMidCrouch;
                temp.Immutable_Data.Crouching = tChar.shSkillIdxCrouching;
                temp.Immutable_Data.StandUp = tChar.shSkillIdxStandFromCrouch;
                temp.Immutable_Data.CrouchAdv = tChar.shSkillIdxCrouchAdvance;
                temp.Immutable_Data.CrouchRetr = tChar.shSkillIdxCrouchRetreat;
                temp.Immutable_Data.TurnStanding = tChar.shSkillIdxTurnStanding;
                temp.Immutable_Data.TurnCrouching = tChar.shSkillIdxTurnCrouching;
                temp.Immutable_Data.BtnGuardStand = tChar.shSkillIdxButtonGuardStand;
                temp.Immutable_Data.BtnGuardCrouch = tChar.shSkillIdxButtonGuardCrouch;
                temp.Immutable_Data.BtnGuardAir = tChar.shSkillIdxButtonGuardAir;
                temp.Immutable_Data.RoundStart = tChar.shSkillIdxStart;
                temp.Immutable_Data.Victory = tChar.shSkillIdxVictory;
                temp.Immutable_Data.Loss = tChar.shSkillIdxLoss;
                temp.Immutable_Data.Draw = tChar.shSkillIdxDraw;
                temp.Immutable_Data.CharSelPic = tChar.shSkillIdxCharSelectPic;
                temp.Immutable_Data.StageFacePic = tChar.shSkillIdxStageFacePic;
                temp.Immutable_Data.SHD = tChar.shSkillIdxR1;
                temp.Immutable_Data.Age = tChar.shAge;
                temp.Immutable_Data.gender = static_cast<Turbo::Runtime::Character::ImmutableData::Gender>(tChar.cGender);
                temp.Immutable_Data.SideHP_YPos = tChar.shYPosOfSideHp;
                temp.Immutable_Data.NearDist = tChar.shNearDistance;
                temp.Immutable_Data.ShaveRatio = tChar.cShaveRatio;
                temp.Immutable_Data.LifeRevThresh = tChar.cLifeRevThreshold;
                temp.Immutable_Data.LifeRevCorrect = tChar.cLifeRevCorrection;
                temp.Immutable_Data.CharRevision = tChar.cCharacterRev;
                temp.Immutable_Data.GuardButton = tChar.cGuardButton;
                temp.Immutable_Data.LifeGaugeMax = tChar.dwLifeGaugeMax;
                temp.Immutable_Data.SpecialGaugeMax = tChar.iSpecialGaugeMax;
                temp.Immutable_Data.SpecialStockMax = tChar.iSpecialStockMax;
                temp.Immutable_Data.iOptionFlags = static_cast<Turbo::Runtime::Character::ImmutableData::OptionFlags>(tChar.iOptionFlags);
                temp.Immutable_Data.SpecialGaugeIncreaseOnATK = tChar.shSpecialGaugeIncreaseOnAttack;
                temp.Immutable_Data.SpecialGaugeIncreaseOnHIT = tChar.shSpecialGaugeIncreaseOnHit;
                temp.Immutable_Data.StartingStock = tChar.cStartingStock;

                for (int i = 0; i < max_story_entries; ++i) {
                    auto entry = &temp.Immutable_Data.StoryEntries[i];
                    auto legacy = &tChar.kgtStoryEntries[i];
                    entry->StoryEntryType = static_cast<Turbo::FileRecord::StoryEntry::EntryType>(legacy->cStoryType);
                    entry->StageIDX = legacy->cStageIdx;
                    entry->RoundsAmount = legacy->cRoundsAmount;
                    entry->LifeCarryOver = legacy->bFirstLifeCarryOver;
                    entry->LifeRecoverAmt = legacy->cLifeRecovery;
                    entry->DivergenceJumpCount = legacy->cWhenDefeatAndFirstRoundBitmask;
                    entry->RoundTime = legacy->shTime;
                    entry->PlayerStartPosX = legacy->shPlayerStartXPos;
                    entry->options = static_cast<Turbo::FileRecord::StoryEntry::OptionsFlags>(legacy->cOptionsBitmask);
                    entry->TimeOverTarget = legacy->cWhenTimeOver;
                    entry->TimeOverPoints = legacy->cWhenTimeOverNumber;
                    entry->Points_CPU_WINS_Target = static_cast<Turbo::FileRecord::StoryEntry::POINT_TARGET_ON_DEFEAT>(legacy->cCpuWins);
                    entry->CPU_WINS_Points = legacy->cCpuWinsNumber;


                    // Migrate legacy CPU Story Entries (7)
                    for (int j = 0; j < max_cpu_story_entries; j++) {
                        auto tCPU = &entry->CPU_Opponents[j];
                        auto lCPU = legacy->kgtStoryEntryCPUs[j];
                        tCPU->bitmask = lCPU.uBitmask;
                        tCPU->CharIDX = lCPU.cCharacterIdx;
                        tCPU->CPU_Level = lCPU.cCpuLevel;
                        tCPU->EnemyBitmask = lCPU.cEnemyBitmask;
                        tCPU->StartPos = lCPU.shStartPos;
                        tCPU->AppearanceTime = lCPU.cTimeMethodNumber;
                        tCPU->AppearanceTimeRand = lCPU.cTimeMethodNumberRandom;
                        tCPU->LifeTarget = lCPU.cLifeMethodTarget;
                        tCPU->TargetLifeThresh = lCPU.cLifeMethodAmount;
                        tCPU->VictoryPtsAwarded = lCPU.cVictoryPointsAmount;
                        tCPU->LifeIncreaseAmt = lCPU.cEffectLifeIncrease;
                        tCPU->SpecialIncreaseAmt = lCPU.cEffectSpecialIncrease;
                        tCPU->VictoryPtsTarget = lCPU.cVictoryPointsTarget;
                        tCPU->TimeOverTarget = lCPU.cWhenTimeTarget;
                        tCPU->TimeOverPtsAwarded = lCPU.cWhenTimeNumber;
                    }
                }

                temp.Wins = tChar.iWins;
                temp.Losses = tChar.iLosses;
                //Skip attempting to assign pointers from file. It's a bad idea
                temp.ComboCount = tChar.iComboCount;
                temp.Health = tChar.iHealth;
                temp.LifeFraction = tChar.iLifePermille;
                temp.showLifeBarOnPlayer = tChar.iShowLife;
                temp.LifeMax = tChar.iLifeMax;
                temp.SpecialTokens = tChar.iSpecialGaugeTokens;
                temp.SpecialGauge = tChar.iSpecialGauge;
                temp.SpecialMax = tChar.iSpecialMax;
                temp.RedDamage = tChar.iDamageBar;
                temp.RedDamageDelay = tChar.iDamageBarDelay;
                temp.hit_flags = static_cast<Turbo::Runtime::Character::HitFlags>(tChar.iHitFlags);
                temp.HitsRecv = tChar.iTimesHit;
                temp.CurrentX = tChar.iCurrentXPos;
                temp.CurrentY = tChar.iCurrentYPos;
                temp.PushBackX = tChar.iPushBackX;
                temp.Facing = tChar.iFacing;
                temp.TargetFacing = tChar.iTargetFacing;
                temp.lastCMD_IDX = tChar.iLastCommandIdx;
                temp.isCPU = tChar.bCpuControlled;
                temp.CPU_Level = tChar.iCpuLevel;
                temp.CPU_Mode = tChar.iCpuMode;
                // Skip "nearest enemy" pointer
                temp.CPU_CMD_IDX = tChar.iCpuCommandIdx;
                temp.CPU_STEP_Delay = tChar.iCpuStepDelay;
                temp.CPU_CMD_Timer = tChar.iCpuCommandTimer;
                temp.CPU_Step_IDX = tChar.iCpuStepIdx;
                temp.CurrentActionCancellableFlag = tChar.iCurrentActionCancellableFlag;
                // Migrate cancel block
                auto& C = temp.currCancelBlock;
                C.cancel_types = static_cast<Turbo::Battle::CancelBlock::CancelTypes>(tChar.cCancelFlags);
                C.CancelLevelMin = tChar.cCancelLevelMin;
                C.CancelSkillIDX = tChar.wCancelSkillIdx;
                C.CancelLevelMax = tChar.cCancelLevelMax;
                temp.VarA = tChar.shVarA;
                temp.VarB = tChar.shVarB;
                temp.VarC = tChar.shVarC;
                temp.VarD = tChar.shVarD;
                temp.VarE = tChar.shVarE;
                temp.VarF = tChar.shVarF;
                temp.VarG = tChar.shVarG;
                temp.VarH = tChar.shVarH;
                temp.VarI = tChar.shVarI;
                temp.VarJ = tChar.shVarJ;
                temp.VarK = tChar.shVarK;
                temp.VarL = tChar.shVarL;
                temp.VarM = tChar.shVarM;
                temp.VarN = tChar.shVarN;
                temp.VarO = tChar.shVarO;
                temp.VarP = tChar.shVarP;
                temp.enemy_bitmask = static_cast<Turbo::Runtime::Character::enemyBitmask>(tChar.iEnemyBitmask);
                temp.WinPoints = tChar.iWinPoints;
                // Skip object pointers.
                temp.hasCrouchAdvance = tChar.iHasCrouchAdvance;
                temp.hasCrouchRetreat = tChar.iHasCrouchRetreat;
                temp.RC_Flags = static_cast<Turbo::Runtime::Character::ThrowFlags>(tChar.iThrowFlags);
                temp.ThrowOffsX = tChar.iThrowOffsetX;
                temp.ThrowOffsY = tChar.iThrowOffsetY;
                temp.useStoredInput = tChar.bUseStoredInput;
                temp.StoredInput = tChar.dwStoredInput;
                temp.iRoundResult = static_cast<Turbo::Runtime::Character::RoundResult>(tChar.iRoundResult);
                temp.chosenPalette = tChar.iColor;
                temp.imageShown = tChar.bImageShown;
                //Color flash state
                {
                    temp.flash.flashType = static_cast<Turbo::Battle::ColorFlashState::FlashType>(tChar.flash.iType);
                    temp.flash.Red = tChar.flash.iRed;
                    temp.flash.Green = tChar.flash.iGreen;
                    temp.flash.Blue = tChar.flash.iBlue;
                    temp.flash.Alpha = tChar.flash.iAlpha;
                    temp.flash.TimeRemaining = tChar.flash.iTimeLeft;
                    temp.flash.baseRed = tChar.flash.iBaseRed;
                    temp.flash.baseGreen = tChar.flash.iBaseGreen;
                    temp.flash.baseBlue = tChar.flash.iBaseBlue;
                    temp.flash.baseAlpha = tChar.flash.iBaseAlpha;
                    temp.flash.Duration = tChar.flash.iDuration;
                }
            }
           
            file.close();
            temp.Immutable_Data._core.isLoaded = true;
            std::cout << "Character data loaded successfully : " << temp.Immutable_Data._core.name << std::endl;
            _fighters[arr_idx] = temp;
            return true;
        }

        static bool LoadCharacterCommands(std::ifstream& file, Turbo::Runtime::Character& _character) {
            const int32_t nameSize = 30;
            const int32_t numCommands = 10;
            int32_t iCount = 0;
            if (!file.read(reinterpret_cast<char*>(&iCount),4)) {
                SpawnErrorMessage("Failed to read Character Command Count from File");
                std::cerr << "Failed to read Character Command Count from File" << std::endl;
                return false;
            }
            if (iCount < 0) {
                SpawnErrorMessage("Failed to read Character Command Count from File");
                std::cerr << "Failed to read Character Command Count from File" << std::endl;
                return false;
            }
            for (int32_t i = 0; i < iCount; i++) {
                //Load in character commands, skip padding bytes as necessary
                // Name
                char name[nameSize];
                if (!file.read(name,nameSize)) {
                    SpawnErrorMessage("Failed to read Character Command Name from File");
                    std::cerr << "Failed to read Character Command Name from File" << std::endl;
                    return false;
                }
                //skip 2 bytes
                if (!file.seekg(2,std::ios::cur)) {
                    SpawnErrorMessage("Failed to skip Character Command Padding from File");
                    std::cerr << "Failed to skip Character Command Padding from File" << std::endl;
                    return false;
                }
                //Command Time (uint16_t)
                uint16_t commandTime;
                if (!file.read(reinterpret_cast<char*>(&commandTime),sizeof(uint16_t))) {
                    std::cerr << "Failed to read Character Command Time from File" << std::endl;
                    return false;
                }
                //Air Command Set (uint16_t)
                uint16_t airCommandSet;
                if (!file.read(reinterpret_cast<char*>(&airCommandSet),sizeof(uint16_t))) {
                    SpawnErrorMessage("Failed to read Character Command Air Command Set from File");
                    std::cerr << "Failed to read Character Command Air Command Set from File" << std::endl;
                    return false;
                }
                //Stand Near Command Set (uint16_t)
                uint16_t standNearCommandSet;
                if (!file.read(reinterpret_cast<char*>(&standNearCommandSet),sizeof(uint16_t))) {
                    SpawnErrorMessage("Failed to read Character Command Stand Near Command Set from File");
                    std::cerr << "Failed to read Character Command Stand Near Command Set from File" << std::endl;
                    return false;
                }
                //Stand Far Command Set (uint16_t)
                uint16_t standFarCommandSet;
                if (!file.read(reinterpret_cast<char*>(&standFarCommandSet),sizeof(uint16_t))) {
                    SpawnErrorMessage("Failed to read Character Command Stand Far Command Set from File");
                    std::cerr << "Failed to read Character Command Stand Far Command Set from File" << std::endl;
                    return false;
                }
                //Crouched Command Set (uint16_t)
                uint16_t crouchedCommandSet;
                if (!file.read(reinterpret_cast<char*>(&crouchedCommandSet),sizeof(uint16_t))) {
                    SpawnErrorMessage("Failed to read Character Command Crouched Command Set from File");
                    std::cerr << "Failed to read Character Command Crouched Command Set from File" << std::endl;
                    return false;
                }
                //Command Inputs (uint16_t [10])
                uint16_t commandInputs[numCommands];
                if (!file.read(reinterpret_cast<char*>(commandInputs),sizeof(uint16_t) * numCommands)) {
                    SpawnErrorMessage("Failed to read Character Command Inputs from File");
                    std::cerr << "Failed to read Character Command Inputs from File" << std::endl;
                    return false;
                }
                //Input Timings (uint16_t [10])
                uint16_t inputTimings[numCommands];
                if (!file.read(reinterpret_cast<char*>(inputTimings),sizeof(uint16_t) * numCommands)) {
                    SpawnErrorMessage("Failed to read Character Input Timings from File");
                    std::cerr << "Failed to read Character Input Timings from File" << std::endl;
                    return false;
                }
                // store name in _character.characterCommands[i]._name (char[] to char[])
                // For loop is probably inefficient...fix this later.
                for (int j = 0; j < nameSize; j++) {
                    _character.Immutable_Data.characterCommands[i]._name[j] = name[j];
                }
                if (strcmp(_character.Immutable_Data.characterCommands[i]._name,name) != 0) {
                    SpawnErrorMessage("Failed to Store Command Name");
                    std::cerr << "Failed to Store Command Name" << std::endl;
                    return false;
                }
                _character.Immutable_Data.characterCommands[i].shCommandTime = commandTime;
                _character.Immutable_Data.characterCommands[i].shAirCommandSet = airCommandSet;
                _character.Immutable_Data.characterCommands[i].shStandNearCommandSet = standNearCommandSet;
                _character.Immutable_Data.characterCommands[i].shStandFarCommandSet = standFarCommandSet;
                _character.Immutable_Data.characterCommands[i].shCrouchedCommandSet = crouchedCommandSet;
                for (int j = 0; j < numCommands; j++) {
                    _character.Immutable_Data.characterCommands[i].shCommandInputs[j] = commandInputs[j];
                    _character.Immutable_Data.characterCommands[i].shCommandInputTimings[j] = inputTimings[j];
                }

            }
            return true;
        }
        static bool LoadPalette(Turbo::FileRecord::Palette* pCurrentPal,std::ifstream& pFile) {
            // Read data from file into currentLegacyPal[j]
            //Legacy::FileRecord::kgtPallette currentLegacyPalEntry{};
            Turbo::FileRecord::Palette currentPalEntry{};
            // Read the 3 colors into Entry and then set the 4th byte to 1
            // Blue
            if (!pFile.read(reinterpret_cast<char*>(&currentPalEntry.b), sizeof(uint8_t))) {
                SpawnErrorMessage("Failed to read palette data from file (blue)");
                std::cerr << "Error reading palette data from file." << std::endl;
                return false;
            }
            // Green
            if (!pFile.read(reinterpret_cast<char*>(&currentPalEntry.g), sizeof(uint8_t))) {
                SpawnErrorMessage("Failed to read palette data from file (green)");
                std::cerr << "Error reading palette data from file." << std::endl;
                return false;
            }
            // Red
            if (!pFile.read(reinterpret_cast<char*>(&currentPalEntry.r), sizeof(uint8_t))) {
                SpawnErrorMessage("Failed to read palette data from file (red)");
                std::cerr << "Error reading palette data from file." << std::endl;
                return false;
            }
            if(!pFile.seekg(1, std::ios::cur)) {
                SpawnErrorMessage("Failed to seek past padding byte(s)");
                std::cerr << "Error seeking past padding byte(s)" << std::endl;
                return false;
            }
            currentPalEntry.a = 1;
            pCurrentPal->r = currentPalEntry.r;
            pCurrentPal->g = currentPalEntry.g;
            pCurrentPal->b = currentPalEntry.b;
            pCurrentPal->a = currentPalEntry.a;
            return true;
        }
        static bool LoadPalettes(std::vector<std::vector<Turbo::FileRecord::Palette>>* pPalettes,std::ifstream& pFile) {
            if (pPalettes == nullptr) {
                return false;
            }
            const uint32_t paletteCount = 8; //8x256 + 1x64 color palettes
            const uint32_t paletteSize = 256;
            const uint32_t paletteSizeTAIL = 64;

            pPalettes->reserve(paletteCount + 1);
            //Legacy::FileRecord::kgtPallette currentLegacyPal[paletteSize]{};
            //std::vector<Legacy::FileRecord::kgtPallette> currentLegacyPal;
            std::vector<Turbo::FileRecord::Palette> currentPal;
            //currentLegacyPal.reserve(paletteSize);
            currentPal.reserve(paletteSize);
            currentPal.resize(paletteSize);
            //currentLegacyPal.resize(paletteSize);
            //Legacy::FileRecord::kgtPallette currentLegacyPalTAIL[paletteSizeTAIL]{};
            std::vector<Turbo::FileRecord::Palette> currentPalTAIL;
            currentPalTAIL.reserve(paletteSizeTAIL);
            currentPalTAIL.resize(paletteSizeTAIL);
            //pPalettes->reserve(paletteCount + 1); // Reserve space for each palette (+1 for the tail)

            //Load data into *legacy* palettes from file, then copy to pPalettes. Reorder BGR to RGBA accordingly.
            for (int i = 0; i < paletteCount; i++) {
                for (int j = 0; j < paletteSize; j++) {
                    if(!LoadPalette(&currentPal[j],pFile)) {
                        SpawnErrorMessage("Failed to load palette entry");
                        return false;
                    }
                }
                pPalettes->push_back(currentPal);
            }
            // Load the end pal (64 entries)
            for (int i = 0; i < paletteSizeTAIL; i++) {
                if(!LoadPalette(&currentPalTAIL[i],pFile)) {
                    SpawnErrorMessage("Failed to load palette entry");
                    return false;
                }
            }
            pPalettes->push_back(currentPalTAIL);
            return true;
        }
        static bool LoadLegacyKGTCore(Turbo::Runtime::Core& pCore, std::ifstream& pFile) {
            const uint32_t nameLen = 256;

            uint32_t ItemsRead{0};
            int32_t itemCount;
            uint32_t iCountMin{0};
            uint32_t iCountMax{0};
            uint32_t size;
            std::array<char, nameLen> name{};
            std::vector<Turbo::Runtime::ImageHeader> arrImageHeaders;
            std::vector<std::vector<Turbo::FileRecord::Palette>> arrPalettes;
            std::vector<Turbo::FileRecord::Palette> arrCurrentPalette; //should probably be loop-local. Palettes must be manually mapped from (B,G,R,1) to (R,G,B,A)
            //Legacy::Runtime::kgtSound* pSound;
            int32_t* piFlags, *piWidth;

            if (!pFile.read(&name[0],nameLen)) {
                //SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Load Error", "Failed to read legacy KGT core name from file", nullptr);
                SpawnErrorMessage("Failed to read legacy KGT core name from file");
                std::cerr << "Failed to read legacy KGT core name from file" << std::endl;
                return false;
            }
            if (strlen(name.data()) == 0) {
                SpawnErrorMessage("Invalid legacy KGT core name");
                std::cerr << "Invalid legacy KGT core name" << std::endl;
                return false;
            }
            pCore.name.resize(strlen(name.data()));
            pCore.name = name.data();
            if (!pFile.read(reinterpret_cast<char*>(&itemCount),sizeof(int32_t))) {
                SpawnErrorMessage("Failed to read legacy KGT core SkillHeader count from file");
                std::cerr << "Failed to read legacy KGT core SkillHeader count from file" << std::endl;
                return false;
            }

            iCountMax = 1024;
            if (itemCount < iCountMin || itemCount > iCountMax) {
                SpawnErrorMessage("Invalid legacy KGT core SkillHeader count");
                std::cerr << "Invalid legacy KGT core SkillHeader count" << std::endl;
                return false;
            }

            if (!LoadSkillHeadersFromFile(pCore, pFile, itemCount)) {
                SpawnErrorMessage("Failed to load legacy KGT core SkillHeaders from file");
                std::cerr << "Failed to load legacy KGT core SkillHeaders from file" << std::endl;
                return false;
            }

            iCountMax = 0x10000;
            if (!pFile.read(reinterpret_cast<char*>(&itemCount),sizeof(int32_t))) {
                SpawnErrorMessage("Failed to read legacy KGT core Skill Step count from file");
                std::cerr << "Failed to read legacy KGT core Skill Step count from file" << std::endl;
                return false;
            }
            if (itemCount > iCountMax || itemCount < iCountMin) {
                SpawnErrorMessage("Invalid legacy KGT core Skill Step count");
                std::cerr << "Invalid legacy KGT core Skill Step count" << std::endl;
                return false;
            }
            // Load skill steps from file
            if (!LoadSkillStepsFromFile(pCore, pFile, itemCount)) {
                SpawnErrorMessage("Failed to read legacy KGT core Skill Steps from file");
                std::cerr << "Failed to read legacy KGT core Skill Steps from file" << std::endl;
                return false;
            }
            // Image Headers and Data
            if (!LoadImageHeadersFromFile(pCore,pFile)) {
                SpawnErrorMessage("Failed to read Image Headers from File");
                std::cerr << "Failed to read Image Headers from File" << std::endl;
                return false;
            }
            //Load Color Palettes (8448 bytes)
            if (!LoadPalettes(&pCore.color_palettes,pFile)) {
                SpawnErrorMessage("Failed to read legacy KGT core Color Palettes from file");
                std::cerr << "Failed to read legacy KGT core Color Palettes from file" << std::endl;
                return false;
            }
            // Load Sounds (256 max)
            if (!LoadLegacySoundDataFromFile(pCore,pFile)) {
                SpawnErrorMessage("Failed to read legacy KGT core Sound Data from file");
                std::cerr << "Failed to read legacy KGT core Sound Data from file" << std::endl;
                return false;
            }
            uint32_t finale = 0;
            if (!pFile.read(reinterpret_cast<char*>(&finale),4)) {
                SpawnErrorMessage("Failed to properly read the last 4 bytes of the kgt common data from file...");
                return false;
            }
            //std::cout << "Final value: " << finale << std::endl;
            return (finale == 0);
        }
        static bool LoadImageHeadersFromFile(Turbo::Runtime::Core& pCore,std::ifstream& pFile) {
            const uint32_t ICOUNT_MAX = 0x2000;
            const uint32_t PRIV_PAL_OFFSET = 0x400;
            uint32_t itemCount{0};

            if (!pFile.read(reinterpret_cast<char*>(&itemCount),4)) {
                SpawnErrorMessage("Failed to read Image Count from File");
                std::cerr << "Failed to read Image Count from File" << std::endl;
                return false;
            }
            if (itemCount < 0 || itemCount > ICOUNT_MAX) {
                SpawnErrorMessage("Invalid Image Count");
                std::cerr << "Invalid Image Count" << std::endl;
                return false;
            }
            //pCore.image_headers.reserve(itemCount);
            pCore.imageCount = itemCount;
            pCore.image_headers.reserve(itemCount);
            for (int i = 0; i < itemCount; i++) {
                Legacy::FileRecord::kgtImageHeader tempImgHdr;
                std::vector<uint8_t> imageData;
                if (!pFile.read(reinterpret_cast<char*>(&tempImgHdr), sizeof(Legacy::FileRecord::kgtImageHeader))) {
                    SpawnErrorMessage("Failed to read legacy KGT core ImageHeader from file");
                    std::cerr << "Failed to read legacy KGT core ImageHeader from file" << std::endl;
                    return false;
                }
                int32_t iWidth = tempImgHdr.iWidth;
                //break;
                int32_t iSize = tempImgHdr.iHeight * iWidth;
                bool flag = tempImgHdr.iFlags & 1;
                if (flag) {
                    iSize += PRIV_PAL_OFFSET;
                    //std::cout << "Image idx: " << i << " has private palette" << std::endl;
                }
                if (tempImgHdr.iSize) {
                    iSize = tempImgHdr.iSize;
                }
                if (iSize) {
                    //read in image data as bytes
                    uint8_t byte{};
                    imageData.reserve(iSize);
                    //imageData.resize(iSize);
                    for (int j = 0; j < iSize; j++) {
                        if (!pFile.read(reinterpret_cast<char*>(&byte), sizeof(uint8_t))) {
                            SpawnErrorMessage("Failed to read legacy KGT core ImageHeader data from file");
                            std::cerr << "Failed to read legacy KGT core ImageHeader data from file" << std::endl;
                            return false;
                        }
                        imageData.emplace_back(byte);
                        //imageData[j] = byte;
                        byte = 0;
                    }
                    /*return false;*/
                }
                //tempImgHdr.pAlloc_or_Offset = 0;
                //pCore.image_headers[i] = tempImgHdr;
                Turbo::Runtime::ImageHeader t;
                t.imgData = imageData;
                t.iFlags = tempImgHdr.iFlags;
                t.iHeight = tempImgHdr.iHeight;
                t.iWidth = tempImgHdr.iWidth;
                t.legacySourceSize = tempImgHdr.iSize;
                pCore.image_headers.emplace_back(t);
            }
            return true;
        }
        static bool LoadSkillHeadersFromFile(Turbo::Runtime::Core& pCore, std::ifstream& pFile, const uint32_t& iCount) {
            pCore.skill_headers.resize(iCount);
            // Read skillheaders from file
            for (int i = 0; i < iCount; i++) {
                char _name[32]{};
                uint16_t _startidx{0};
                constexpr uint8_t _pad = 1;
                int32_t _flags{0};
                if (!pFile.read(_name, sizeof(_name))) {
                    SpawnErrorMessage("Failed to read legacy KGT core SkillHeader name from file");
                    std::cerr << "Failed to read legacy KGT core SkillHeader name from file" << std::endl;
                    return false;
                }
                pCore.skill_headers[i].name.resize(strlen(_name));
                pCore.skill_headers[i].name = _name;
                if (!pFile.read(reinterpret_cast<char*>(&_startidx),sizeof(uint16_t))) {
                    SpawnErrorMessage("Failed to read legacy KGT core SkillHeader startidx from file");
                    std::cerr << "Failed to read legacy KGT core SkillHeader startidx from file" << std::endl;
                    return false;
                }
                pCore.skill_headers[i].startIdx = _startidx;
                if(!pFile.seekg(_pad, std::ios::cur)) {
                    SpawnErrorMessage("Failed to seek past padding byte(s)");
                    std::cerr << "Error seeking past padding byte(s)" << std::endl;
                    return false;
                } //skip padding
                if (!pFile.read(reinterpret_cast<char*>(&_flags),sizeof(uint32_t))) {
                    SpawnErrorMessage("Failed to read legacy KGT core SkillHeader flags from file");
                    std::cerr << "Failed to read legacy KGT core SkillHeader flags from file" << std::endl;
                    return false;
                }
                pCore.skill_headers[i].flags = _flags;
            }
            //pCore.skill_headers = arrSkillHeaders;
            pCore.actionsCount = iCount;
            return true;
        }
        static bool LoadSkillStepsFromFile(Turbo::Runtime::Core& pCore, std::ifstream& pFile, const uint32_t& iCount) {
            pCore.skill_steps.resize(iCount);
            Turbo::Battle::ScriptStep::type type{Turbo::Battle::ScriptStep::type::EMPTY};
            uint16_t param1{0};
            uint16_t param2{0};
            uint8_t param3{0};
            uint8_t param4{0};
            constexpr uint8_t pad = 9;
            for (int i = 0; i < iCount; ++i) {
                if (!pFile.read(reinterpret_cast<char*>(&type),sizeof(type))) {
                    SpawnErrorMessage("Failed to read legacy KGT core Skill Step type from file");
                    std::cerr << "Failed to read legacy KGT core Skill Step type from file" << std::endl;
                    return false;
                }
                if (!pFile.read(reinterpret_cast<char *>(&param1),sizeof(param1))) {
                    SpawnErrorMessage("Failed to read legacy KGT core Skill Step param1 from file");
                    std::cerr << "Failed to read legacy KGT core Skill Step p1 from file" << std::endl;
                    return false;
                }
                if (!pFile.read(reinterpret_cast<char *>(&param2),sizeof(param2))) {
                    SpawnErrorMessage("Failed to read legacy KGT core Skill Step param2 from file");
                    std::cerr << "Failed to read legacy KGT core Skill Step p2 from file" << std::endl;
                    return false;
                }
                if (!pFile.read(reinterpret_cast<char *>(&param3),sizeof(param3))) {
                    SpawnErrorMessage("Failed to read legacy KGT core Skill Step param3 from file");
                    std::cerr << "Failed to read legacy KGT core Skill Step p3 from file" << std::endl;
                    return false;
                }
                if (!pFile.read(reinterpret_cast<char *>(&param4),sizeof(param4))) {
                    SpawnErrorMessage("Failed to read legacy KGT core Skill Step param4 from file");
                    std::cerr << "Failed to read legacy KGT core Skill Step p4 from file" << std::endl;
                    return false;
                }
                // 9 "padding" bytes, what they contain seems to depend on skill step type...may be unnecessary entirely.
                if(!pFile.seekg(pad, std::ios::cur)) {
                    SpawnErrorMessage("Failed to seek past padding byte(s)");
                    std::cerr << "Error seeking past padding byte(s)" << std::endl;
                    return false;
                }
                /*for (int j = 0; j < pad; ++j) {
                    if (!pFile.read(reinterpret_cast<char *>(&pCore.skill_steps[i].stepPadding[j]),sizeof(pCore.skill_steps[i].stepPadding[j]))) {
                        std::cerr << "Failed to read legacy KGT core Skill Step pad from file" << std::endl;
                        return false;
                    }
                }*/
                pCore.skill_steps[i].skill_type = type;
                pCore.skill_steps[i].param1 = param1;
                pCore.skill_steps[i].param2 = param2;
                pCore.skill_steps[i].param3 = param3;
                pCore.skill_steps[i].param4 = param4;
            }
            return true;
        }
        static bool LoadLegacySoundDataFromFile(Turbo::Runtime::Core& pCore, std::ifstream& pFile) {
            constexpr uint32_t maxSounds = 256;
            constexpr uint8_t pad = 1;
            constexpr uint8_t legacySize = 42;
            int32_t soundCount = 0;
            if (!pFile.read(reinterpret_cast<char *>(&soundCount), sizeof(soundCount))) {
                SpawnErrorMessage("Failed to read legacy sound count from file");
                return false;
            }
            if (soundCount < 0 || soundCount > maxSounds) {
                SpawnErrorMessage("Invalid legacy sound count");
                return false;
            }
            pCore.soundCount = soundCount;
            pCore.sounds.reserve(pCore.soundCount);
            pCore.sounds.resize(pCore.soundCount);
            for (int i = 0; i < pCore.soundCount; i++) {
                Legacy::FileRecord::kgtSound ls;
                Turbo::Runtime::Sound s;
                if (!pFile.read(reinterpret_cast<char *>(&ls), sizeof(ls))) {
                    SpawnErrorMessage("Failed to read raw legacy sound struct from file");
                    return false;
                }
                uint32_t size = ls.iSize;
                if (size) {
                    s.Alloc.reserve(size);
                    s.Alloc.resize(size);
                    if (!pFile.read(reinterpret_cast<char *>(s.Alloc.data()), size)) {
                        SpawnErrorMessage("Failed to read raw legacy sound data from file");
                        return false;
                    }
                    for (int j = 0; j < 32; j++) {
                        s.name[j] = ls.szName[j];
                    }
                    s.soundSize = size;
                    s.flags = static_cast<Turbo::Runtime::Sound::Flags>(ls.cFlags);
                    switch (s.flags & Turbo::Runtime::Sound::Flags::TEST) {
                        case Turbo::Runtime::Sound::Flags::WAV:
                            // Create wavObj from Alloc data, store in s
                            //TODO : Implement audio data parsing code
                            break;
                        default:
                            //break;
                            SpawnErrorMessage("Unsupported legacy sound format");
                            return false;
                    }
                }
                pCore.sounds[i] = s;
            }
            return true;
        }
        static bool LoadLegacyStageFile(Runtime::StageBank &_stages, const uint32_t& arr_idx, const std::string& filename) {
            const uint32_t sigSize = 16;
            std::ifstream file;
            Turbo::Runtime::Stage temp;
            if (!LoadLegacyDataFile(file,filename)) {
                file.close();
                return false;
            }
            std::array<char, sigSize> sig{}; //temporary buffer needed for cSignature parsing.
            if(!file.read(&sig[0],sigSize)) {
                std::cerr << "Failed to read from file: " << filename << std::endl;
                file.close();
                return false;
            }
            if (strlen(sig.data()) == 0) {
                std::cerr << "Invalid signature" << std::endl;
                file.close();
                return false;
            }
            temp._core.signature.resize(strlen(sig.data()));
            temp._core.signature = sig.data();
            if (!LoadLegacyKGTCore(temp._core,file)) {
                const std::string errMsg = "Failed to load KGT Core Info for " + filename + "\n";
                SpawnErrorMessage(errMsg.c_str());
                std::cerr << "Load Failure: KGT Core Info for " << filename << std::endl;
                file.close();
                return false;
            }
            if (!file.read(reinterpret_cast<char*>(&temp.bgmIDX), sizeof(temp.bgmIDX))) {
                const std::string errMsg = "Failed to load BGM Index for " + filename + "\n";
                SpawnErrorMessage(errMsg.c_str());
                std::cerr << "Load Failure: BGM Index for " << filename << std::endl;
                file.close();
                return false;
            }
            file.close();
            temp._core.isLoaded = true;
            _stages[arr_idx] = temp;
            return true;
        }
        static bool LoadLegacyDemoFile(Runtime::DemoBank &_demos, const uint32_t& arr_idx, const std::string& filename) {
            const uint16_t sigSize = 16;
            std::ifstream file;
            Legacy::Runtime::kgt_demo_file lTemp;
            Turbo::Runtime::Demo temp;
            if (!LoadLegacyDataFile(file, filename)) {
                file.close();
                return false;
            }
            std::array<char, sigSize> sig{}; //temporary buffer needed for cSignature parsing.
            if(!file.read(&sig[0],sigSize)) {
                std::cerr << "Failed to read from file: " << filename << std::endl;
                file.close();
                return false;
            }
            if (strlen(sig.data()) == 0) {
                std::cerr << "Invalid signature" << std::endl;
                file.close();
                return false;
            }
            temp._core.signature.resize(strlen(sig.data()));
            temp._core.signature = sig.data();
            if (!LoadLegacyKGTCore(temp._core,file)) {
                file.close();
                return false;
            }
            if (!file.read(reinterpret_cast<char*>(&lTemp.cBgmSelection),0x409)) {
                file.close();
                return false;
            }
            temp.bgmIDX = lTemp.wBgmSelection;
            temp.iTime = lTemp.iTime;
            file.close();
            temp._core.isLoaded = true;
            _demos[arr_idx] = temp;
            return true;
        }
        static bool LoadLegacySystemData(const std::string& filename, Turbo::Runtime::System& _system) {
            const uint16_t sigSize = 16;
            const uint32_t DATA_CHUNK = 66108; //0x1023c
            std::ifstream file;
            Legacy::Runtime::kgtSystem lTemp;
            Turbo::Runtime::System temp;
            if (!LoadLegacyDataFile(file, filename)) {
                file.close();
                return false;
            }
            std::array<char, sigSize> sig{}; //temporary buffer needed for cSignature parsing.
            if(!file.read(&sig[0],sigSize)) {
                std::cerr << "Failed to read from file: " << filename << std::endl;
                file.close();
                return false;
            }
            if (strlen(sig.data()) == 0) {
                std::cerr << "Invalid signature" << std::endl;
                file.close();
                return false;
            }
            temp._core.signature.resize(strlen(sig.data()));
            temp._core.signature = sig.data();
            if (!LoadLegacyKGTCore(temp._core,file)) {
                file.close();
                return false;
            }

            // Read in legacy data into lTemp in one massive chunk since it's always the same
            // It's a buffer overflow, but it's how the old engine did it
            if (!file.read(reinterpret_cast<char*>(&lTemp.szCharacterNames),DATA_CHUNK)) {
                file.close();
                return false;
            }

            //TODO Copy needed data from old to new struct -- lots of manual labor....
            for (const auto& _name : lTemp.szCharacterNames) {
                if (strcmp(_name, "") == 0 ) {
                    break;
                }
                temp.CharacterNames.emplace_back(_name);
            }
            temp.CharacterNames.shrink_to_fit();

            for (const auto& _name : lTemp.szStageNames) {
                if (strcmp(_name, "") == 0 ) {
                    break;
                }
                temp.StageNames.emplace_back(_name);
            }
            temp.StageNames.shrink_to_fit();

            for (const auto& _name : lTemp.szDemoNames) {
                if (strcmp(_name, "") == 0 ) {
                    break;
                }
                temp.DemoNames.emplace_back(_name);
            }
            temp.DemoNames.shrink_to_fit();

            for (const auto& _name : lTemp.szCommonImageNames) {
                if (strcmp(_name, "") == 0 ) {
                    break;
                }
                temp.CommonImageNames.emplace_back(_name);
            }
            temp.CommonImageNames.shrink_to_fit();

            for (int i = 0; i < temp.CharacterNames.size(); i++) {
                auto _flag = lTemp.cCharacterModeFlags[i];
                temp.charModeFlags.emplace_back(static_cast<Turbo::Runtime::System::charModeFlag>(_flag));
            }
            temp.charModeFlags.shrink_to_fit();

            //Hit Junctions
            for (const auto& _junction : lTemp.kgtHitJunctions) {
                Turbo::FileRecord::SystemHitJunction j{};

                for (int i = 0; i < 30; i++) {
                    j.name[i] = _junction.szName[i];
                }
                j.doingFlag = static_cast<Turbo::FileRecord::SystemHitJunction::Flags>(_junction.cDoing);
                temp.HitJunctions.emplace_back(j);
            }

            // Script Indices and Fields
            {
                // Stiff Time Values
                temp.cStiffTimeHit = lTemp.cStiffTimeHit;
                temp.cStiffTimeGuard = lTemp.cStiffTimeGuard;
                temp.cStiffTimeOffset = lTemp.cStiffTimeOffset;

                //Indices and bitmask
                temp.cTitleDemoIdx = static_cast<uint8_t>(lTemp.cTitleDemoIdx);
                temp.cStoryModeDemoIdx = static_cast<uint8_t>(lTemp.cStoryModeDemoIdx);
                temp.cVsSingleDemoIdx = static_cast<uint8_t>(lTemp.cVsSingleDemoIdx);
                temp.cVsTeamDemoIdx = static_cast<uint8_t>(lTemp.cVsTeamDemoIdx);
                temp.cGameOverDemoIdx = static_cast<uint8_t>(lTemp.cGameOverDemoIdx);
                temp.cOpeningDemoIdx = static_cast<uint8_t>(lTemp.cOpeningDemoIdx);
                temp.system_bitmask = static_cast<Turbo::Runtime::System::SystemBitmask>(lTemp.cSystemBitmask);

                //Skill Indices
                temp.shSkillIdxNone = lTemp.shSkillIdxNone;
                temp.shSkillIdxHitLetterHit = lTemp.shSkillIdxHitLetterHit;
                temp.shSkillIdxHitNumber0 = lTemp.shSkillIdxHitNumber0;
                temp.shSkillIdxHitNumber1 = lTemp.shSkillIdxHitNumber1;
                temp.shSkillIdxHitNumber2 = lTemp.shSkillIdxHitNumber2;
                temp.shSkillIdxHitNumber3 = lTemp.shSkillIdxHitNumber3;
                temp.shSkillIdxHitNumber4 = lTemp.shSkillIdxHitNumber4;
                temp.shSkillIdxHitNumber5 = lTemp.shSkillIdxHitNumber5;
                temp.shSkillIdxHitNumber6 = lTemp.shSkillIdxHitNumber6;
                temp.shSkillIdxHitNumber7 = lTemp.shSkillIdxHitNumber7;
                temp.shSkillIdxHitNumber8 = lTemp.shSkillIdxHitNumber8;
                temp.shSkillIdxHitNumber9 = lTemp.shSkillIdxHitNumber9;
                temp.shSkillIdxOffsetHitMark = lTemp.shSkillIdxOffsetHitMark;
                temp.shSkillIdxRoundAniStartTime = lTemp.shSkillIdxRoundAniStartTime;
                temp.shSkillIdxRoundAniEndTime = lTemp.shSkillIdxRoundAniEndTime;
                temp.shSkillIdxRound1 = lTemp.shSkillIdxRound1;
                temp.shSkillIdxRound2 = lTemp.shSkillIdxRound2;
                temp.shSkillIdxRound3 = lTemp.shSkillIdxRound3;
                temp.shSkillIdxRound4 = lTemp.shSkillIdxRound4;
                temp.shSkillIdxRound5 = lTemp.shSkillIdxRound5;
                temp.shSkillIdxRound6 = lTemp.shSkillIdxRound6;
                temp.shSkillIdxRound7 = lTemp.shSkillIdxRound7;
                temp.shSkillIdxRound8 = lTemp.shSkillIdxRound8;
                temp.shSkillIdxRound9 = lTemp.shSkillIdxRound9;
                temp.shSkillIdxRoundFinal = lTemp.shSkillIdxRoundFinal;
                temp.shSkillIdxSpirits = lTemp.shSkillIdxSpirits;
                temp.shSkillIdxKO = lTemp.shSkillIdxKO;
                temp.shSkillIdxPerfect = lTemp.shSkillIdxPerfect;
                temp.shSkillIdxYouWin = lTemp.shSkillIdxYouWin;
                temp.shSkillIdxYouLose = lTemp.shSkillIdxYouLose;
                temp.shSkillIdx1pWins = lTemp.shSkillIdx1pWins;
                temp.shSkillIdx2pWins = lTemp.shSkillIdx2pWins;
                temp.shSkillIdxDraw = lTemp.shSkillIdxDraw;
                temp.shSkillIdxDoubleKO = lTemp.shSkillIdxDoubleKO;
                temp.shSkillIdxUnlimitedSign = lTemp.shSkillIdxUnlimitedSign;
                temp.shSkillIdxTimeNumber0 = lTemp.shSkillIdxTimeNumber0;
                temp.shSkillIdxTimeNumber1 = lTemp.shSkillIdxTimeNumber1;
                temp.shSkillIdxTimeNumber2 = lTemp.shSkillIdxTimeNumber2;
                temp.shSkillIdxTimeNumber3 = lTemp.shSkillIdxTimeNumber3;
                temp.shSkillIdxTimeNumber4 = lTemp.shSkillIdxTimeNumber4;
                temp.shSkillIdxTimeNumber5 = lTemp.shSkillIdxTimeNumber5;
                temp.shSkillIdxTimeNumber6 = lTemp.shSkillIdxTimeNumber6;
                temp.shSkillIdxTimeNumber7 = lTemp.shSkillIdxTimeNumber7;
                temp.shSkillIdxTimeNumber8 = lTemp.shSkillIdxTimeNumber8;
                temp.shSkillIdxTimeNumber9 = lTemp.shSkillIdxTimeNumber9;
                temp.shSkillIdxSpecialStockNumber0 = lTemp.shSkillIdxSpecialStockNumber0;
                temp.shSkillIdxSpecialStockNumber1 = lTemp.shSkillIdxSpecialStockNumber1;
                temp.shSkillIdxSpecialStockNumber2 = lTemp.shSkillIdxSpecialStockNumber2;
                temp.shSkillIdxSpecialStockNumber3 = lTemp.shSkillIdxSpecialStockNumber3;
                temp.shSkillIdxSpecialStockNumber4 = lTemp.shSkillIdxSpecialStockNumber4;
                temp.shSkillIdxSpecialStockNumber5 = lTemp.shSkillIdxSpecialStockNumber5;
                temp.shSkillIdxSpecialStockNumber6 = lTemp.shSkillIdxSpecialStockNumber6;
                temp.shSkillIdxSpecialStockNumber7 = lTemp.shSkillIdxSpecialStockNumber7;
                temp.shSkillIdxSpecialStockNumber8 = lTemp.shSkillIdxSpecialStockNumber8;
                temp.shSkillIdxSpecialStockNumber9 = lTemp.shSkillIdxSpecialStockNumber9;
                temp.shSkillIdxVictoryMarkOn = lTemp.shSkillIdxVictoryMarkOn;
                temp.shSkillIdxVictoryMarkOff = lTemp.shSkillIdxVictoryMarkOff;
                temp.shSkillIdxStageLayout1 = lTemp.shSkillIdxStageLayout1;
                temp.shSkillIdxStageLayout2 = lTemp.shSkillIdxStageLayout2;
                temp.shSkillIdxStageLayout3 = lTemp.shSkillIdxStageLayout3;
                temp.shSkillIdxStageLayout4 = lTemp.shSkillIdxStageLayout4;
                temp.shSkillIdxStageLayout5 = lTemp.shSkillIdxStageLayout5;
                temp.shSkillIdxStageLayout6 = lTemp.shSkillIdxStageLayout6;
                temp.shSkillIdxStageLayout7 = lTemp.shSkillIdxStageLayout7;
                temp.shSkillIdxStageLayout8 = lTemp.shSkillIdxStageLayout8;
                temp.shSkillIdxStageLayout9 = lTemp.shSkillIdxStageLayout9;
                temp.shSkillIdxStageLayout10 = lTemp.shSkillIdxStageLayout10;
                temp.shSkillIdx1pLifeGauge = lTemp.shSkillIdx1pLifeGauge;
                temp.shSkillIdx2pLifeGauge = lTemp.shSkillIdx2pLifeGauge;
                temp.shSkillIdx1pSpecialGauge = lTemp.shSkillIdx1pSpecialGauge;
                temp.shSkillIdx2pSpecialGauge = lTemp.shSkillIdx2pSpecialGauge;
                temp.shSkillIdxPositionTimer = lTemp.shSkillIdxPositionTimer;
                temp.shSkillIdxPos1pFace = lTemp.shSkillIdxPos1pFace;
                temp.shSkillIdxPos2pFace = lTemp.shSkillIdxPos2pFace;
                temp.shSkillIdxPosSpecialStock1p = lTemp.shSkillIdxPosSpecialStock1p;
                temp.shSkillIdxPosSpecialStock2p = lTemp.shSkillIdxPosSpecialStock2p;
                temp.shSkillIdxPosVictoryMark1p = lTemp.shSkillIdxPosVictoryMark1p;
                temp.shSkillIdxPosVictoryMark2p = lTemp.shSkillIdxPosVictoryMark2p;
                temp.shSkillIdxTitleCursor = lTemp.shSkillIdxTitleCursor;
                temp.shSkillIdxPositionForStoryMode = lTemp.shSkillIdxPositionForStoryMode;
                temp.shSkillIdxPositionForVsMode = lTemp.shSkillIdxPositionForVsMode;
                temp.shSkillIdxContinueCursor = lTemp.shSkillIdxContinueCursor;
                temp.shSkillIdxPositionCursorItDoes = lTemp.shSkillIdxPositionCursorItDoes;
                temp.shSkillIdxPositionCursorItDoesNot = lTemp.shSkillIdxPositionCursorItDoesNot;
                temp.shSkillIdx1pVsScreenCursor = lTemp.shSkillIdx1pVsScreenCursor;
                temp.shSkillIdx2pVsScreenCursor = lTemp.shSkillIdx2pVsScreenCursor;
                temp.shSkillIdx1pVsCursorAfterInput = lTemp.shSkillIdx1pVsCursorAfterInput;
                temp.shSkillIdx2pVsCursorAfterInput = lTemp.shSkillIdx2pVsCursorAfterInput;
                temp.shSkillIdxPosCursorForTeamBattle = lTemp.shSkillIdxPosCursorForTeamBattle;
                temp.shSkillIdxPause = lTemp.shSkillIdxPause;
                temp.shSkillIdxSpare6 = lTemp.shSkillIdxSpare6;
                temp.shSkillIdxSpare7 = lTemp.shSkillIdxSpare7;
                temp.shSkillIdxSpare8 = lTemp.shSkillIdxSpare8;
                temp.shSkillIdxSpare9 = lTemp.shSkillIdxSpare9;
                temp.shSkillIdxSpare10 = lTemp.shSkillIdxSpare10;
                temp.shSkillIdxSpare11 = lTemp.shSkillIdxSpare11;
                temp.shSkillIdxSpare12 = lTemp.shSkillIdxSpare12;
                temp.shSkillIdxSpare13 = lTemp.shSkillIdxSpare13;
                temp.shSkillIdxSpare14 = lTemp.shSkillIdxSpare14;
                temp.shSkillIdxSpare15 = lTemp.shSkillIdxSpare15;
                temp.shSkillIdxSpare16 = lTemp.shSkillIdxSpare16;
                temp.shSkillIdxSpare17 = lTemp.shSkillIdxSpare17;
                temp.shSkillIdxSpare18 = lTemp.shSkillIdxSpare18;
                temp.shSkillIdxSpare19 = lTemp.shSkillIdxSpare19;
                temp.CharSelStartX = lTemp.shCharacterSelectStartX;
                temp.CharSelStartY = lTemp.shCharacterSelectStartY;
                temp.shDistanceBetweenCharactersX = lTemp.shDistanceBetweenCharactersX;
                temp.shDistanceBetweenCharactersY = lTemp.shDistanceBetweenCharactersY;
                temp.shColumnsInSelectScreen = lTemp.shColumnsInSelectScreen;
                temp.shRowsInSelectScreen = lTemp.shRowsInSelectScreen;
                temp.shPlayerOneCursorX = lTemp.shPlayerOneCursorX;
                temp.shPlayerOneCursorY = lTemp.shPlayerOneCursorY;
                temp.shPlayerOneSelectionWidth = lTemp.shPlayerOneSelectionWidth;
                temp.shPlayerOneSelectionHeight = lTemp.shPlayerOneSelectionHeight;
                temp.shPlayerTwoCursorX = lTemp.shPlayerTwoCursorX;
                temp.shPlayerTwoCursorY = lTemp.shPlayerTwoCursorY;
                temp.shPlayerTwoSelectionWidth = lTemp.shPlayerTwoSelectionWidth;
                temp.shPlayerTwoSelectionHeight = lTemp.shPlayerTwoSelectionHeight;
            }


            file.close();
            temp._core.isLoaded = true;
            _system = temp;
            return true;
        }
        //Helper methods
        static void SpawnErrorMessage(const char* message) {
                if (message == nullptr || message[0] == '\0')
                    return;
                SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Load Error", message, nullptr);
        }
        static bool LoadLegacyDataFile(std::ifstream& _file,const std::string& filename) {
            std::ifstream file(filename, std::ios::binary);
            if (!file.is_open()) {
                std::cerr << "Failed to open file: " << filename << std::endl;
                return false;
            }
            file.seekg(0, std::ios::beg);
            _file = std::move(file);
            return true;
        }

        //Constructors and whatnot
        FileLoader()=default;
        ~FileLoader(){Cleanup();}

    };
} // FM2DT

#endif //INC_2DFM2ND_TURBO_FILELOADER_HPP
