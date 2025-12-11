#include "input.h"
#include "catgirl1.h"
#include "variables.h"
#include "options.h"

u16 posx = 120; //15
u16 posy = 171; //22
u16 max = 187;  //24 //Change these values for
u16 min = 171;  //22 //number of menu items
u16 cpos = 0; // Current position
u16 options = 0;
u16 flag = 1;
u16 gameflag = 0;
u16 textflag = 0;
//char strct[3];

u16 a = 0;
u16 b = 0;
u16 c = 0;
u16 jyp = 0;
u16 btns = 0;
u16 actions [4];
u16 aim = 0;
u16 shoot = 0;
u16 jump = 0;
u16 jflag = 0;
u8 facingleft = 0;
fix32 countr = FIX32(0);
s16 xorder = 0;
s16 yorder = 0;
u16 st = 0;
u16 set = 0;

void handleCpos();
void menuInput();
//void directToward();
void motionToward();
//void fallToward();
void handleText();
void facePosition();
//void stateMachine(); //Only used here so its not in the .h file

void handleInput( u16 joy, u16 changed, u16 state)
{
    if (joy == JOY_1)
    {
        //Directions
        if (state & BUTTON_LEFT)
        {
            jyp = 5; //West
            if (state & BUTTON_UP)
            {
                jyp = 6; //Northwest
            }
            else if (state & BUTTON_DOWN)
            {
                jyp = 4; //Southwest
            }
        }
        else if (state & BUTTON_UP)
        {
            jyp = 7; //North
            if (state & BUTTON_RIGHT)
            {
                jyp = 8; //Northeast
            }
            else if (state & BUTTON_LEFT)
            {
                jyp = 6; //Northwest
            }
        }
        else if (state & BUTTON_RIGHT)
        {
            jyp = 1; //East
            if (state & BUTTON_UP)
            {
                jyp = 8; //Northeast
            }
            else if (state & BUTTON_DOWN)
            {
                jyp = 2; //Southeast
            }
        }
        else if (state & BUTTON_DOWN)
        {
            jyp = 3; //South
            if (state & BUTTON_RIGHT)
            {
                jyp = 2; //Southeast
            }
            else if (state & BUTTON_LEFT)
            {
                jyp = 4; //Southwest
            }
        }
        else if (changed)
        {
            jyp = 0; //No direction
        }
            //Button Start
            btns = 0; //No buttons pressed
        if (state & BUTTON_START)
        {
            btns = 1; //Start button is active
        }
        else if (changed)
        {
            btns = 0;
        }
        if (state & BUTTON_A)
        {
            a = 1;
        }
        else if (changed)
        {
            a = 0;
        }
        if (state & BUTTON_B)
        {
            b = 1;
        }
        else if (changed)
        {
            b = 0;
        }
        if (state & BUTTON_C)
        {
            c = 1;
        }
        else if (changed)
        {
            c = 0;
        }
        menuInput();
        arrangeButtons();
        motionToward();
    }
}

void menuInput()
{
    if (jyp == 7) //UP
    {
        //Can't move further than minimum
        if(posy != min)
        {
            posy=posy-16;
            if(options == 3 || options == 9 || options == 10)
            {
                cpos--; //sub current position
            }
        }
    }
    else if (jyp == 3) //DOWN
    {
        //Can't move further than maximum
        if(posy != max)
        {
            posy=posy+16;
            if(options == 3 || options == 9 || options == 10)
            {
                cpos++; //add to current position
            }
        }
    }
    if(btns == 1)
    {
        if(gameflag == 1)
        {
            gameflag = 0;
            options = 6; //This
            posx = 120;
            posy = 171;
            max = 187;
            min = 171;
            cpos = 0;
            set = 0;
        }
    }
    if (a == 1 || b == 1 || c == 1 || btns == 1)
    {
        if(posy == min && options == 0)
        {
            gameflag = 1;//VDP_drawText("Start", 1, 1); //Start game
        }
        else if(posy == max && options == 0)
        {
            options = 1; //Options
            set = 0;
        }
        if(options == 3) //Options screen
        {
            if(cpos == 0)
            {
                options = 4; // Sound select
                set = 0;
            }
            if(cpos == 1)
            {
                options = 5; // Controls select
                set = 0;
            }

            if(cpos == 2)
            {
                options = 6; //This
                posx = 120;
                posy = 171;
                max = 187;
                min = 171;
                cpos = 0;
                set = 0;
            }
        }
        if(options == 9)
        {
            if(cpos == 0)
            {
                cpos = 0;//options = 7; //Sound toggle on/off
            }
            if(cpos == 1)
            {
                options = 1; //Return to options
                cpos = 0;
                set = 0;
            }
        }
        if(options == 10)
        {
            if(cpos == 0)
            {
                textflag = 0;
                options = 8; //Change controls
            }
            if(cpos == 1)
            {
                textflag = 1;
            }
            if(cpos == 2)
            {
                textflag = 0;
                VDP_clearText(3, 3, 20);
                options = 1; //Return to options
                cpos = 0;
                set = 0;
            }
        }
    }

}

