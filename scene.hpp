#include <SDL_events.h>
#include <exception>
#include <iostream>
#include <mutex>

#include <SDL2/SDL.h>

#include <SDL2/SDL_video.h>
#include <SDL_keycode.h>
#include <SDL_loadso.h>
#include <SDL_pixels.h>
#include <SDL_render.h>
#include <SDL_stdinc.h>
#include <SDL_error.h>


#include "camera.hpp"
#include "hittable_list.hpp"

class scene {
public:

    scene(const scene&) = delete;
    scene& operator=(const scene&) = delete;
    
    static scene& get_instance() {
        static scene instance;
        return instance;
    }

    void first_init(int width, int height, int render_width, int render_height, camera_settings& settings) {
        static std::once_flag flag;
        try {
            std::call_once(flag, &scene::initialize, this, width, height, render_width, render_height, settings);
        } catch (std::exception) {}
    }

    camera& get_camera() {
        return cam;
    }

    bool handle_keboard_press(const SDL_Event event) {
        if (event.key.keysym.sym == SDLK_w) {
            cam.move_forward();
            return true;
        }
        if (event.key.keysym.sym == SDLK_d) {
            cam.move_right();
            return true;
            // cam.lookfrom = cam.lookfrom + vec3(1, 0, 0);
            // cam.lookat = cam.lookat + vec3(1, 0, 0);
        }
        if (event.key.keysym.sym == SDLK_a) {
            cam.move_left();
            return true;
            // cam.lookfrom = cam.lookfrom + vec3(1, 0, 0);
            // cam.lookat = cam.lookat + vec3(1, 0, 0);
        }
        if (event.key.keysym.sym == SDLK_s) {
            cam.move_back();
            return true;
            // cam.lookfrom = cam.lookfrom + vec3(1, 0, 0);
            // cam.lookat = cam.lookat + vec3(1, 0, 0);
        }
        return false;
    }

    bool handle_mouse_motion(const SDL_Event& event) {
        cam.rotate(-event.motion.xrel,
               -event.motion.yrel);
        return true;
    }

    void update(const hittable_list& world) {
        cam.render(world);
        
        SDL_UpdateTexture(texture, nullptr, cam.get_pixels().data(), cam.image_width * sizeof(uint32_t));
        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, texture, nullptr, nullptr);
        SDL_RenderPresent(renderer);
    }

    void loop(const hittable_list& world) {
        bool running = true;
        SDL_Event event;

        bool flag = false;

        while (running) {
            flag = false;

            while (SDL_PollEvent(&event)) {
                if (event.type == SDL_QUIT) {
                    running = false;
                }
                if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE) {
                    running = false;
                }
                if (event.type == SDL_KEYDOWN) {
                    flag |= handle_keboard_press(event);
                }
                if (event.type == SDL_MOUSEMOTION) {
                    flag |= handle_mouse_motion(event);
                }
            }
            if (flag) {
                update(world);
            }

        }
    }

private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* texture;

    camera cam;
    

    scene() {
        std::cout << "Объект сцены создан";
    }

    ~scene() {
        SDL_DestroyTexture(texture);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
    }

    void initialize(int width, int height, int render_width, int render_height, camera_settings& camera_settings) {
        cam.first_init(camera_settings);
        if (SDL_Init(SDL_INIT_VIDEO) != 0) {
            std::cerr << "SDL_Init error: " << SDL_GetError() << "\n";
            return;
        }

        window = SDL_CreateWindow(
            "Hello SDL World",
            SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
            width, height,
            SDL_WINDOW_SHOWN
        );

        if (!window) {
            std::cerr << "Could not create window: " << SDL_GetError() << "\n";
            SDL_Quit();
            return;
        }

        renderer = SDL_CreateRenderer(
            window, -1,
            SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
        );

        if (!renderer) {
            std::cerr << "Could not create renderer: " << SDL_GetError() << "\n";
            SDL_DestroyWindow(window);
            SDL_Quit();
            return;
        }

        texture = SDL_CreateTexture(
            renderer,
            SDL_PIXELFORMAT_ARGB8888,
            SDL_TEXTUREACCESS_STREAMING,
            render_width,
            render_height
        );

        if (!texture) {
            std::cerr << "Could not create texture: " << SDL_GetError() << "\n";
            SDL_DestroyRenderer(renderer);
            SDL_DestroyWindow(window);
            SDL_Quit();
            return;
        }

        SDL_SetRelativeMouseMode(SDL_TRUE);

        std::cout << "SDL инициализирован";
    }

};