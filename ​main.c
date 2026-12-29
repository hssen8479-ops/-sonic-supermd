#include <genesis.h>

static void handleInput(u16 joy, u16 changed, u16 state)
{
    if (changed & state & BUTTON_START)
    {
        VDP_drawText("Sonic SuperMD Test - OK", 6, 12);
    }
}

int main(bool hardReset)
{
    s16 sonicX = 120;
    s16 sonicY = 140;
    s16 velY = 0;
    bool onGround = TRUE;

    JOY_init();
    JOY_setEventHandler(&handleInput);

    VDP_drawText("SONIC SUPERMD READY", 10, 2);
    VDP_drawText("D-Pad: Move | A/B/C: Jump", 5, 4);

    while (TRUE)
    {
        u16 joy = JOY_readJoypad(JOY_1);

        if (joy & BUTTON_LEFT)
        {
            sonicX -= 2;
        }
        if (joy & BUTTON_RIGHT)
        {
            sonicX += 2;
        }

        if (sonicX < 8) sonicX = 8;
        if (sonicX > 300) sonicX = 300;

        if (onGround && (joy & (BUTTON_A | BUTTON_B | BUTTON_C)))
        {
            velY = -6;
            onGround = FALSE;
        }

        if (!onGround)
        {
            sonicY += velY;
            velY += 1;
            if (sonicY >= 140)
            {
                sonicY = 140;
                velY = 0;
                onGround = TRUE;
            }
        }

        VDP_clearTextLine(14);
        VDP_drawText("X:", 4, 14);
        VDP_drawText("Y:", 14, 14);

        SYS_doVBlankProcess();
    }

    return 0;
}
