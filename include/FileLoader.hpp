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
            int32_t iCount=0;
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
            //TODO : FINISH THIS FUNCTION BEFORE PROCEEDING. Data mismatch -- skip padding, read in pallettes, sounds, etc.
            if (!LoadLegacyKGTCore(temp._core,file)) {
                std::cerr << "Load Failure: KGT Core Info for " << filename << std::endl;
                file.close();
                return false;
            }
            //Read in character commands
            /*if (!LoadCharacterCommands(file,temp)) {
                std::cerr << "Load Failure: Character Commands for " << filename << std::endl;
                file.close();
                return false;
            }*/
            file.close();
            return true;
        }
        static bool LoadCharacterCommands(std::ifstream& file, Turbo::Runtime::Character& _character) {
            const int32_t nameSize = 30;
            const int32_t numCommands = 10;
            int32_t iCount = 0;
            if (!file.read(reinterpret_cast<char*>(&iCount),4)) {
                std::cerr << "Failed to read Character Command Count from File" << std::endl;
                return false;
            }
            if (iCount < 0) {
                std::cerr << "Failed to read Character Command Count from File" << std::endl;
                return false;
            }
            for (int32_t i = 0; i < iCount; i++) {
                //Load in character commands, skip padding bytes as necessary
                // Name
                char name[nameSize];
                if (!file.read(name,nameSize)) {
                    std::cerr << "Failed to read Character Command Name from File" << std::endl;
                    return false;
                }
                //skip 2 bytes
                if (!file.seekg(2,std::ios::cur)) {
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
                    std::cerr << "Failed to read Character Command Air Command Set from File" << std::endl;
                    return false;
                }
                //Stand Near Command Set (uint16_t)
                uint16_t standNearCommandSet;
                if (!file.read(reinterpret_cast<char*>(&standNearCommandSet),sizeof(uint16_t))) {
                    std::cerr << "Failed to read Character Command Stand Near Command Set from File" << std::endl;
                    return false;
                }
                //Stand Far Command Set (uint16_t)
                uint16_t standFarCommandSet;
                if (!file.read(reinterpret_cast<char*>(&standFarCommandSet),sizeof(uint16_t))) {
                    std::cerr << "Failed to read Character Command Stand Far Command Set from File" << std::endl;
                    return false;
                }
                //Crouched Command Set (uint16_t)
                uint16_t crouchedCommandSet;
                if (!file.read(reinterpret_cast<char*>(&crouchedCommandSet),sizeof(uint16_t))) {
                    std::cerr << "Failed to read Character Command Crouched Command Set from File" << std::endl;
                    return false;
                }
                //Command Inputs (uint16_t [10])
                uint16_t commandInputs[numCommands];
                if (!file.read(reinterpret_cast<char*>(commandInputs),sizeof(uint16_t) * numCommands)) {
                    std::cerr << "Failed to read Character Command Inputs from File" << std::endl;
                    return false;
                }
                //Input Timings (uint16_t [10])
                uint16_t inputTimings[numCommands];
                if (!file.read(reinterpret_cast<char*>(inputTimings),sizeof(uint16_t) * numCommands)) {
                    std::cerr << "Failed to read Character Input Timings from File" << std::endl;
                    return false;
                }
                // store name in _character.characterCommands[i]._name (char[] to char[])
                // For loop is probably inefficient...fix this later.
                for (int j = 0; j < nameSize; j++) {
                    _character.characterCommands[i]._name[j] = name[j];
                }
                if (strcmp(_character.characterCommands[i]._name,name) != 0) {
                    std::cerr << "Failed to Store Command Name" << std::endl;
                    return false;
                }
            }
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
                    // Read data from file into currentLegacyPal[j]
                    //Legacy::FileRecord::kgtPallette currentLegacyPalEntry{};
                    Turbo::FileRecord::Palette currentPalEntry{};
                    // Read the 3 colors into Entry and then set the 4th byte to 1
                    // Blue
                    if (!pFile.read(reinterpret_cast<char*>(&currentPalEntry.b), sizeof(uint8_t))) {
                        std::cerr << "Error reading palette data from file." << std::endl;
                        return false;
                    }
                    // Green
                    if (!pFile.read(reinterpret_cast<char*>(&currentPalEntry.g), sizeof(uint8_t))) {
                        std::cerr << "Error reading palette data from file." << std::endl;
                        return false;
                    }
                    // Red
                    if (!pFile.read(reinterpret_cast<char*>(&currentPalEntry.r), sizeof(uint8_t))) {
                        std::cerr << "Error reading palette data from file." << std::endl;
                        return false;
                    }
                    pFile.seekg(1, std::ios::cur);
                    currentPalEntry.a = 1;
                    currentPal[j] = currentPalEntry;
                }
                pPalettes->push_back(currentPal);
            }
            // Load the end pal (64 entries)
            for (int i = 0; i < paletteSizeTAIL; i++) {
                // Read data from file into currentLegacyPal[j]
                //Legacy::FileRecord::kgtPallette currentLegacyPalEntry{};
                Turbo::FileRecord::Palette currentPalEntry{};
                // Read the 3 colors into Entry and then set the 4th byte to 1
                // Blue
                if (!pFile.read(reinterpret_cast<char*>(&currentPalEntry.b), sizeof(uint8_t))) {
                    std::cerr << "Error reading palette data from file." << std::endl;
                    return false;
                }
                // Green
                if (!pFile.read(reinterpret_cast<char*>(&currentPalEntry.g), sizeof(uint8_t))) {
                    std::cerr << "Error reading palette data from file." << std::endl;
                    return false;
                }
                // Red
                if (!pFile.read(reinterpret_cast<char*>(&currentPalEntry.r), sizeof(uint8_t))) {
                    std::cerr << "Error reading palette data from file." << std::endl;
                    return false;
                }
                pFile.seekg(1, std::ios::cur);
                currentPalEntry.a = 1;
                currentPalTAIL[i] = currentPalEntry;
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
            // Image Headers and Data
            if (!LoadImageHeadersFromFile(pCore,pFile)) {
                std::cerr << "Failed to read Image Headers from File" << std::endl;
                return false;
            }
            //Load Color Palettes (8448 bytes....) and convert because buffer overflows are bullshit.
            if (!LoadPalettes(&pCore.color_palettes,pFile)) {
                std::cerr << "Failed to read legacy KGT core Color Palettes from file" << std::endl;
                return false;
            }
            return true;
        }
        static bool LoadImageHeadersFromFile(Turbo::Runtime::Core& pCore,std::ifstream& pFile) {
            const uint32_t ICOUNT_MAX = 0x2000;
            const uint32_t PRIV_PAL_OFFSET = 0x400;
            uint32_t itemCount{0};

            if (!pFile.read(reinterpret_cast<char*>(&itemCount),4)) {
                std::cerr << "Failed to read Image Count from File" << std::endl;
                return false;
            }
            if (itemCount < 0 || itemCount > ICOUNT_MAX) {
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
            Turbo::Battle::ScriptStep::type type{Turbo::Battle::ScriptStep::type::EMPTY};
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

        FileLoader()=default;
        ~FileLoader(){Cleanup();}
    };
} // FM2DT

#endif //INC_2DFM2ND_TURBO_FILELOADER_HPP
