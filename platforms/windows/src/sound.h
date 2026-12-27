// lazer's sounds. Windows mixes overlapping clips and the device is only open
// while one plays, so an idle app never keeps audio or the PC awake.
#include <mmsystem.h>
#include <mmreg.h>
#include <msacm.h>

static volatile DWORD volume = 100;

typedef struct {
    WAVEFORMATEX format;
    WAVEHDR header;
    int16_t data[];
} Clip;

static const void *resource(int id, DWORD *bytes) {
    HRSRC found = FindResourceW(NULL, MAKEINTRESOURCEW(id), MAKEINTRESOURCEW(10)); // RCDATA
    HGLOBAL loaded = found ? LoadResource(NULL, found) : NULL;
    *bytes = found ? SizeofResource(NULL, found) : 0;
    return loaded ? LockResource(loaded) : NULL;
}

static DWORD WINAPI play(void *arg) {
    Clip *c = arg;
    HWAVEOUT out;
    HANDLE event = CreateEventW(NULL, FALSE, FALSE, NULL);
    if (event && waveOutOpen(&out, WAVE_MAPPER, &c->format, (DWORD_PTR)event, 0,
                             CALLBACK_EVENT) == MMSYSERR_NOERROR) {
        // Opening signals too. Give up if the device disappears.
        int tries = 4 + 2 * c->header.dwBufferLength / c->format.nAvgBytesPerSec;
        if (waveOutPrepareHeader(out, &c->header, sizeof(c->header)) == MMSYSERR_NOERROR &&
            waveOutWrite(out, &c->header, sizeof(c->header)) == MMSYSERR_NOERROR)
            while (tries-- > 0 && !(c->header.dwFlags & WHDR_DONE))
                WaitForSingleObject(event, 500);
        waveOutReset(out);
        waveOutUnprepareHeader(out, &c->header, sizeof(c->header));
        waveOutClose(out);
    }
    if (event) CloseHandle(event);
    HeapFree(GetProcessHeap(), 0, c);
    return 0;
}

// Copies 16-bit stereo. A slow audio driver must not delay the animation.
static void start(const int16_t *pcm, DWORD bytes, DWORD rate, double left, double right) {
    Clip *c = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, sizeof(Clip) + bytes);
    if (!c) return;
    double gain = volume / 100.;
    c->format = (WAVEFORMATEX){.wFormatTag = WAVE_FORMAT_PCM, .nChannels = 2,
        .nSamplesPerSec = rate, .nAvgBytesPerSec = 4*rate, .nBlockAlign = 4, .wBitsPerSample = 16};
    c->header.lpData = (LPSTR)c->data;
    c->header.dwBufferLength = bytes;
    for (DWORD i = 0; i < bytes/4; ++i) {
        c->data[2*i] = (int16_t)(pcm[2*i] * gain * left);
        c->data[2*i+1] = (int16_t)(pcm[2*i+1] * gain * right);
    }
    HANDLE thread = CreateThread(NULL, 0, play, c, 0, NULL);
    if (thread) CloseHandle(thread);
    else HeapFree(GetProcessHeap(), 0, c);
}

// Match MenuCursorContainer.playTapSample. Balance runs from -1 (left) to 1.
static void tap(double base, double balance) {
    static uint32_t seed = 1;
    DWORD bytes;
    const int16_t *pcm = resource(3, &bytes);
    if (!pcm) return;
    // Resampling by the declared rate changes the pitch, by up to 1 % at random.
    seed = seed * 1664525 + 1013904223;
    DWORD rate = (DWORD)(44100. * (base - .01 + .02 * (seed / 4294967296.)));
    start(pcm, bytes, rate, base * fmin(1., 1. - balance), base * fmin(1., 1. + balance));
}

// Windows ships the MP3 decoder. The resource is 256 kbit/s, 44.1 kHz stereo.
static void fanfare(void) {
    DWORD bytes, size = 0;
    const void *mp3 = resource(6, &bytes);
    MPEGLAYER3WAVEFORMAT from = {.wfx = {.wFormatTag = WAVE_FORMAT_MPEGLAYER3, .nChannels = 2,
        .nSamplesPerSec = 44100, .nAvgBytesPerSec = 32000, .nBlockAlign = 1,
        .cbSize = MPEGLAYER3_WFX_EXTRA_BYTES}, .wID = MPEGLAYER3_ID_MPEG,
        .fdwFlags = MPEGLAYER3_FLAG_PADDING_ISO, .nBlockSize = 835, .nFramesPerBlock = 1,
        .nCodecDelay = 1393};
    WAVEFORMATEX to = {.wFormatTag = WAVE_FORMAT_PCM, .nChannels = 2, .nSamplesPerSec = 44100,
        .nAvgBytesPerSec = 176400, .nBlockAlign = 4, .wBitsPerSample = 16};
    HACMSTREAM stream;
    if (!mp3 || acmStreamOpen(&stream, NULL, &from.wfx, &to, NULL, 0, 0,
                              ACM_STREAMOPENF_NONREALTIME)) return;
    if (!acmStreamSize(stream, bytes, &size, ACM_STREAMSIZEF_SOURCE)) {
        BYTE *in = HeapAlloc(GetProcessHeap(), 0, bytes), *pcm = HeapAlloc(GetProcessHeap(), 0, size);
        ACMSTREAMHEADER h = {.cbStruct = sizeof(h), .pbSrc = in, .cbSrcLength = bytes,
                             .pbDst = pcm, .cbDstLength = size};
        if (in && pcm) {
            CopyMemory(in, mp3, bytes);
            if (!acmStreamPrepareHeader(stream, &h, 0)) {
                if (!acmStreamConvert(stream, &h, ACM_STREAMCONVERTF_START))
                    start((const int16_t *)pcm, h.cbDstLengthUsed & ~3u, 44100, 1., 1.);
                acmStreamUnprepareHeader(stream, &h, 0);
            }
        }
        if (in) HeapFree(GetProcessHeap(), 0, in);
        if (pcm) HeapFree(GetProcessHeap(), 0, pcm);
    }
    acmStreamClose(stream, 0);
}