void updateOptions()
{
    if(options == 2)
    {
        min = 43;
        max = 75;
        posy = 43;
        options = 3;
    }

    if(options == 3)
    {
        handleCpos();
    }
    if(options == 9)
    {
        handleCpos();
    }
    if(options == 10)
    {
        handleCpos();
    }

    if(options == 4)
    {
        min = 43;
        max = 59;
        posy = 43;
        options = 9;
        cpos = 0;
    }
    if(options == 5)
    {
        VDP_clearText(3, 3, 20);
        min = 43;
        max = 75;
        posy = 43;
        options = 10;
        cpos = 0;
    }

    if(options == 8)
    {
        if(flag == 6)
        {
            flag = 0;
        }
        flag=flag+1; //  <-------------
        options = 10;
    }

    if(options == 8 || options == 10)
    {
        if(flag == 1)
        {
            VDP_clearText(3, 3, 20);
            VDP_drawText("A-Aim B-Shoot C-Jump", 3, 3);
        }
        if(flag == 2)
        {
            VDP_clearText(3, 3, 20);
            VDP_drawText("A-Shoot B-Jump C-Aim", 3, 3);
        }
        if(flag == 3)
        {
            VDP_clearText(3, 3, 20);
            VDP_drawText("A-Jump B-Aim C-Shoot", 3, 3);
        }
        if(flag == 4)
        {
            VDP_clearText(3, 3, 20);
            VDP_drawText("A-Aim B-Jump C-Shoot", 3, 3);
        }
        if(flag == 5)
        {
            VDP_clearText(3, 3, 20);
            VDP_drawText("A-Shoot B-Aim C-Jump", 3, 3);
        }
        if(flag == 6)
        {
            VDP_clearText(3, 3, 20);
            VDP_drawText("A-Jump B-Shoot C-Aim", 3, 3);
        }
    }
}

void handleCpos()
{
    if(cpos == 0)VDP_drawText("1", 1, 1);
    if(cpos == 1)VDP_drawText("2", 1, 1);
    if(cpos == 2)VDP_drawText("3", 1, 1);
    //intToStr(options,strct,2);
    //VDP_drawText(strct, 1, 3);
}

