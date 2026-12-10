#ifndef GAME_H
#define GAME_H

#define NAME_LENGTH 50
#define TYPE_NAME_LENGTH 20
#define ROUND_SUMMARY_LENGTH 200

typedef struct {
    char atkName[TYPE_NAME_LENGTH];
    char defName[TYPE_NAME_LENGTH];
    double multiplier;
} TypeEffect;

typedef struct {
    char name[TYPE_NAME_LENGTH];
    TypeEffect effects[19];
} Type;

typedef enum {
    PHYSICAL,
    SPECIAL
} MoveCategory;

typedef struct {
    char name[NAME_LENGTH];
    Type type;
    MoveCategory category;
    int power;
    int range;
} Move;

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    char name[NAME_LENGTH];
    Type types[2];
    int maxHP;
    int currentHP;
    int attack;
    int defense;
    int spAtk;
    int spDef;
    int speed;
    Move moves[4];
} Pokemon;

typedef struct {
    char name[NAME_LENGTH];
    Pokemon Pokemons[6];
    int currentIndex;
    Position position;
} Player;

typedef struct {
    int roundNumber;
    char summary[ROUND_SUMMARY_LENGTH];
} RoundLog;

void initializeTypes(Type Types[18], Type *NoneType);

void initializeMoves(Move **Moves, int *moveCount, Type Types[18]);

void initializePokemons(Pokemon **Pokemons, int *pokemonCount, Type Types[18], Type *NoneType, Move *Moves, int moveCount);

void initialize(Type Types[18], Move **Moves, int *moveCount, Pokemon **Pokemons, int *pokemonCount, Player *Player1, Player *Player2);

int calculateDistance(Position p1, Position p2);

void printBoard(Player Player1, Player Player2);

void matchRound(Player *Player1, Player *Player2, RoundLog *log, int roundNumber);

void applyDamage(Player *Player1, Player *Player2, int action1, int action2, int moveIndex1, int moveIndex2, RoundLog *log);

void game(Player *Player1, Player *Player2, Move *Moves, Pokemon *Pokemons);

void freeMemory(Move *Moves, Pokemon *Pokemons);

#endif