#include <stdio.h>
#include <stdlib.h>
#include "game.h"

int calculateDistance(Position p1, Position p2){
    int distance;

    distance = abs(p1.x - p2.x) + abs(p1.y - p2.y);

    return distance;
}

void printBoard(Player Player1, Player Player2){
    char board[10][10];
    int i, j;

    Pokemon pokemon1;
    Pokemon pokemon2;

    pokemon1 = Player1.Pokemons[Player1.currentIndex - 1];
    pokemon2 = Player2.Pokemons[Player2.currentIndex - 1];

    for (i = 0; i < 10; i++){
        for (j = 0; j < 10; j++){
            board[i][j] = '.';
        }
    }

    board[Player1.position.y][Player1.position.x] = '1';
    board[Player2.position.y][Player2.position.x] = '2';

    printf("    0 1 2 3 4 5 6 7 8 9\n");

    for (i = 0; i < 10; i++){
        printf("%2d  ", i);

        for (j = 0; j < 10; j++){
            printf("%c ", board[i][j]);
        }

        printf("\n");
    }

    printf("\n1: %s HP %d/%d (%d,%d)\n",
           pokemon1.name, pokemon1.currentHP, pokemon1.maxHP,
           Player1.position.x, Player1.position.y);

    printf("2: %s HP %d/%d (%d,%d)\n",
           pokemon2.name, pokemon2.currentHP, pokemon2.maxHP,
           Player2.position.x, Player2.position.y);

    printf("Distance: %d\n",
           calculateDistance(Player1.position, Player2.position));
}