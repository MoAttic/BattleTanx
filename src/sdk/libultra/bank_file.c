#include <ultra64.h>
#include <PR/libaudio.h>

/* Relocate the sound and wave only once, even when instruments share them. */
static void func_801109B8(ALSound *sound, s32 base, u8 *table) {
    ALWaveTable *wave;

    if (sound->flags) {
        return;
    }
    sound->flags = 1;
    sound->envelope = (ALEnvelope *)((s32)sound->envelope + base);
    sound->keyMap = (ALKeyMap *)((s32)sound->keyMap + base);
    sound->wavetable = (ALWaveTable *)((s32)sound->wavetable + base);
    wave = sound->wavetable;
    if (wave->flags) {
        return;
    }
    wave->flags = 1;
    wave->base += (s32)table;
    if (wave->type == AL_ADPCM_WAVE) {
        wave->waveInfo.adpcmWave.book = (ALADPCMBook *)((s32)wave->waveInfo.adpcmWave.book + base);
        if (wave->waveInfo.adpcmWave.loop) {
            wave->waveInfo.adpcmWave.loop = (ALADPCMloop *)((s32)wave->waveInfo.adpcmWave.loop + base);
        }
    } else if (wave->type == AL_RAW16_WAVE) {
        if (wave->waveInfo.rawWave.loop) {
            wave->waveInfo.rawWave.loop = (ALRawLoop *)((s32)wave->waveInfo.rawWave.loop + base);
        }
    }
}

static void func_801109C0(ALInstrument *instrument, s32 base, u8 *table) {
    s32 i;
    if (instrument->flags) {
        return;
    }
    instrument->flags = 1;
    for (i = 0; i < instrument->soundCount; i++) {
        instrument->soundArray[i] = (ALSound *)((s32)instrument->soundArray[i] + base);
        func_801109B8(instrument->soundArray[i], base, table);
    }
}

/* Patch the percussion instrument before the bank programs. */
static void func_80110AAC(ALBank *bank, s32 base, u8 *table) {
    s32 i;
    if (bank->flags) {
        return;
    }
    bank->flags = 1;
    if (bank->percussion) {
        bank->percussion = (ALInstrument *)((s32)bank->percussion + base);
        func_801109C0(bank->percussion, base, table);
    }
    for (i = 0; i < bank->instCount; i++) {
        bank->instArray[i] = (ALInstrument *)((s32)bank->instArray[i] + base);
        if (bank->instArray[i]) {
            func_801109C0(bank->instArray[i], base, table);
        }
    }
}

void func_80110AB4(ALBankFile *file, u8 *table) {
    s32 i;

    if (file->revision != 0x4231) {
        return;
    }
    for (i = 0; i < file->bankCount; i++) {
        file->bankArray[i] = (ALBank *)((s32)file->bankArray[i] + (s32)file);
        if (file->bankArray[i]) {
            func_80110AAC(file->bankArray[i], (s32)file, table);
        }
    }
}
