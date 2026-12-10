#include <stdio.h>
#include <stdlib.h>
#include "game.h"

int main(){
    Type Types[18];
    Move *Moves = NULL;
    int moveCount = 0;
    Pokemon *Pokemons = NULL;
    int pokemonCount = 0;
    Player Player1, Player2;

    initialize(Types, &Moves, &moveCount, &Pokemons, &pokemonCount, &Player1, &Player2);

    game(&Player1, &Player2, Moves, Pokemons);

    freeMemory(Moves, Pokemons);

    return 0;
}