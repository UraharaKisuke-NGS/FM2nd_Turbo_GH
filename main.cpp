#include "vendored/SDL/include/SDL3/SDL.h"
#define SDL_MAIN_USE_CALLBACKS
#include <bits/unique_lock.h>

#include "vendored/SDL/include/SDL3/SDL_main.h"


struct MyAppState {
    SDL_Window* window = nullptr;
    SDL_GPUDevice* device = nullptr;
};
/*SDL_GPUTexture* testTex = nullptr;
SDL_GPUTextureCreateInfo testTexInfo{
    .type = SDL_GPU_TEXTURETYPE_2D,
    .format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM_SRGB,
    .usage = SDL_GPU_TEXTUREUSAGE_SAMPLER,
    .width = 125,
    .height = 229,
    .layer_count_or_depth = 1,
    .num_levels = 1,
};*/
// This function runs once at startup
SDL_AppResult SDL_AppInit(void** appstate, int argc, char* argv[])
{
    //SDL_Log("Init");
    MyAppState* myAppState = new MyAppState();
    *appstate = myAppState;
    myAppState->window = SDL_CreateWindow("Hello, SDL GPU!", 1280,720,0);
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
SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event)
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

// This function runs once per frame, and is the heart of the application
SDL_AppResult SDL_AppIterate(void* appstate)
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
            .clear_color = SDL_FColor{0.4f,0.6f,0.9f,1.0f},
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
void SDL_AppQuit(void* appstate, SDL_AppResult result)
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
