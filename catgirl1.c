#include <genesis.h>
#include "commons.h"
#include "options.h"
#include "catgirl1.h"
#include "sprite.h"
#include "input.h"
#include "npc.h"

u16 frame = 0;
fix32 camposx = -1;
fix32 camposy = -1;
fix32 pos1x = FIX32(108); //108
fix32 pos1y = FIX32(110); //100
fix32 box1x = FIX32(120);  //
fix32 box1y = FIX32(108);  //
fix32 box1c = FIX32(128);  //
fix32 bnd1x = FIX32(136);  //
fix32 bnd1y = FIX32(156);  //
fix32 movx = FIX32(0);
fix32 movy = FIX32(0);
fix32 ground = FIX32(156); //
u16 wposx = 148;
u16 wposy = 110;
u16 w2posx = 186; //148
u16 w2posy = 113; //100

void catgirlSprite()
{
    //u16 pal[64];

    SYS_disableInts();

    // Init sprites engine
    SPR_init(16,256,256);

    gsprites[0] = SPR_addSprite(&catg_sprite, fix32ToInt(pos1x - camposx), fix32ToInt(pos1y - camposy), TILE_ATTR(PAL2, TRUE, FALSE, 0));
    gsprites[1] = SPR_addSprite(&squirt_sprite, wposx, wposy, TILE_ATTR(PAL2, TRUE, FALSE, 0));
    gsprites[7] = SPR_addSprite(&squirt2_sprite, w2posx, w2posy, TILE_ATTR(PAL2, TRUE, FALSE, 0));

    // Prepare palettes
    memcpy(&palette[32], catg_sprite.palette->data, 16 * 2);
    VDP_setPalette(2, catg_sprite.palette->data);

    SPR_setVisibility(gsprites[1], HIDDEN);
    SPR_setVisibility(gsprites[7], HIDDEN);

    SYS_enableInts();
}

