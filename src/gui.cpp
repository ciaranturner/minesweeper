#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>

#include <SDL.h>
#include <SDL_ttf.h>

#include <board.h>
#include <cell.h>

using namespace std;

int DIMENSIONS = 10;
int BOMB_COUNT = 10;

const int BOARD_X = 70;
const int BOARD_Y = 170;
const int BOARD_SIZE = 530;
int CELL_SIZE = BOARD_SIZE / DIMENSIONS;

void renderText(SDL_Renderer *renderer, TTF_Font *font, string &text, SDL_Color color, int x,
                int y) {
    SDL_Surface *textSurface = TTF_RenderText_Blended(font, text.c_str(), color);
    SDL_Texture *textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
    SDL_Rect renderRect = {x, y, textSurface->w, textSurface->h};
    SDL_FreeSurface(textSurface);
    SDL_RenderCopy(renderer, textTexture, NULL, &renderRect);
    SDL_DestroyTexture(textTexture);
}

void drawBoxWithBorder(SDL_Renderer *renderer, SDL_Rect rect, SDL_Color fillColor,
                       SDL_Color borderColor) {
    SDL_SetRenderDrawColor(renderer, fillColor.r, fillColor.g, fillColor.b, fillColor.a);
    SDL_RenderFillRect(renderer, &rect);

    SDL_SetRenderDrawColor(renderer, borderColor.r, borderColor.g, borderColor.b, borderColor.a);
    SDL_RenderDrawRect(renderer, &rect);
}

void drawBackground(SDL_Renderer *renderer) {
    SDL_RenderClear(renderer);
    SDL_Rect outerBox;
    outerBox.x = 50;
    outerBox.y = 70;
    outerBox.w = 570;
    outerBox.h = 650;
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDrawRect(renderer, &outerBox);

    SDL_Rect innerBox;
    innerBox.x = 70;
    innerBox.y = 90;
    innerBox.w = 530;
    innerBox.h = 60;
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDrawRect(renderer, &innerBox);

    SDL_Rect gameplayBox;
    gameplayBox.x = BOARD_X;
    gameplayBox.y = BOARD_Y;
    gameplayBox.w = CELL_SIZE * DIMENSIONS;
    gameplayBox.h = CELL_SIZE * DIMENSIONS;
    SDL_RenderDrawRect(renderer, &gameplayBox);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_Rect smileBox;
    smileBox.x = 315;
    smileBox.y = 100;
    smileBox.w = 40;
    smileBox.h = 40;
    SDL_RenderDrawRect(renderer, &smileBox);

    SDL_Rect eyeBox;
    eyeBox.x = 323;
    eyeBox.y = 108;
    eyeBox.w = 8;
    eyeBox.h = 8;
    SDL_RenderFillRect(renderer, &eyeBox);

    SDL_Rect eyeBox2;
    eyeBox2.x = 338;
    eyeBox2.y = 108;
    eyeBox2.w = 8;
    eyeBox2.h = 8;
    SDL_RenderFillRect(renderer, &eyeBox2);

    SDL_RenderDrawLine(renderer, 323, 125, 335, 135);
    SDL_RenderDrawLine(renderer, 335, 135, 347, 125);

    SDL_SetRenderDrawColor(renderer, 200, 70, 70, 255);
    SDL_Rect flagBox;
    flagBox.x = 100;
    flagBox.y = 100;
    flagBox.w = 120;
    flagBox.h = 40;
    SDL_RenderDrawRect(renderer, &flagBox);

    SDL_Rect timerBox;
    timerBox.x = 450;
    timerBox.y = 100;
    timerBox.w = 120;
    timerBox.h = 40;
    SDL_RenderDrawRect(renderer, &timerBox);
}

string cellText(const Cell &cell, bool reveal) {
    if (reveal && cell.isBomb())
        return "X";
    if (!cell.isOpened())
        return " ";
    if (cell.isBomb())
        return "X";
    if (cell.getAdjacentBombs() == 0)
        return " ";
    return to_string(cell.getAdjacentBombs());
}

void displayBoard(const Board &board, SDL_Renderer *rend, TTF_Font *font) {
    SDL_Color b = {180, 180, 180, 0};
    SDL_Color f = {0, 0, 0, 0};
    SDL_Color color = {255, 255, 255, 0};

    SDL_RenderClear(rend);
    drawBackground(rend);
    string text = to_string(board.getBombCount() - board.getFlagCount());
    int buffer = 0;
    if (text.size() > 1)
        buffer = 8;
    renderText(rend, font, text, color, 155 - buffer, 108);
    color = {255, 255, 255, 255};

    string labels[3] = {"Easy", "Medium", "Hard"};
    int sizes[3] = {10, 16, 22};
    for (int i = 0; i < 3; i++) {
        SDL_Rect button = {180 + i * 110, 20, 90, 30};
        SDL_Color border = {255, 255, 255, 255};
        if (DIMENSIONS == sizes[i])
            border = {200, 70, 70, 255};
        drawBoxWithBorder(rend, button, {0, 0, 0, 255}, border);
        int textW, textH;
        TTF_SizeText(font, labels[i].c_str(), &textW, &textH);
        renderText(rend, font, labels[i], color, button.x + (button.w - textW) / 2,
                   button.y + (button.h - textH) / 2);
    }

    for (int i = 0; i < DIMENSIONS; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            const Cell &cell = board.getCell(i, j);
            SDL_Rect box;
            box.x = BOARD_X + j * CELL_SIZE;
            box.y = BOARD_Y + i * CELL_SIZE;
            box.w = CELL_SIZE;
            box.h = CELL_SIZE;
            if (cell.getFlag()) {
                f = {220, 220, 220, 0};
            } else if (cell.isOpened()) {
                f = {150, 80, 150, 0};
            } else {
                f = {50, 80, 160, 0};
            }
            text = cellText(cell, board.getGameState() == GameState::Lost);
            drawBoxWithBorder(rend, box, f, b);
            int textW, textH;
            TTF_SizeText(font, text.c_str(), &textW, &textH);
            renderText(rend, font, text, color, box.x + (CELL_SIZE - textW) / 2,
                       box.y + (CELL_SIZE - textH) / 2);
        }
    }
}

