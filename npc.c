#include <genesis.h>
#include "commons.h"
#include "options.h"
#include "catgirl1.h"
#include "sprite.h"
#include "input.h"
#include "npc.h"

fix32 bposx = FIX32(390); //bubble x pos
fix32 bposy = FIX32(118); //bubble y pos
fix32 b2posx = FIX32(390); //bubble 2 x pos
fix32 b2posy = FIX32(118); //bubble 2 y pos
fix32 b3posx = FIX32(390); //bubble 3 x pos
fix32 b3posy = FIX32(118); //bubble 3 y pos
fix32 bgposx = FIX32(388); //bunnygirl x pos //380
fix32 bgposy = FIX32(102); //bunnygirl y pos

void bunnygirlSprite()
{

    SYS_disableInts();

    gsprites[3] = SPR_addSprite(&bgirlb_sprite, fix32ToInt(bgposx), fix32ToInt(bgposy), TILE_ATTR(PAL2, TRUE, FALSE, 0));
    gsprites[4] = SPR_addSprite(&bubble_sprite, fix32ToInt(bposx), fix32ToInt(bposy), TILE_ATTR(PAL0, TRUE, FALSE, 0));
    gsprites[5] = SPR_addSprite(&bubble_sprite, fix32ToInt(b2posx), fix32ToInt(b2posy), TILE_ATTR(PAL0, TRUE, FALSE, 0));
    gsprites[6] = SPR_addSprite(&bubble_sprite, fix32ToInt(b3posx), fix32ToInt(b3posy), TILE_ATTR(PAL0, TRUE, FALSE, 0));

    SYS_enableInts();
}

void bubble1() //Creates a bubble that slowly drifts
{
    if(bposx > FIX32(360))
    {
        bposx += FIX32(-0.8);
        bposy += FIX32(-0.2);
    }
    if(bposx < FIX32(360) && bposx >= FIX32(300))
    {
        bposx += FIX32(-0.5);
        bposy += FIX32(0.1);
    }
    if(bposy < FIX32(10)|| bposx < FIX32(100) || bposy > FIX32(200))//
    {
        bposy = FIX32(118);
        bposx = FIX32(390);
    }
    if(bposx < FIX32(300) && bposx >= FIX32(200))
    {
        bposx += FIX32(-0.4);
        bposy += FIX32(-0.2);
    }
    if(bposx < FIX32(200) && bposx >= FIX32(100))
    {
        bposx += FIX32(-0.4);
        bposy += FIX32(0.1);
    }
}

void bubble2() //Creates a bubble that slowly drifts
{
    if(b2posx > FIX32(360))
    {
        b2posx += FIX32(-0.6);
        b2posy += FIX32(-0.2);
    }
    if(b2posx < FIX32(360) && b2posx >= FIX32(300))
    {
        b2posx += FIX32(-0.4);
        b2posy += FIX32(0.1);
    }
    if(b2posy < FIX32(10)|| b2posx < FIX32(100) || b2posy > FIX32(200))//
    {
        b2posy = FIX32(118);
        b2posx = FIX32(390);
    }
    if(b2posx < FIX32(300) && b2posx >= FIX32(250))
    {
        b2posx += FIX32(-0.4);
        b2posy += FIX32(0.2);
    }
    if(b2posx < FIX32(250) && b2posx >= FIX32(200))
    {
        b2posx += FIX32(-0.4);
        b2posy += FIX32(-0.1);
    }
    if(b2posx < FIX32(200) && b2posx >= FIX32(100))
    {
        b2posx += FIX32(-0.4);
        b2posy += FIX32(0.1);
    }
}

void bubble3() //Creates a bubble that slowly drifts
{
    if(b3posx > FIX32(360))
    {
        b3posx += FIX32(-0.7);
        b3posy += FIX32(-0.1);
    }
    if(b3posx < FIX32(360) && b3posx >= FIX32(300))
    {
        b3posx += FIX32(-0.4);
        b3posy += FIX32(0.1);
    }
    if(b3posy < FIX32(10)|| b3posx < FIX32(100) || b3posy > FIX32(200))//
    {
        b3posy = FIX32(118);
        b3posx = FIX32(390);
    }
    if(b3posx < FIX32(300) && b3posx >= FIX32(250))
    {
        b3posx += FIX32(-0.4);
        b3posy += FIX32(-0.1);
    }
    if(b3posx < FIX32(250) && b3posx >= FIX32(200))
    {
        b3posx += FIX32(-0.3);
        b3posy += FIX32(0.1);
    }
    if(b3posx < FIX32(200) && b3posx >= FIX32(100))
    {
        b3posx += FIX32(-0.3);
        b3posy += FIX32(-0.1);
    }
}
