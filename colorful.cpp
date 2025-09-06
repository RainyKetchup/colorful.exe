#include <windows.h>
#include <ctime>
#include <cstdlib>
#include <vector>
#include <string>
#include <iostream>
#include <cmath>
#include <thread>
#include <mmsystem.h>
#pragma comment(lib, "mmsystem.lib")

// colors.exe - gdi malware (4 payloads, approximately 30 seconds each, approximately 2 minutes total)

class Timer {
    private:
    DWORD startTime;

    public:
    void start() {
        startTime = GetTickCount();
    }

    DWORD elapsed() const {
        return GetTickCount() - startTime;
    }
};

// PAYLOAD 1
DWORD WINAPI circles(LPVOID lpParam) {
    HDC hdc = GetDC(NULL);
    int wid = GetSystemMetrics(SM_CXSCREEN);
    int hei = GetSystemMetrics(SM_CYSCREEN);
    int counter = 0;
    
    while (true) {
        int top = rand() % hei;
        int bottom = rand() % hei;
        int left = rand() % wid;
        int right = rand() % wid;
        int size = rand() % (100 - 1 + 1) + 1;
        std::vector<int> styles = {PS_SOLID, PS_DASH, PS_DOT};
        int style = styles[rand() % styles.size()];
        BYTE r = rand() % 256;
        BYTE g = rand() % 256;
        BYTE b = rand() % 256;
        HBRUSH brush = CreateSolidBrush(RGB(r, g, b));
        HPEN pen = CreatePen(style, size, RGB(r, g, b));
        SelectObject(hdc, brush);
        SelectObject(hdc, pen);
        Ellipse(hdc, left, top, right, bottom);
        DeleteObject(brush);
        DeleteObject(pen);
        counter++;

        if (counter > 50000) {
            break;
        }
    } 

    ReleaseDC(NULL, hdc);

    return 0;
}

DWORD WINAPI lines(LPVOID lpParam) {
    HDC hdc = GetDC(NULL);
    int counter = 0;
    
    while (true) {
        int x1 = rand() % GetSystemMetrics(SM_CXSCREEN);
        int y1 = rand() % GetSystemMetrics(SM_CYSCREEN);
        int x2 = rand() % GetSystemMetrics(SM_CXSCREEN);
        int y2 = rand() % GetSystemMetrics(SM_CYSCREEN);

        if (x2 == x1) {
            x2 = rand() % GetSystemMetrics(SM_CXSCREEN) + 100;

            if (x2 > GetSystemMetrics(SM_CXSCREEN)) {
                x2 = x2 - GetSystemMetrics(SM_CXSCREEN);
            }
        }

        if (y2 == y1) {
            y2 = rand() % GetSystemMetrics(SM_CXSCREEN);

            if (y2 > GetSystemMetrics(SM_CYSCREEN)) {
                y2 = y2 - GetSystemMetrics(SM_CYSCREEN);
            }
        }

        BYTE r = rand() % 256;
        BYTE g = rand() % 256;
        BYTE b = rand() % 256;

        int size = rand() % (100 - 1 + 1) + 1;
        std::vector<int> styles = {PS_SOLID, PS_DASH, PS_DOT};
        int style = styles[rand() % styles.size()];

        HPEN pen = CreatePen(style, size, RGB(r, g, b));
        SelectObject(hdc, pen);
        MoveToEx(hdc, x1, y1, NULL);
        LineTo(hdc, x2, y2);
        DeleteObject(pen);
        counter++;

        if (counter > 100) {
            break;
        }
    }

    ReleaseDC(NULL, hdc);

    return 0;
}

DWORD WINAPI rectangles(LPVOID lpParam) {
    HDC hdc = GetDC(NULL);
    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);
    int counter = 0;
    while (true) {
        int left = rand() % w;
        int top = rand() % h;
        int right = rand() % w;
        int bottom = rand() % h;
        int size = rand() % (100 - 1 + 1) + 1;
        std::vector<int> styles = {PS_SOLID, PS_DASH, PS_DOT};
        int style = styles[rand() % styles.size()];
        RECT rect = {left, top, right, bottom};
        BYTE r = rand() % 256;
        BYTE g = rand() % 256;
        BYTE b = rand() % 256;
        COLORREF color = RGB(r, g, b);
        HBRUSH brush = CreateSolidBrush(color);
        HPEN pen = CreatePen(style, size, color);
        SelectObject(hdc, brush);
        SelectObject(hdc, pen);
        Rectangle(hdc, rect.left, rect.top, rect.right, rect.bottom);
        counter++;

        if (counter > 200) {
            break;
        }
    }

    return 0;
}

DWORD WINAPI polygons(LPVOID lpParam) {
    HDC hdc = GetDC(NULL);
    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);
    int counter = 0;

    while (true) {
        COLORREF color = RGB(rand() % 256, rand() % 256, rand() % 256);
        int size = rand() % (10 - 1 + 1) + 1;
        std::vector<int> styles = {PS_SOLID, PS_DASH, PS_DOT};
        int style = styles[rand() % styles.size()];
        HBRUSH brush = CreateSolidBrush(color);
        HPEN pen = CreatePen(style, size, color);
        SelectObject(hdc, brush);
        SelectObject(hdc, pen);
        std::vector<POINT> points;

        for (int i = 0; i < rand() % (1000 - 1 + 1) + 1; i++) {
            points.push_back({rand() % w, rand() % h});
        }

        Polygon(hdc, points.data(), points.size());
        DeleteObject(brush);
        DeleteObject(pen);
        counter++;

        if (counter > 100) {
            break;
        }
    }

    ReleaseDC(NULL, hdc);

    return 0;
}

LPCWSTR randStr(int len) {
    LPCSTR str = "";

    for (int i = 0; i < len; i++) {
        char c;
        if (rand() % 2) {
            c = 'A' + rand() % 26;
        } else {
            c = 'a' + rand() % 26;
        }
        str += c;
    }

    return (LPWSTR)str;
}

DWORD WINAPI text(LPVOID lpParam) {
    HDC hdc = GetDC(NULL);
    int counter = 0;

    while (true) {
        int x = rand() % GetSystemMetrics(SM_CXSCREEN);
        int y = rand() % GetSystemMetrics(SM_CYSCREEN);
        LPCWSTR str = randStr(10);
        COLORREF color = RGB(rand() % 256, rand() % 256, rand() % 256);
        SetTextColor(hdc, color);
        SetBkMode(hdc, TRANSPARENT);
        SetBkColor(hdc, color);
        TextOutA(hdc, x, y,(char*)randStr, 1000);
        counter++;

        if (counter > 500) {
            break;
        }
    }

    ReleaseDC(NULL, hdc);

    return 0;
}

