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

namespace FM2DT {
    class FileLoader {
        // Loads game files. Make sure to convert all Legacy files to new format.
    private:
        bool Cleanup(){return false;}
    public:
        // Load legacy KGT file using LegacyTypes
        bool LoadLegacyKGT(const std::string& filename) {return false;}
        bool LoadLegacyPlayerFile(void* tempParamReplaceMe){return false;}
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
