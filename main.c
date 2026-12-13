#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include "template/dynamic_array.h"
#include "template/sdl.h"

typedef struct
{
    int x;
    int size;
    float y;
    float speed;
    double rotation;
    double rotation_speed;
} Snowflake;

int main(void)
{
    const int screen_width = 900;
    const int screen_height = 700;
    int running = 1;
    srand((unsigned int)time(NULL));

    /// Create the window.
    SDL_Context context = sdl_context_init("Snowflakes - Draft 8", screen_width, screen_height);

    SDL_Texture *snowflake_texture =
        IMG_LoadTexture(context.renderer, "snowflake.svg");
    if (snowflake_texture == NULL)
    {
        fprintf(stderr, "Could not load snowflake.svg: %s\n", IMG_GetError());
        sdl_context_free(&context);
        return 1;
    }

    if (SDL_SetTextureBlendMode(snowflake_texture, SDL_BLENDMODE_BLEND) != 0)
    {
        fprintf(stderr, "Could not set snowflake transparency: %s\n", SDL_GetError());
        SDL_DestroyTexture(snowflake_texture);
        sdl_context_free(&context);
        return 1;
    }

    dynarray snowflakes;
    dynarray_init(&snowflakes, 10);

    Uint32 previous_time = SDL_GetTicks();

    while (running)
    {
        SDL_Event event;

        /// Check for events and update all the snowflakes.
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                running = 0;
            }
            else if (event.type == SDL_MOUSEBUTTONDOWN)
            {
                Snowflake *snowflake = malloc(sizeof(Snowflake));
                if (snowflake == NULL)
                {
                    fprintf(stderr, "Could not create a snowflake\n");
                    continue;
                }

                snowflake->x = event.button.x;
                snowflake->y = event.button.y;
                snowflake->size = 20 + rand() % 41;
                snowflake->speed = (float)(50 + rand() % 201);
                snowflake->rotation = (double)(rand() % 360);
                snowflake->rotation_speed = snowflake->speed;
                if (rand() % 2 == 0)
                {
                    snowflake->rotation_speed =
                        -snowflake->rotation_speed;
                }
                dynarray_push(&snowflakes, snowflake);
            }
        }

        Uint32 current_time = SDL_GetTicks();
        float delta_time = (float)(current_time - previous_time) / 1000.0f;
        previous_time = current_time;

        for (int i = 0; i < snowflakes.size; i++)
        {
            Snowflake *snowflake = snowflakes.items[i];
            snowflake->y += snowflake->speed * delta_time;
            snowflake->rotation +=
                snowflake->rotation_speed * delta_time;

            if (snowflake->y - snowflake->size / 2 >= screen_height)
            {
                dynarray_remove(&snowflakes, snowflake);
                i--;
            }
        }

        SDL_SetRenderDrawColor(context.renderer, 18, 30, 55, 255);
        SDL_RenderClear(context.renderer);

        /// Draw all the snowflakes.
        for (int i = 0; i < snowflakes.size; i++)
        {
            Snowflake *snowflake = snowflakes.items[i];
            int alpha = 255;
            int fade_start = screen_height - 120;

            if (snowflake->y > fade_start)
            {
                alpha = (int)((screen_height - snowflake->y) * 255 / 120);
                if (alpha < 0)
                {
                    alpha = 0;
                }
            }

            SDL_SetTextureAlphaMod(snowflake_texture, (Uint8)alpha);

            SDL_Rect destination = {
                snowflake->x - snowflake->size / 2,
                (int)(snowflake->y - snowflake->size / 2.0f),
                snowflake->size,
                snowflake->size
            };
            SDL_RenderCopyEx(
                context.renderer,
                snowflake_texture,
                NULL,
                &destination,
                snowflake->rotation,
                NULL,
                SDL_FLIP_NONE);
        }

        SDL_RenderPresent(context.renderer);
    }

    dynarray_free(&snowflakes);
    SDL_DestroyTexture(snowflake_texture);
    sdl_context_free(&context);

    return 0;
}
