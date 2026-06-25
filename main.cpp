#include <SDL2/SDL.h>
#include <fstream>
#include <iostream>
#include <string>
#include <cmath>

const int WIDTH = 800;
const int HEIGHT = 600;
const int FPS = 60;
const int FRAME_DELAY = 1000 / FPS;

void drawRect(SDL_Renderer* r, float x, float y, float w, float h) {
    SDL_Rect rect{(int)x, (int)y, (int)w, (int)h};
    SDL_RenderFillRect(r, &rect);
}

class Paddle {
public:
    float x, y, w = 15, h = 100;
    float speed = 7;

    Paddle(float px, float py) : x(px), y(py) {}

    void move(float dy) {
        y += dy;
        if (y < 0) y = 0;
        if (y + h > HEIGHT) y = HEIGHT - h;
    }

    void render(SDL_Renderer* r) {
        drawRect(r, x, y, w, h);
    }
};

class Ball {
public:
    float x, y, size = 15;
    float vx = 5, vy = 4;

    Ball() {
        reset();
    }

    void reset() {
        x = WIDTH / 2 - size / 2;
        y = HEIGHT / 2 - size / 2;
        vx = (rand() % 2 == 0) ? 5 : -5;
        vy = (rand() % 2 == 0) ? 4 : -4;
    }

    void update() {
        x += vx;
        y += vy;

        if (y <= 0 || y + size >= HEIGHT) {
            vy *= -1;
        }
    }

    void render(SDL_Renderer* r) {
        drawRect(r, x, y, size, size);
    }

    SDL_Rect rect() {
        return SDL_Rect{(int)x, (int)y, (int)size, (int)size};
    }
};

class Game {
private:
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    bool running = true;
    bool paused = false;
    bool gameOver = false;

    Paddle player{30, HEIGHT / 2 - 50};
    Paddle ai{WIDTH - 45, HEIGHT / 2 - 50};
    Ball ball;

    int playerScore = 0;
    int aiScore = 0;
    int highScore = 0;

public:
    bool init() {
        if (SDL_Init(SDL_INIT_VIDEO) < 0) {
            std::cout << "SDL init failed: " << SDL_GetError() << "\n";
            return false;
        }

        window = SDL_CreateWindow(
            "C++ SDL2 Pong",
            SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED,
            WIDTH,
            HEIGHT,
            SDL_WINDOW_SHOWN
        );

        if (!window) {
            std::cout << "Window creation failed: " << SDL_GetError() << "\n";
            return false;
        }

        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

        if (!renderer) {
            std::cout << "Renderer creation failed: " << SDL_GetError() << "\n";
            return false;
        }

        loadHighScore();
        return true;
    }

    void run() {
        while (running) {
            Uint32 start = SDL_GetTicks();

            handleInput();

            if (!paused && !gameOver) {
                update();
            }

            render();

            int frameTime = SDL_GetTicks() - start;
            if (FRAME_DELAY > frameTime) {
                SDL_Delay(FRAME_DELAY - frameTime);
            }
        }
    }

    void handleInput() {
        SDL_Event e;

        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) running = false;

