#include <stdio.h>
#include <stdlib.h>

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include "animation.h"

const int SCREEN_WIDTH = 320; // 160
const int SCREEN_HEIGHT = 240; // 120

typedef struct SDLState
{
    SDL_Window *window;
    SDL_Renderer *renderer;
    int width, height, sWidth, sHeight;
} SDLState;

typedef struct Resources 
{
    int ANIM_PLAYER_IDLE;
    Animation *playerAnims;
    size_t playerAnimCount;
    // SDL_Texture *textures;
} Resources;

void resources_Load(Resources *res, SDLState *state)
{
    res->playerAnimCount = 4;
    res->playerAnims = malloc(sizeof(Animation) * res->playerAnimCount);

    if(!res->playerAnims) {
        res->playerAnimCount = 0;
        return;
    }

    res->ANIM_PLAYER_IDLE = 0;
    
    animation_Init(&res->playerAnims[res->ANIM_PLAYER_IDLE], 4, 2.0f);

    // for(size_t i=0; i<res->playerAnimCount; ++i) {
        
    // }
}

bool init(SDLState *state);
void cleanup(SDLState *state);

int main(int argc, char *argv[])
{
    SDLState state = { 0 };
    state.width = 640;
    state.height = 480;
    state.sWidth = SCREEN_WIDTH;
    state.sHeight = SCREEN_HEIGHT;

    if(!init(&state)) 
    {
        printf("Initialization failed.\n");
        return -1;
    }

    // load assets
    SDL_Texture *playerTexture = IMG_LoadTexture(state.renderer, "assets/player.png");
    SDL_SetTextureScaleMode(playerTexture, SDL_SCALEMODE_NEAREST);

    // game data
    const bool *keys = SDL_GetKeyboardState(NULL);
    float playerX = 100;
    const float ground = state.sHeight;
    const float spriteSize = 32;
    bool flipHorizontal = false;
    uint64_t prevTime = SDL_GetTicks();

    // main loop
    bool runningLoop = true;
    while(runningLoop) 
    {
        uint64_t nowTime = SDL_GetTicks();
        float deltaTime = (nowTime - prevTime) / 1000.0f;

        SDL_Event event = { 0 };
        while(SDL_PollEvent(&event)) 
        {
            switch(event.type) 
            {
                case SDL_EVENT_QUIT:
                {
                    runningLoop = false;
                    break;
                }
                case SDL_EVENT_WINDOW_RESIZED:
                {
                    state.width = event.window.data1;
                    state.height = event.window.data2;
                    break;
                }
            }
        }

        // movement
        float moveOffset = 0;
        if(keys[SDL_SCANCODE_A])
        {
            flipHorizontal = true;
            moveOffset += -200.0f;
        }
        if(keys[SDL_SCANCODE_D])
        {
            flipHorizontal = false;
            moveOffset += 200.0f;
        }
        playerX += moveOffset * deltaTime;

        // game logic here

        // draw
        SDL_SetRenderDrawColor(state.renderer, 34, 40, 49, 255);
        SDL_RenderClear(state.renderer);

        SDL_FRect src = {
            .x = 0,
            .y = 0,
            .w = spriteSize,
            .h = spriteSize,
        };

        SDL_FRect dst = {
            .x = playerX,
            .y = ground - spriteSize,
            .w = spriteSize,
            .h = spriteSize,
        };

        // SDL_RenderTexture(state.renderer, playerTexture, &src, &dst);
        SDL_RenderTextureRotated(
            state.renderer, 
            playerTexture, 
            &src, 
            &dst, 
            0, 
            NULL, 
            (flipHorizontal ?SDL_FLIP_HORIZONTAL :SDL_FLIP_NONE)
        );

        // swap buffers
        SDL_RenderPresent(state.renderer);
        prevTime = nowTime;
    }

    SDL_DestroyTexture(playerTexture);
    cleanup(&state);
    return 0;
}

bool init(SDLState *state)
{
    bool initSuccess = true;

    if(!SDL_Init(SDL_INIT_VIDEO)) 
    {
        printf("SDL was not initialized. %s\n", SDL_GetError());
        initSuccess = false;
    }

    // create window
    state->window = SDL_CreateWindow(
        "Graphics with SDL3",
        state->width,
        state->height,
        SDL_WINDOW_RESIZABLE
    );

    if(state->window == NULL) 
    {
        printf("Window was not created. %s\n", SDL_GetError());
        cleanup(state);
        initSuccess = false;
    }

    // create renderer
    state->renderer = SDL_CreateRenderer(state->window, NULL);

    if(state->renderer == NULL) 
    {
        printf("Renderer was not created. %s\n", SDL_GetError());
        cleanup(state);
        initSuccess = false;
    }

    // presentation config
    SDL_SetRenderLogicalPresentation(state->renderer, state->sWidth, state->sHeight, SDL_LOGICAL_PRESENTATION_LETTERBOX);
    return initSuccess;
}

void cleanup(SDLState *state) 
{
    SDL_DestroyRenderer(state->renderer);
    SDL_DestroyWindow(state->window);
    SDL_Quit();
}
