#include <windows.h>
#include <cmath>
#include <mmsystem.h>

#pragma comment(lib, "winmm.lib")

int screenWidth = 0;
int screenHeight = 0;

bool isSound1Finished = false; bool isSound2Finished = false; bool isSound3Finished = false;
bool isSound4Finished = false; bool isSound5Finished = false; bool isSound6Finished = false;
bool isSound7Finished = false;

// Очистка экрана после каждой фазы
void RefreshScreenClean() {
    InvalidateRect(NULL, NULL, TRUE);
    UpdateWindow(GetDesktopWindow());
}

// Пустая функция хаоса (мышка и лишние окна полностью вырезаны отсюда)
void UpdateGlobalChaos(HDC hdcScreen) {
    // Чисто, ничего не спавнится
}
DWORD WINAPI SoundPhase1(LPVOID lp) {
    HWAVEOUT h; WAVEFORMATEX w = {WAVE_FORMAT_PCM, 1, 8000, 8000, 1, 8, 0}; waveOutOpen(&h, WAVE_MAPPER, &w, 0, 0, CALLBACK_NULL); 
    const int len = 8000 * 24; char* buf = new char[len]; 
    for (unsigned long long t = 0; t < (unsigned long long)len; t++) { 
        int melody = (int)(t * ("36364646"[t >> 13 & 7] - '0') & t >> 5); 
        int arp = (int)(t * ((t >> 9 | t >> 13) & 15 & t >> 6)); 
        int sub = (int)((t >> 4 & t >> 8) * (t >> 11 & t >> 12 & 3)); 
        buf[t] = static_cast<char>((melody | arp | sub) & 255); 
    } 
    WAVEHDR hdr = {buf, (DWORD)len, 0, 0, 0, 0, NULL, 0}; waveOutPrepareHeader(h, &hdr, sizeof(WAVEHDR)); waveOutWrite(h, &hdr, sizeof(WAVEHDR)); 
    while (!(hdr.dwFlags & WHDR_DONE)) Sleep(50); waveOutUnprepareHeader(h, &hdr, sizeof(WAVEHDR)); waveOutClose(h); delete[] buf; isSound1Finished = true; return 0;
}

DWORD WINAPI SoundPhase2(LPVOID lp) {
    HWAVEOUT h; WAVEFORMATEX w = {WAVE_FORMAT_PCM, 1, 16000, 16000, 1, 8, 0}; waveOutOpen(&h, WAVE_MAPPER, &w, 0, 0, CALLBACK_NULL); 
    const int len = 16000 * 30; char* buf = new char[len]; 
    for (unsigned long long t = 0; t < (unsigned long long)len; t++) { 
        int crunch = (int)(t * (1 + (5 & t >> 10)) * (3 + (t >> 17 & t >> 14) / 3 & t >> 13) >> (3 & t >> 9)); 
        int slide = (t & 16384) ? (int)(t >> 3) : 0; 
        buf[t] = static_cast<char>((crunch | slide) & 255); 
    } 
    WAVEHDR hdr = {buf, (DWORD)len, 0, 0, 0, 0, NULL, 0}; waveOutPrepareHeader(h, &hdr, sizeof(WAVEHDR)); waveOutWrite(h, &hdr, sizeof(WAVEHDR)); 
    while (!(hdr.dwFlags & WHDR_DONE)) Sleep(50); waveOutUnprepareHeader(h, &hdr, sizeof(WAVEHDR)); waveOutClose(h); delete[] buf; isSound2Finished = true; return 0;
}

DWORD WINAPI SoundPhase3(LPVOID lp) {
    HWAVEOUT h; WAVEFORMATEX w = {WAVE_FORMAT_PCM, 1, 22050, 22050, 1, 8, 0}; waveOutOpen(&h, WAVE_MAPPER, &w, 0, 0, CALLBACK_NULL); 
    const int len = 22050 * 30; char* buf = new char[len]; 
    for (DWORD t = 0; t < (DWORD)len; ++t) { 
        int syn = (int)((t >> 5 | t * 3) & (t >> 7 | t * 5)); 
        int seq = (int)((t * ("45325432"[t >> 11 & 7] - '0')) & (t >> 4)); 
        int sweep = (int)(t >> (t >> 14 & 3)); 
        buf[t] = static_cast<char>((syn ^ seq | sweep) & 255); 
    } 
    WAVEHDR hdr = {buf, (DWORD)len, 0, 0, 0, 0, 0, 0}; waveOutPrepareHeader(h, &hdr, sizeof(WAVEHDR)); waveOutWrite(h, &hdr, sizeof(WAVEHDR)); 
    while (!(hdr.dwFlags & WHDR_DONE)) Sleep(50); waveOutUnprepareHeader(h, &hdr, sizeof(WAVEHDR)); waveOutClose(h); delete[] buf; isSound3Finished = true; return 0;
}

