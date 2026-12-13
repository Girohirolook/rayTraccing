#include "geometry.hpp"
#include "hittable.hpp"
#include "hittable_list.hpp"
#include "material.hpp"
#include "sphere.hpp"
#include "camera.hpp"
#include "vec3.hpp"


#include <SDL2/SDL_video.h>
#include <SDL_keycode.h>
#include <SDL_loadso.h>
#include <SDL_pixels.h>
#include <SDL_render.h>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <memory>

#include <chrono>
#include <SDL2/SDL.h>
#include <ranges>

// int main() {
    // hittable_list world;


    // auto material_ground = std::make_shared<lambertian>(color(0.8, 0.8, 0.0));
    // auto material_center = std::make_shared<lambertian>(color(0.1, 0.2, 0.5));
    // auto material_left = std::make_shared<dielectric>(1.50);
    // auto material_bubble = std::make_shared<dielectric>(1.00 / 1.50);
    // // auto material_left = std::make_shared<metal>(color(0.8, 0.8, 0.8), 0.2);
    // auto material_right = std::make_shared<metal>(color(0.8, 0.6, 0.2), 1);

    // world.add(std::make_shared<sphere>(point3(0.0, -100.5, -1.0), 100, material_ground));
    // world.add(std::make_shared<sphere>(point3( 0.0, 0.0, -1.2), 0.5, material_center));
    // world.add(std::make_shared<sphere>(point3(-1.0, 0.0, -1.0), 0.5, material_left));
    // world.add(std::make_shared<sphere>(point3(-1.0,    0.0, -1.0),   0.4, material_bubble));
    // world.add(std::make_shared<sphere>(point3( 1.0, 0.0, -1.0), 0.5, material_right));

    // camera cam;

    // cam.aspect_ratio = 16.0 / 9.0;
    // cam.image_width  = 800;
    // cam.samples_per_pixel = 10;
    // cam.max_depth = 10;

    // cam.vfov = 20;
    // cam.lookfrom = point3(-4, 4, 2);
    // cam.lookat = point3(0, 0, -1);
    // cam.vup = vec3(0, 1, 0);

//     cam.render(world);
// }


