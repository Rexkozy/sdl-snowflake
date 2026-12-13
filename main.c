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
    int y;
    int size;
    int speed;
    double rotation;
} Snowflake;

int main(void)
{
    const int screen_width = 900;
    const int screen_height = 700;
    int running = 1;
    srand((unsigned int)time(NULL));

    /// Create the window.
    SDL_Context context = sdl_context_init("Snowflakes - Draft 6", screen_width, screen_height);

    SDL_Texture *snowflake_texture =
        IMG_LoadTexture(context.renderer, "snowflake.svg");
    if (snowflake_texture == NULL)
    {
        fprintf(stderr, "Could not load snowflake.svg: %s\n", IMG_GetError());
        sdl_context_free(&context);
        return 1;
    }

    dynarray snowflakes;
    dynarray_init(&snowflakes, 10);

    while (running)
    {
        SDL_Event event;

        /// Check for window and mouse events.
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
                snowflake->speed = 1 + rand() % 5;
                snowflake->rotation = (double)(rand() % 360);
                dynarray_push(&snowflakes, snowflake);
            }
        }

        for (int i = 0; i < snowflakes.size; i++)
        {
            Snowflake *snowflake = snowflakes.items[i];
            snowflake->y += snowflake->speed;
            snowflake->rotation += snowflake->speed * 2.0;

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

            SDL_Rect destination = {
                snowflake->x - snowflake->size / 2,
                snowflake->y - snowflake->size / 2,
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
