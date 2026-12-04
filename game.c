#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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


void matchRound(Player *Player1, Player *Player2, RoundLog *log, int roundNumber){
    int action1, action2;
    int moveIndex1 = 0, moveIndex2 = 0;
    int switchIndex1 = 0, switchIndex2 = 0;
    int i, nextIndex;
    Position target1, target2;
    Pokemon *pokemon1, *pokemon2;

    printBoard(*Player1, *Player2); // display the board

    printf("\n%s, choose your action:\n", Player1->name); //get player1 action
    printf("1 - Attack\n");
    printf("2 - Change Pokemon\n");
    printf("3 - Move\n");
    printf("Your choice: ");
    scanf("%d", &action1);

    while (action1 < 1 || action1 > 3) {
        printf("Invalid choice. Please enter 1, 2 or 3: ");
        scanf("%d", &action1);
    }

    printf("\n%s, choose your action:\n", Player2->name); //get player2 action
    printf("1 - Attack\n");
    printf("2 - Change Pokemon\n");
    printf("3 - Move\n");
    printf("Your choice: ");
    scanf("%d", &action2);

    while (action2 < 1 || action2 > 3) {
        printf("Invalid choice. Please enter 1, 2 or 3: ");
        scanf("%d", &action2);
    }

    //get player1 input
    if (action1 == 1) {
        pokemon1 = &Player1->Pokemons[Player1->currentIndex - 1];

        printf("\nAvailable moves:\n");

        for (i = 0; i < 4; i++) {
            printf("%d - %s (range %d)\n",
                   i + 1, pokemon1->moves[i].name,
                   pokemon1->moves[i].range);
        }

        printf("Please select a move (1-4): ");
        scanf("%d", &moveIndex1);

        while (moveIndex1 < 1 || moveIndex1 > 4) {
            printf("Invalid choice. Please select a move (1-4): ");
            scanf("%d", &moveIndex1);
        }
    }
    else if (action1 == 2) {
        printf("\nAvailable Pokemon:\n");

        for (i = 0; i < 6; i++) {
            if (Player1->Pokemons[i].currentHP > 0) {
                printf("%d - %s\n", i + 1, Player1->Pokemons[i].name);
            }
        }

        printf("Please select a Pokemon (1-6): ");
        scanf("%d", &switchIndex1);

        while (switchIndex1 < 1 || switchIndex1 > 6 ||
               Player1->Pokemons[switchIndex1 - 1].currentHP <= 0) {
            printf("Invalid choice. Please select an available Pokemon: ");
            scanf("%d", &switchIndex1);
        }
    }
    else if (action1 == 3) {
        printf("Please enter target x and y: ");
        scanf("%d %d", &target1.x, &target1.y);

        while (target1.x < 0 || target1.x > 9 ||
               target1.y < 0 || target1.y > 9 ||
               (target1.x == Player2->position.x &&
                target1.y == Player2->position.y) ||
               calculateDistance(target1, Player1->position) < 1 ||
               calculateDistance(target1, Player1->position) > 3) {

            printf("Invalid position. Enter target x and y again: ");
            scanf("%d %d", &target1.x, &target1.y);
        }
    }

    //get player2 input
    if (action2 == 1) {
        pokemon2 = &Player2->Pokemons[Player2->currentIndex - 1];

        printf("\nAvailable moves:\n");

        for (i = 0; i < 4; i++) {
            printf("%d - %s (range %d)\n",
                   i + 1, pokemon2->moves[i].name,
                   pokemon2->moves[i].range);
        }

        printf("Please select a move (1-4): ");
        scanf("%d", &moveIndex2);

        while (moveIndex2 < 1 || moveIndex2 > 4) {
            printf("Invalid choice. Please select a move (1-4): ");
            scanf("%d", &moveIndex2);
        }
    }
    else if (action2 == 2) {
        printf("\nAvailable Pokemon:\n");

        for (i = 0; i < 6; i++) {
            if (Player2->Pokemons[i].currentHP > 0) {
                printf("%d - %s\n", i + 1, Player2->Pokemons[i].name);
            }
        }

        printf("Please select a Pokemon (1-6): ");
        scanf("%d", &switchIndex2);

        while (switchIndex2 < 1 || switchIndex2 > 6 ||
               Player2->Pokemons[switchIndex2 - 1].currentHP <= 0) {
            printf("Invalid choice. Please select an available Pokemon: ");
            scanf("%d", &switchIndex2);
        }
    }
    else if (action2 == 3) {
        printf("Please enter target x and y: ");
        scanf("%d %d", &target2.x, &target2.y);

        while (target2.x < 0 || target2.x > 9 ||
               target2.y < 0 || target2.y > 9 ||
               (target2.x == Player1->position.x &&
                target2.y == Player1->position.y) ||
               calculateDistance(target2, Player2->position) < 1 ||
               calculateDistance(target2, Player2->position) > 3) {

            printf("Invalid position. Enter target x and y again: ");
            scanf("%d %d", &target2.x, &target2.y);
        }
    }

    if (action1 == 2) { //switching pokemon
        Player1->currentIndex = switchIndex1;
    }

    if (action2 == 2) {
        Player2->currentIndex = switchIndex2;
    }

    pokemon1 = &Player1->Pokemons[Player1->currentIndex - 1]; //get current pokemon
    pokemon2 = &Player2->Pokemons[Player2->currentIndex - 1];

    if (action1 == 3 && action2 == 3) { //apply movement
        if (pokemon1->speed >= pokemon2->speed) {
            Player1->position = target1;

            if (target2.x == Player1->position.x &&
                target2.y == Player1->position.y) {
                printf("\nPlayer 2's movement was cancelled.\n");
            }
            else {
                Player2->position = target2;
            }
        }
        else {
            Player2->position = target2;

            if (target1.x == Player2->position.x &&
                target1.y == Player2->position.y) {
                printf("\nPlayer 1's movement was cancelled.\n");
            }
            else {
                Player1->position = target1;
            }
        }
    }
    else if (action1 == 3) {
        Player1->position = target1;
    }
    else if (action2 == 3) {
        Player2->position = target2;
    }

    applyDamage(Player1, Player2, action1, action2, //apply attacks
                moveIndex1, moveIndex2);

    if (Player1->Pokemons[Player1->currentIndex - 1].currentHP <= 0) { //switch if poke died
        for (i = 1; i <= 6; i++) {
            nextIndex = (Player1->currentIndex - 1 + i) % 6;

            if (Player1->Pokemons[nextIndex].currentHP > 0) {
                Player1->currentIndex = nextIndex + 1;
                break;
            }
        }
    }

    if (Player2->Pokemons[Player2->currentIndex - 1].currentHP <= 0) { //switch if poke died
        for (i = 1; i <= 6; i++) {
            nextIndex = (Player2->currentIndex - 1 + i) % 6;

            if (Player2->Pokemons[nextIndex].currentHP > 0) {
                Player2->currentIndex = nextIndex + 1;
                break;
            }
        }
    }

    log->roundNumber = roundNumber; //fill the round log
    strcpy(log->summary, "Round completed. Actions are shown above.");
}

