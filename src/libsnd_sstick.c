#include "common.h"
#include "midi_track.h"
#include "sound_tick.h"

int func_8012D4BC(void);

void SsSetTickMode(long setting)
{
    int video = func_8012D4BC();

    if (setting & 0x1000) {
        soundTickMode.external = 1;
        soundTickMode.mode = setting & 0xFFF;
    } else {
        soundTickMode.external = 0;
        soundTickMode.mode = setting;
    }
    if (soundTickMode.mode < 6) {
        switch (soundTickMode.mode) {
        case 4:
            soundTickRate = 50;
            if (video == 1)
                soundTickMode.mode = 5;
            else
                soundTickMode.mode = 50;
            break;
        case 1:
            soundTickRate = 60;
            if (video == 0)
                soundTickMode.mode = 5;
            else
                soundTickMode.mode = 60;
            break;
        case 3:
            soundTickRate = 120;
            break;
        case 2:
            soundTickRate = 240;
            break;
        case 5:
            if (video == 0) soundTickRate = 60;
            else if (video == 1) soundTickRate = 50;
            else soundTickRate = 60;
            break;
        case 0:
            if (video == 0) soundTickRate = 60;
            else if (video == 1) soundTickRate = 50;
            else soundTickRate = 60;
            break;
        default:
            soundTickRate = 60;
            break;
        }
    } else {
        soundTickRate = soundTickMode.mode;
    }
}
