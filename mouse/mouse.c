/* Mouse and arrow keys for the Muppet Monster Adventure port (v0.1), which reads the keyboard only.
   This DLL takes the place of SDL2.dll and passes everything on to the untouched SDL2real.dll. */
#include <windows.h>
#include <mmsystem.h>
#define EXE_STAMP 0x6AE53480U /* port v0.1 */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
#define IMP(r, n, a) __declspec(dllimport) r n a
IMP(const u8 *, real_GetKeyboardState, (int *)); IMP(int, real_PollEvent, (void *));
IMP(u32, SDL_GetRelativeMouseState, (int *, int *)); IMP(int, SDL_SetRelativeMouseMode, (int));
IMP(void *, SDL_GetKeyboardFocus, (void)); IMP(u32, SDL_GetWindowFlags, (void *)); IMP(u32, SDL_GetTicks, (void));
enum { A = 4, C_ = 6, D = 7, E = 8, F = 9, G = 10, R = 21, S = 22, V = 25, W = 26, X = 27, K = 14, Q = 20, ESC = 41, SPACE = 44, F1 = 58,
       RIGHT = 79, LEFT = 80, LSHIFT = 225, RSHIFT = 229, DOWN = 81, UP = 82 };
/* The memory of the game (2 MB), or 0. g_ram, the pointer to it, sits at a fixed place in v0.1 of the port;
   a piece of the game's own code proves that it is the right one. */
static const u8 *ram(void) {
    static const u8 sign[12] = { 0xC0, 0xFF, 0xBD, 0x27, 0x80, 0x00, 0x02, 0x24, 0x24, 0x00, 0xB1, 0xAF };
    static int state; static const u8 *volatile *pp;
    if (!state) {
        u8 *b = (u8 *)GetModuleHandleA(0); IMAGE_NT_HEADERS *h = (IMAGE_NT_HEADERS *)(b + ((IMAGE_DOS_HEADER *)b)->e_lfanew);
        state = h->OptionalHeader.SizeOfImage > 0x8935F0 && h->FileHeader.TimeDateStamp == EXE_STAMP ? 1 : -1; pp = (void *)(b + 0x8935E8);
    }
    const u8 *m = state > 0 ? *pp : 0;
    if (m) for (int i = 0; i < 12; i++) if (m[0x73600 + i] != sign[i]) return 0;
    return m;
}
/* 1 = Robin swims under water, 2 = he dashes (Q), 0 = anything else, also in the pause menu and in films */
static int doing(void) {
    const u8 *m = ram(); if (!m || *(const u32 *)(m + 0xB84C8) != 0x1000) return 0; /* 0x1000 = the game is being played */
    if (m[0xB7BF1] == 10) return 1;
    u32 p = *(const u32 *)(m + 0xB7794); return (p >> 21) == 0x400 && m[(p & 0x1FFFFF) + 48] == 25 ? 2 : 0;
}
/* F6 or K = save (on a Mac F6 needs Fn). The game saves only through its own pause menu, so this walks through it: pause, SAVE GAME and then either
   "create file: YES" or "first slot, overwrite: YES"; the player's keys wait meanwhile. Times are in frames of the game. */
