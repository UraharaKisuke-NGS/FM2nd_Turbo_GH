//
// Created by tarnishedcoder on 10/8/26.
//

#ifndef INC_2DFM2ND_TURBO_PROTOS_HPP
#define INC_2DFM2ND_TURBO_PROTOS_HPP
#include "../vendored/SDL/include/SDL3/SDL.h"
//#define SDL_MAIN_USE_CALLBACKS
//#include <bits/unique_lock.h>
#include <memory>
#include "../vendored/SDL/include/SDL3/SDL_main.h"

template<typename T>
void SDL_AppQuit(T* appstate, SDL_AppResult result);
template<typename T>
SDL_AppResult SDL_AppInit(T** appstate, int argc, char* argv[]);
template<typename T>
SDL_AppResult SDL_AppEvent(T* appstate, SDL_Event* event);
template<typename T>
SDL_AppResult SDL_Gpu_Draw(T* appstate);
#endif //INC_2DFM2ND_TURBO_PROTOS_HPP
