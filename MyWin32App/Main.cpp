#define STRICT
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <wchar.h>

extern "C" {
    int add(int a, int b) { return a + b; }
    int subtract(int a, int b) { return a - b; }
    int multiply(int a, int b) { return a * b; }
    int divide(int a, int b) { if (b == 0) return 0; return a / b; }
}

LRESULT CALLBACK WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
HWND hEditA, hEditB, hStaticResult;

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    WNDCLASSEX wc = { sizeof(WNDCLASSEX) };
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszMenuName = NULL;
    wc.lpszClassName = L"CalcClass";
    wc.hIconSm = LoadIcon(NULL, IDI_APPLICATION);

    if (!RegisterClassEx(&wc)) return 0;

    HWND hWnd = CreateWindow(
        L"CalcClass",
        L"Калькулятор с библиотекой",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        450, 350,
        NULL, NULL, hInstance, NULL
    );

    if (!hWnd) return 0;

    CreateWindow(L"STATIC", L"Число A:", WS_CHILD | WS_VISIBLE,
        20, 30, 60, 25, hWnd, NULL, hInstance, NULL);
    hEditA = CreateWindow(L"EDIT", L"10", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_NUMBER,
        100, 30, 100, 25, hWnd, NULL, hInstance, NULL);

    CreateWindow(L"STATIC", L"Число B:", WS_CHILD | WS_VISIBLE,
        20, 80, 60, 25, hWnd, NULL, hInstance, NULL);
    hEditB = CreateWindow(L"EDIT", L"5", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_NUMBER,
        100, 80, 100, 25, hWnd, NULL, hInstance, NULL);

    CreateWindow(L"BUTTON", L"Сложение (A+B)", WS_CHILD | WS_VISIBLE,
        220, 30, 200, 30, hWnd, (HMENU)1, hInstance, NULL);
    CreateWindow(L"BUTTON", L"Вычитание (A-B)", WS_CHILD | WS_VISIBLE,
        220, 70, 200, 30, hWnd, (HMENU)2, hInstance, NULL);
    CreateWindow(L"BUTTON", L"Умножение (A×B)", WS_CHILD | WS_VISIBLE,
        220, 110, 200, 30, hWnd, (HMENU)3, hInstance, NULL);
    CreateWindow(L"BUTTON", L"Деление (A÷B)", WS_CHILD | WS_VISIBLE,
        220, 150, 200, 30, hWnd, (HMENU)4, hInstance, NULL);

    hStaticResult = CreateWindow(L"STATIC", L"Результат: введите числа и нажмите кнопку",
        WS_CHILD | WS_VISIBLE | SS_CENTER,
        20, 200, 400, 50, hWnd, NULL, hInstance, NULL);

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return (int)msg.wParam;
}

LRESULT CALLBACK WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        wchar_t bufA[32], bufB[32], resultStr[128];
        int a, b, result;

        GetWindowText(hEditA, bufA, 32);
        GetWindowText(hEditB, bufB, 32);
        a = (int)wcstol(bufA, NULL, 10);
        b = (int)wcstol(bufB, NULL, 10);

        if (id == 1) {
            result = add(a, b);
            swprintf(resultStr, 128, L"Сложение: %d + %d = %d", a, b, result);
        }
        else if (id == 2) {
            result = subtract(a, b);
            swprintf(resultStr, 128, L"Вычитание: %d - %d = %d", a, b, result);
        }
        else if (id == 3) {
            result = multiply(a, b);
            swprintf(resultStr, 128, L"Умножение: %d × %d = %d", a, b, result);
        }
        else if (id == 4) {
            if (b == 0) {
                swprintf(resultStr, 128, L"Деление: на ноль делить нельзя!");
            }
            else {
                result = divide(a, b);
                swprintf(resultStr, 128, L"Деление: %d ÷ %d = %d", a, b, result);
            }
        }
        else {
            break;
        }

        SetWindowText(hStaticResult, resultStr);
        break;
    }

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hWnd, uMsg, wParam, lParam);
    }
    return 0;
}