#define GAME(rva) ((u8 *)GetModuleHandleA(0) + (rva))
static u32 frame_no(void) { return **(u32 *volatile *)GAME(0x83FC70); }
static int has_save(void) {
    char p[MAX_PATH + 16]; u8 d[2] = { 0 }; DWORD n = GetModuleFileNameA(0, p, MAX_PATH); while (n && p[n - 1] != '\\') n--; lstrcpyA(p + n, "memcard1.mcd");
    HANDLE f = CreateFileA(p, GENERIC_READ, 7, 0, OPEN_EXISTING, 0, 0); if (f == INVALID_HANDLE_VALUE) return 0;
    SetFilePointer(f, 128, 0, FILE_BEGIN); ReadFile(f, d, 1, &n, 0); CloseHandle(f); return d[0] == 0x51;
}
static int quick_save(u8 *k, int pressed) {
    static const struct { u16 at; u8 key; } create[] = { { 0, 40 }, { 70, S }, { 110, SPACE }, { 260, SPACE }, { 560, SPACE }, { 680, SPACE } },
        over[] = { { 0, 40 }, { 70, S }, { 110, SPACE }, { 260, SPACE }, { 340, W }, { 390, SPACE }, { 690, SPACE }, { 810, SPACE } };
    static int step, was; static u32 t0; const u8 *m = ram(); u32 st = m ? *(const u32 *)(m + 0xB84C8) : 0;
    if (pressed && !was && !step && st == 0x1000) { step = has_save() ? 2 : 1; t0 = frame_no(); }
    was = pressed; if (!step) return 0;
    u32 t = frame_no() - t0; int n = step == 2 ? 8 : 6, end = step == 2 ? 900 : 770;
    if (t > (u32)end || (t > 60 && st != 0xE81)) { step = 0; return 0; } /* done, or the pause menu did not open or was left */
    for (int i = 0; i < 512; i++) k[i] = 0;
    for (int i = 0; i < n; i++) { u32 a = step == 2 ? over[i].at : create[i].at; if (t >= a && t < a + 10) k[step == 2 ? over[i].key : create[i].key] = 1; }
    return 1;
}
/* what broke goes into the log: code, place in the program, and the calls that led there */
static LONG WINAPI crashed(EXCEPTION_POINTERS *e) {
    WCHAR p[MAX_PATH + 32]; char s[4096], name[MAX_PATH]; HMODULE m = 0; u8 *a = e->ExceptionRecord->ExceptionAddress, *exe = GAME(0);
    DWORD n = GetModuleFileNameW(0, p, MAX_PATH), size = ((IMAGE_NT_HEADERS *)(exe + ((IMAGE_DOS_HEADER *)exe)->e_lfanew))->OptionalHeader.SizeOfImage;
    while (n && p[n - 1] != '\\') n--; lstrcpyW(p + n, L"muppet-log.txt");
    GetModuleHandleExA(6, (LPCSTR)a, &m); name[0] = 0; if (m) GetModuleFileNameA(m, name, MAX_PATH);
    const u8 *g = ram(); int l = wsprintfA(s, "\r\n[crash] code %08X at %s+%X, frame %u, level %02X, state %X\r\n[crash] calls:", e->ExceptionRecord->ExceptionCode, name,
        (u32)(a - (u8 *)m), ram() ? frame_no() : 0, g ? g[0xDEBB4] : 0, g ? *(const u32 *)(g + 0xB84C8) : 0);
    MEMORY_BASIC_INFORMATION b; u8 **q = (u8 **)e->ContextRecord->Rsp; int c = 0;
    if (VirtualQuery(q, &b, sizeof b)) for (u8 **z = (u8 **)((u8 *)b.BaseAddress + b.RegionSize); q < z && c < 60; q++) if (*q > exe && *q < exe + size) { l += wsprintfA(s + l, " %X", (u32)(*q - exe)); c++; }
    l += wsprintfA(s + l, "\r\n"); HANDLE f = CreateFileW(p, FILE_APPEND_DATA, 7, 0, OPEN_ALWAYS, 0, 0); WriteFile(f, s, l, &n, 0); CloseHandle(f);
    return EXCEPTION_CONTINUE_SEARCH;
}
#ifndef TEST_KEYS
#define TEST_KEYS
#endif
static int on, held, started, enabled, invert, swim = 0; static double speed, acc; static u32 last, until[3];
static void capture(int v) { if (on != v && enabled) { on = v; acc = 0; SDL_SetRelativeMouseMode(v); SDL_GetRelativeMouseState(0, 0); } }
static void config(void) {
    char p[MAX_PATH + 16]; DWORD n = GetModuleFileNameA(0, p, MAX_PATH); while (n && p[n - 1] != '\\') n--; lstrcpyA(p + n, "mouse.ini");
    enabled = GetPrivateProfileIntA("Mouse", "Enabled", 1, p); invert = GetPrivateProfileIntA("Mouse", "Invert", 0, p);
    swim = GetPrivateProfileIntA("Swim", "NaturalUpDown", 0, p);
    int s = GetPrivateProfileIntA("Mouse", "Speed", 100, p); speed = (s < 10 ? 10 : s > 500 ? 500 : s) / 100.0;
}
__declspec(dllexport) int my_PollEvent(void *ev) {
    static int once; if (!once) { once = 1; SetUnhandledExceptionFilter(crashed); }
    int r = real_PollEvent(ev);
    if (r && ev) {
        u32 *e = ev;
        if (e[0] == 0x300) { /* key down: settings menu frees the pointer, walking takes it back */
            u32 k = e[4];
            if (k == F1 || k == ESC) capture(0);
            else if (k == W || k == A || k == S || k == D) capture(1);
        } else if (e[0] == 0x401 && !on && enabled) { capture(1); held = 1; } /* this click only takes the pointer */
    }
    return r;
}
__declspec(dllexport) const u8 *my_GetKeyboardState(int *num) {
    static u8 k[512]; const u8 *r = real_GetKeyboardState(num); TEST_KEYS u32 now = SDL_GetTicks(), dt = now - last; last = now;
    for (int i = 0; i < 512; i++) k[i] = r[i];
    if (quick_save(k, r[63] | r[K])) return k;
    k[W] |= r[UP]; k[A] |= r[LEFT]; k[S] |= r[DOWN]; k[D] |= r[RIGHT]; k[SPACE] |= r[X]; k[Q] |= r[LSHIFT] | r[RSHIFT];
    int what = doing();
    if (swim && what == 1) { u8 t = k[W]; k[W] = k[S]; k[S] = t; }
    void *w = SDL_GetKeyboardFocus();
    if (!started && w) { started = 1; config(); if (SDL_GetWindowFlags(w) & 1) capture(1); }
    if (!on || !w) { acc = 0; return k; }
    int dx = 0, dy = 0; u32 b = SDL_GetRelativeMouseState(&dx, &dy);
    if (held) { if (b) b = 0; else held = 0; }
    static const u8 key[3] = { F, R, E }; /* left, wheel, right: held at least 50 ms so that the game sees every click */
    for (int i = 0; i < 3; i++) { if (b >> i & 1) until[i] = now + 50; if ((int)(until[i] - now) > 0) k[key[i]] = 1; }
    /* the game turns its camera at one speed while L2 or R2 is held: hold it for as long as the movement asks */
    acc += (invert ? -dx : dx) * speed; if (acc > 200) acc = 200; if (acc < -200) acc = -200;
    double use = (dt > 50 ? 50 : dt) * 0.9;
    /* in a dash the game holds the camera behind Robin whatever L2 and R2 say, and under water they turn the camera but not
       his course: there the mouse turns Robin himself and the camera follows */
    int right = what ? D : V, left = what ? A : C_;
    if (acc > 4) { k[right] = 1; acc = acc > use ? acc - use : 0; } else if (acc < -4) { k[left] = 1; acc = acc < -use ? acc + use : 0; }
    return k;
}
/* what the game says (and why it ends) goes into muppet-log.txt beside it; the exe uses the stderr of msvcrt.dll */
static void open_log(void) {
    HANDLE o = GetStdHandle(STD_ERROR_HANDLE); WCHAR p[MAX_PATH + 32]; HMODULE m = GetModuleHandleA("msvcrt.dll");
    if ((o && o != INVALID_HANDLE_VALUE && GetFileType(o) != FILE_TYPE_UNKNOWN) || !m) return;
    void *(*open)(const WCHAR *, const WCHAR *, void *) = (void *)GetProcAddress(m, "_wfreopen");
    int (*buf)(void *, char *, int, size_t) = (void *)GetProcAddress(m, "setvbuf");
    char *(*iob)(void) = (void *)GetProcAddress(m, "__iob_func");
    DWORD n = GetModuleFileNameW(0, p, MAX_PATH); while (n && p[n - 1] != '\\') n--; lstrcpyW(p + n, L"muppet-log.txt");
    WCHAR q[MAX_PATH + 32]; lstrcpyW(q, p); lstrcpyW(q + n, L"muppet-log-old.txt"); MoveFileExW(p, q, MOVEFILE_REPLACE_EXISTING); /* the run before this one */
    if (open && buf && iob) { void *f = open(p, L"w", iob() + 2 * 48); if (f) buf(f, 0, 4, 0); } /* 48 = size of FILE, 4 = unbuffered */
}
/* Sound in Wine on a Mac. SDL's own output takes about 2 percent less than the game makes there; the port throws the rest
   away piece by piece, which crackles. So the sound goes out through waveOut, in step with the clock. On Windows SDL plays it. */