void arrangeButtons()
{
    switch(flag)
    {
        case 1:
        {
        //command action1
        if(a == 1)actions[0] = 1; //if(changed & state & BUTTON_A)
        if(b == 1)actions[1] = 1; //if(changed & state & BUTTON_B)
        if(c == 1)actions[2] = 1; //if(changed & state & BUTTON_C)
        if(a == 0)actions[0] = 0; //if(changed)
        if(b == 0)actions[1] = 0; //if(changed)
        if(c == 0)actions[2] = 0; //if(changed)
        }
        break;
        case 2:
        {
        //command action2
        if(a == 1)actions[1] = 1; //if(changed & state & BUTTON_A)
        if(b == 1)actions[2] = 1; //if(changed & state & BUTTON_B)
        if(c == 1)actions[0] = 1; //if(changed & state & BUTTON_C)
        if(a == 0)actions[1] = 0; //if(changed)
        if(b == 0)actions[2] = 0; //if(changed)
        if(c == 0)actions[0] = 0; //if(changed)
        }
        break;
        case 3:
        {
        //command action3
        if(a == 1)actions[2] = 1; //if(changed & state & BUTTON_A)
        if(b == 1)actions[0] = 1; //if(changed & state & BUTTON_B)
        if(c == 1)actions[1] = 1; //if(changed & state & BUTTON_C)
        if(a == 0)actions[2] = 0; //if(changed)
        if(b == 0)actions[0] = 0; //if(changed)
        if(c == 0)actions[1] = 0; //if(changed)
        }
        break;
        case 4:
        {
        //command action4
        if(a == 1)actions[0] = 1; //if(changed & state & BUTTON_A)
        if(b == 1)actions[2] = 1; //if(changed & state & BUTTON_B)
        if(c == 1)actions[1] = 1; //if(changed & state & BUTTON_C)
        if(a == 0)actions[0] = 0; //if(changed)
        if(b == 0)actions[2] = 0; //if(changed)
        if(c == 0)actions[1] = 0; //if(changed)
        }
        break;
        case 5:
        {
        //command action5
        if(a == 1)actions[1] = 1; //if(changed & state & BUTTON_A)
        if(b == 1)actions[0] = 1; //if(changed & state & BUTTON_B)
        if(c == 1)actions[2] = 1; //if(changed & state & BUTTON_C)
        if(a == 0)actions[1] = 0; //if(changed)
        if(b == 0)actions[0] = 0; //if(changed)
        if(c == 0)actions[2] = 0; //if(changed)
        }
        break;
        case 6:
        {
        //command action6
        if(a == 1)actions[2] = 1; //if(changed & state & BUTTON_A)
        if(b == 1)actions[1] = 1; //if(changed & state & BUTTON_B)
        if(c == 1)actions[0] = 1; //if(changed & state & BUTTON_C)
        if(a == 0)actions[2] = 0; //if(changed)
        if(b == 0)actions[1] = 0; //if(changed)
        if(c == 0)actions[0] = 0; //if(changed)
        }
        break;
    }

    if(jyp == 8)
    {
        xorder = +1;
        yorder = -1;
    }
    else if(jyp == 1)
    {
        xorder = +1;
        yorder = 0;
    }
    else if(jyp == 2)
    {
        xorder = +1;
        yorder = +1;
    }
    else if(jyp == 6)
    {
        xorder = -1;
        yorder = -1;
    }
    else if(jyp == 5)
    {
        xorder = -1;
        yorder = 0;
    }
    else if(jyp == 4)
    {
        xorder = -1;
        yorder = +1;
    }
    else if(jyp == 0 || jyp == 3 || jyp == 7)
    {
        xorder = 0;
        yorder = 0;
    }
}

void handleText()
{
    if(actions[0] == 1)
    {
        //VDP_drawText("1", 12, 14);
        SPR_setVisibility(asprites[2], VISIBLE);
    }
    if(actions[1] == 1)
    {
        //VDP_drawText("2", 14, 14);
        SPR_setVisibility(asprites[1], VISIBLE);
    }
    if(actions[2] == 1)
    {
        //VDP_drawText("3", 16, 14);
        SPR_setVisibility(asprites[3], VISIBLE);
    }
    /*if(actions[0] == 1 && actions[1] == 1 && actions[2] == 1)
    {
        SPR_setVisibility(asprites[4], VISIBLE);
    }*/
}