void updatePhysics()
{
    if(actions[0] == 0)
    {
        if (xorder > 0) //Left
        {
            movx += ACCEL;
            // going opposite side, quick breaking
            if (movx < 0) movx += ACCEL;

            if (movx >= MAX_SPEED) movx = MAX_SPEED;
        }
        else if (xorder < 0) //Right
        {
            movx -= ACCEL;
            // going opposite side, quick breaking
            if (movx > 0) movx -= ACCEL;

            if (movx <= -MAX_SPEED) movx = -MAX_SPEED;
        }
        else
        {
            if ((movx < FIX32(0.1)) && (movx > FIX32(-0.1)))
                movx = 0;
            else if ((movx < FIX32(0.3)) && (movx > FIX32(-0.3)))
                movx -= movx >> 2;
            else if ((movx < FIX32(1)) && (movx > FIX32(-1)))
                movx -= movx >> 3;
            else
                movx -= movx >> 4;
        }
    }
    else if(actions[0] == 1)
    {
        if ((movx < FIX32(0.1)) && (movx > FIX32(-0.1)))
            movx = 0;
        else if ((movx < FIX32(0.3)) && (movx > FIX32(-0.3)))
            movx -= movx >> 2;
        else if ((movx < FIX32(1)) && (movx > FIX32(-1)))
            movx -= movx >> 3;
        else
            movx -= movx >> 4;
    }

    //Simulate ground----------------------------

    if (box1c < FIX32(42))
    {
        ground = FIX32(168);
    }
    if (box1c > FIX32(41) && box1c < FIX32(49))
    {
        ground = FIX32(167);
    }
    if (box1c > FIX32(48) && box1c < FIX32(53))
    {
        ground = FIX32(166);
    }
    if (box1c > FIX32(52) && box1c < FIX32(56))
    {
        ground = FIX32(165);
    }
    if (box1c > FIX32(55) && box1c < FIX32(67))
    {
        ground = FIX32(164);
    }
    if (box1c > FIX32(66) && box1c < FIX32(83))
    {
        ground = FIX32(163);
    }
    if (box1c > FIX32(82) && box1c < FIX32(85))
    {
        ground = FIX32(164);
    }
    if (box1c == FIX32(85))
    {
        ground = FIX32(165);
    }
    if (box1c > FIX32(85) && box1c < FIX32(88))
    {
        ground = FIX32(166);
    }
    if (box1c > FIX32(87) && box1c < FIX32(90))
    {
        ground = FIX32(167);
    }
    if (box1c == FIX32(90))
    {
        ground = FIX32(168);
    }
    if (box1c > FIX32(90) && box1c < FIX32(93))
    {
        ground = FIX32(169);
    }
    if (box1c > FIX32(92) && box1c < FIX32(95))
    {
        ground = FIX32(170);
    }
    if (box1c > FIX32(94) && box1c < FIX32(97))
    {
        ground = FIX32(171);
    }
    if (box1c > FIX32(96) && box1c < FIX32(99))
    {
        ground = FIX32(172);
    }
    if (box1c > FIX32(98) && box1c < FIX32(101))
    {
        ground = FIX32(173);
    }
    if (box1c > FIX32(100) && box1c < FIX32(105))
    {
        ground = FIX32(174);
    }
    if (box1c > FIX32(104) && box1c < FIX32(110))
    {
        ground = FIX32(175);
    }
    if (box1c > FIX32(109) && box1c < FIX32(120))
    {
        ground = FIX32(176);
    }
    if (box1c > FIX32(119) && box1c < FIX32(127))
    {
        ground = FIX32(177);
    }
    if (box1c > FIX32(126) && box1c < FIX32(131))
    {
        ground = FIX32(178);
    }
    if (box1c > FIX32(130) && box1c < FIX32(133))
    {
        ground = FIX32(179);
    }
    if (box1c > FIX32(132) && box1c < FIX32(136))
    {
        ground = FIX32(180);
    }
    if (box1c > FIX32(135) && box1c < FIX32(138))
    {
        ground = FIX32(181);
    }
    if (box1c > FIX32(137) && box1c < FIX32(140))
    {
        ground = FIX32(182);
    }
    if (box1c > FIX32(139) && box1c < FIX32(143))
    {
        ground = FIX32(183);
    }
    if (box1c == FIX32(143))
    {
        ground = FIX32(184);
    }
    if (box1c > FIX32(143) && box1c < FIX32(145))
    {
        ground = FIX32(185);
    }
    if (box1c > FIX32(144) && box1c < FIX32(148))
    {
        ground = FIX32(186);
    }
    if (box1c > FIX32(147) && box1c < FIX32(157))
    {
        ground = FIX32(187);
    }
    if (box1c > FIX32(156) && box1c < FIX32(159))
    {
        ground = FIX32(188);
    }
    if (box1c > FIX32(158) && box1c < FIX32(161))
    {
        ground = FIX32(189);
    }
    if (box1c > FIX32(160) && box1c < FIX32(164))
    {
        ground = FIX32(190);
    }
    if (box1c == FIX32(164))
    {
        ground = FIX32(191);
    }
    if (box1c > FIX32(164) && box1c < FIX32(167))
    {
        ground = FIX32(192);
    }
    if (box1c > FIX32(166) && box1c < FIX32(169))
    {
        ground = FIX32(193);
    }
    if (box1c > FIX32(168) && box1c < FIX32(171))
    {
        ground = FIX32(194);
    }
    if (box1c > FIX32(170) && box1c < FIX32(219))
    {
        ground = FIX32(195);
    }
    if (box1c > FIX32(218) && box1c < FIX32(222))
    {
        ground = FIX32(196);
    }
    if (box1c > FIX32(221) && box1c < FIX32(256))
    {
        ground = FIX32(197);
    }
    if (box1c > FIX32(255) && box1c < FIX32(258))
    {
        ground = FIX32(196);
    }
    if (box1c > FIX32(257) && box1c < FIX32(259))
    {
        ground = FIX32(195);
    }
    if (box1c == FIX32(260))
    {
        ground = FIX32(194);
    }
    if (box1c > FIX32(260) && box1c < FIX32(263))
    {
        ground = FIX32(193);
    }
    if (box1c > FIX32(262) && box1c < FIX32(265))
    {
        ground = FIX32(192);
    }
    if (box1c > FIX32(264) && box1c < FIX32(270))
    {
        ground = FIX32(191);
    }
    if (box1c == FIX32(270))
    {
        ground = FIX32(190);
    }
    if (box1c > FIX32(270) && box1c < FIX32(275))
    {
        ground = FIX32(189);
    }
    if (box1c > FIX32(274) && box1c < FIX32(281))
    {
        ground = FIX32(188);
    }
    if (box1c > FIX32(280) && box1c < FIX32(292))
    {
        ground = FIX32(187);
    }
    if (box1c > FIX32(291) && box1c < FIX32(315))
    {
        ground = FIX32(186);
    }
    if (box1c > FIX32(314) && box1c < FIX32(316))
    {
        ground = FIX32(185);
    }
    if (box1c > FIX32(315) && box1c < FIX32(317))
    {
        ground = FIX32(184);
    }
    if (box1c > FIX32(316) && box1c < FIX32(319))
    {
        ground = FIX32(184);
    }
    if (box1c > FIX32(318) && box1c < FIX32(322))
    {
        ground = FIX32(183);
    }
    if (box1c == FIX32(323))
    {
        ground = FIX32(182);
    }
    if (box1c > FIX32(323) && box1c < FIX32(326))
    {
        ground = FIX32(181);
    }
    if (box1c == FIX32(326))
    {
        ground = FIX32(180);
    }
    if (box1c > FIX32(326) && box1c < FIX32(331))
    {
        ground = FIX32(179);
    }
    if (box1c == FIX32(331))
    {
        ground = FIX32(178);
    }
    if (box1c == FIX32(332))
    {
        ground = FIX32(177);
    }
    if (box1c == FIX32(333))
    {
        ground = FIX32(176);
    }
    if (box1c > FIX32(333) && box1c < FIX32(337))
    {
        ground = FIX32(175);
    }
    if (box1c > FIX32(336) && box1c < FIX32(340))
    {
        ground = FIX32(174);
    }
    if (box1c > FIX32(339) && box1c < FIX32(370))
    {
        ground = FIX32(173);
    }
    if (box1c == FIX32(370))
    {
        ground = FIX32(172);
    }
    if (box1c > FIX32(370) && box1c < FIX32(374))
    {
        ground = FIX32(171);
    }
    if (box1c > FIX32(373) && box1c < FIX32(376))
    {
        ground = FIX32(170);
    }
    if (box1c > FIX32(375) && box1c < FIX32(378))
    {
        ground = FIX32(169);
    }
    if (box1c > FIX32(377) && box1c < FIX32(381))
    {
        ground = FIX32(168);
    }
    if (box1c > FIX32(380) && box1c < FIX32(383))
    {
        ground = FIX32(167);
    }
    if (box1c > FIX32(382) && box1c < FIX32(386))
    {
        ground = FIX32(166);
    }
    if (box1c > FIX32(385) && box1c < FIX32(388))
    {
        ground = FIX32(165);
    }
    if (box1c == FIX32(388))
    {
        ground = FIX32(164);
    }
    if (box1c > FIX32(388) && box1c < FIX32(391))
    {
        ground = FIX32(163);
    }
    if (box1c > FIX32(390) && box1c < FIX32(395))
    {
        ground = FIX32(162);
    }
    if (box1c > FIX32(394) && box1c < FIX32(399))
    {
        ground = FIX32(161);
    }
    if (box1c > FIX32(398) && box1c < FIX32(404))
    {
        ground = FIX32(160);
    }
    if (box1c > FIX32(403) && box1c < FIX32(418))
    {
        ground = FIX32(161);
    }
    if (box1c > FIX32(417) && box1c < FIX32(422))
    {
        ground = FIX32(162);
    }
    if (box1c > FIX32(421) && box1c < FIX32(427))
    {
        ground = FIX32(163);
    }
    if (box1c > FIX32(426))
    {
        ground = FIX32(164);
    }
    //-------------------------------------------

    if (movy != 0) // != 0
    {
        if (bnd1y > ground) //replacing ground with tile position gives the right height?
        {
            bnd1y = ground; //actual bounding position set from detected ground
            box1y = bnd1y - FIX32(48); //When position reverts due to bounding bottom ,set box position
            pos1y = box1y - FIX32(8); //Set frame position based on box position from bounding position
            movy = 0;
            st = 0;
            frame = 0;
        }
        else movy += GRAVITY;
        if (movy <= FIX32(-0.1)&& movy >= FIX32(-2))
        {
            st = 0;
        }
    }

    if(movy == 0)
    {
        bnd1y = ground;
        box1y = bnd1y - FIX32(48); //When position reverts due to bounding bottom ,set box position
        pos1y = box1y - FIX32(8); //Set frame position based on box position from bounding position
    }

    bubble1();
    bubble2();
    bubble3();

    pos1x += movx;
    pos1y += movy;
    box1x = pos1x + FIX32(12); //Bounding box top left corner
    box1y = pos1y + FIX32(8);
    box1c = box1x + FIX32(8);
    bnd1x = box1x + FIX32(16); //Bounding box bottom right corner
    bnd1y = box1y + FIX32(48);
    w2posx = wposx-16;
    w2posy = wposy-16;
    wposx = fix32ToInt(pos1x - camposx);
    wposy = fix32ToInt(pos1y - camposy);
    wposx = wposx+40;

    if (pos1x >= MAX_POSX)
    {
        pos1x = MAX_POSX;
        movx = 0;
    }
    else if (pos1x <= MIN_POSX)
    {
        pos1x = MIN_POSX;
        movx = 0;
    }

    //------Camera------

    fix32 px_scr, py_scr;
    fix32 npx_cam, npy_cam;

    // get sprite position on screen
    px_scr = pos1x - camposx;
    py_scr = pos1y - camposy;

    // calculate new camera position
    if (px_scr > FIX32(140)) npx_cam = pos1x - FIX32(140);
    else if (px_scr < FIX32(140)) npx_cam = pos1x - FIX32(140);
    else npx_cam = camposx;
    /*if (py_scr > FIX32(160)) npy_cam = pos1y - FIX32(160);
    else if (py_scr < FIX32(100)) npy_cam = pos1y - FIX32(100);
    else*/ npy_cam = camposy;

    // clip camera position
    if (npx_cam < FIX32(0)) npx_cam = FIX32(0);
    else if (npx_cam > FIX32(192)) npx_cam = FIX32(192);
    //if (npy_cam < FIX32(0)) npy_cam = FIX32(0);
    //else if (npy_cam > FIX32(100)) npy_cam = FIX32(100);

    // set camera position
    updateCamera(npx_cam, npy_cam);

    //------------------

    SPR_setPosition(gsprites[0], fix32ToInt(pos1x - camposx), fix32ToInt(pos1y - camposy)); //Frame position for player
    SPR_setPosition(gsprites[3], fix32ToInt(bgposx - camposx), fix32ToInt(bgposy)); //Bunny girl frame adjustment
    SPR_setPosition(gsprites[4], fix32ToInt(bposx - camposx), fix32ToInt(bposy - camposy)); //Bubble1 frame adjustment
    SPR_setPosition(gsprites[5], fix32ToInt(b2posx - camposx), fix32ToInt(b2posy - camposy)); //Bubble2 frame adjustment
    SPR_setPosition(gsprites[6], fix32ToInt(b3posx - camposx), fix32ToInt(b3posy - camposy)); //Bubble3 frame adjustment
}

