#ifndef CATGIRL_H
#define CATGIRL_H

#include <genesis.h>
#include "sprite.h"

Sprite *gsprites[20];

#define CATGIRL_WU		0 //Walk
#define CATGIRL_W		1
#define CATGIRL_WD		2
#define CATGIRL_NULL	3 //Stand
#define CATGIRL_U		4 //Aim
#define CATGIRL_SU		5
#define CATGIRL_S		6
#define CATGIRL_SD		7
#define CATGIRL_D		8
#define CATGIRL_AU		9 //In the air / falling
#define CATGIRL_ASU		10
#define CATGIRL_AS		11
#define CATGIRL_ASD		12
#define CATGIRL_AD		13

#define SQUIRT_U		0
#define SQUIRT_SU   	1
#define SQUIRT_SU2		2
#define SQUIRT_S		3
#define SQUIRT_SD		4
#define SQUIRT_SD2		5
#define SQUIRT_D		6

#define SQUIRT2_U		0
#define SQUIRT2_SU   	1
#define SQUIRT2_S		2
#define SQUIRT2_SD		3
#define SQUIRT2_D		4

#define MAX_SPEED       FIX32(8)
#define RUN_SPEED       FIX32(6)
#define BRAKE_SPEED     FIX32(2)

#define JUMP_SPEED      FIX32(-6)
#define GRAVITY         FIX32(0.4)
#define ACCEL           FIX32(0.08)
#define DE_ACCEL        FIX32(1.2)

#define MIN_POSX        FIX32(1)
#define MAX_POSX        FIX32(400)
#define MAX_POSY        FIX32(110)

extern u16 frame;
extern u8 facingleft;
extern fix32 pos1x;
extern fix32 pos1y;
extern fix32 movx;
extern fix32 movy;
extern fix32 countr;

void catgirlSprite();
void updatePhysics();
void updateCamera(fix32 x, fix32 y);
void insertSprite();
void flipSprite();

#endif //CATGIRL_H
