#ifndef NPC_H
#define NPC_H

#include <genesis.h>
#include "sprite.h"
#include "catgirl1.h"

extern fix32 bposx; //bubble x pos
extern fix32 bposy; //bubble y pos
extern fix32 b2posx; //bubble 2 x pos
extern fix32 b2posy; //bubble 2 y pos
extern fix32 b3posx; //bubble 3 x pos
extern fix32 b3posy; //bubble 3 y pos
extern fix32 bgposx; //bunnygirl x pos //380
extern fix32 bgposy; //bunnygirl y pos

void bunnygirlSprite();
void bubble1();
void bubble2();
void bubble3();

#endif //NPC_H
