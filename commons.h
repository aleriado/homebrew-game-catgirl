#ifndef COMMONS_H
#define COMMONS_H

#include <genesis.h>
#include "gfx.h"
#include "sprite.h"

#define TILE1	1
#define TILE2	2
#define TILE3	3
#define TILE4	4
#define TILE5	5
#define TILE6	6
#define TILE7	7
#define TILE8	8
#define TILE9	9
#define TILEA	10
#define TILEB	11
#define TILEC	12
#define TILED	13
#define TILEE	14
#define TILEF	15
#define TILE10	16

    s16 posx;
    s16 posy;
    //u16 palette[64];
    //u16 ind;
    int counter;

void titleScreen();
void optionState();
void blackScreen();
void gameScreen();

#endif