DWORD WINAPI iconSpam(LPVOID lpParam) {
    HDC hdc = GetDC(NULL);
    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);

    HICON icons[10] = {
        LoadIcon(NULL, IDI_APPLICATION), 
        LoadIcon(NULL, IDI_ASTERISK), 
        LoadIcon(NULL, IDI_ERROR), 
        LoadIcon(NULL, IDI_EXCLAMATION), 
        LoadIcon(NULL, IDI_HAND),
        LoadIcon(NULL, IDI_INFORMATION),
        LoadIcon(NULL, IDI_QUESTION),
        LoadIcon(NULL, IDI_SHIELD),
        LoadIcon(NULL, IDI_WARNING),
        LoadIcon(NULL, IDI_WINLOGO),
    };

    int counter = 0;

    while (true) {
        int pos[10][2] = {
            {rand() % w, rand() % h}, 
            {rand() % w, rand() % h}, 
            {rand() % w, rand() % h}, 
            {rand() % w, rand() % h}, 
            {rand() % w, rand() % h}, 
            {rand() % w, rand() % h}, 
            {rand() % w, rand() % h}, 
            {rand() % w, rand() % h}, 
            {rand() % w, rand() % h}, 
            {rand() % w, rand() % h}
        };

        for (int i = 0; i < 10; i++) {
            DrawIcon(hdc, pos[i][0], pos[i][1], icons[i]);
        }
        counter++;

        if (counter > 20000) {
            break;
        }
    }
    
    ReleaseDC(NULL, hdc);

    return 0;
}

DWORD WINAPI bodyLineCircles(LPVOID lpParam) {
    HDC hdc = GetDC(NULL);
    int counter = 0;
    int hatches[5] = {HS_BDIAGONAL, HS_CROSS, HS_DIAGCROSS, HS_HORIZONTAL, HS_VERTICAL};

    while (true) {
        int left = rand() % GetSystemMetrics(SM_CXSCREEN);
        int top = rand() % GetSystemMetrics(SM_CYSCREEN);
        int right = rand() % GetSystemMetrics(SM_CXSCREEN);
        int bottom = rand() % GetSystemMetrics(SM_CYSCREEN);
        COLORREF color = RGB(rand() % 256, rand() % 256, rand() % 256);
        HBRUSH brush = CreateHatchBrush(hatches[rand() % 5], color);
        HPEN pen = CreatePen(PS_SOLID, 5, color);
        SelectObject(hdc, brush);
        SelectObject(hdc, pen);
        Ellipse(hdc, left, top, right, bottom);
        DeleteObject(brush);
        DeleteObject(pen);
        counter++;

        if (counter > 40000) {
            break;
        }
    } 

    ReleaseDC(NULL, hdc);

    return 0;
}

DWORD WINAPI lineCircles(LPVOID lpParam) {
    HDC hdc = GetDC(NULL);
    int counter = 0;

    while (true) {
        int left = rand() % GetSystemMetrics(SM_CXSCREEN);
        int top = rand() % GetSystemMetrics(SM_CYSCREEN);
        int right = rand() % GetSystemMetrics(SM_CXSCREEN);
        int bottom = rand() % GetSystemMetrics(SM_CYSCREEN);
        COLORREF color = RGB(rand() % 256, rand() % 256, rand() % 256);
        HBRUSH brush = (HBRUSH)GetStockObject(NULL_BRUSH);
        HPEN pen = CreatePen(PS_SOLID, 5, color);
        SelectObject(hdc, brush);
        SelectObject(hdc, pen);
        Ellipse(hdc, left, top, right, bottom);
        DeleteObject(brush);
        DeleteObject(pen);
        counter++;

        if (counter > 50000) {
            break;
        }
    }

    ReleaseDC(NULL, hdc);

    return 0;
}

// PAYLOAD 2
DWORD WINAPI bouncingCircles(LPVOID lpParam) {
    HDC hdc = GetDC(NULL);
    int x = 100, y = 100;
    int dx = 25, dy = 50;
    int radius = 60;
    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);
    int counter = 0;
    RECT rect = {x - radius, y - radius, x + radius, y + radius};


    while (true) {
        FillRect(hdc, &rect, (HBRUSH)GetSysColorBrush(COLOR_DESKTOP));
        COLORREF color = RGB(rand() % 256, rand() % 256, rand() % 256);
        HBRUSH brush = CreateSolidBrush(color);
        SelectObject(hdc, brush);

        x += dx;
        y += dy;
        
        if (x - radius < 0 || x + radius > w) { dx = -dx; }
        if (y - radius < 0 || y + radius > h) { dy = -dy; }

        Ellipse(hdc, x - radius, y - radius, x + radius, y + radius);
        DeleteObject(brush);
        counter++;

        if (counter > 200) {
            break;
        }
    }

    ReleaseDC(NULL, hdc);

    return 0;
}

DWORD WINAPI sizeChangingRects(LPVOID lpParam) {
    HDC hdc = GetDC(NULL);
    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);
    int counter = 0;
        RECT rect = {rand() % w, rand() % h, rand() % w, rand() % h};
        COLORREF color = RGB(rand() % 256, rand() % 256, rand() % 256);
        HBRUSH brush = CreateSolidBrush(color);
        SelectObject(hdc, brush);
        Rectangle(hdc, rect.left, rect.top, rect.right, rect.bottom);
        while (true) {
            rect.left -= 1;
            rect.top -= 1;
            rect.right += 1;
            rect.bottom +=  1;
            Rectangle(hdc, rect.left, rect.top, rect.right, rect.bottom);
            if (rect.left < 0) { rect.left += 1; }
            if (rect.top < 0) { rect.top += 1; }
            if (rect.right > w) { rect.right -= 1; }
            if (rect.bottom > h) { rect.bottom -= 1; }
            counter++;
            if (counter > 100) { break; }
        }
    DeleteObject(brush);
    ReleaseDC(NULL, hdc);

    return 0;
}

DWORD WINAPI createDots(LPVOID lpParam) {
    HDC hdc = GetDC(NULL);
    int counter = 0;
    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);

    while (true) {
        int x = rand() % w;
        int y = rand() % h;
        int size = rand() % (10 - 1 + 1) + 1;
        HBRUSH brush = CreateSolidBrush(RGB(rand() % 256, rand() % 256, rand() % 256));
        SelectObject(hdc, brush);
        Rectangle(hdc, x, y, x + size, y + size);
        DeleteObject(brush);
        counter++;
        if (counter > 250) { break; }
    }

    ReleaseDC(NULL, hdc);

    return 0;
}