typedef struct { int freq; u16 format; u8 channels, silence; u16 samples, padding; u32 size; void (*callback)(void *, u8 *, int); void *userdata; } Spec;
IMP(u32, real_OpenAudioDevice, (const char *, int, const Spec *, Spec *, int));
static void (*game_sound)(void *, u8 *, int); static void *game_data;
static void fill(short *o, int n) {
    static short q[4096 * 2]; static int have; static double t0, taken, pos, late; static LONGLONG hz; LARGE_INTEGER c;
    if (!hz) { QueryPerformanceFrequency(&c); hz = c.QuadPart; }
    QueryPerformanceCounter(&c); double t = (double)c.QuadPart / hz, r = 1;
    if (taken < 11025) t0 = t - taken / 44100; /* the first buffers are filled at once */
    else { double e = (t - t0) - taken / 44100; if (e > 0.5 || e < -0.5) t0 += e; else late += (e - late) / 64; r += late / 16; if (r > 1.003) r = 1.003; if (r < 0.997) r = 0.997; }
    for (int i = 0; i < n; i++) {
        int p = (int)pos; while (p + 1 >= have) { game_sound(game_data, (u8 *)(q + have * 2), 128 * 4); have += 128; }
        double f = pos - p; for (int j = 0; j < 2; j++) o[2 * i + j] = (short)(q[2 * p + j] * (1 - f) + q[2 * p + 2 + j] * f); pos += r;
    }
    int p = (int)pos; taken += p; have -= p; pos -= p; for (int i = 0; i < have * 2; i++) q[i] = q[i + p * 2];
}
enum { BUFFERS = 5, FRAMES = 1024 };
static HWAVEOUT wave; static HANDLE played;
static DWORD WINAPI sound(void *a) {
    static short d[BUFFERS][FRAMES * 2]; static WAVEHDR h[BUFFERS]; SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_TIME_CRITICAL);
    for (int i = 0; i < BUFFERS; i++) { h[i].lpData = (char *)d[i]; h[i].dwBufferLength = sizeof d[i]; waveOutPrepareHeader(wave, &h[i], sizeof h[i]); h[i].dwFlags |= WHDR_DONE; }
    for (int i = 0;; i = (i + 1) % BUFFERS) {
        while (!(*(volatile DWORD *)&h[i].dwFlags & WHDR_DONE)) WaitForSingleObject(played, 50);
        fill(d[i], FRAMES); h[i].dwFlags &= ~WHDR_DONE; if (waveOutWrite(wave, &h[i], sizeof h[i])) { h[i].dwFlags |= WHDR_DONE; Sleep(20); }
    }
}
__declspec(dllexport) u32 my_OpenAudioDevice(const char *name, int capture, const Spec *want, Spec *got, int changes) {
    WAVEFORMATEX f = { WAVE_FORMAT_PCM, 2, 44100, 44100 * 4, 4, 16, 0 };
    if (!wave && !capture && want->callback && want->freq == 44100 && want->format == 0x8010 && want->channels == 2 && GetProcAddress(GetModuleHandleA("ntdll.dll"), "wine_get_version")) {
        played = CreateEventA(0, 0, 0, 0);
        if (!waveOutOpen(&wave, WAVE_MAPPER, &f, (DWORD_PTR)played, 0, CALLBACK_EVENT)) {
            game_sound = want->callback; game_data = want->userdata; if (got) *got = *want; CreateThread(0, 0, sound, 0, 0, 0); return 2;
        }
        wave = 0;
    }
    return real_OpenAudioDevice(name, capture, want, got, changes);
}
BOOL WINAPI DllMain(HINSTANCE h, DWORD w, void *p) { if (w == DLL_PROCESS_ATTACH) open_log(); return TRUE; }
