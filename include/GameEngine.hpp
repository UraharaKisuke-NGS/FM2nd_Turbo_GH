//
// Created by tarnishedcoder on 10/8/26.
//

#ifndef INC_2DFM2ND_TURBO_GAMEENGINE_HPP
#define INC_2DFM2ND_TURBO_GAMEENGINE_HPP
#include "Types.hpp"
namespace FM2DT::Engine {
    class GameEngine {
        // The game engine. Not sure what else to say about that.
        // Composed of file loader, audio engine, renderer, draw layers, and game objects

        //KGT_FILE_LOADER -- loads data from disk, builds, and returns requested objects
        // Audio Engine
        // Renderer
        // Game Objects (Players, stages, demos, system, etc)
        /*std::vector<kgtEngineObject> GameObjects;*/
        //Draw Layers

        void Cleanup() {
            // Free any allocated structures before exit
        }
    public:
        GameEngine()=default;
        ~GameEngine()=default;
        bool Init() {
            bool result = false;
            // Load game structures into containers from disk
            return result;
        }
        void Update() {
            // Update game objects
        }
        /*void Draw(){}*/

        void ExitGame() {
            Cleanup();
        }
    };
} // FM2DT

#endif //INC_2DFM2ND_TURBO_GAMEENGINE_HPP