DWORD WINAPI shiftRectangles(LPVOID lpParam) {
    HDC hdc = GetDC(NULL);
    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);
    int offset = w / 10;
    RECT rect1 = {0, 0, w / 10, h};
    RECT rect2 = {w - w / 10, 0, w, h};
    RECT rect = {0, 0, w, h};
    
    COLORREF color1 = RGB(rand() % 256, rand() % 256, rand() % 256);
    COLORREF color2 = RGB(rand() % 256, rand() % 256, rand() % 256);
    HBRUSH brush1 = CreateSolidBrush(color1);
    HBRUSH brush2 = CreateSolidBrush(color2);
    SelectObject(hdc, brush1);
    Rectangle(hdc, rect1.left, rect1.top, rect1.right, rect1.bottom);
    SelectObject(hdc, brush2);
    Rectangle(hdc, rect2.left, rect2.top, rect2.right, rect2.bottom);
    DeleteObject(brush1);
    DeleteObject(brush2);

    for (int i = 0; i < 47; i++) {
        COLORREF c1 = RGB(rand() % 256, rand() % 256, rand() % 256);
        COLORREF c2 = RGB(rand() % 256, rand() % 256, rand() % 256);
        HBRUSH b1 = CreateSolidBrush(c1);
        HBRUSH b2 = CreateSolidBrush(c2);
        SelectObject(hdc, b1);
        Rectangle(hdc, rect1.left + offset, rect1.top, rect1.right, rect1.bottom);
        SelectObject(hdc, b2);
        Rectangle(hdc, rect2.left, rect2.top, rect2.right - offset, rect2.bottom);
        DeleteObject(b1);
        DeleteObject(b2);
        offset += w / 110;
    }

    for (int i = 0; i < 65; i++) {
        COLORREF c3 = RGB(rand() % 256, rand() % 256, rand() % 256);
        COLORREF c4 = RGB(rand() % 256, rand() % 256, rand() % 256);
        HBRUSH b3 = CreateSolidBrush(c3);
        HBRUSH b4 = CreateSolidBrush(c4);
        SelectObject(hdc, b3);
        Rectangle(hdc, rect1.left + offset, rect1.top, rect1.right, rect1.bottom);
        SelectObject(hdc, b4);
        Rectangle(hdc, rect2.left, rect2.top, rect2.right - offset, rect2.bottom);
        DeleteObject(b3);
        DeleteObject(b4);
        offset -= w / 110;
    }

    for (int i = 0; i < 10; i++) {
        COLORREF c5 = RGB(rand() % 256, rand() % 256, rand() % 256);
        COLORREF c6 = RGB(rand() % 256, rand() % 256, rand() % 256);
        HBRUSH b5 = CreateSolidBrush(c5);
        HBRUSH b6 = CreateSolidBrush(c6);
        SelectObject(hdc, b5);
        Rectangle(hdc, rect1.left, rect1.top, rect1.right, rect1.bottom);
        SelectObject(hdc, b6);
        Rectangle(hdc, rect2.left, rect2.top, rect2.right, rect2.bottom);
        DeleteObject(b5);
        DeleteObject(b6);
    }

    for (int i = 0; i < 33; i++) {
        COLORREF color = RGB(rand() % 256, rand() % 256, rand() % 256);
        HBRUSH brush = CreateSolidBrush(color);
        SelectObject(hdc, brush);
        Rectangle(hdc, rect.left, rect.top, rect.right, rect.bottom);
        DeleteObject(brush);
    }

    ReleaseDC(NULL, hdc);

    return 0;
}

wchar_t randUnicodeChar() {
    uint32_t unicode = rand() % 0x110000;

    while ((unicode >= 0x0000 && unicode <= 0x001F) || 
        (unicode == 0x007F) || 
        (unicode >= 0x4E00 && unicode <= 0x9FFF) || 
        (unicode >= 0x3400 && unicode <= 0x4DBF) || 
        (unicode >= 0x20000 && unicode <= 0x2A6DF) ||
        (unicode >= 0x2F800 && unicode <= 0x2FA1F) || 
        (unicode >= 0xE000 && unicode <= 0xF8FF) ||
        (unicode >= 0xF0000 && unicode <= 0xFFFFD)) {
        unicode = rand() % 0x110000;
    }

    return static_cast<wchar_t>(unicode);
}

WCHAR* genRandUniStr(int len) {
    WCHAR* result = new WCHAR[len + 1];
    
    for (int i = 0; i < len; i++) {
        result[i] = randUnicodeChar();
    }

    result[len] = L'\0';
    
    return result;
}

DWORD WINAPI msgBox(LPVOID lpParam) {
    BYTE num = rand() % (50 - 5 + 1) + 5;
    WCHAR* randStr1 = genRandUniStr(num);
    WCHAR* randStr2 = genRandUniStr(num);
    MessageBoxW(NULL, randStr1, randStr2, MB_OK | MB_ICONQUESTION);
    delete[] randStr1;
    delete[] randStr2;
    return 0;
}

DWORD WINAPI msgBoxes(LPVOID lpParam) {
    for (int i = 0; i < 250; i++) {
        CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)msgBox, NULL, 0, NULL);
    }
    Sleep(3000);

    return 0;
}

// PAYLOAD 3
DWORD WINAPI staticEffect(LPVOID lpParam) {
    HDC hdc = GetDC(NULL);
    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);
    int counter = 0;

    while (true) {
        int x = rand() % w;
        int y = rand() % h;
        BitBlt(hdc, x, y, w, h, hdc, 0, 0, SRCINVERT);
        BitBlt(hdc, 0, 0, w, h, hdc, x, y, SRCINVERT);
        counter++;
        if (counter > 50) { break; }
    }

    ReleaseDC(NULL, hdc);

    return 0;
}

DWORD WINAPI glitchEffect(LPVOID lpParam) {
    HDC hdc = GetDC(NULL);
    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);
    int counter = 0;

    while (true) {
        int x = rand() % w;
        int y = rand() % h;
        BitBlt(hdc, x, y, w, h, hdc, 0, 0, NOTSRCERASE);
        BitBlt(hdc, 0, 0, w, h, hdc, x, y, SRCPAINT);
        BitBlt(hdc, 0, 0, w, h, hdc, x, y, NOTSRCERASE);
        BitBlt(hdc, x, y, w, h, hdc, 0, 0, SRCPAINT);
        counter++;
        if (counter > 30) { break; }
    }

    ReleaseDC(NULL, hdc);

    return 0;
}

