#include <windows.h>

HWND cells[9];
char board[9];
char player = 'X';
int turns = 0;

void resetGame()
{
    for (int i = 0; i < 9; i++)
    {
        board[i] = 0;
        SetWindowTextA(cells[i], "");
    }
    player = 'X';
    turns = 0;
}

bool checkWin()
{
    int w[8][3] = {{0, 1, 2}, {3, 4, 5}, {6, 7, 8}, {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, {0, 4, 8}, {2, 4, 6}};
    for (int i = 0; i < 8; i++)
        if (board[w[i][0]] == player && board[w[i][1]] == player && board[w[i][2]] == player)
            return true;
    return false;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    if (msg == WM_CREATE)
    {
        for (int i = 0; i < 9; i++)
            cells[i] = CreateWindowA("BUTTON", "", WS_CHILD | WS_VISIBLE,
                                     10 + (i % 3) * 100, 10 + (i / 3) * 100, 95, 95,
                                     hwnd, (HMENU)(INT_PTR)(100 + i), NULL, NULL);
        resetGame();
        return 0;
    }
    if (msg == WM_COMMAND)
    {
        int i = LOWORD(wp) - 100;
        if (i >= 0 && i < 9 && board[i] == 0)
        {
            board[i] = player;
            char text[2] = {player, 0};
            SetWindowTextA(cells[i], text);
            turns++;
            if (checkWin())
            {
                MessageBoxA(hwnd, player == 'X' ? "Player X wins!" : "Player O wins!", "XO", MB_OK);
                resetGame();
            }
            else if (turns == 9)
            {
                MessageBoxA(hwnd, "Draw!", "XO", MB_OK);
                resetGame();
            }
            else
            {
                player = (player == 'X') ? 'O' : 'X';
            }
        }
        return 0;
    }
    if (msg == WM_DESTROY)
    {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(hwnd, msg, wp, lp);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int show)
{
    WNDCLASSA wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = "XOGame";
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    RegisterClassA(&wc);

    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT r = {0, 0, 315, 315};
    AdjustWindowRect(&r, style, FALSE);
    HWND hwnd = CreateWindowA("XOGame", "XO Game", style, CW_USEDEFAULT, CW_USEDEFAULT,
                              r.right - r.left, r.bottom - r.top, NULL, NULL, hInst, NULL);
    ShowWindow(hwnd, show);

    MSG m;
    while (GetMessageA(&m, NULL, 0, 0))
    {
        TranslateMessage(&m);
        DispatchMessageA(&m);
    }
    return 0;
}