void motionToward() //
{
    switch(jyp)
        {
            case 0:  //No direction
            {
                if(st == 1)frame = 12;
                else frame = 0;
                if(facingleft == 0)
                {
                    SPR_setPosition(gsprites[1],wposx,wposy+23);
                    SPR_setPosition(gsprites[7],w2posx+24,w2posy+29);
                }
                else if(facingleft == 1)
                {
                    SPR_setPosition(gsprites[1],wposx-48,wposy+23);
                    SPR_setPosition(gsprites[7],w2posx-64,w2posy+29);
                }
            }
            break;
            case 1:
            {
                facingleft = 0; //
                if(st == 1)frame = 12;
                else if(aim == 1)frame = 3; //RIGHT
                else frame = 6; //Walk RIGHT
                SPR_setPosition(gsprites[1],wposx+1,wposy+24);
                SPR_setPosition(gsprites[7],w2posx+25,w2posy+30);
            }
            break;
            case 2:
            {
                facingleft = 0;
                if(st == 1)frame = 13;
                else if(aim == 1)frame = 2; //RIGHT DOWN
                else frame = 8; //Walk RIGHT DOWN
                SPR_setPosition(gsprites[1],wposx-4,wposy+44);
                SPR_setPosition(gsprites[7],w2posx+20,w2posy+68);
            }
            break;
            case 3:
            {
                if(st == 1)frame = 14;
                else frame = 1; //DOWN
                if(facingleft == 0)
                {
                    SPR_setPosition(gsprites[1],wposx-16,wposy+56);
                    SPR_setPosition(gsprites[7],w2posx-16,w2posy+80); //-16 +80
                }
                else if(facingleft == 1)
                {
                    SPR_setPosition(gsprites[1],wposx-32,wposy+56);
                    SPR_setPosition(gsprites[7],w2posx-24,w2posy+80); //-24 +80
                }
            }
            break;
            case 4:
            {
                facingleft = 1; //LEFT DOWN
                if(st == 1)frame = 13;
                else if(aim == 1)frame = 2;//
                else frame = 8;//
                SPR_setPosition(gsprites[1],wposx-44,wposy+44);
                SPR_setPosition(gsprites[7],w2posx-60,w2posy+68);
            }
            break;
            case 5:
            {
                facingleft = 1; //
                if(st == 1)frame = 12;
                else if(aim == 1)frame = 3; //LEFT
                else frame = 6; //Walk LEFT
                SPR_setPosition(gsprites[1],wposx-49,wposy+24);
                SPR_setPosition(gsprites[7],w2posx-65,w2posy+30);
            }
            break;
            case 6:
            {
                facingleft = 1; //LEFT UP
                if(st == 1)frame = 11;
                else if(aim == 1)frame = 4;
                else frame = 7;//
                SPR_setPosition(gsprites[1],wposx-44,wposy+4);
                SPR_setPosition(gsprites[7],w2posx-60,w2posy-10); //-60 -10
            }
            break;
            case 7:
            {
                if(st == 1)frame = 10;
                else frame = 5;//UP
                if(facingleft == 0)
                {
                    SPR_setPosition(gsprites[1],wposx-16,wposy-8);
                    SPR_setPosition(gsprites[7],w2posx-16,w2posy-24);
                }
                else if(facingleft == 1)
                {
                    SPR_setPosition(gsprites[1],wposx-32,wposy-8);
                    SPR_setPosition(gsprites[7],w2posx-24,w2posy-24);
                }
            }
            break;
            case 8:
            {
                facingleft = 0; //RIGHT UP
                if(st == 1)frame = 11;
                else if(aim == 1)frame = 4;
                else frame = 7;//
                SPR_setPosition(gsprites[1],wposx-4,wposy+4);
                SPR_setPosition(gsprites[7],w2posx+20,w2posy-10);
            }
            break;
            default:
            {
                frame = 0;
                if(facingleft == 0)
                {
                    SPR_setPosition(gsprites[1],wposx,wposy+23);
                    SPR_setPosition(gsprites[7],w2posx+24,w2posy+29);
                }
                else if(facingleft == 1)
                {
                    SPR_setPosition(gsprites[1],wposx-48,wposy+23);
                    SPR_setPosition(gsprites[7],w2posx-64,w2posy+29);
                }
            }
            break;
        }
}

void commandFunction()
{
    //Bare handed
    if(actions[0] == 1)
    {
        //VDP_drawText("Aim", 14, 10);
        aim = 1;
    }
    if(actions[0] == 0)
    {
        //VDP_clearText(14, 10, 8);
        aim = 0;
    }
    if(actions[1] == 1)
    {
        //VDP_drawText("Shoot", 14, 8);
        shoot = 1;
        SPR_setVisibility(gsprites[1], VISIBLE);
        if(countr < FIX32(1))
        {
            SPR_setVisibility(gsprites[7], VISIBLE);
            countr=countr+FIX32(0.1);
        }
        else if(countr > FIX32(1))
        {
            SPR_setVisibility(gsprites[7], HIDDEN);
            countr = FIX32(2);
        }
    }
    if(actions[1] == 0)
    {
        //VDP_clearText(14, 8, 8);
        shoot = 0;
        SPR_setVisibility(gsprites[1], HIDDEN);
        SPR_setVisibility(gsprites[7], HIDDEN);
        countr = FIX32(0);
    }
    if(actions[2] == 1) //Button configured for jump
    {
        //VDP_drawText("Jump", 14, 6);
        if(jump==0 && movy == 0)
        {
            movy = JUMP_SPEED; //Jumps
            jump = 1;
            frame = 12;
        }
    }
    if(actions[2] == 0)
    {
        //VDP_clearText(14, 6, 8);
        jump = 0;
        st = 0;
    }
    if(jump == 1)
    {
        if(jflag == 0)
        {
            st = 1;
        }
        jflag = jflag + 1;
    }
    if(jump == 0)
    {
        jflag = 0;
    }
}
