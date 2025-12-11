#include <genesis.h>
#include "commons.h"
#include "options.h"
#include "catgirl1.h"

//Sprite *asprites[6];

u16 palette[64];
u16 ind;

void commandFunction();
void unhandleSprite();
void clearScreen3();
void insertSprite();

void titleScreen()
{
    ind = 0;

    // Disable interrupts when accessing VDP
    SYS_disableInts();
    VDP_resetScreen();
    VDP_setPaletteColors(0, palette_black, 64);
    //VDP_setPaletteColors(0, palette_gray, 16);
        // reset palettes
    ind = TILE_USERINDEX;
    // Load images
    VDP_drawImageEx(PLAN_A, &title_image, TILE_ATTR_FULL(PAL1, FALSE, FALSE, FALSE, ind), 7, 2, FALSE, TRUE);
    ind += title_image.tileset->numTile;

    // Prepare palettes
    memcpy(&palette[16], title_image.palette->data, 16 * 2);
    VDP_setPalette(0, title_image.palette->data);

    //VDP process done - re-enable interrupts
    SYS_enableInts();
    VDP_fadeIn(0, (2 * 16) - 1, palette, 1, FALSE);

    VDP_drawText("Start", 17, 22);
    VDP_drawText("Options", 17, 24);
}

void optionState()
{
    ind = 0;

    if(options == 1)
    {
        blackScreen();
        options = 2;
    }
    if(options == 3)
    {
        clearScreen3();
        VDP_drawText("Sound", 17, 6);
        VDP_drawText("Controls", 17, 8);
        VDP_drawText("Return", 17, 10);
        VDP_waitVSync();
    }
    if(options == 9)
    {
        clearScreen3();
        //Draw text for enable / disable sound
        VDP_drawText("Sound off", 17, 6);
        //VDP_drawText("Return", 17, 10); // Return to options screen 3
        VDP_drawText("Return", 17, 8);
    }
    if(options == 10)
    {
        clearScreen3();
        //Display text for control functions assignet to buttons
        VDP_drawText("Change Controls", 17, 6);
        VDP_drawText("Test Controls", 17, 8);
        VDP_drawText("Return", 17, 10); // Return to options screen 3
    }
    if(options == 6)
    {
        options = 0;
        titleScreen();
    }
}

void blackScreen()
{
    SYS_disableInts();
    VDP_resetScreen();
    ind = TILE_USERINDEX;
    memcpy(&palette[32], blackscreen_image.palette->data, 16 * 2);
    VDP_setPalette(2, blackscreen_image.palette->data);
    VDP_drawImageEx(PLAN_A, &blackscreen_image, TILE_ATTR_FULL(PAL2, FALSE, FALSE, FALSE, ind), 7, 4, FALSE, TRUE);
    ind += blackscreen_image.tileset->numTile;
    SYS_enableInts();
}

void gameScreen()
{
    SYS_disableInts();
    VDP_setPaletteColors(0, palette_black, 64);
    VDP_drawImageEx(PLAN_A, &fgtile_image, TILE_ATTR_FULL(PAL0, FALSE, FALSE, FALSE, ind), 0, 0, FALSE, TRUE);
    ind += fgtile_image.tileset->numTile;
    VDP_drawImageEx(PLAN_B, &bgtile_image, TILE_ATTR_FULL(PAL3, FALSE, FALSE, FALSE, ind), 0, 0, FALSE, TRUE);
    ind += bgtile_image.tileset->numTile;

    // Prepare palettes
    memcpy(&palette[0], fgtile_image.palette->data, 16 * 2);
    VDP_setPalette(0, fgtile_image.palette->data);
    memcpy(&palette[48], bgtile_image.palette->data, 16 * 2);
    VDP_setPalette(3, bgtile_image.palette->data);
    SYS_enableInts();
    VDP_fadeIn(0, (2 * 16) - 1, palette, 1, FALSE);
}

void clearScreen3()
{
    //Clear the text from options screen 3
    VDP_clearText(17, 6, 8);
    VDP_clearText(17, 8, 8);
    VDP_clearText(17, 10, 8);
}
