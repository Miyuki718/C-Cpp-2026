//
// Created by songy on 2026/11/11.
//

#include "game.h"
#include "board.h"
#include "rules.h"
#include "common.h"

void initGame(Game *game, GameMode mode, AIDifficulty difficulty) {
    initBoard(game->board);
    game->currentPlayer = BLACK;
    game->status = GAME_PLAYING;
    game->mode = mode;
    game->difficulty = difficulty;
    game->moveCount = 0;
}

int gamePlayMove(Game *game, Move move) {
    if (game->status != GAME_PLAYING) {
        return 0;
    }

    if (!placeStone(game->board, move.row, move.col, game->currentPlayer)) {
        return 0;
    }

    game->moveCount++;

    game->lastMove = move;

    if (checkWin(game->board, move.row, move.col, game->currentPlayer)) {
        if (game->currentPlayer == BLACK) {
            game->status = GAME_BLACK_WIN;
        } else {
            game->status = GAME_WHITE_WIN;
        }
    }

    if (game->moveCount == MAX_MOVES) {
        game->status = GAME_DRAW;
    }

    switchPlayer(game);

    return 1;
}

void switchPlayer(Game *game) {
    game->currentPlayer = (game->currentPlayer == BLACK) ? WHITE: BLACK;
}

int isGameOver(const Game *game) {
    return game->status != GAME_PLAYING;
}