            if (e.type == SDL_KEYDOWN) {
                if (e.key.keysym.sym == SDLK_ESCAPE) running = false;
                if (e.key.keysym.sym == SDLK_p) paused = !paused;
                if (e.key.keysym.sym == SDLK_r) resetGame();
            }
        }

        const Uint8* keys = SDL_GetKeyboardState(NULL);

        if (keys[SDL_SCANCODE_W]) player.move(-player.speed);
        if (keys[SDL_SCANCODE_S]) player.move(player.speed);
    }

    void update() {
        ball.update();

        // AI paddle movement
        float aiCenter = ai.y + ai.h / 2;
        float ballCenter = ball.y + ball.size / 2;

        if (ballCenter < aiCenter - 10) ai.move(-ai.speed * 0.75f);
        if (ballCenter > aiCenter + 10) ai.move(ai.speed * 0.75f);

        SDL_Rect ballRect = ball.rect();

        SDL_Rect playerRect{(int)player.x, (int)player.y, (int)player.w, (int)player.h};
        SDL_Rect aiRect{(int)ai.x, (int)ai.y, (int)ai.w, (int)ai.h};

        if (SDL_HasIntersection(&ballRect, &playerRect)) {
            ball.vx = std::abs(ball.vx) + 0.3f;
            ball.vy += (ball.y - player.y) / 35.0f;
        }

        if (SDL_HasIntersection(&ballRect, &aiRect)) {
            ball.vx = -std::abs(ball.vx) - 0.3f;
            ball.vy += (ball.y - ai.y) / 35.0f;
        }

        if (ball.x < 0) {
            aiScore++;
            ball.reset();
        }

        if (ball.x > WIDTH) {
            playerScore++;
            if (playerScore > highScore) {
                highScore = playerScore;
                saveHighScore();
            }
            ball.reset();
        }

        if (playerScore >= 10 || aiScore >= 10) {
            gameOver = true;
        }
    }

    void renderDigit(int num, int x, int y) {
        bool seg[10][7] = {
            {1,1,1,1,1,1,0},
            {0,1,1,0,0,0,0},
            {1,1,0,1,1,0,1},
            {1,1,1,1,0,0,1},
            {0,1,1,0,0,1,1},
            {1,0,1,1,0,1,1},
            {1,0,1,1,1,1,1},
            {1,1,1,0,0,0,0},
            {1,1,1,1,1,1,1},
            {1,1,1,1,0,1,1}
        };

        int w = 30, h = 6, l = 40;

        if (seg[num][0]) drawRect(renderer, x, y, w, h);
        if (seg[num][1]) drawRect(renderer, x + w, y, h, l);
        if (seg[num][2]) drawRect(renderer, x + w, y + l, h, l);
        if (seg[num][3]) drawRect(renderer, x, y + 2 * l, w, h);
        if (seg[num][4]) drawRect(renderer, x - h, y + l, h, l);
        if (seg[num][5]) drawRect(renderer, x - h, y, h, l);
        if (seg[num][6]) drawRect(renderer, x, y + l, w, h);
    }

    void renderNumber(int number, int x, int y) {
        std::string s = std::to_string(number);
        for (int i = 0; i < (int)s.size(); i++) {
            renderDigit(s[i] - '0', x + i * 50, y);
        }
    }

    void render() {
        SDL_SetRenderDrawColor(renderer, 15, 15, 20, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

        for (int i = 0; i < HEIGHT; i += 30) {
            drawRect(renderer, WIDTH / 2 - 2, i, 4, 15);
        }

        player.render(renderer);
        ai.render(renderer);
        ball.render(renderer);

        renderNumber(playerScore, WIDTH / 2 - 120, 40);
        renderNumber(aiScore, WIDTH / 2 + 70, 40);

        SDL_SetRenderDrawColor(renderer, 0, 200, 100, 255);
        renderNumber(highScore, 20, 20);

        if (paused || gameOver) {
            SDL_SetRenderDrawColor(renderer, 255, 80, 80, 255);
            drawRect(renderer, 250, 270, 300, 60);
        }

        SDL_RenderPresent(renderer);
    }

    void resetGame() {
        playerScore = 0;
        aiScore = 0;
        player.y = HEIGHT / 2 - 50;
        ai.y = HEIGHT / 2 - 50;
        ball.reset();
        paused = false;
        gameOver = false;
    }

    void loadHighScore() {
        std::ifstream file("highscore.txt");
        if (file) file >> highScore;
    }

    void saveHighScore() {
        std::ofstream file("highscore.txt");
        file << highScore;
    }

    void clean() {
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
    }
};

int main() {
    Game game;

    if (!game.init()) {
        return 1;
    }

    game.run();
    game.clean();

    return 0;
}