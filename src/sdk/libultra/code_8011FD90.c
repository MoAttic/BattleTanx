#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/decoder.h"

/* The original helper receives its parameters in registers s0 through s6. */
Acmd *func_8011FD90(Acmd *cmd, s32 bytes, Decoder *decoder, s16 input,
                    s32 flags, s16 output, s32 samples) {
    u32 address;
    s32 offset = 0;

    if (bytes > 0) {
        address = decoder->dma((u32)decoder->cursor, bytes, decoder->dmaState);
        offset = address & 7;
        bytes += offset;
        aSetBuffer(cmd++, 0, input, 0, (bytes & ~7) + 8);
        aLoadBuffer(cmd++, address - offset);
    }
    if (flags & 2) {
        aSetLoop(cmd++, (u32)decoder->history & 0x1FFFFFFF);
    }
    aSetBuffer(cmd++, 0, input + offset, output, samples * 2);
    aADPCMdec(cmd++, flags, (u32)decoder->state & 0x1FFFFFFF);
    decoder->first = 0;
    return cmd;
}
#else
INCLUDE_ASM("span_1000", func_8011FD90);
#endif
#ifdef NON_MATCHING
Acmd *func_8011FEBC(AudioSource *source, s32 buffer, s32 samples, s32 time, Acmd *cmd) {
    Decoder *decoder = (Decoder *)source;
    ALWaveTable *wave = decoder->wave;
    s16 *output = (s16 *)buffer;
    s32 looping, available, count, needed, frames, bytes;
    s32 overflow, padding, decoded, offset;
    s16 destination, scratch;

    if (!samples) {
        return cmd;
    }
    aLoadADPCM(cmd++, decoder->bookSize, (u32)wave->waveInfo.adpcmWave.book->book & 0x1FFFFFFF);
    looping = decoder->end < (u32)(decoder->position + samples) && decoder->count;
    count = looping ? decoder->end - decoder->position : samples;
    available = decoder->partial ? 16 - decoder->partial : 0;
    needed = count - available;
    if (needed < 0) needed = 0;
    frames = (needed + 15) >> 4;
    bytes = frames * 9;

    if (looping) {
        cmd = func_8011FD90(cmd, bytes, decoder, 0, decoder->first, *output, needed);
        *output += decoder->partial ? decoder->partial * 2 : 32;
        decoder->partial = decoder->start & 15;
        decoder->cursor = wave->base + ((decoder->start >> 4) + 1) * 9;
        decoder->position = decoder->start;
        destination = *output;
        while (count < samples) {
            scratch = (destination + ((frames + 1) << 5)) & ~31;
            destination += count * 2;
            samples -= count;
            if (decoder->count && decoder->count != (u32)-1) decoder->count--;
            count = samples < decoder->end - decoder->start ? samples : decoder->end - decoder->start;
            needed = count + decoder->partial - 16;
            if (needed < 0) needed = 0;
            frames = (needed + 15) >> 4;
            bytes = frames * 9;
            cmd = func_8011FD90(cmd, bytes, decoder, 0, decoder->first | 2, scratch, needed);
            aDMEMMove(cmd++, scratch + decoder->partial * 2, destination, count * 2);
        }
        decoder->partial = (decoder->partial + samples) & 15;
        decoder->position += samples;
        decoder->cursor += bytes;
        return cmd;
    }

    overflow = decoder->cursor + bytes - wave->base - wave->len;
    if (overflow < 0) overflow = 0;
    padding = (overflow / 9) * 16;
    decoded = frames * 16 + available;
    if (padding > decoded) padding = decoded;
    offset = 0;
    if ((padding & ~15) < samples) {
        cmd = func_8011FD90(cmd, bytes - overflow, decoder, 0, decoder->first,
                            *output, frames * 16 - padding);
        *output += decoder->partial ? decoder->partial * 2 : 32;
        decoder->partial = (decoder->partial + samples) & 15;
        decoder->position += samples;
        offset = (decoded - padding) * 2;
    } else {
        decoder->partial = 0;
    }
    decoder->cursor += bytes;
    if (padding) {
        decoder->partial = 0;
        aClearBuffer(cmd++, *output + offset, padding * 2);
    }
    return cmd;
}
#else
INCLUDE_ASM("span_1000", func_8011FEBC);
#endif
