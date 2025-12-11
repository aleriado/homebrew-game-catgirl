#include <genesis.h>
#include "gfx.h"
#include "sprite.h"
#include "commons.h"
#include "options.h"
#include "input.h"
#include "catgirl1.h"
#include "npc.h"

//--At start the engine automatically does the following--//
//
//Sets default values for VDP register
//Cleans video RAM
//Loads 4 default palettes ; Grey, Red, Green and Blue
//Loads a default font for text print need
//Initializes input handling
//Resets sound and music
//Loads a default sound driver
//
//--------------------------------------------------------//

void handleInput(u16 joy, u16 changed, u16 state); //Joypad

//Funtions used from other files
void handleSprite(); //text.c (graphical menu text sprites & stuff)
void titlescreen(); //commons.c
void optionState(); //commons.c
void updateOptions(); //input.c
void handleText(); //input.c
void gameScreen(); //commons.c
void insertSprite(); //catgirl.c
void flipSprite(); //catgirl.c
void updatePhysics(); //catgirl.c
void introScreens(); //intro.c

int main( )
{
    //Clean game in case of soft reset
    VDP_init();
    VDP_resetScreen();
    gameflag=0;
    set=0;

    introScreens();

    titleScreen();

    //Initialize joypad
    JOY_init();
    JOY_setEventHandler( &handleInput ); //input.c

    // == Game Loop == //

	while(1)
    {
        if(gameflag == 1)
        {
            blackScreen();
            gameScreen();
            catgirlSprite();
            bunnygirlSprite();
            while(gameflag == 1)
            {
                 commandFunction();
                 updatePhysics();
                 insertSprite();
                 flipSprite();
                 SPR_update();
                 VDP_waitVSync();
            }
            set = 0;
        }
		//Wait for screen refresh
        updateOptions();
        optionState();
        handleSprite(); //
        if(textflag == 1)
        {
            handleText();
        }
        SPR_update();
        VDP_waitVSync();
    }
    return 0;
}
