#include "Platform.hpp"
#include <iostream>

Platform::Platform(const char* title, int windowWidth, int windowHeight, int textureWidth, int textureHeight)
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        std::cerr << "SDL could not initialize. SDL Error: " << SDL_GetError() << std::endl;
    }

    window = SDL_CreateWindow(
        title,
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        windowWidth,
        windowHeight,
        SDL_WINDOW_SHOWN
    );

    if (!window)
    {
        std::cerr << "Window could not be created. SDL Error: " << SDL_GetError() << std::endl;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    if (!renderer)
    {
        std::cerr << "Renderer could not be created. SDL Error: " << SDL_GetError() << std::endl;
    }
    
    texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_RGBA8888,
        SDL_TEXTUREACCESS_STREAMING,
        textureWidth,
        textureHeight
    );

    if (!texture)
    {
        std::cerr << "Texture could not be created. SDL Error: " << SDL_GetError() << std::endl;
    }
}

Platform::~Platform()
{
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void Platform::update(const void* buffer, int pitch)
{
    SDL_UpdateTexture(texture, nullptr, buffer, pitch);
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture, nullptr, nullptr);
    SDL_RenderPresent(renderer);
}

bool Platform::processInput(uint8_t* keys)
{
    SDL_Event event;
    bool quit = false;
    bool state = false;

    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_QUIT)
        {
            quit = true;
        }

        if (event.type == SDL_KEYDOWN)
        {
            state = true;
        }
        else if (event.type == SDL_KEYUP)
        {
            state = false;
        }
        
        if (event.type == SDL_KEYDOWN || event.type == SDL_KEYUP)
        {
            switch (event.key.keysym.sym)
            {
                case SDLK_x:
                {
                    keys[0x0] = state;
                    break;
                }

                case SDLK_1:
                {
                    keys[0x1] = state;
                    break;
                }

                case SDLK_2:
                {
                    keys[0x2] = state;
                    break;
                }

                case SDLK_3:
                {
                    keys[0x3] = state;
                    break;
                }

                case SDLK_q:
                {
                    keys[0x4] = state;
                    break;
                }

                case SDLK_w:
                {
                    keys[0x5] = state;
                    break;
                }

                case SDLK_e:
                {
                    keys[0x6] = state;
                    break;
                }

                case SDLK_a:
                {
                    keys[0x7] = state;
                    break;
                }

                case SDLK_s:
                {
                    keys[0x8] = state;
                    break;
                }

                case SDLK_d:
                {
                    keys[0x9] = state;
                    break;
                }

                case SDLK_z:
                {
                    keys[0xA] = state;
                    break;
                }

                case SDLK_c:
                {
                    keys[0xB] = state;
                    break;
                }

                case SDLK_4:
                {
                    keys[0xC] = state;
                    break;
                }

                case SDLK_r:
                {
                    keys[0xD] = state;
                    break;
                }

                case SDLK_f:
                {
                    keys[0xE] = state;
                    break;
                }

                case SDLK_v:
                {
                    keys[0xF] = state;
                    break;
                }
                
                case SDLK_ESCAPE:
                {
                    quit = true;
                    break;
                }

                default:
                {
                    break;
                }
            }    
        }
    }

    return quit;
}