#ifndef HANDLE_INPUT_H
#define HANDLE_INPUT_H

//This is an include file for input interaction.

#include <genesis.h>

extern u16 a;
extern u16 b;
extern u16 c;
extern u16 jyp;
extern u16 btns;
extern u16 actions [4]; //Array
extern u16 aim;
extern u16 shoot;
extern u16 jump;
extern u8 facingleft;
extern u16 wposx;
extern u16 wposy;
extern u16 w2posx; //148
extern u16 w2posy; //100
extern s16 xorder;
extern s16 yorder;
extern u16 st;

void updateOptions();
void arrangeButtons();
void commandFunction();
void handleText();

#endif
