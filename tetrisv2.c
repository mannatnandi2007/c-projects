#include <SDL2/SDL.h>
#include <time.h>
#include <stdlib.h>
#include <stdbool.h>

#define SCREEN_WIDTH 400
#define SCREEN_HEIGHT 800
#define BLOCK_SIZE 40
#define WIDTH 10
#define HEIGHT 20

int field[HEIGHT][WIDTH] = {0};

typedef struct {
    int shape[4][4];
    int x, y;
} Tetromino;

Tetromino pieces[7] = {
    {{{1,1,1,1}},0,0},
    {{{1,1},{1,1}},0,0},
    {{{0,1,0},{1,1,1}},0,0},
    {{{1,0,0},{1,1,1}},0,0},
    {{{0,0,1},{1,1,1}},0,0},
    {{{0,1,1},{1,1,0}},0,0},
    {{{1,1,0},{0,1,1}},0,0}
};

Tetromino current;

bool collision(int nx, int ny) {
    for(int i=0;i<4;i++)
        for(int j=0;j<4;j++)
            if(current.shape[i][j]) {
                int x = nx + j;
                int y = ny + i;
                if(x < 0 || x >= WIDTH || y >= HEIGHT)
                    return true;
                if(y >= 0 && field[y][x])
                    return true;
            }
    return false;
}

void merge() {
    for(int i=0;i<4;i++)
        for(int j=0;j<4;j++)
            if(current.shape[i][j])
                field[current.y+i][current.x+j] = 1;
}

void clear_lines() {
    for(int i=0;i<HEIGHT;i++) {
        bool full = true;
        for(int j=0;j<WIDTH;j++) {
            if(field[i][j] == 0) {
                full = false;
                break;
            }
        }

        if(full) {
            for(int k=i;k>0;k--)
                for(int j=0;j<WIDTH;j++)
                    field[k][j] = field[k-1][j];

            for(int j=0;j<WIDTH;j++)
                field[0][j] = 0;
        }
    }
}

void new_piece() {
    current = pieces[rand()%7];
    current.x = WIDTH/2 - 2;
    current.y = 0;
}

void rotate() {
    int temp[4][4] = {0};

    for(int i=0;i<4;i++)
        for(int j=0;j<4;j++)
            temp[j][3-i] = current.shape[i][j];

    int backup[4][4];
    for(int i=0;i<4;i++)
        for(int j=0;j<4;j++)
            backup[i][j] = current.shape[i][j];

    for(int i=0;i<4;i++)
        for(int j=0;j<4;j++)
            current.shape[i][j] = temp[i][j];

    if(collision(current.x, current.y)) {
        for(int i=0;i<4;i++)
            for(int j=0;j<4;j++)
                current.shape[i][j] = backup[i][j];
    }
}

void draw(SDL_Renderer *renderer) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    // Draw field
    for(int i=0;i<HEIGHT;i++) {
        for(int j=0;j<WIDTH;j++) {
            if(field[i][j]) {
                SDL_Rect r = {j*BLOCK_SIZE, i*BLOCK_SIZE, BLOCK_SIZE, BLOCK_SIZE};
                SDL_SetRenderDrawColor(renderer, 0, 200, 255, 255);
                SDL_RenderFillRect(renderer, &r);
            }
        }
    }

    // Draw current piece
    for(int i=0;i<4;i++) {
        for(int j=0;j<4;j++) {
            if(current.shape[i][j]) {
                SDL_Rect r = {(current.x+j)*BLOCK_SIZE, (current.y+i)*BLOCK_SIZE, BLOCK_SIZE, BLOCK_SIZE};
                SDL_SetRenderDrawColor(renderer, 255, 100, 0, 255);
                SDL_RenderFillRect(renderer, &r);
            }
        }
    }

    SDL_RenderPresent(renderer);
}

int main() {
    srand(time(0));

    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Tetris",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        SCREEN_WIDTH,
        SCREEN_HEIGHT,
        0);

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    new_piece();

    bool quit = false;
    SDL_Event e;

    Uint32 lastFall = SDL_GetTicks();

    while(!quit) {
        while(SDL_PollEvent(&e)) {
            if(e.type == SDL_QUIT)
                quit = true;

            if(e.type == SDL_KEYDOWN) {
                switch(e.key.keysym.sym) {
                    case SDLK_LEFT:
                        if(!collision(current.x-1, current.y)) current.x--;
                        break;
                    case SDLK_RIGHT:
                        if(!collision(current.x+1, current.y)) current.x++;
                        break;
                    case SDLK_DOWN:
                        if(!collision(current.x, current.y+1)) current.y++;
                        break;
                    case SDLK_UP:
                        rotate();
                        break;
                }
            }
        }

        if(SDL_GetTicks() - lastFall > 500) {
            if(!collision(current.x, current.y+1)) {
                current.y++;
            } else {
                merge();
                clear_lines();
                new_piece();

                if(collision(current.x, current.y)) {
                    SDL_Delay(2000);
                    quit = true;
                }
            }
            lastFall = SDL_GetTicks();
        }

        draw(renderer);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
