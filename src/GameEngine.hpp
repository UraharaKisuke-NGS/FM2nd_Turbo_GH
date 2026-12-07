//
// Created by tarnishedcoder on 10/8/26.
//

#ifndef INC_2DFM2ND_TURBO_GAMEENGINE_HPP
#define INC_2DFM2ND_TURBO_GAMEENGINE_HPP
#include <filesystem>
#include "loaders/FileLoader.hpp"
namespace FM2DT::Engine {
    class GameEngine {
        // The game engine. Not sure what else to say about that.
        // Composed of file loader, audio engine, renderer, draw layers, and game objects
        //KGT_FILE_LOADER -- loads data from disk, builds, and returns requested objects

        //Turbo::FileLoader loader;

        // Audio Engine
        // Renderer
        // Game Objects (Players, stages, demos, system, etc)
        /*std::vector<kgtEngineObject> GameObjects;*/
        const std::string Game_Ini_Filename = "game.ini";
        const std::string Testplay_Ini_Filename = "2D Fighter Maker 2002.ini";
        std::string game_dir{"./"};

        std::vector<Turbo::Runtime::Character> Fighters;
        std::vector<Turbo::Runtime::Stage> Stages;
        std::vector<Turbo::Runtime::Demo> Demos;
        Turbo::Runtime::System System;
        //Draw Layers

        void Cleanup() {
            // Free any allocated structures before exit
        }


    public:
        struct GameCfg {
            struct TestPlaySettings {
                bool P1_IS_CPU{false};
                bool P2_IS_CPU{false};
                bool VS_Mode{false};
                bool Exit{false};
                bool HitJudge{false};
                bool ShowInfo{false};
                bool Joystick{false};
                uint32_t StageIDX{0};
                uint32_t game_speed{10};
                uint32_t time{60};
                uint8_t numVS_Rounds_Single{3};
                uint8_t numVS_Rounds_Team{3};
            }testplay_settings{};
            std::string gameName{"Test Play"};
            uint32_t windowX{0};
            uint32_t windowY{0};
            uint32_t windowW{640};
            uint32_t windowH{480};
            uint32_t screen_mode{0};
            struct KeyboardBindings
            {
                uint8_t UP;
                uint8_t RIGHT;
                uint8_t DOWN;
                uint8_t LEFT;
                uint8_t A;
                uint8_t B;
                uint8_t C;
                uint8_t D;
                uint8_t E;
                uint8_t F;
                uint8_t PAUSE;
            };
            struct JoystickBindings {
                uint8_t A;
                uint8_t B;
                uint8_t C;
                uint8_t D;
                uint8_t E;
                uint8_t F;
                uint8_t PAUSE;
            };
            KeyboardBindings p1_keyboard_bindings={
                .UP=84,
                .RIGHT=70,
                .DOWN=66,
                .LEFT=72,
                .A=65,
                .B=83,
                .C=68,
                .D=81,
                .E=87,
                .F=69,
                .PAUSE=27
            };
            KeyboardBindings p2_keyboard_bindings={
                .UP=104,
                .RIGHT=100,
                .DOWN=98,
                .LEFT=102,
                .A=74,
                .B=75,
                .C=76,
                .D=73,
                .E=79,
                .F=80,
                .PAUSE=27
            };

            JoystickBindings p1_joystick_bindings={
                .A=0,
                .B=1,
                .C=2,
                .D=3,
                .E=4,
                .F=5,
                .PAUSE=9
            };
            JoystickBindings p2_joystick_bindings={
                .A=0,
                .B=1,
                .C=2,
                .D=3,
                .E=4,
                .F=5,
                .PAUSE=9
            };