DWORD WINAPI screenCopy(LPVOID lpParam) {
    HDC hdc = GetDC(NULL);
    HDC mem = CreateCompatibleDC(hdc);
    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);
    int counter = 0;
    
    HBITMAP bitmap = CreateCompatibleBitmap(hdc, w, h);
    HBITMAP oldBitmap = (HBITMAP)SelectObject(mem, bitmap);

    int width = 100;
    int height = 100;
    
    while (true) {
        int x = rand() % (w - 100);
        int y = rand() % (h - 100);
        BitBlt(mem, 0, 0, width, height, hdc, x, y, SRCCOPY);
        BitBlt(hdc, rand() % w, rand() % h, width, height, mem, 0, 0, NOTSRCCOPY);
        counter++;
        if (counter > 100) { break; }
    }

    SelectObject(mem, oldBitmap);
    DeleteObject(bitmap);
    DeleteDC(mem);
    ReleaseDC(NULL, hdc);

    return 0;
}

DWORD WINAPI darkRectsEffect(LPVOID lpParam) {
    HDC hdc = GetDC(NULL);
    HDC mem = CreateCompatibleDC(hdc);
    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);
    int counter = 0;
    
    HBITMAP bitmap = CreateCompatibleBitmap(hdc, w, h);
    HBITMAP oldBitmap = (HBITMAP)SelectObject(mem, bitmap);

    int width = w;
    int height = h;
    
    while (true) {
        int x = rand() % w;
        int y = rand() % h;
        BitBlt(mem, 0, 0, width, height, hdc, x, y, SRCERASE);
        BitBlt(hdc, rand() % w, rand() % h, width, height, mem, 0, 0, SRCERASE);
        counter++;
        if (counter > 100) { break; }
    }

    SelectObject(mem, oldBitmap);
    DeleteObject(bitmap);
    DeleteDC(mem);
    ReleaseDC(NULL, hdc);

    return 0;
}

DWORD WINAPI moveEffect(LPVOID lpParam) {
    HDC hdc = GetDC(NULL);
    int counter = 0;
    while (true) {
        BitBlt(hdc, 1, 10, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), hdc, 10, 1, SRCERASE);
        counter++;
        if (counter > 100) { break; }
    }

    ReleaseDC(NULL, hdc);

    return 0;
}

DWORD WINAPI darkEffect(LPVOID lpParam) {
    HDC hdc = GetDC(NULL);
    for (int i = 0; i < 3; i++) {
        BitBlt(hdc, rand() % 5, rand() % 5, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), hdc, rand() % 10, rand() % 10, SRCAND);
        BitBlt(hdc, rand() % 10, rand() % 10, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), hdc, rand() % 5, rand() % 5, SRCAND);
        BitBlt(hdc, rand() % 10, rand() % 10, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), hdc, rand() % 15, rand() % 15, SRCAND);
        BitBlt(hdc, rand() % 15, rand() % 15, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), hdc, rand() % 10, rand() % 10, SRCAND);
        BitBlt(hdc, rand() % 20, rand() % 20, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), hdc, rand() % 20, rand() % 20, SRCAND);
        BitBlt(hdc, rand() % 25, rand() % 25, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), hdc, rand() % 15, rand() % 15, SRCAND);
        BitBlt(hdc, rand() % 30, rand() % 30, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), hdc, rand() % 25, rand() % 25, SRCAND);
        BitBlt(hdc, rand() % 35, rand() % 35, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), hdc, rand() % 20, rand() % 20, SRCAND);
        BitBlt(hdc, rand() % 40, rand() % 40, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), hdc, rand() % 30, rand() % 30, SRCAND);
        BitBlt(hdc, rand() % 45, rand() % 45, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), hdc, rand() % 25, rand() % 25, SRCAND);
        BitBlt(hdc, rand() % 50, rand() % 50, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), hdc, rand() % 50, rand() % 50, SRCAND);
    }

    ReleaseDC(NULL, hdc);

    return 0;
}

DWORD WINAPI horizontalStretch(LPVOID lpParam) {
    int counter = 0;
	while(true) {
        HDC hdc = GetDC(NULL);
        int w = GetSystemMetrics(SM_CXSCREEN);
        int h = GetSystemMetrics(SM_CYSCREEN);
		StretchBlt(hdc, -10, 0, w + 50, h, hdc, 0, 0, w, h, SRCCOPY);
		ReleaseDC(NULL, hdc);
        counter++;
        if (counter > 100) { break; }
	}

    return 0;
}

DWORD WINAPI verticalStretch(LPVOID lpParam) {
    int counter = 0;
	while(true) {
        HDC hdc = GetDC(NULL);
        int w = GetSystemMetrics(SM_CXSCREEN);
        int h = GetSystemMetrics(SM_CYSCREEN);
		StretchBlt(hdc, -10, 0, w, h + 50, hdc, 0, 0, w, h, SRCCOPY);
		ReleaseDC(NULL, hdc);
        counter++;
        if (counter > 100) { break; }
	}

    return 0;
}

DWORD WINAPI box(LPVOID lpParam) {
    MessageBox(NULL, NULL, NULL, MB_OK);
    return 0;
}

void clear() {
    CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)box, NULL, 0, NULL);
}

DWORD WINAPI screenInvert(LPVOID lpParam) {
    HDC hdc = GetDC(NULL);
    int counter = 0;
    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);
    while (true) {
        PatBlt(hdc, 0, 0, w, h, PATINVERT);
        Sleep(100);
        counter++;
        if (counter > 20) { break; }
    }

    ReleaseDC(NULL, hdc);

    return 0;
}

DWORD WINAPI screenRepeat(LPVOID lpParam) {
    HDC hdc = GetDC(NULL);
    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);
    int counter = 0;
    while (true) {
        int x = rand() % w;
        int y = rand() % h;
        BitBlt(hdc, 10, 10, w, h, hdc, x, y, SRCCOPY);
        BitBlt(hdc, x, y, w, h, hdc, 10, 10, SRCCOPY);
        counter++;
        if (counter > 100) { break; }
    }

    return 0;
}

DWORD WINAPI moreLines(LPVOID lpParam) {
    HDC hdc = GetDC(NULL);
    int counter = 0;
    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);
    std::vector<int> types = {PS_SOLID, PS_DOT, PS_DASH, PS_DASHDOT, PS_DASHDOTDOT};

    while (true) {
        int type = rand() % 4;
        int size = rand() % (20 - 1 + 1) + 1;
        POINT points[] = {{rand() % w, rand() % h}, {rand() % w, rand() % h}, {rand() % w, rand() % h}, {rand() % w, rand() % h}};
        COLORREF color = RGB(rand() % 256, rand() % 256, rand() % 256);
        HPEN pen = CreatePen(types[type], size, color);
        SelectObject(hdc, pen);
        PolyBezier(hdc, points, 4);
        DeleteObject(pen);
        counter++;
        if (counter > 100) { break; }
    }

    ReleaseDC(NULL, hdc);

    return 0;
}