DWORD WINAPI SoundPhase4(LPVOID lp) {
    HWAVEOUT h; WAVEFORMATEX w = {WAVE_FORMAT_PCM, 1, 16000, 16000, 1, 8, 0}; waveOutOpen(&h, WAVE_MAPPER, &w, 0, 0, CALLBACK_NULL); 
    const int len = 16000 * 30; char* buf = new char[len]; 
    for (DWORD t = 0; t < (DWORD)len; ++t) buf[t] = static_cast<char>((3 * (t >> 6 | t | t >> (t >> 16 & 31)) + (7 & t >> 11) * t) % 256); 
    WAVEHDR hdr = {buf, (DWORD)len, 0, 0, 0, 0, 0, 0}; waveOutPrepareHeader(h, &hdr, sizeof(WAVEHDR)); waveOutWrite(h, &hdr, sizeof(WAVEHDR)); 
    while (!(hdr.dwFlags & WHDR_DONE)) Sleep(50); waveOutUnprepareHeader(h, &hdr, sizeof(WAVEHDR)); waveOutClose(h); delete[] buf; isSound4Finished = true; return 0;
}
DWORD WINAPI SoundPhase5(LPVOID lp) {
    HWAVEOUT h; WAVEFORMATEX w = {WAVE_FORMAT_PCM, 1, 8000, 8000, 1, 8, 0}; waveOutOpen(&h, WAVE_MAPPER, &w, 0, 0, CALLBACK_NULL); 
    const int len = 8000 * 30; char* buf = new char[len]; 
    for (DWORD t = 0; t < (DWORD)len; ++t) buf[t] = static_cast<char>(((t * (t >> 5 | t >> 8) >> (t >> 16 & 5)) | t >> 4) & 255); 
    WAVEHDR hdr = {buf, (DWORD)len, 0, 0, 0, 0, 0, 0}; waveOutPrepareHeader(h, &hdr, sizeof(WAVEHDR)); waveOutWrite(h, &hdr, sizeof(WAVEHDR)); 
    while (!(hdr.dwFlags & WHDR_DONE)) Sleep(50); waveOutUnprepareHeader(h, &hdr, sizeof(WAVEHDR)); waveOutClose(h); delete[] buf; isSound5Finished = true; return 0;
}

DWORD WINAPI SoundPhase6(LPVOID lp) {
    HWAVEOUT h; WAVEFORMATEX w = {WAVE_FORMAT_PCM, 1, 11025, 11025, 1, 8, 0}; waveOutOpen(&h, WAVE_MAPPER, &w, 0, 0, CALLBACK_NULL); 
    const int len = 11025 * 40; char* buf = new char[len]; 
    for (unsigned long long t = 0; t < (unsigned long long)len; ++t) { 
        int lead = (int)(t * ("35787532"[t >> 10 & 7] - '0') & t >> 4); 
        int bass = (int)((t * (t >> 8 | t >> 5) & 64) | ((t * 3 & t >> 9) ^ (int)(t >> 3))); 
        buf[t] = static_cast<char>((lead | bass) & 255); 
    } 
    WAVEHDR hdr = {buf, (DWORD)len, 0, 0, 0, 0, 0, 0}; waveOutPrepareHeader(h, &hdr, sizeof(WAVEHDR)); waveOutWrite(h, &hdr, sizeof(WAVEHDR)); 
    while (!(hdr.dwFlags & WHDR_DONE)) Sleep(50); waveOutUnprepareHeader(h, &hdr, sizeof(WAVEHDR)); waveOutClose(h); delete[] buf; isSound6Finished = true; return 0;
}