bool translateMove(int x, int y, int &r, int &c) {
    if (x < BOARD_X || y < BOARD_Y)
        return false;
    r = (y - BOARD_Y) / CELL_SIZE;
    c = (x - BOARD_X) / CELL_SIZE;
    return r < DIMENSIONS && c < DIMENSIONS;
}

int main(int, char *[]) {
    srand(time(0));
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        cerr << "SDL initialization failed: " << SDL_GetError() << endl;
        return EXIT_FAILURE;
    }
    if (TTF_Init() < 0) {
        cerr << "TTF initialization failed: " << TTF_GetError() << endl;
        return EXIT_FAILURE;
    }

    SDL_Window *window = SDL_CreateWindow("Minesweeper", SDL_WINDOWPOS_UNDEFINED,
                                          SDL_WINDOWPOS_UNDEFINED, 670, 750, 0);
    SDL_Renderer *renderer =
        SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    TTF_Font *font = TTF_OpenFont("assets/fonts/Roboto-Medium.ttf", 20);
    if (!font) {
        cerr << "Failed to load font: " << TTF_GetError() << endl;
        return EXIT_FAILURE;
    }
    drawBackground(renderer);
    Board board(DIMENSIONS, BOMB_COUNT);
    SDL_Event windowEvent;
    bool firstClick = true;
    bool playing = true;
    bool running = true;
    int r, c;
    Uint32 startTime = 0;
    string timerTxt = "0";
    SDL_Color timeColor = {255, 255, 255, 255};
    while (running) {
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

        while (SDL_PollEvent(&windowEvent)) {
            switch (windowEvent.type) {
            case SDL_MOUSEBUTTONDOWN: {
                int x = windowEvent.button.x;
                int y = windowEvent.button.y;
                bool newGame = false;
                if (y >= 20 && y <= 50) {
                    if (x >= 180 && x <= 270) {
                        DIMENSIONS = 10;
                        BOMB_COUNT = 10;
                        newGame = true;
                    } else if (x >= 290 && x <= 380) {
                        DIMENSIONS = 16;
                        BOMB_COUNT = 40;
                        newGame = true;
                    } else if (x >= 400 && x <= 490) {
                        DIMENSIONS = 22;
                        BOMB_COUNT = 99;
                        newGame = true;
                    }
                }
                if (x >= 315 && x <= 355 && y >= 100 && y <= 140)
                    newGame = true;

                if (newGame) {
                    CELL_SIZE = BOARD_SIZE / DIMENSIONS;
                    board = Board(DIMENSIONS, BOMB_COUNT);
                    firstClick = true;
                    playing = true;
                    timerTxt = "0";
                } else if (playing && translateMove(x, y, r, c)) {
                    if (windowEvent.button.button == SDL_BUTTON_LEFT) {
                        if (firstClick) {
                            board.handleFirstClick(r, c);
                            firstClick = false;
                            startTime = SDL_GetTicks();
                        } else
                            board.processMove(r, c);
                    } else if (windowEvent.button.button == SDL_BUTTON_RIGHT) {
                        board.flagCell(r, c);
                    }
                }
                break;
            }
            case SDL_QUIT: {
                running = false;
                break;
            }
            }
        }
        if (playing && board.getGameState() != GameState::Playing) {
            if (board.getGameState() == GameState::Won)
                cout << "You won" << endl;
            else
                cout << "You lost" << endl;
            playing = false;
        }

        if (playing && !firstClick)
            timerTxt = to_string((SDL_GetTicks() - startTime) / 1000);

        displayBoard(board, renderer, font);
        renderText(renderer, font, timerTxt, timeColor, 505, 108);

        if (!playing) {
            string resultTxt = "You lost";
            if (board.getGameState() == GameState::Won)
                resultTxt = "You won";
            int textW, textH;
            TTF_SizeText(font, resultTxt.c_str(), &textW, &textH);

            SDL_Rect newBox;
            newBox.w = textW + 40;
            newBox.h = textH + 20;
            newBox.x = BOARD_X + (CELL_SIZE * DIMENSIONS - newBox.w) / 2;
            newBox.y = BOARD_Y + (CELL_SIZE * DIMENSIONS - newBox.h) / 2;
            drawBoxWithBorder(renderer, newBox, {0, 0, 0, 255}, {200, 70, 70, 255});
            renderText(renderer, font, resultTxt, timeColor, newBox.x + (newBox.w - textW) / 2,
                       newBox.y + (newBox.h - textH) / 2);
        }
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_CloseFont(font);
    TTF_Quit();
    SDL_Quit();
    return EXIT_SUCCESS;
}
