#include "text.h" //Its called text because its the sprite for text selection
#include "variables.h"
#include "options.h"

Sprite *asprites[6];

void unhandleSprite();

void handleSprite()
{
    //u16 pal[64];

    SYS_disableInts();

    if(set == 0)
    {
        // Init sprites engine
        SPR_init(16,256,256);

        // Prepare palettes
        memcpy(&palette[32], soaker_sprite.palette->data, 16 * 2);
        VDP_setPalette(2, soaker_sprite.palette->data);

        asprites[0] = SPR_addSprite(&soaker_sprite, posx-8, posy-3, TILE_ATTR(PAL2, TRUE, FALSE, FALSE));
    }
    if(set == 0 && options == 10) //|| options == 5
    {
        ind = 0;
        ind = TILE_USERINDEX;

        // Prepare palettes
        memcpy(&palette[16], shoot_sprite.palette->data, 16 * 2);
        VDP_setPalette(1, shoot_sprite.palette->data);

        VDP_drawImageEx(PLAN_A, &s_shade_image, TILE_ATTR_FULL(PAL1, FALSE, FALSE, FALSE, ind), 3, 14, FALSE, TRUE);
        ind += s_shade_image.tileset->numTile;
        VDP_drawImageEx(PLAN_A, &a_shade_image, TILE_ATTR_FULL(PAL1, FALSE, FALSE, FALSE, ind), 17, 19, FALSE, TRUE);
        ind += a_shade_image.tileset->numTile;
        VDP_drawImageEx(PLAN_A, &j_shade_image, TILE_ATTR_FULL(PAL1, FALSE, FALSE, FALSE, ind), 29, 14, FALSE, TRUE);
        ind += j_shade_image.tileset->numTile;

        asprites[1] = SPR_addSprite(&shoot_sprite, 23, 116, TILE_ATTR(PAL1, TRUE, FALSE, FALSE));
        asprites[2] = SPR_addSprite(&aim_sprite, 136, 156, TILE_ATTR(PAL1, TRUE, FALSE, FALSE));
        asprites[3] = SPR_addSprite(&jump_sprite, 232, 115, TILE_ATTR(PAL1, TRUE, FALSE, FALSE));
        //asprites[4] = SPR_addSprite(&dynamic_sprite, 120, 96, TILE_ATTR(PAL1, TRUE, FALSE, FALSE));
    }
    set = 1;

    SPR_setPosition(asprites[0],posx-8, posy-3);

    if(options == 10)
    {
        SPR_setVisibility(asprites[1], HIDDEN);
        SPR_setVisibility(asprites[2], HIDDEN);
        SPR_setVisibility(asprites[3], HIDDEN);
        //SPR_setVisibility(asprites[4], HIDDEN);
    }
    SYS_enableInts();
}

void unhandleSprite()
{
    SPR_releaseSprite(asprites[0]);
    SPR_reset();
}