DWORD WINAPI SoundPhase7(LPVOID lpParam) {
    HWAVEOUT hWaveOut = 0; WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 11025, 11025, 1, 8, 0 }; waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);
    const int soundDurationSamples = 11025 * 40; char* buffer = new char[soundDurationSamples];
    for (unsigned long long t = 0; t < (unsigned long long)soundDurationSamples; ++t) { 
        buffer[t] = static_cast<char>(((t >> (t >> 11 & 3)) | (t * 2 & t >> 6) ^ (t >> 14)) & 255); 
    }
    WAVEHDR header = { buffer, (DWORD)soundDurationSamples, 0, 0, 0, 0, 0, 0 }; waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR)); waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    while (!(header.dwFlags & WHDR_DONE)) { Sleep(50); } waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR)); waveOutClose(hWaveOut); delete[] buffer;
    isSound7Finished = true; return 0;
}
void RunPhase1() {
    isSound1Finished = false; CreateThread(NULL, 0, SoundPhase1, NULL, 0, NULL); HDC hdcScreen = GetDC(0); int invertTimer = 0;
    while (!isSound1Finished) { 
        hdcScreen = GetDC(0); POINT vertices[3]; int m = rand() % 3;
        if (m == 0) { vertices[0].x = screenWidth; vertices[0].y = 0; vertices[1].x = 0; vertices[1].y = 0; vertices[2].x = screenWidth; vertices[2].y = screenHeight; } 
        else if (m == 1) { vertices[0].x = 0; vertices[0].y = screenHeight; vertices[1].x = screenWidth; vertices[1].y = screenHeight; vertices[2].x = 0; vertices[2].y = 0; } 
        else { int o = (rand() % 40) - 20; vertices[0].x = o; vertices[0].y = 0; vertices[1].x = screenWidth + o; vertices[1].y = 0; vertices[2].x = o; vertices[2].y = screenHeight; }
        PlgBlt(hdcScreen, vertices, hdcScreen, 0, 0, screenWidth, screenHeight, NULL, 0, 0); UpdateGlobalChaos(hdcScreen);
        invertTimer += 10; if (invertTimer >= 100) { int ry = rand() % screenHeight; int rh = 100 + (rand() % 300); BitBlt(hdcScreen, 0, ry, screenWidth, rh, hdcScreen, 0, ry, DSTINVERT); invertTimer = 0; } 
        ReleaseDC(0, hdcScreen); Sleep(10); 
    }
}

void RunPhase2() {
    isSound2Finished = false; CreateThread(NULL, 0, SoundPhase2, NULL, 0, NULL); HDC hdc = GetDC(0); float a = 0.0f;
    while (!isSound2Finished) { 
        hdc = GetDC(0); HBRUSH hr = CreateSolidBrush(RGB(255, 0, 255)); HBRUSH ob = (HBRUSH)SelectObject(hdc, hr); BitBlt(hdc, 0, 0, screenWidth, screenHeight, hdc, 0, 0, SRCAND); SelectObject(hdc, ob); DeleteObject(hr); 
        int gy = (screenHeight / 2 - 100) + (int)(sin(a) * (screenHeight / 2.5f)); int gh = 60 + (rand() % 40); HBRUSH hg = CreateSolidBrush(RGB(0, 255, 0)); ob = (HBRUSH)SelectObject(hdc, hg); PatBlt(hdc, 0, gy, screenWidth, gh, PATINVERT); SelectObject(hdc, ob); DeleteObject(hg); 
        UpdateGlobalChaos(hdc); if (rand() % 12 == 0) { BitBlt(hdc, 0, rand() % screenHeight, screenWidth, 100, hdc, 0, 0, DSTINVERT); } 
        a += 0.15f; ReleaseDC(0, hdc); Sleep(15); 
    }
}

