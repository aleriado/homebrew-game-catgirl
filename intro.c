#include <genesis.h>
#include "gfx.h"
#include "sprite.h"
#include "sprites.h"

void introScreens() //The intro was the first thing coded ,no reason to change it since it works
{
	// Define variables
    u16 ANIM_LOGO = 0;
    u16 ANIM_CATG = 0;
    s16 posx = 111; //0x6F (Hex)
    s16 posy = 88; //0x58 (Hex)
    u16 palette[64];
    u16 ind = 0;
    int counter = 0;

	// Disable interrupts when accessing VDP
    SYS_disableInts();
    // Initialization
    VDP_setScreenWidth320();
	VDP_setScreenHeight240();
	// Init sprites engine
    SPR_init(16,256,256);

    // Init logo sprite
    ind = TILE_USERINDEX;

    sprites[0] = SPR_addSprite(&sega_logo_sprite, posx, posy, TILE_ATTR(PAL0, TRUE, FALSE, FALSE));
	sprites[1] = SPR_addSprite(&catgirl_sprite, posx-40, posy-24, TILE_ATTR(PAL2, TRUE, FALSE, FALSE));
    //SPR_update(sprites, 1);
	// Prepare palettes
	memcpy(&palette[0], sega_logo_sprite.palette->data, 16 * 2);
	VDP_setPalette(0, sega_logo_sprite.palette->data);
	
	memcpy(&palette[32], catgirl_sprite.palette->data, 16 * 2);
	VDP_setPalette(2, catgirl_sprite.palette->data);
	//Animation
	SPR_setAnim(sprites[0], ANIM_LOGO);
	SPR_setAnim(sprites[1], ANIM_CATG);

	// VDP process done, re enable interrupts
	SYS_enableInts();

    while(counter <= 31) //SEGA logo intro animation plays
    {
		SPR_nextFrame(sprites[0]);
        SPR_update();
		//Wait for screen refresh
        VDP_waitVSync();
		counter++;
    }
	counter = 0;
	while(counter <= 70) //SEGA logo intro animation stops
    {
		//Wait for screen refresh
        VDP_waitVSync();
		counter++;
    }
	counter = 0;
	//Can we disappear the sega logo sprite?
	//sprites[0] = SPR_addSprite(&sega_logo_sprite, posx, posy, TILE_ATTR(PAL0, TRUE, FALSE, FALSE));
	SPR_setVisibility(sprites[0], HIDDEN);
	SPR_setVisibility(sprites[1], HIDDEN);
	while(counter <= 50) //Disappear the SEGA logo sprite - Show black screen
    {
		SPR_update();
		//Wait for screen refresh
        VDP_waitVSync();
		counter++;
    }
	counter = 0;
	// Disable interrupts when accessing VDP
	SYS_disableInts();
	    // set all palette to black
    VDP_setPaletteColors(0, palette_black, 64);
	// Load images
    VDP_drawImageEx(PLAN_A, &spritesmind_image, TILE_ATTR_FULL(PAL1, FALSE, FALSE, FALSE, ind), 7, 4, FALSE, TRUE);
	ind += spritesmind_image.tileset->numTile;
    VDP_drawImageEx(PLAN_A, &hikdev_image, TILE_ATTR_FULL(PAL0, FALSE, FALSE, FALSE, ind), 8, 14, FALSE, TRUE);
    ind += hikdev_image.tileset->numTile;
	
	// Prepare palettes
	memcpy(&palette[0], hikdev_image.palette->data, 16 * 2);
	//VDP_setPalette(0, hikdev_image.palette->data);
    memcpy(&palette[16], spritesmind_image.palette->data, 16 * 2);
	//VDP_setPalette(1, spritesmind_image.palette->data);

    //VDP process done - re-enable interrupts
    SYS_enableInts();

	// fade in
    VDP_fadeIn(0, (2 * 16) - 1, palette, 32, FALSE);
	
	while(counter <= 120) //Disappear the SEGA logo sprite - Show black screen
    {
		SPR_update();
		//Wait for screen refresh
        VDP_waitVSync();
		counter++;
    }
	
	// fade out
    VDP_fadeOut(0, (4 * 16) - 1, 32, FALSE);
	
	while(counter <= 50) //Show black screen
    {
		SPR_update();
		//Wait for screen refresh
        VDP_waitVSync();
		counter++;
    }
	
	// Disable interrupts when accessing VDP
    SYS_disableInts();
	VDP_resetScreen();
        // reset palettes
    VDP_setPaletteColors(0, palette_black, 64);
	// Load images
    VDP_drawImageEx(PLAN_A, &agdg_image, TILE_ATTR_FULL(PAL0, FALSE, FALSE, FALSE, ind), 13, 5, FALSE, TRUE);
    ind += agdg_image.tileset->numTile;
	
	// Prepare palettes
	memcpy(&palette[0], agdg_image.palette->data, 16 * 2);

    //VDP process done - re-enable interrupts
    SYS_enableInts();
	
		// fade in
    VDP_fadeIn(0, (2 * 16) - 1, palette, 32, FALSE);
	
	while(counter <= 300) //Fade in
    {
		//Wait for screen refresh
        VDP_waitVSync();
		counter++;
    }
	
	// fade out
    VDP_fadeOut(0, (4 * 16) - 1, 32, FALSE);
	
	while(counter <= 200) //Show black screen
    {
		//Wait for screen refresh
        VDP_waitVSync();
		counter++;
    }
    
    SYS_disableInts();
    VDP_resetScreen();
    SYS_enableInts();
}