void updateCamera(fix32 x, fix32 y)
{
    if ((x != camposx) || (y != camposy))
    {
        camposx = x;
        camposy = y;
        VDP_setHorizontalScroll(PLAN_A, fix32ToInt(-camposx));
        VDP_setHorizontalScroll(PLAN_B, fix32ToInt(-camposx) >> 3);
        //VDP_setVerticalScroll(PLAN_A, fix32ToInt(camposy));
        //VDP_setVerticalScroll(PLAN_B, fix32ToInt(camposy) >> 3);
    }
}

void flipSprite()
{
    //Set attribute facing left or facing right
    SPR_setHFlip(gsprites[0],facingleft);
    SPR_setHFlip(gsprites[1],facingleft);
    SPR_setHFlip(gsprites[7],facingleft);
}

void insertSprite()
{
    switch(frame)
    {
        case 0:
        {
            SPR_setAnim(gsprites[0], CATGIRL_NULL);
            SPR_setAnim(gsprites[1], SQUIRT_S);
            SPR_setAnim(gsprites[7], SQUIRT2_S);
        }
        break;
        case 1:
        {
            SPR_setAnim(gsprites[0], CATGIRL_D);
            SPR_setAnim(gsprites[1], SQUIRT_D);
            SPR_setAnim(gsprites[7], SQUIRT2_D);
        }
        break;
        case 2:
        {
            SPR_setAnim(gsprites[0], CATGIRL_SD);
            SPR_setAnim(gsprites[1], SQUIRT_SD);
            SPR_setAnim(gsprites[7], SQUIRT2_SD);
        }
        break;
        case 3:
        {
            SPR_setAnim(gsprites[0], CATGIRL_S);
            SPR_setAnim(gsprites[1], SQUIRT_S);
            SPR_setAnim(gsprites[7], SQUIRT2_S);
        }
        break;
        case 4:
        {
            SPR_setAnim(gsprites[0], CATGIRL_SU);
            SPR_setAnim(gsprites[1], SQUIRT_SU);
            SPR_setAnim(gsprites[7], SQUIRT2_SU);
        }
        break;
        case 5:
        {
            SPR_setAnim(gsprites[0], CATGIRL_U);
            SPR_setAnim(gsprites[1], SQUIRT_U);
            SPR_setAnim(gsprites[7], SQUIRT2_U);
        }
        break;
        case 6:
        {
            SPR_setAnim(gsprites[0], CATGIRL_W);
            SPR_setAnim(gsprites[1], SQUIRT_S);
            SPR_setAnim(gsprites[7], SQUIRT2_S);
        }
        break;
        case 7:
        {
            SPR_setAnim(gsprites[0], CATGIRL_WU);
            SPR_setAnim(gsprites[1], SQUIRT_SU);
            SPR_setAnim(gsprites[7], SQUIRT2_SU);
        }
        break;
        case 8:
        {
            SPR_setAnim(gsprites[0], CATGIRL_WD);
            SPR_setAnim(gsprites[1], SQUIRT_SD);
            SPR_setAnim(gsprites[7], SQUIRT2_SD);
        }
        break;
        case 10:
        {
            SPR_setAnim(gsprites[0], CATGIRL_AU);
            SPR_setAnim(gsprites[1], SQUIRT_U);
            SPR_setAnim(gsprites[7], SQUIRT2_U);
        }
        break;
        case 11:
        {
            SPR_setAnim(gsprites[0], CATGIRL_ASU);
            SPR_setAnim(gsprites[1], SQUIRT_SU);
            SPR_setAnim(gsprites[7], SQUIRT2_SU);
        }
        break;
        case 12:
        {
            SPR_setAnim(gsprites[0], CATGIRL_AS);
            SPR_setAnim(gsprites[1], SQUIRT_S);
            SPR_setAnim(gsprites[7], SQUIRT2_S);
        }
        break;
        case 13:
        {
            SPR_setAnim(gsprites[0], CATGIRL_ASD);
            SPR_setAnim(gsprites[1], SQUIRT_SD);
            SPR_setAnim(gsprites[7], SQUIRT2_SD);
        }
        break;
        case 14:
        {
            SPR_setAnim(gsprites[0], CATGIRL_AD);
            SPR_setAnim(gsprites[1], SQUIRT_D);
            SPR_setAnim(gsprites[7], SQUIRT2_D);
        }
        break;
        default:
        {
            SPR_setAnim(gsprites[0], CATGIRL_NULL);
            SPR_setAnim(gsprites[1], SQUIRT_S);
            SPR_setAnim(gsprites[7], SQUIRT2_S);
        }
        break;
    }
}