void RunPhase3() {
    isSound3Finished = false; CreateThread(NULL, 0, SoundPhase3, NULL, 0, NULL); HDC hdcScreen = GetDC(0); float cx = (float)(screenWidth / 2), cy = (float)(screenHeight / 2); float sx = 9.0f, sy = 7.0f, wt = 0.0f;
    while (!isSound3Finished) { 
        hdcScreen = GetDC(0); int pw = 30 + (rand() % 40), ph = 30 + (rand() % 40); int sx_p = rand() % (screenWidth - pw), sy_p = rand() % (screenHeight - ph); int dx = sx_p + (int)(sin(wt) * 25.0f), dy = sy_p + (int)(cos(wt) * 15.0f); 
        BitBlt(hdcScreen, dx, dy, pw, ph, hdcScreen, sx_p, sy_p, SRCCOPY); cx += sx; cy += sy; if (cx <= 0 || cx + 80 >= screenWidth) sx = -sx; if (cy <= 0 || cy + 80 >= screenHeight) sy = -sy; 
        POINT p[3]; p[0].x = (int)cx; p[0].y = (int)cy; p[1].x = (int)cx + 60; p[1].y = (int)cy; p[2].x = (int)cx + 20; p[2].y = (int)cy + 80; 
        HBRUSH hb = CreateSolidBrush(RGB(rand() % 256, rand() % 256, rand() % 256)); HBRUSH ob = (HBRUSH)SelectObject(hdcScreen, hb); Polygon(hdcScreen, p, 3); 
        if (rand() % 4 == 0) { POINT pBlt[3]; pBlt[0].x = (int)cx; pBlt[0].y = (int)cy; pBlt[1].x = (int)cx + 60; pBlt[1].y = (int)cy; pBlt[2].x = (int)cx + 20; pBlt[2].y = (int)cy + 80; PlgBlt(hdcScreen, pBlt, hdcScreen, (int)cx, (int)cy, 60, 80, NULL, 0, 0); } 
        SelectObject(hdcScreen, ob); DeleteObject(hb); UpdateGlobalChaos(hdcScreen); wt += 0.1f; ReleaseDC(0, hdcScreen); Sleep(10); 
    }
}

void RunPhase4() {
    isSound4Finished = false; CreateThread(NULL, 0, SoundPhase4, NULL, 0, NULL); HDC hdcScreen = GetDC(0); float angle = 0.0f; float targetX = (float)(rand() % (screenWidth - 60)), targetY = (float)(rand() % (screenHeight - 60)), targetSpeedX = 7.0f, targetSpeedY = 6.0f; 
    HICON hErrorIcon = LoadIcon(NULL, IDI_ERROR);
    while (!isSound4Finished) { 
        hdcScreen = GetDC(0); int xShift = (int)(sin(angle) * 35.0f); for (int y = 0; y < screenHeight; y += 16) { BitBlt(hdcScreen, xShift, y, screenWidth, 16, hdcScreen, 0, y, SRCCOPY); } 
        targetX += targetSpeedX; targetY += targetSpeedY; if (targetX <= 0 || targetX + 45 >= screenWidth) targetSpeedX = -targetSpeedX; if (targetY <= 0 || targetY + 45 >= screenHeight) targetSpeedY = -targetSpeedY; 
        DrawIconEx(hdcScreen, (int)targetX, (int)targetY, hErrorIcon, 32, 32, 0, NULL, DI_NORMAL); UpdateGlobalChaos(hdcScreen); angle += 0.15f; ReleaseDC(0, hdcScreen); Sleep(10); 
    }
}

void RunPhase5() {
    isSound5Finished = false; CreateThread(NULL, 0, SoundPhase5, NULL, 0, NULL); HDC hdcScreen = GetDC(0); DWORD colorChangeTimer = GetTickCount(); int r = 255, g = 0, b = 0; float zoomTimer = 0.0f;
    while (!isSound5Finished) { 
        hdcScreen = GetDC(0); if (GetTickCount() - colorChangeTimer >= 2000) { r = rand() % 256; g = rand() % 256; b = rand() % 256; colorChangeTimer = GetTickCount(); } 
        int zoomOffset = 4 + (int)(sin(zoomTimer) * 6.0f); int slideX = (int)(cos(zoomTimer * 0.5f) * 15.0f); HBRUSH hColorBrush = CreateSolidBrush(RGB(r, g, b)); HBRUSH hOldBrush = (HBRUSH)SelectObject(hdcScreen, hColorBrush); 
        StretchBlt(hdcScreen, zoomOffset + slideX, zoomOffset, screenWidth - (zoomOffset * 2), screenHeight - (zoomOffset * 2), hdcScreen, 0, 0, screenWidth, screenHeight, SRCCOPY); PatBlt(hdcScreen, 0, 0, screenWidth, screenHeight, PATINVERT); SelectObject(hdcScreen, hOldBrush); DeleteObject(hColorBrush); 
        UpdateGlobalChaos(hdcScreen); zoomTimer += 0.2f; ReleaseDC(0, hdcScreen); Sleep(15); 
    }
}

