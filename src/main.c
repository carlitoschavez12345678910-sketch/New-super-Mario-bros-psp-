
#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include <pspdisplay.h>
#include <string.h>

PSP_MODULE_INFO("New Super Mario Bros PSP", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

int main(int argc, char *argv[])
{
    pspDebugScreenInit();

    SceCtrlData pad;
    int screen = 0;

    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_DIGITAL);

    while (1)
    {
        sceCtrlReadBufferPositive(&pad, 1);

        if (pad.Buttons & PSP_CTRL_SELECT)
        {
            screen = 1 - screen;
            sceKernelDelayThread(200000);
        }

        pspDebugScreenClear();

        pspDebugScreenSetTextColor(0xFFFFFFFF);

        pspDebugScreenPrintf("NEW SUPER MARIO BROS. PSP\n\n");

        if (screen == 0)
        {
            pspDebugScreenPrintf("PANTALLA PRINCIPAL\n\n");
            pspDebugScreenPrintf("Mario Adventure\n");
        }
        else
        {
            pspDebugScreenPrintf("PANTALLA SECUNDARIA\n\n");
            pspDebugScreenPrintf("Mapa e interfaz DS\n");
        }

        pspDebugScreenPrintf("\n\nSELECT: Cambiar pantalla");

        sceDisplayWaitVblankStart();
    }

    sceKernelExitGame();
    return 0;
}
