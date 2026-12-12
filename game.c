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

int clearInputLine(void){
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF) {
    }

    return ch;
}

int matchRound(Player *Player1, Player *Player2, RoundLog *log, int roundNumber){
    int action1, action2;
    int moveIndex1 = 0, moveIndex2 = 0;
    int switchIndex1 = 0, switchIndex2 = 0;
    int i, nextIndex;
    Position target1, target2;
    Pokemon *pokemon1, *pokemon2;

    log->summary[0] = '\0';

    printBoard(*Player1, *Player2); // display the board

    printf("\n%s, choose your action:\n", Player1->name); //get player1 action
    printf("1 - Attack\n");
    printf("2 - Change Pokemon\n");
    printf("3 - Move\n");
    printf("Your choice: ");

    while (scanf("%d", &action1) != 1 ||
           action1 < 1 || action1 > 3) {

        if (clearInputLine() == EOF) {
            return 0;
        }

        printf("Invalid choice. Please enter 1, 2 or 3: ");
    }

    clearInputLine();

    printf("\n%s, choose your action:\n", Player2->name); //get player2 action
    printf("1 - Attack\n");
    printf("2 - Change Pokemon\n");
    printf("3 - Move\n");
    printf("Your choice: ");

    while (scanf("%d", &action2) != 1 ||
           action2 < 1 || action2 > 3) {

        if (clearInputLine() == EOF) {
            return 0;
        }

        printf("Invalid choice. Please enter 1, 2 or 3: ");
    }

    clearInputLine();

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

        while (scanf("%d", &moveIndex1) != 1 ||
               moveIndex1 < 1 || moveIndex1 > 4) {

            if (clearInputLine() == EOF) {
                return 0;
            }

            printf("Invalid choice. Please select a move (1-4): ");
        }

        clearInputLine();
    }
    else if (action1 == 2) {
        printf("\nAvailable Pokemon:\n");

        for (i = 0; i < 6; i++) {
            if (Player1->Pokemons[i].currentHP > 0) {
                printf("%d - %s\n", i + 1, Player1->Pokemons[i].name);
            }
        }

        printf("Please select a Pokemon (1-6): ");

        while (scanf("%d", &switchIndex1) != 1 ||
               switchIndex1 < 1 || switchIndex1 > 6 ||
               Player1->Pokemons[switchIndex1 - 1].currentHP <= 0) {

            if (clearInputLine() == EOF) {
                return 0;
            }

            printf("Invalid choice. Please select an available Pokemon: ");
        }

        clearInputLine();
    }
    else if (action1 == 3) {
        printf("Please enter target x and y: ");

        while (scanf("%d %d", &target1.x, &target1.y) != 2 ||
               target1.x < 0 || target1.x > 9 ||
               target1.y < 0 || target1.y > 9 ||
               (target1.x == Player2->position.x &&
                target1.y == Player2->position.y) ||
               calculateDistance(target1, Player1->position) < 1 ||
               calculateDistance(target1, Player1->position) > 3) {

            if (clearInputLine() == EOF) {
                return 0;
            }

            printf("Invalid position. Enter target x and y again: ");
        }

        clearInputLine();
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

        while (scanf("%d", &moveIndex2) != 1 ||
               moveIndex2 < 1 || moveIndex2 > 4) {

            if (clearInputLine() == EOF) {
                return 0;
            }

            printf("Invalid choice. Please select a move (1-4): ");
        }

        clearInputLine();
    }
    else if (action2 == 2) {
        printf("\nAvailable Pokemon:\n");

        for (i = 0; i < 6; i++) {
            if (Player2->Pokemons[i].currentHP > 0) {
                printf("%d - %s\n", i + 1, Player2->Pokemons[i].name);
            }
        }

        printf("Please select a Pokemon (1-6): ");

        while (scanf("%d", &switchIndex2) != 1 ||
               switchIndex2 < 1 || switchIndex2 > 6 ||
               Player2->Pokemons[switchIndex2 - 1].currentHP <= 0) {

            if (clearInputLine() == EOF) {
                return 0;
            }

            printf("Invalid choice. Please select an available Pokemon: ");
        }

        clearInputLine();
    }
    else if (action2 == 3) {
        printf("Please enter target x and y: ");

        while (scanf("%d %d", &target2.x, &target2.y) != 2 ||
               target2.x < 0 || target2.x > 9 ||
               target2.y < 0 || target2.y > 9 ||
               (target2.x == Player1->position.x &&
                target2.y == Player1->position.y) ||
               calculateDistance(target2, Player2->position) < 1 ||
               calculateDistance(target2, Player2->position) > 3) {

            if (clearInputLine() == EOF) {
                return 0;
            }

            printf("Invalid position. Enter target x and y again: ");
        }

        clearInputLine();
    }

    if (action1 == 2) {
    Player1->currentIndex = switchIndex1;

    sprintf(log->summary + strlen(log->summary),
            "P1 switched to %s. ",
            Player1->Pokemons[switchIndex1 - 1].name);
    }

    if (action2 == 2) {
    Player2->currentIndex = switchIndex2;

    sprintf(log->summary + strlen(log->summary),
            "P2 switched to %s. ",
            Player2->Pokemons[switchIndex2 - 1].name);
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

    if (action1 == 3) {
        if (Player1->position.x == target1.x &&
            Player1->position.y == target1.y) {

        sprintf(log->summary + strlen(log->summary),
                "%s moved to (%d,%d). ",
                pokemon1->name,
                Player1->position.x, Player1->position.y);
        }
        else {
        sprintf(log->summary + strlen(log->summary),
                "%s movement cancelled. ",
                pokemon1->name);
        }
    }

    if (action2 == 3) {
        if (Player2->position.x == target2.x &&
            Player2->position.y == target2.y) {

        sprintf(log->summary + strlen(log->summary),
                "%s moved to (%d,%d). ",
                pokemon2->name,
                Player2->position.x, Player2->position.y);
        }
        else {
            sprintf(log->summary + strlen(log->summary),
                "%s movement cancelled. ",
                pokemon2->name);
        }
    }

    applyDamage(Player1, Player2, action1, action2, //apply attacks
                moveIndex1, moveIndex2, log);

    if (Player1->Pokemons[Player1->currentIndex - 1].currentHP <= 0) { //switch if poke died
        sprintf(log->summary + strlen(log->summary), "%s fainted. ", pokemon1->name); //Saves the message in the battle history, displayed at the end of the game.
        printf("\n%s fainted!\n", pokemon1->name);

        for (i = 1; i <= 6; i++) {
            nextIndex = (Player1->currentIndex - 1 + i) % 6;

            if (Player1->Pokemons[nextIndex].currentHP > 0) {
                Player1->currentIndex = nextIndex + 1;

                sprintf(log->summary + strlen(log->summary), "P1 switched to %s. ",
                        Player1->Pokemons[nextIndex].name);

                printf("Player 1 switched to %s!\n",
                        Player1->Pokemons[nextIndex].name);
                break;
            }
        }
    }

    if (Player2->Pokemons[Player2->currentIndex - 1].currentHP <= 0) { //switch if poke died
        sprintf(log->summary + strlen(log->summary), "%s fainted. ", pokemon2->name);
        printf("\n%s fainted!\n", pokemon2->name);

        for (i = 1; i <= 6; i++) {
            nextIndex = (Player2->currentIndex - 1 + i) % 6;

            if (Player2->Pokemons[nextIndex].currentHP > 0) {
                Player2->currentIndex = nextIndex + 1;

                sprintf(log->summary + strlen(log->summary), "P2 switched to %s. ",
                        Player2->Pokemons[nextIndex].name);

                printf("Player 2 switched to %s!\n",
                        Player2->Pokemons[nextIndex].name);
                break;
            }
        }
    }

    log->roundNumber = roundNumber; //fill the round log
    return 1;
}

