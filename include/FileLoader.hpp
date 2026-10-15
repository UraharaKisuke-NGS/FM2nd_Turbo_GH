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
namespace FM2DT {
    class FileLoader {
        // Loads game files. Make sure to convert all Legacy files to new format.
    private:
        Legacy::Runtime::kgtSystem legacySystem;
        std::vector<Legacy::Runtime::kgt_character_struct> legacyCharacters;
        std::vector<Legacy::Runtime::kgt_stage> legacyStages;
        std::vector<Legacy::Runtime::kgt_demo_file> legacyDemos;
        bool Cleanup(){return false;}
    public:
        // Load legacy KGT file using LegacyTypes
        //bool LoadLegacyKGT(const std::string& filename) {return false;}
        static bool LoadLegacyPlayerFile(uint32_t arr_idx, const std::string& filename) {
            // Load a character file into the provided index in legacyCharacters.
            const int32_t sigSize = 16;
            Turbo::Runtime::Character temp;
            std::ifstream file(filename, std::ios::binary);
            if (!file.is_open()) {
                std::cerr << "Failed to open file: " << filename << std::endl;
                return false;
            }
            file.seekg(0, std::ios::beg);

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
                std::cerr << "Load Failure: KGT Core Info for " << filename << std::endl;
                file.close();
                return false;
            }
            file.close();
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
                std::cerr << "Failed to read legacy KGT core name from file" << std::endl;
                return false;
            }
            if (strlen(name.data()) == 0) {
                std::cerr << "Invalid legacy KGT core name" << std::endl;
                return false;
            }
            pCore.name.resize(strlen(name.data()));
            pCore.name = name.data();
            if (!pFile.read(reinterpret_cast<char*>(&itemCount),sizeof(int32_t))) {
                std::cerr << "Failed to read legacy KGT core SkillHeader count from file" << std::endl;
                return false;
            }

            iCountMax = 1024;
            if (itemCount < iCountMin || itemCount > iCountMax) {
                std::cerr << "Invalid legacy KGT core SkillHeader count" << std::endl;
                return false;
            }

            if (!LoadSkillHeadersFromFile(pCore, pFile, itemCount)) {
                std::cerr << "Failed to load legacy KGT core SkillHeaders from file" << std::endl;
                return false;
            }

            iCountMax = 0x10000;
            if (!pFile.read(reinterpret_cast<char*>(&itemCount),sizeof(int32_t))) {
                std::cerr << "Failed to read legacy KGT core Skill Step count from file" << std::endl;
                return false;
            }
            if (itemCount > iCountMax || itemCount < iCountMin) {
                std::cerr << "Invalid legacy KGT core Skill Step count" << std::endl;
                return false;
            }
            // Load skill steps from file
            if (!LoadSkillStepsFromFile(pCore, pFile, itemCount)) {
                std::cerr << "Failed to read legacy KGT core Skill Steps from file" << std::endl;
                return false;
            }

            //TODO Resume Work Here Tomorrow : Legacy code -> main.c line 295
            // Image data & Headers
            iCountMax = 0x2000;

            return true;
        }
        static bool LoadSkillHeadersFromFile(Turbo::Runtime::Core& pCore, std::ifstream& pFile, const uint32_t& iCount) {
            pCore.skill_headers.resize(iCount);
            // Read skillheaders from file
            for (int i = 0; i < iCount; i++) {
                char _name[32]{};
                uint16_t _startidx{0};
                uint8_t _pad;
                int32_t _flags{0};
                if (!pFile.read(_name, sizeof(_name))) {
                    std::cerr << "Failed to read legacy KGT core SkillHeader name from file" << std::endl;
                    return false;
                }
                pCore.skill_headers[i].name.resize(strlen(_name));
                pCore.skill_headers[i].name = _name;
                if (!pFile.read(reinterpret_cast<char*>(&_startidx),sizeof(uint16_t))) {
                    std::cerr << "Failed to read legacy KGT core SkillHeader startidx from file" << std::endl;
                    return false;
                }
                pCore.skill_headers[i].startIdx = _startidx;
                if (!pFile.read(reinterpret_cast<char*>(&_pad),sizeof(uint8_t))) {
                    std::cerr << "Failed to read legacy KGT core SkillHeader pad from file" << std::endl;
                    return false;
                }
                pCore.skill_headers[i].pad = _pad;
                if (!pFile.read(reinterpret_cast<char*>(&_flags),sizeof(uint32_t))) {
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
            Turbo::SkillType type{Turbo::SkillType::EMPTY};
            uint16_t p1{0};
            uint16_t p2{0};
            uint8_t p3{0};
            uint8_t p4{0};
            for (int i = 0; i < iCount; ++i) {
                if (!pFile.read(reinterpret_cast<char*>(&type),sizeof(type))) {
                    std::cerr << "Failed to read legacy KGT core Skill Step type from file" << std::endl;
                    return false;
                }
                if (!pFile.read(reinterpret_cast<char *>(&p1),sizeof(p1))) {
                    std::cerr << "Failed to read legacy KGT core Skill Step p1 from file" << std::endl;
                    return false;
                }
                if (!pFile.read(reinterpret_cast<char *>(&p2),sizeof(p2))) {
                    std::cerr << "Failed to read legacy KGT core Skill Step p2 from file" << std::endl;
                    return false;
                }
                if (!pFile.read(reinterpret_cast<char *>(&p3),sizeof(p3))) {
                    std::cerr << "Failed to read legacy KGT core Skill Step p3 from file" << std::endl;
                    return false;
                }
                if (!pFile.read(reinterpret_cast<char *>(&p4),sizeof(p4))) {
                    std::cerr << "Failed to read legacy KGT core Skill Step p4 from file" << std::endl;
                    return false;
                }
                for (int j = 0; j < 9; ++j) {
                    if (!pFile.read(reinterpret_cast<char *>(&pCore.skill_steps[i].stepPadding[j]),sizeof(pCore.skill_steps[i].stepPadding[j]))) {
                        std::cerr << "Failed to read legacy KGT core Skill Step pad from file" << std::endl;
                        return false;
                    }
                }
                pCore.skill_steps[i].skill_type = type;
                pCore.skill_steps[i].param1 = p1;
                pCore.skill_steps[i].param2 = p2;
                pCore.skill_steps[i].param3 = p3;
                pCore.skill_steps[i].param4 = p4;
            }
            return true;
        }
        bool LoadLegacyStageFile(void* tempParamReplaceMe){return false;}
        bool LoadLegacyDemoFile(void* tempParamReplaceMe){return false;}
        void Convert_L_KGT(const std::string& filename){return;} // Convert legacy KGT file to new format
        void Convert_L_Player(void* tempParamReplaceMe){return;}
        void Convert_L_Stage(void* tempParamReplaceMe){return;}
        void Convert_L_Demo(void* tempParamReplaceMe){return;}
        FileLoader()=default;
        ~FileLoader(){Cleanup();}
    };
} // FM2DT

#endif //INC_2DFM2ND_TURBO_FILELOADER_HPP