void RunPhase6() {
    isSound6Finished = false; CreateThread(NULL, 0, SoundPhase6, NULL, 0, NULL); HDC hdcScreen = GetDC(0); DWORD colorChangeTimer = GetTickCount(); int r = 255, g = 255, b = 255;
    HICON preloadedIcons[7]; LPCSTR iconTypes[] = { IDI_APPLICATION, IDI_HAND, IDI_QUESTION, IDI_EXCLAMATION, IDI_ASTERISK, IDI_WINLOGO, IDI_SHIELD }; for (int i = 0; i < 7; i++) preloadedIcons[i] = LoadIcon(NULL, iconTypes[i]); 
    while (!isSound6Finished) { 
        hdcScreen = GetDC(0); BitBlt(hdcScreen, 15, 0, screenWidth, screenHeight, hdcScreen, 0, 0, SRCCOPY); if (GetTickCount() - colorChangeTimer >= 1500) { r = rand() % 256; g = rand() % 256; b = rand() % 256; colorChangeTimer = GetTickCount(); }
        HBRUSH hColorBrush = CreateSolidBrush(RGB(r, g, b)); HBRUSH hOldBrush = (HBRUSH)SelectObject(hdcScreen, hColorBrush); PatBlt(hdcScreen, 0, 0, screenWidth, screenHeight, PATINVERT); SelectObject(hdcScreen, hOldBrush); DeleteObject(hColorBrush);
        DrawIconEx(hdcScreen, rand() % (screenWidth - 40), rand() % (screenHeight - 40), preloadedIcons[rand() % 7], 32, 32, 0, NULL, DI_NORMAL); UpdateGlobalChaos(hdcScreen); ReleaseDC(0, hdcScreen); Sleep(12); 
    }
}

void RunPhase7() {
    isSound7Finished = false; CreateThread(NULL, 0, SoundPhase7, NULL, 0, NULL); HDC hdcScreen = GetDC(0); float waveAngle = 0.0f;
    HICON preloadedIcons[7]; LPCSTR iconTypes[] = { IDI_APPLICATION, IDI_HAND, IDI_QUESTION, IDI_EXCLAMATION, IDI_ASTERISK, IDI_WINLOGO, IDI_SHIELD }; for (int i = 0; i < 7; i++) preloadedIcons[i] = LoadIcon(NULL, iconTypes[i]);
    while (!isSound7Finished) { 
        hdcScreen = GetDC(0); for (int y = 0; y < screenHeight; y += 4) { int xWaveShift = (int)(sin(y * 0.015f + waveAngle) * 40.0f); BitBlt(hdcScreen, xWaveShift, y, screenWidth, 4, hdcScreen, 0, y, SRCCOPY); }
        for (int i = 0; i < 3; i++) { DrawIconEx(hdcScreen, rand() % (screenWidth - 40), rand() % (screenHeight - 40), preloadedIcons[rand() % 7], 32, 32, 0, NULL, DI_NORMAL); }
        if (rand() % 8 == 0) { BitBlt(hdcScreen, 0, rand() % screenHeight, screenWidth, 120, hdcScreen, 0, 0, DSTINVERT); }
        UpdateGlobalChaos(hdcScreen); waveAngle += 0.12f; ReleaseDC(0, hdcScreen); Sleep(15); 
    }
}
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    int combinedMsg = MessageBoxW(
        NULL, 
        L"This is a GDI Only Run?", 
        L"EPS.EXE", 
        MB_YESNO | MB_ICONINFORMATION | MB_SYSTEMMODAL
    );
    if (combinedMsg == IDNO) exit(0);

    int msg3 = MessageBoxW(
        NULL, 
        L"Are you sure? For notepileptics!", 
        L"Warning", 
        MB_YESNO | MB_ICONWARNING | MB_SYSTEMMODAL
    );
    
    if (msg3 == IDYES) {
        screenWidth = GetSystemMetrics(SM_CXSCREEN); 
        screenHeight = GetSystemMetrics(SM_CYSCREEN);
        
        RunPhase1();          RefreshScreenClean(); Sleep(1000); 
        RunPhase2();          RefreshScreenClean(); Sleep(1000); 
        RunPhase3();          RefreshScreenClean(); Sleep(1000); 
        RunPhase4();          RefreshScreenClean(); Sleep(1000); 
        RunPhase5();          RefreshScreenClean(); Sleep(1000); 
        RunPhase6();          RefreshScreenClean(); Sleep(1000); 
        RunPhase7();          RefreshScreenClean(); Sleep(1000); 
        
        RefreshScreenClean();
    } else { 
        exit(0); 
    }
    return 0;
}