void applyDamage(Player *Player1, Player *Player2, int action1, int action2, int moveIndex1, int moveIndex2, RoundLog *log){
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

            sprintf(log->summary + strlen(log->summary), "%s used %s (out of range). ",
                    attacker->name, move->name);
                   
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

        sprintf(log->summary + strlen(log->summary), "%s used %s (%d damage). ",
                attacker->name, move->name, damage);

        printf("\n%s used %s and dealt %d damage to %s!\n",
               attacker->name, move->name, damage, defender->name);

        printf("%s HP: %d/%d\n",
               defender->name, defender->currentHP, defender->maxHP);
    }
}

void game(Player *Player1, Player *Player2, Move *Moves, Pokemon *Pokemons){
    RoundLog *history = NULL;
    RoundLog *temp;
    int roundNumber = 1;
    int i;
    int alive1, alive2;

    alive1 = 1;
    alive2 = 1;

    while (alive1 > 0 && alive2 > 0) {

        temp = realloc(history, roundNumber * sizeof(RoundLog));

        if (temp == NULL) {
            printf("Memory allocation failed.\n");
            free(history);
            freeMemory(Moves, Pokemons);
            exit(1);
        }

        history = temp;

        if (matchRound(Player1, Player2, &history[roundNumber - 1], roundNumber) == 0) {
            printf("\nInput ended. Game stopped.\n");
            free(history);
            return;
        }

        alive1 = 0;
        alive2 = 0;

        for (i = 0; i < 6; i++) {
            if (Player1->Pokemons[i].currentHP > 0) {
                alive1++;
            }

            if (Player2->Pokemons[i].currentHP > 0) {
                alive2++;
            }
        }

        roundNumber++;
    }

    if (alive1 > 0) {
        printf("\n%s wins!\n", Player1->name);
    }
    else {
        printf("\n%s wins!\n", Player2->name);
    }

    printf("\nBattle History:\n");

    for (i = 0; i < roundNumber - 1; i++) {
        printf("Round %d: %s\n",
               history[i].roundNumber,
               history[i].summary);
    }

    free(history);
}

void freeMemory(Move *Moves, Pokemon *Pokemons){
    free(Moves);
    free(Pokemons);
}