DWORD WINAPI waveEffect(LPVOID lpParam) {
    HDC hdc = GetDC(NULL);
    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);
    int counter = 0;
    int waveHeight = 100;

        for (int i = 0; i < h; i += 5) {
            int offset1 = (sin(i * 0.1) * waveHeight);
            int offset2 = (cos(i * 0.1) * waveHeight);
            StretchBlt(hdc, 0, i, w, 5, hdc, 0, i + offset1, w, 5, SRCCOPY);
            StretchBlt(hdc, 0, i, w, 5, hdc, 0, i + offset2, w, 5, SRCCOPY);
        }

    ReleaseDC(NULL, hdc);

    return 0;
}

// PAYLOAD 4
typedef union _RGBQUAD {
	COLORREF rgb;
	struct {
		BYTE b;
		BYTE g;
		BYTE r;
		BYTE Reserved;
	};
}_RGBQUAD, * PRGBQUAD;

DWORD WINAPI fractal1(LPVOID lpParam) {
	int time = GetTickCount();
	int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);
	RGBQUAD* data = (RGBQUAD*)VirtualAlloc(0, (w * h + w) * sizeof(RGBQUAD), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	for (int i = 0; i < 100; i++, i += 3) {
		HDC hdc = GetDC(NULL);
		HDC mem = CreateCompatibleDC(hdc);
		HBITMAP hbm = CreateBitmap(w, h, 1, 32, data);
		SelectObject(mem, hbm);
		BitBlt(mem, 0, 0, w, h, hdc, 0, 0, SRCCOPY);
		GetBitmapBits(hbm, w * h * 4, data);
		int v = 0;
		BYTE byte = 0;
		if ((GetTickCount() - time) > 1000)
			byte = rand() % 15;
		for (int i = 0; w * h > i; i++) {
			int x = i % w, y = i / w;
			if (!(i % h) && !(rand() % 10))
				v = rand() % 100;
			*((BYTE*)data + 4 * i + v) += tan(~x^v + ~y^v) * M_PI;
		}
		SetBitmapBits(hbm, w * h * 4, data);
		BitBlt(hdc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
		DeleteObject(hbm);
		DeleteObject(mem);
	}

    return 0;
}

DWORD WINAPI fractal2(LPVOID lpParam) {
	int time = GetTickCount();
	int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);
	RGBQUAD* data = (RGBQUAD*)VirtualAlloc(0, (w * h + w) * sizeof(RGBQUAD), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	for (int i = 0; i < 300; i++, i += 3) {
		HDC hdc = GetDC(NULL);
		HDC mem = CreateCompatibleDC(hdc);
		HBITMAP hbm = CreateBitmap(w, h, 1, 32, data);
		SelectObject(mem, hbm);
		BitBlt(mem, 0, 0, w, h, hdc, 0, 0, SRCCOPY);
		GetBitmapBits(hbm, w * h * 4, data);
		int v = 0;
		BYTE byte = 0;
		if ((GetTickCount() - time) > 1000)
			byte = rand() % 15;
		for (int i = 0; w * h > i; i++) {
			int x = i % w, y = i / w;
			if (!(i % h) && !(rand() % 10))
				v = rand() % 100;
			*((BYTE*)data + 4 * i + v) += (sin(x) + sin(y)) * M_PI;
		}
		SetBitmapBits(hbm, w * h * 4, data);
		BitBlt(hdc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
		DeleteObject(hbm);
		DeleteObject(mem);
	}

    return 0;
}

DWORD WINAPI fractal3(LPVOID lpParam) {
	int time = GetTickCount();
	int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);
	RGBQUAD* data = (RGBQUAD*)VirtualAlloc(0, (w * h + w) * sizeof(RGBQUAD), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	for (int i = 0; i < 100; i++, i += 3) {
		HDC hdc = GetDC(NULL);
		HDC mem = CreateCompatibleDC(hdc);
		HBITMAP hbm = CreateBitmap(w, h, 1, 32, data);
		SelectObject(mem, hbm);
		BitBlt(mem, 0, 0, w, h, hdc, 0, 0, SRCCOPY);
		GetBitmapBits(hbm, w * h * 4, data);
		int v = 0;
		BYTE byte = 0;
		if ((GetTickCount() - time) > 1000)
			byte = rand() % 15;
		for (int i = 0; w * h > i; i++) {
			int x = i % w, y = i / w;
			if (!(i % h) && !(rand() % 10))
				v = rand() % 100;
			*((BYTE*)data + 4 * i + v) += x^y;
		}
		SetBitmapBits(hbm, w * h * 4, data);
		BitBlt(hdc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
		DeleteObject(hbm);
		DeleteObject(mem);
	}

    return 0;
}

DWORD WINAPI fractal4(LPVOID lpParam) {
	int time = GetTickCount();
	int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);
	RGBQUAD* data = (RGBQUAD*)VirtualAlloc(0, (w * h + w) * sizeof(RGBQUAD), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	for (int i = 0; i < 100; i++, i += 3) {
		HDC hdc = GetDC(NULL);
		HDC mem = CreateCompatibleDC(hdc);
		HBITMAP hbm = CreateBitmap(w, h, 1, 32, data);
		SelectObject(mem, hbm);
		BitBlt(mem, 0, 0, w, h, hdc, 0, 0, SRCCOPY);
		GetBitmapBits(hbm, w * h * 4, data);
		int v = 0;
		BYTE byte = 0;
		if ((GetTickCount() - time) > 1000)
			byte = rand() % 15;
		for (int i = 0; w * h > i; i++) {
			int x = i % w, y = i / w;
			if (!(i % h) && !(rand() % 10))
				v = rand() % 100;
			*((BYTE*)data + 4 * i + v) += x|y;
		}
		SetBitmapBits(hbm, w * h * 4, data);
		BitBlt(hdc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
		DeleteObject(hbm);
		DeleteObject(mem);
	}

    return 0;
}

DWORD WINAPI fractal5(LPVOID lpParam) {
	int time = GetTickCount();
	int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);
	RGBQUAD* data = (RGBQUAD*)VirtualAlloc(0, (w * h + w) * sizeof(RGBQUAD), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	for (int i = 0; i < 100; i++, i += 3) {
		HDC hdc = GetDC(NULL);
		HDC mem = CreateCompatibleDC(hdc);
		HBITMAP hbm = CreateBitmap(w, h, 1, 32, data);
		SelectObject(mem, hbm);
		BitBlt(mem, 0, 0, w, h, hdc, 0, 0, SRCCOPY);
		GetBitmapBits(hbm, w * h * 4, data);
		int v = 0;
		BYTE byte = 0;
		if ((GetTickCount() - time) > 1000)
			byte = rand() % 15;
		for (int i = 0; w * h > i; i++) {
			int x = i % w, y = i / w;
			if (!(i % h) && !(rand() % 10))
				v = rand() % 100;
			*((BYTE*)data + 4 * i + v) += x&y;
		}
		SetBitmapBits(hbm, w * h * 4, data);
		BitBlt(hdc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
		DeleteObject(hbm);
		DeleteObject(mem);
	}

    return 0;
}

DWORD WINAPI fractal6(LPVOID lpParam) {
	int time = GetTickCount();
	int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);
	RGBQUAD* data = (RGBQUAD*)VirtualAlloc(0, (w * h + w) * sizeof(RGBQUAD), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	for (int i = 0; i < 500; i++, i += 3) {
		HDC hdc = GetDC(NULL);
		HDC mem = CreateCompatibleDC(hdc);
		HBITMAP hbm = CreateBitmap(w, h, 1, 32, data);
		SelectObject(mem, hbm);
		BitBlt(mem, 0, 0, w, h, hdc, 0, 0, SRCCOPY);
		GetBitmapBits(hbm, w * h * 4, data);
		int v = 0;
		BYTE byte = 0;
		if ((GetTickCount() - time) > 1000)
			byte = rand() % 15;
		for (int i = 0; w * h > i; i++) {
			int x = i % w, y = i / w;
			if (!(i % h) && !(rand() % 10))
				v = rand() % 100;
			*((BYTE*)data + 4 * i + v) += x;
		}
		SetBitmapBits(hbm, w * h * 4, data);
		BitBlt(hdc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
		DeleteObject(hbm);
		DeleteObject(mem);
	}

    return 0;
}

DWORD WINAPI fractal7(LPVOID lpParam) {
	int time = GetTickCount();
	int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);
	RGBQUAD* data = (RGBQUAD*)VirtualAlloc(0, (w * h + w) * sizeof(RGBQUAD), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	for (int i = 0; i < 500; i++, i += 3) {
		HDC hdc = GetDC(NULL);
		HDC mem = CreateCompatibleDC(hdc);
		HBITMAP hbm = CreateBitmap(w, h, 1, 32, data);
		SelectObject(mem, hbm);
		BitBlt(mem, 0, 0, w, h, hdc, 0, 0, SRCCOPY);
		GetBitmapBits(hbm, w * h * 4, data);
		int v = 0;
		BYTE byte = 0;
		if ((GetTickCount() - time) > 1000)
			byte = rand() % 15;
		for (int i = 0; w * h > i; i++) {
			int x = i % w, y = i / w;
			if (!(i % h) && !(rand() % 10))
				v = rand() % 100;
			*((BYTE*)data + 4 * i + v) += y;
		}
		SetBitmapBits(hbm, w * h * 4, data);
		BitBlt(hdc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
		DeleteObject(hbm);
		DeleteObject(mem);
	}

    return 0;
}

DWORD WINAPI fractal8(LPVOID lpParam) {
	int time = GetTickCount();
	int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);
	RGBQUAD* data = (RGBQUAD*)VirtualAlloc(0, (w * h + w) * sizeof(RGBQUAD), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	for (int i = 0; i < 400; i++, i += 3) {
		HDC hdc = GetDC(NULL);
		HDC mem = CreateCompatibleDC(hdc);
		HBITMAP hbm = CreateBitmap(w, h, 1, 32, data);
		SelectObject(mem, hbm);
		BitBlt(mem, 0, 0, w, h, hdc, 0, 0, SRCCOPY);
		GetBitmapBits(hbm, w * h * 4, data);
		int v = 0;
		BYTE byte = 0;
		if ((GetTickCount() - time) > 1000)
			byte = rand() % 15;
		for (int i = 0; w * h > i; i++) {
			int x = i % w, y = i / w;
			if (!(i % h) && !(rand() % 10))
				v = rand() % 100;
			*((BYTE*)data + 4 * i + v) += tan(sin(sqrt(x)) + cos(sqrt(y)));
		}
		SetBitmapBits(hbm, w * h * 4, data);
		BitBlt(hdc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
		DeleteObject(hbm);
		DeleteObject(mem);
	}

    return 0;
}

DWORD WINAPI fractal9(LPVOID lpParam) {
	int time = GetTickCount();
	int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);
	RGBQUAD* data = (RGBQUAD*)VirtualAlloc(0, (w * h + w) * sizeof(RGBQUAD), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	for (int i = 0; i < 300; i++, i += 3) {
		HDC hdc = GetDC(NULL);
		HDC mem = CreateCompatibleDC(hdc);
		HBITMAP hbm = CreateBitmap(w, h, 1, 32, data);
		SelectObject(mem, hbm);
		BitBlt(mem, 0, 0, w, h, hdc, 0, 0, SRCCOPY);
		GetBitmapBits(hbm, w * h * 4, data);
		int v = 0;
		BYTE byte = 0;
		if ((GetTickCount() - time) > 1000)
			byte = rand() % 15;
		for (int i = 0; w * h > i; i++) {
			int x = i % w, y = i / w;
			if (!(i % h) && !(rand() % 10))
				v = rand() % 100;
			*((BYTE*)data + 4 * i + v) += tan(sin(sqrt(x)) + cos(sqrt(y)) * exp(-sqrt(x + y))) * M_PI;
		}
		SetBitmapBits(hbm, w * h * 4, data);
		BitBlt(hdc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
		DeleteObject(hbm);
		DeleteObject(mem);
	}

    return 0;
}

DWORD WINAPI fractal10(LPVOID lpParam) {
	int time = GetTickCount();
	int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);
	RGBQUAD* data = (RGBQUAD*)VirtualAlloc(0, (w * h + w) * sizeof(RGBQUAD), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	for (int i = 0; i < 200; i++, i += 3) {
		HDC hdc = GetDC(NULL);
		HDC mem = CreateCompatibleDC(hdc);
		HBITMAP hbm = CreateBitmap(w, h, 1, 32, data);
		SelectObject(mem, hbm);
		BitBlt(mem, 0, 0, w, h, hdc, 0, 0, SRCCOPY);
		GetBitmapBits(hbm, w * h * 4, data);
		int v = 0;
		BYTE byte = 0;
		if ((GetTickCount() - time) > 1000)
			byte = rand() % 15;
		for (int i = 0; w * h > i; i++) {
			int x = i % w, y = i / w;
			if (!(i % h) && !(rand() % 10))
				v = rand() % 100;
			*((BYTE*)data + 4 * i + v) /= (~(x^y))^(~(x|y))&v;
		}
		SetBitmapBits(hbm, w * h * 4, data);
		BitBlt(hdc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
		DeleteObject(hbm);
		DeleteObject(mem);
	}

    return 0;
}

DWORD WINAPI fractal11(LPVOID lpParam) {
	int time = GetTickCount();
	int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);
	RGBQUAD* data = (RGBQUAD*)VirtualAlloc(0, (w * h + w) * sizeof(RGBQUAD), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	for (int i = 0; i < 200; i++, i += 3) {
		HDC hdc = GetDC(NULL);
		HDC mem = CreateCompatibleDC(hdc);
		HBITMAP hbm = CreateBitmap(w, h, 1, 32, data);
		SelectObject(mem, hbm);
		BitBlt(mem, 0, 0, w, h, hdc, 0, 0, SRCCOPY);
		GetBitmapBits(hbm, w * h * 4, data);
		int v = 0;
		BYTE byte = 0;
		if ((GetTickCount() - time) > 1000)
			byte = rand() % 15;
		for (int i = 0; w * h > i; i++) {
			int x = i % w, y = i / w;
			if (!(i % h) && !(rand() % 10))
				v = rand() % 100;
			*((BYTE*)data + 4 * i + v) *= (~(x^y))^(~(x|y))&v;
		}
		SetBitmapBits(hbm, w * h * 4, data);
		BitBlt(hdc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
		DeleteObject(hbm);
		DeleteObject(mem);
	}

    return 0;
}

DWORD WINAPI fractal12(LPVOID lpParam) {
	int time = GetTickCount();
	int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);
	RGBQUAD* data = (RGBQUAD*)VirtualAlloc(0, (w * h + w) * sizeof(RGBQUAD), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	for (int i = 0; i < 50; i++, i += 3) {
		HDC hdc = GetDC(NULL);
		HDC mem = CreateCompatibleDC(hdc);
		HBITMAP hbm = CreateBitmap(w, h, 1, 32, data);
		SelectObject(mem, hbm);
		BitBlt(mem, 0, 0, w, h, hdc, 0, 0, SRCCOPY);
		GetBitmapBits(hbm, w * h * 4, data);
		int v = 0;
		BYTE byte = 0;
		if ((GetTickCount() - time) > 1000)
			byte = rand() % 15;
		for (int i = 0; w * h > i; i++) {
			int x = i % w, y = i / w;
			if (!(i % h) && !(rand() % 10))
				v = rand() % 100;
			*((BYTE*)data + 4 * i + v) += pow(x, y);
		}
		SetBitmapBits(hbm, w * h * 4, data);
		BitBlt(hdc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
		DeleteObject(hbm);
		DeleteObject(mem);
	}

    return 0;
}

// 4 Sounds
VOID WINAPI sound1() {
	HWAVEOUT hWaveOut = 0;
	WAVEFORMATEX wfx = {1, WAVE_FORMAT_PCM, 10000, 10000, 1, 8, 0};
	waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);
	char buffer[10000 * 30] = {};

	for (DWORD t = 0; t < sizeof(buffer); t++) {
		buffer[t] = static_cast<char>(t*((t&4096?t%65536<59392?7:t&7:16)+(1&t>>14))>>(3&-t>>(t&2048?2:10))|t>>(t&16384?t&4096?10:3:2));
	}

	WAVEHDR header = {buffer, sizeof(buffer), 0, 0, 0, 0, 0, 0};
	waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
	waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
	waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
	waveOutClose(hWaveOut);
}

VOID WINAPI sound2() {
	HWAVEOUT hWaveOut = 0;
	WAVEFORMATEX wfx = {1, WAVE_FORMAT_PCM, 7000, 7000, 1, 8, 0};
	waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);
	char buffer[7000 * 30] = {};

	for (DWORD t = 0; t < sizeof(buffer); t++) {
		buffer[t] = static_cast<char>(5*t&t>>7|3*t&t>>10);
	}

	WAVEHDR header = {buffer, sizeof(buffer), 0, 0, 0, 0, 0, 0};
	waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
	waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
	waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
	waveOutClose(hWaveOut);
}

VOID WINAPI sound3() {
	HWAVEOUT hWaveOut = 0;
	WAVEFORMATEX wfx = {1, WAVE_FORMAT_PCM, 20000, 20000, 1, 8, 0};
	waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);
	char buffer[20000 * 30] = {};

	for (DWORD t = 0; t < sizeof(buffer); t++) {
		buffer[t] = static_cast<char>(t/8>>(t>>9)*t/((t>>14&3)+4));
	}

	WAVEHDR header = {buffer, sizeof(buffer), 0, 0, 0, 0, 0, 0};
	waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
	waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
	waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
	waveOutClose(hWaveOut);
}

VOID WINAPI sound4() {
	HWAVEOUT hWaveOut = 0;
	WAVEFORMATEX wfx = {1, WAVE_FORMAT_PCM, 9000, 9000, 1, 8, 0};
	waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);
	char buffer[10000 * 35] = {};

	for (DWORD t = 0; t < sizeof(buffer); t++) {
		buffer[t] = static_cast<char>(t|t%255&(t)+t);
	}

	WAVEHDR header = {buffer, sizeof(buffer), 0, 0, 0, 0, 0, 0};
	waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
	waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
	waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
	waveOutClose(hWaveOut);
}

int main() {
    int confirm = MessageBoxA(NULL, "This is a malware. Do you want to run?", "colors.exe", MB_YESNO | MB_ICONERROR);

    if (confirm == IDNO) {
        exit(0);
    } else if (confirm == IDYES) {
        srand(static_cast<unsigned int>(time(nullptr)));
        Timer t;

        t.start();
        sound1();
        HANDLE thread0 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)circles, NULL, 0, NULL);
        Sleep(3750);
        clear();
        TerminateThread(thread0, 0);
        CloseHandle(thread0);
        HANDLE thread1 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)lines, NULL, 0, NULL);
        Sleep(3750);
        clear();
        TerminateThread(thread1, 0);
        CloseHandle(thread1);
        HANDLE thread2 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)rectangles, NULL, 0, NULL);
        Sleep(3750);
        clear();
        TerminateThread(thread2, 0);
        CloseHandle(thread2);
        HANDLE thread3 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)polygons, NULL, 0, NULL);
        Sleep(3750);
        clear();
        TerminateThread(thread3, 0);
        CloseHandle(thread3);
        HANDLE thread4 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)text, NULL, 0, NULL);
        Sleep(3750);
        clear();
        TerminateThread(thread4, 0);
        CloseHandle(thread4);
        HANDLE thread5 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)iconSpam, NULL, 0, NULL);
        Sleep(3750);
        clear();
        TerminateThread(thread5, 0);
        CloseHandle(thread5);
        HANDLE thread6 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)bodyLineCircles, NULL, 0, NULL);
        Sleep(3750);
        clear();
        TerminateThread(thread6, 0);
        CloseHandle(thread6);
        HANDLE thread7 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)lineCircles, NULL, 0, NULL);
        Sleep(3750);
        clear();
        TerminateThread(thread7, 0);
        CloseHandle(thread7);
        std::clog << "Elapsed Time From Payload 1: " << t.elapsed() << std::endl;

        t.start();
        sound2();
        HANDLE thread8 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)bouncingCircles, NULL, 0, NULL);
        Sleep(6000);
        clear();
        TerminateThread(thread8, 0);
        CloseHandle(thread8);
        HANDLE thread9 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)sizeChangingRects, NULL, 0, NULL);
        Sleep(6000);
        clear();
        TerminateThread(thread9, 0);
        CloseHandle(thread9);
        HANDLE thread10 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)createDots, NULL, 0, NULL);
        Sleep(6000);
        clear();
        TerminateThread(thread10, 0);
        CloseHandle(thread10);
        HANDLE thread11 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)shiftRectangles, NULL, 0, NULL);
        Sleep(6000);
        clear();
        TerminateThread(thread11, 0);
        CloseHandle(thread11);
        HANDLE thread12 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)msgBoxes, NULL, 0, NULL);
        Sleep(6000);
        clear();
        TerminateThread(thread12, 0);
        CloseHandle(thread12);
        std::clog << "Elapsed Time From Payload 2: " << t.elapsed() << std::endl;

        t.start();
        sound3();
        HANDLE thread13 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)staticEffect, NULL, 0, NULL);
        Sleep(2500);
        clear();
        TerminateThread(thread13, 0);
        CloseHandle(thread13);
        HANDLE thread14 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)glitchEffect, NULL, 0, NULL);
        Sleep(2500);
        clear();
        TerminateThread(thread14, 0);
        CloseHandle(thread14);
        HANDLE thread15 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)screenCopy, NULL, 0, NULL);
        Sleep(2500);
        clear();
        TerminateThread(thread15, 0);
        CloseHandle(thread15);
        HANDLE thread16 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)darkRectsEffect, NULL, 0, NULL);
        Sleep(2500);
        clear();
        TerminateThread(thread16, 0);
        CloseHandle(thread16);
        HANDLE thread17 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)moveEffect, NULL, 0, NULL);
        Sleep(2500);
        clear();
        TerminateThread(thread17, 0);
        CloseHandle(thread17);
        HANDLE thread18 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)darkEffect, NULL, 0, NULL);
        Sleep(2500);
        clear();
        TerminateThread(thread18, 0);
        CloseHandle(thread18);
        HANDLE thread19 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)horizontalStretch, NULL, 0, NULL);
        Sleep(2500);
        clear();
        TerminateThread(thread19, 0);
        CloseHandle(thread19);
        HANDLE thread20 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)verticalStretch, NULL, 0, NULL);
        Sleep(2500);
        clear();
        TerminateThread(thread20, 0);
        CloseHandle(thread20);
        HANDLE thread21 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)screenInvert, NULL, 0, NULL);
        Sleep(2500);
        clear();
        TerminateThread(thread21, 0);
        CloseHandle(thread21);
        HANDLE thread22 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)screenRepeat, NULL, 0, NULL);
        Sleep(2500);
        clear();
        TerminateThread(thread22, 0);
        CloseHandle(thread22);
        HANDLE thread23 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)moreLines, NULL, 0, NULL);
        Sleep(2500);
        clear();
        TerminateThread(thread23, 0);
        CloseHandle(thread23);
        HANDLE thread24 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)waveEffect, NULL, 0, NULL);
        Sleep(2500);
        clear();
        TerminateThread(thread24, 0);
        CloseHandle(thread24);
        std::clog << "Elapsed Time From Payload 3: " << t.elapsed() << std::endl;

        t.start();
        sound4();
        HANDLE thread25 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)fractal1, NULL, 0, NULL);
        Sleep(2500);
        clear();
        TerminateThread(thread25, 0);
        CloseHandle(thread25);
        HANDLE thread26 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)fractal2, NULL, 0, NULL);
        Sleep(2500);
        clear();
        TerminateThread(thread26, 0);
        CloseHandle(thread26);
        HANDLE thread27 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)fractal3, NULL, 0, NULL);
        Sleep(2500);
        clear();
        TerminateThread(thread27, 0);
        CloseHandle(thread27);
        HANDLE thread28 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)fractal4, NULL, 0, NULL);
        Sleep(2500);
        clear();
        TerminateThread(thread28, 0);
        CloseHandle(thread28);
        HANDLE thread29 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)fractal5, NULL, 0, NULL);
        Sleep(2500);
        clear();
        TerminateThread(thread29, 0);
        CloseHandle(thread29);
        HANDLE thread30 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)fractal6, NULL, 0, NULL);
        Sleep(2500);
        clear();
        TerminateThread(thread30, 0);
        CloseHandle(thread30);
        HANDLE thread31 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)fractal7, NULL, 0, NULL);
        Sleep(2500);
        clear();
        TerminateThread(thread31, 0);
        CloseHandle(thread31);
        HANDLE thread32 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)fractal8, NULL, 0, NULL);
        Sleep(2500);
        clear();
        TerminateThread(thread32, 0);
        CloseHandle(thread32);
        HANDLE thread33 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)fractal9, NULL, 0, NULL);
        Sleep(2500);
        clear();
        TerminateThread(thread33, 0);
        CloseHandle(thread33);
        HANDLE thread34 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)fractal10, NULL, 0, NULL);
        Sleep(2500);
        clear();
        TerminateThread(thread34, 0);
        CloseHandle(thread25);
        HANDLE thread35 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)fractal11, NULL, 0, NULL);
        Sleep(2500);
        clear();
        TerminateThread(thread35, 0);
        CloseHandle(thread35);
        HANDLE thread36 = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)fractal12, NULL, 0, NULL);
        Sleep(2500);
        clear();
        TerminateThread(thread36, 0);
        CloseHandle(thread36);
        std::clog << "Elapsed Time From Payload 4: " << t.elapsed() << std::endl;
    } else {
        exit(0);
    }

    return 0;
}