void applyDamage(Player *Player1, Player *Player2, int action1, int action2, int moveIndex1, int moveIndex2){
    Pokemon *pokemon1, *pokemon2;
    Pokemon *attacker, *defender;
    Move *move;

    int firstPlayer;
    int attackerAction, attackerMoveIndex;
    int i, j, distance, damage;

    double attackStat, defenseStat;
    double typeEffect1, typeEffect2, stab;
    double damageAmount;

    pokemon1 = &Player1->Pokemons[Player1->currentIndex - 1];
    pokemon2 = &Player2->Pokemons[Player2->currentIndex - 1];

    if (pokemon1->speed >= pokemon2->speed) {
        firstPlayer = 1;
    }
    else {
        firstPlayer = 2;
    }

    for (i = 0; i < 2; i++) {

        if ((i == 0 && firstPlayer == 1) || (i == 1 && firstPlayer == 2)) {

            attacker = pokemon1;
            defender = pokemon2;
            attackerAction = action1;
            attackerMoveIndex = moveIndex1;
        }
        else {
            attacker = pokemon2;
            defender = pokemon1;
            attackerAction = action2;
            attackerMoveIndex = moveIndex2;
        }

        if (attackerAction != 1) {
            continue;
        }

        if (attacker->currentHP <= 0 || defender->currentHP <= 0) {
            continue;
        }

        move = &attacker->moves[attackerMoveIndex - 1];

        distance = calculateDistance(Player1->position, Player2->position);

        if (distance > move->range) {
            printf("\n%s is out of range! (distance %d, range %d)\n",
                   move->name, distance, move->range);
            continue;
        }

        if (move->category == PHYSICAL) {
            attackStat = attacker->attack;
            defenseStat = defender->defense;
        }
        else {
            attackStat = attacker->spAtk;
            defenseStat = defender->spDef;
        }

        typeEffect1 = 1.0;

        for (j = 0; j < 19; j++) {
            if (strcmp(move->type.effects[j].defName, defender->types[0].name) == 0) {
                typeEffect1 = move->type.effects[j].multiplier;
                break;
            }
        }

        typeEffect2 = 1.0;

        for (j = 0; j < 19; j++) {
            if (strcmp(move->type.effects[j].defName, defender->types[1].name) == 0) {
                typeEffect2 = move->type.effects[j].multiplier;
                break;
            }
        }

        stab = 1.0;

        if (strcmp(move->type.name, attacker->types[0].name) == 0 ||
            strcmp(move->type.name, attacker->types[1].name) == 0) {
            stab = 1.5;
        }

        damageAmount = move->power * (attackStat / defenseStat)* typeEffect1 * typeEffect2 * stab;

        damage = (int)damageAmount;

        defender->currentHP -= damage;

        printf("\n%s used %s and dealt %d damage to %s!\n",
               attacker->name, move->name, damage, defender->name);

        printf("%s HP: %d/%d\n",
               defender->name, defender->currentHP, defender->maxHP);
    }
}
