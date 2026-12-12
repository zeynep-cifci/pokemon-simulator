#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"
#include <time.h>

void initializeTypes(Type Types[18], Type *NoneType){
    FILE *file;
    int i, j;
    char line[100];

    file = fopen("types.txt", "r");

    if (file == NULL){
        printf("Error: Could not open types.txt\n");
        exit(1);
    }

    for (i = 0; i < 18; i++){
        fgets(line, sizeof(line), file);
        sscanf(line, "%19s", Types[i].name);

        for (j = 0; j < 18; j++){
            fgets(line, sizeof(line), file);

            sscanf(line, "%19s %lf",
                   Types[i].effects[j].defName,
                   &Types[i].effects[j].multiplier);

            strcpy(Types[i].effects[j].atkName, Types[i].name);
        }

        strcpy(Types[i].effects[18].atkName, Types[i].name);
        strcpy(Types[i].effects[18].defName, "None");
        Types[i].effects[18].multiplier = 1.0;
    }

    strcpy(NoneType->name, "None");

    for (j = 0; j < 19; j++){
        strcpy(NoneType->effects[j].atkName, "None");

        if (j < 18){
            strcpy(NoneType->effects[j].defName, Types[j].name);
        }
        else{
            strcpy(NoneType->effects[j].defName, "None");
        }

        NoneType->effects[j].multiplier = 1.0;
    }

    fclose(file);
}

void initializeMoves(Move **Moves, int *moveCount, Type Types[18]){
    FILE *file;
    int i, j;
    char line[100];
    char typeName[TYPE_NAME_LENGTH];
    char categoryName[20];
    double power;

    file = fopen("moves.txt", "r");

    if (file == NULL){
        printf("Error: Could not open moves.txt\n");
        exit(1);
    }

    *moveCount = 0;

    while (fgets(line, sizeof(line), file) != NULL){
        (*moveCount)++;
    }

    *Moves = malloc(*moveCount * sizeof(Move));

    if (*Moves == NULL){
        printf("Error: Memory allocation failed\n");
        fclose(file);
        exit(1);
    }

    rewind(file);

    for (i = 0; i < *moveCount; i++){
        fscanf(file, "%49s %19s %19s %lf",
               (*Moves)[i].name,
               typeName,
               categoryName,
               &power);

        (*Moves)[i].power = (int)power;

        for (j = 0; j < 18; j++){
            if (strcmp(typeName, Types[j].name) == 0){
                (*Moves)[i].type = Types[j];
                break;
            }
        }

        if (strcmp(categoryName, "Physical") == 0){
            (*Moves)[i].category = PHYSICAL;
            (*Moves)[i].range = 2;
        }
        else{
            (*Moves)[i].category = SPECIAL;
            (*Moves)[i].range = 4;
        }
    }

    fclose(file);
}

void initializePokemons(Pokemon **Pokemons, int *pokemonCount, Type Types[18], Type *NoneType, Move *Moves, int moveCount){
    FILE *file;
    int i, j, k;
    int duplicate;
    int selectedMoves[4];
    char line[100];
    char type1Name[TYPE_NAME_LENGTH];
    char type2Name[TYPE_NAME_LENGTH];

    file = fopen("pokemon.txt", "r");

    if (file == NULL){
        printf("Error: Could not open pokemon.txt\n");
        free(Moves);
        exit(1);
    }

    *pokemonCount = 0;

    while (fgets(line, sizeof(line), file) != NULL){
        (*pokemonCount)++;
    }

    *Pokemons = malloc(*pokemonCount * sizeof(Pokemon));

    if (*Pokemons == NULL){
        printf("Error: Memory allocation failed\n");
        fclose(file);
        free(Moves);
        exit(1);
    }

    rewind(file);

    for (i = 0; i < *pokemonCount; i++){
        fscanf(file, "%49s %19s %19s %d %d %d %d %d %d",
               (*Pokemons)[i].name,
               type1Name,
               type2Name,
               &(*Pokemons)[i].maxHP,
               &(*Pokemons)[i].attack,
               &(*Pokemons)[i].defense,
               &(*Pokemons)[i].spAtk,
               &(*Pokemons)[i].spDef,
               &(*Pokemons)[i].speed);

        (*Pokemons)[i].currentHP = (*Pokemons)[i].maxHP;

        for (j = 0; j < 18; j++){
            if (strcmp(type1Name, Types[j].name) == 0)
            {
                (*Pokemons)[i].types[0] = Types[j];
                break;
            }
        }

        if (strcmp(type2Name, "-") == 0){
            (*Pokemons)[i].types[1] = *NoneType;
        }
        else{
            for (j = 0; j < 18; j++){
                if (strcmp(type2Name, Types[j].name) == 0){
                    (*Pokemons)[i].types[1] = Types[j];
                    break;
                }
            }
        }

        for (j = 0; j < 4; j++){
            do{
                selectedMoves[j] = rand() % moveCount;
                duplicate = 0;

                for (k = 0; k < j; k++){
                    if (selectedMoves[j] == selectedMoves[k]){
                        duplicate = 1;
                    }
                }

            } while (duplicate == 1);

            (*Pokemons)[i].moves[j] = Moves[selectedMoves[j]];
        }
    }

    fclose(file);
}

void initialize(Type Types[18], Move **Moves, int *moveCount, Pokemon **Pokemons, int *pokemonCount, Player *Player1, Player *Player2){
    Type NoneType;
    Player *players[2];
    srand(time(NULL));
    int i, j, k;
    int randomIndex;
    int duplicate;

    initializeTypes(Types, &NoneType);

    initializeMoves(Moves, moveCount, Types);

    initializePokemons(Pokemons, pokemonCount, Types, &NoneType, *Moves, *moveCount);

    strcpy(Player1->name, "Player 1");
    strcpy(Player2->name, "Player 2");

    Player1->currentIndex = 1;
    Player2->currentIndex = 1;

    Player1->position.x = 0;
    Player1->position.y = 4;

    Player2->position.x = 9;
    Player2->position.y = 4;

    players[0] = Player1;
    players[1] = Player2;

    for (i = 0; i < 2; i++){
        for (j = 0; j < 6; j++){
            do{
                randomIndex = rand() % (*pokemonCount);
                duplicate = 0;

                for (k = 0; k < j; k++){
                    if (strcmp((*Pokemons)[randomIndex].name, players[i]->Pokemons[k].name) == 0 &&
                        strcmp((*Pokemons)[randomIndex].types[0].name, players[i]->Pokemons[k].types[0].name) == 0 &&
                        strcmp((*Pokemons)[randomIndex].types[1].name, players[i]->Pokemons[k].types[1].name) == 0)
                    {
                        duplicate = 1;
                        break;
                    }
                }

            } while (duplicate == 1);

            players[i]->Pokemons[j] = (*Pokemons)[randomIndex];
        }
    }
}