int main(int argc, char* argv[]) {
    const double aspect_ratio = 16.0 / 9.0;
    const int WIDTH = 800;
    const int HEIGHT = int(WIDTH / aspect_ratio);

    const int RENDER_WIDTH = WIDTH / 2;
    const int RENDER_HEIGHT = int(RENDER_WIDTH / aspect_ratio);

    const double sensitivity = 0.001;
    

    hittable_list world;

    auto material_ground = std::make_shared<lambertian>(color(0.8, 0.8, 0.0));
    auto material_center = std::make_shared<lambertian>(color(0.1, 0.2, 0.5));
    auto material_left = std::make_shared<dielectric>(1.50);
    auto material_bubble = std::make_shared<dielectric>(1.00 / 1.50);
    auto material_right = std::make_shared<metal>(color(0.8, 0.6, 0.2), 1);

    world.add(std::make_shared<sphere>(point3(0.0, -100.5, -1.0), 100, material_ground));
    world.add(std::make_shared<sphere>(point3( 0.0, 0.0, -1.2), 0.5, material_center));
    world.add(std::make_shared<sphere>(point3(-1.0, 0.0, -1.0), 0.5, material_left));
    world.add(std::make_shared<sphere>(point3(-1.0,    0.0, -1.0),   0.4, material_bubble));
    world.add(std::make_shared<sphere>(point3( 1.0, 0.0, -1.0), 0.5, material_right));

    camera cam;

    cam.aspect_ratio = aspect_ratio;
    cam.image_width  = RENDER_WIDTH;
    cam.samples_per_pixel = 1;
    cam.max_depth = 10;

    cam.vfov = 20;
    cam.lookfrom = point3(0, 0, 3);
    cam.lookat = point3(0, 0, -1);
    cam.vup = vec3(0, 1, 0);

    cam.initialize();


    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL_Init error: " << SDL_GetError() << "\n";
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "Hello SDL World",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WIDTH, HEIGHT,
        SDL_WINDOW_SHOWN
    );

    if (!window) {
        std::cerr << "Could not create window: " << SDL_GetError() << "\n";
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(
        window, -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );

    if (!renderer) {
        std::cerr << "Could not create renderer: " << SDL_GetError() << "\n";
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    SDL_Texture* texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        RENDER_WIDTH,
        RENDER_HEIGHT
    );

    if (!texture) {
        std::cerr << "Could not create texture: " << SDL_GetError() << "\n";
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    SDL_SetRelativeMouseMode(SDL_TRUE);

    std::vector<uint32_t> pixels(RENDER_WIDTH * RENDER_HEIGHT);
    cam.render(world, pixels);


    bool running = true;
    SDL_Event event;
    Uint64 start = SDL_GetPerformanceCounter();
    Uint64 last = start;
    const double freq = static_cast<double>(SDL_GetPerformanceFrequency());
    vec3 dir = unit_vector(cam.lookat - cam.lookfrom);
    double yaw = std::atan2(dir.x(), dir.z());
    double pitch = std::asin(dir.y());
    const float move_speed = 1.0f;
    bool flag = false;
    // double yaw = 0;
    // double pitch = 0;

    while (running) {
        flag = false;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
            if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE) {
                running = false;
            }
            if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_w) {
                vec3 forward = unit_vector(cam.lookat - cam.lookfrom);
                cam.lookfrom += forward * move_speed;
                flag = true;
            }
            if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_d) {
                cam.lookfrom = cam.lookfrom + vec3(1, 0, 0);
                cam.lookat = cam.lookat + vec3(1, 0, 0);
                // cam.initialize();
                flag = true;
                // cam.render(world, pixels);
            }
            if (event.type == SDL_MOUSEMOTION) {
                // std::cout << "asdadda";
                yaw += -event.motion.xrel * sensitivity;
                pitch += -event.motion.yrel * sensitivity;

                // std::cout << yaw << " " << pitch;
                const double max_pitch = 89.0f * M_PI / 180.0f;
                if (pitch > max_pitch)  pitch = max_pitch;
                if (pitch < -max_pitch) pitch = -max_pitch;
                flag = true;
            }
            const Uint8* keys = SDL_GetKeyboardState(nullptr);
    
            // Вычисли forward и right из yaw/pitch
            float cos_yaw = std::cos(yaw);
            float sin_yaw = std::sin(yaw);
            // vec3 forward(sin_yaw, 0, cos_yaw);
            // vec3 right(cos_yaw, 0, -sin_yaw);
            
            // if (keys[SDL_SCANCODE_W]) cam.lookfrom += forward * move_speed;
            // if (keys[SDL_SCANCODE_S]) cam.lookfrom += -(forward * move_speed);
            // if (keys[SDL_SCANCODE_A]) cam.lookfrom += -(right * move_speed);
            // if (keys[SDL_SCANCODE_D]) cam.lookfrom += right * move_speed;
            
            // Обнови lookat на основе yaw/pitch
            cam.lookat = cam.lookfrom + vec3(
                std::sin(yaw) * std::cos(pitch),
                std::sin(pitch),
                std::cos(yaw) * std::cos(pitch)
            );
            // std::cout << std::sin(yaw) << " " << std::cos(pitch) << " " << yaw << " " << pitch;

     

        }
        if (flag) {
            cam.initialize();
            cam.render(world, pixels);
        }
        // auto t0 = std::chrono::high_resolution_clock::now();
        // cam.render(world, pixels);
        // auto t1 = std::chrono::high_resolution_clock::now();
        // double render_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
        // std::cout << "render: " << render_ms << " ms\n";

        SDL_UpdateTexture(texture, nullptr, pixels.data(), RENDER_WIDTH * sizeof(uint32_t));
        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, texture, nullptr, nullptr);
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