            const KeyboardBindings default_keyboard_bindings[2]
            {
                {
                    .UP=84,
                    .RIGHT=70,
                    .DOWN=66,
                    .LEFT=72,
                    .A=65,
                    .B=83,
                    .C=68,
                    .D=81,
                    .E=87,
                    .F=69,
                    .PAUSE=27
                   },

                {
                    .UP=104,
                    .RIGHT=100,
                    .DOWN=98,
                    .LEFT=102,
                    .A=74,
                    .B=75,
                    .C=76,
                    .D=73,
                    .E=79,
                    .F=80,
                    .PAUSE=27
                  }
            };
            const JoystickBindings default_joystick_bindings[2]
            {
                {
                    .A=0,
                    .B=1,
                    .C=2,
                    .D=3,
                    .E=4,
                    .F=5,
                    .PAUSE=9
                },
                {
                    .A=0,
                    .B=1,
                    .C=2,
                    .D=3,
                    .E=4,
                    .F=5,
                    .PAUSE=9
                }
            };
        }config;
        GameEngine()=default;
        ~GameEngine()=default;
        bool Init() {
            bool result = false;
            std::filesystem::path kgtFilePath{};
            auto currentDir = std::filesystem::current_path();

            for (const auto& entry : std::filesystem::directory_iterator(currentDir)) {
                if (entry.path().extension() == ".KGT") {
                    kgtFilePath = entry.path();
                    break;
                }
            }

            // Load game.ini file or 2D Fighter Maker 2002.ini file
            //**********************
            // TODO
            //**********************

            // Load game structures into containers from disk
            result = Turbo::FileLoader::LoadLegacySystemData(kgtFilePath, this->System);
            if (result) {
                uint32_t arrIDX = 0;
                uint32_t _size = 0;
                this->Fighters.reserve(this->System.CharacterNames.size());
                this->Fighters.resize(this->System.CharacterNames.size());
                this->Stages.reserve(this->System.StageNames.size());
                this->Stages.resize(this->System.StageNames.size());
                this->Demos.reserve(this->System.DemoNames.size());
                this->Demos.resize(this->System.DemoNames.size());
                config.gameName = System._core.name;

                for (const auto& f_name : this->System.CharacterNames) {
                    //Load a fighter for each name, skip blank (empty name)
                    if (f_name.empty()) {
                        break;
                    }
                    std::string filename = f_name + ".player";
                    std::filesystem::path fighter_path;
                    if (std::filesystem::exists(filename)) {
                        fighter_path = currentDir / filename;
                    }
                    /*auto fighter_path = currentDir.string() + f_name + ".player";*/
                    result = Turbo::FileLoader::LoadLegacyPlayerFile(this->Fighters,arrIDX, fighter_path);
                    if (!result) {
                        return false;
                    }
                    arrIDX++;
                }
                arrIDX = 0;
                for (const auto& s_name : this->System.StageNames) {
                    //Load a stage for each name, skip blank (empty name)
                    if (s_name.empty()) {
                        break;
                    }
                    std::string filename = s_name + ".stage";
                    std::filesystem::path stage_path;
                    if (std::filesystem::exists(filename)) {
                        stage_path = currentDir / filename;
                    }

                    result = Turbo::FileLoader::LoadLegacyStageFile(this->Stages,arrIDX, stage_path);
                    if (!result) {
                        return false;
                    }
                    arrIDX++;
                }
                arrIDX = 0;
                for (const auto& d_name : this->System.DemoNames) {
                    //Load a demo for each name, skip blank (empty name)
                    if (d_name.empty()) {
                        break;
                    }
                    std::string filename = d_name + ".demo";
                    std::filesystem::path demo_path;
                    if (std::filesystem::exists(filename)) {
                        demo_path = currentDir / filename;
                    }

                    result = Turbo::FileLoader::LoadLegacyDemoFile(this->Demos,arrIDX, demo_path);
                    if (!result) {
                        return false;
                    }
                    arrIDX++;
                }
            }
            //result = Turbo::FileLoader::LoadLegacyPlayerFile(this->Fighters,0,"../../test_assets/Gouki.player");

            return result;
        }

        void Update() {
            // Update game objects
        }
        /*void Draw(){}*/

        void ExitGame() {
            Cleanup();
        }

        const std::string& GetGameName() {
            return this->config.gameName;
        }
    };
} // FM2DT

#endif //INC_2DFM2ND_TURBO_GAMEENGINE_HPP
