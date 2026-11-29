#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"

FILE *file;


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
        strcpy(NoneType->effects[j].defName, "None");
        NoneType->effects[j].multiplier = 1.0;
    }

    fclose(file);
}
