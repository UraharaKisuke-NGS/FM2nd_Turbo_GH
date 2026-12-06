/*
#include "include/FileLoader.hpp"
*/
#include "include/protos.hpp"
#include "include/GameEngine.hpp"

struct MyAppState {
    SDL_Window* window = nullptr;
    SDL_GPUDevice* device = nullptr;
};

static constexpr SDL_FColor clearColor = {.r = 0,.g = 0,.b = 0,.a = 1.0f};
static constexpr uint16_t WIN_WIDTH = 640;
static constexpr uint16_t WIN_HEIGHT = 480;

int main(int argc, char* argv[]) {

    //FM2DT::Turbo::FileLoader loader;
    //loader.LoadLegacySystemData("../../test_assets/Akuma_Tutorial_Basics.KGT");
    //loader.LoadLegacyPlayerFile(0,"../../test_assets/Gouki.player");
    FM2DT::Engine::GameEngine game;
    bool gameLoaded = game.Init();
    if (!gameLoaded) {
        return 0;
    }
    auto name = game.GetGameName();
    if (name.empty()) {
        return 0;
    }
    void* app_state = new(MyAppState);
    SDL_AppResult res = SDL_AppInit(&app_state,name.data());
    if ( res == SDL_APP_CONTINUE) {
        bool isRunning = true;
        SDL_Event event;

        // Main Loop -- this should be handled by the game engine object
        while (isRunning) {
            while (SDL_PollEvent(&event)) {
                if (event.type == SDL_EVENT_KEY_DOWN || event.type == SDL_EVENT_KEY_UP) {
                    //Handle input
                    SDL_Log("Key event");
                }
                if (event.type == SDL_EVENT_QUIT) {
                    res = SDL_AppEvent(app_state,&event);
                }
            }
            if (res == SDL_APP_SUCCESS || res == SDL_APP_FAILURE) {
                isRunning = false;
                SDL_Log("User Quit");
                break;
            }
            //Game Update

            //Draw Stuff
            res = SDL_Gpu_Draw(app_state);
        }
    }
    SDL_AppQuit(app_state,res);
    SDL_Quit();
    return 0;
}

// This function runs once at startup
template<typename T>
SDL_AppResult SDL_AppInit(T** appstate, const char* GameName)
{
    if (GameName == nullptr) {
        SDL_Log("GameName is null");
        return SDL_APP_FAILURE;
    }
    //SDL_Log("Init");
    MyAppState* myAppState = new MyAppState();
    *appstate = myAppState;
    myAppState->window = SDL_CreateWindow(GameName, WIN_WIDTH,WIN_HEIGHT,0);
    /*testTex = SDL_CreateGPUTexture(myAppState->device, );*/
    if (myAppState->window == nullptr) {
        SDL_Log("Couldn't create window: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    SDL_GPUShaderFormat formatFlags = SDL_GPU_SHADERFORMAT_SPIRV|SDL_GPU_SHADERFORMAT_DXIL|SDL_GPU_SHADERFORMAT_MSL;
    myAppState->device = SDL_CreateGPUDevice(formatFlags,true,nullptr);
    if (myAppState->device == nullptr) {
        SDL_Log("Couldn't create GPU device: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    if (!SDL_ClaimWindowForGPUDevice(myAppState->device,myAppState->window)) {
        SDL_Log("Couldn't claim window for GPU device: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    // Continue running the application
    return SDL_APP_CONTINUE;
}

// This function runs when a new event (mouse input, keypresses, etc) occurs
template<typename T>
SDL_AppResult SDL_AppEvent(T* appstate, SDL_Event* event)
{
    //SDL_Log("Event");
    switch (event->type)
    {
        case SDL_EVENT_QUIT:
            // Quit the application with a success state
            return SDL_APP_SUCCESS;
        default:
            // Continue running the application
            return SDL_APP_CONTINUE;
    }
}

// This function runs once per frame. Draw stuff here
template<typename T>
SDL_AppResult SDL_Gpu_Draw(T* appstate)
{
    //SDL_Log("Iterate");
    MyAppState* myAppState = static_cast<MyAppState*>(appstate);
    SDL_GPUCommandBuffer* commandBuffer = SDL_AcquireGPUCommandBuffer(myAppState->device);
    if (commandBuffer == nullptr) {
        SDL_Log("Couldn't acquire GPU Command buffer!: %s",SDL_GetError());
        return SDL_APP_FAILURE;
    }
    SDL_GPUTexture* swapChainTexture;
    if (!SDL_WaitAndAcquireGPUSwapchainTexture(commandBuffer,myAppState->window,&swapChainTexture,nullptr,nullptr)) {
        SDL_Log("Couldn't acquire swapchain texture! : %s",SDL_GetError());
        return SDL_APP_FAILURE;
    }
    if (swapChainTexture != nullptr) {
        SDL_GPUColorTargetInfo colorTargetInfo = {
            .texture = swapChainTexture,
            .clear_color = clearColor,
            .load_op = SDL_GPU_LOADOP_CLEAR,
            .store_op = SDL_GPU_STOREOP_STORE,
        };
        SDL_GPURenderPass* renderPass = SDL_BeginGPURenderPass(commandBuffer,&colorTargetInfo,1,nullptr);
        SDL_EndGPURenderPass(renderPass);
    }
    SDL_SubmitGPUCommandBuffer(commandBuffer);
    // Continue running the application
    return SDL_APP_CONTINUE;
}

// This function runs once at shutdown
template<typename T>
void SDL_AppQuit(T* appstate, SDL_AppResult result)
{
    //SDL_Log("Quit");
    switch (result) {
        case SDL_APP_SUCCESS:
            SDL_Log("Application Quit Successfully");
            break;
        case SDL_APP_FAILURE:
            SDL_Log("Application Quit With Error");
            break;
        default:
            SDL_Log("Application Quit with an unexpected result");
    }
    MyAppState* myAppState = static_cast<MyAppState*>(appstate);
    SDL_ReleaseWindowFromGPUDevice(myAppState->device,myAppState->window);
    SDL_DestroyGPUDevice(myAppState->device);
    SDL_DestroyWindow(myAppState->window);
    delete myAppState;
}

