#ifndef CONFIG_H
#define CONFIG_H

#include "raylib.h"
#include "raygui.h"

#include <string.h>
#include <stdbool.h>
#include <stdio.h>

#define NUM_ITENS   6
#define TEXT_LENGHT 16

#define REDISH (Color){179, 72, 72, 255}

typedef struct {
    bool cbx_status[NUM_ITENS]; 
    bool enter_status[NUM_ITENS]; 
    char itens[NUM_ITENS][TEXT_LENGHT];
}List;

#endif