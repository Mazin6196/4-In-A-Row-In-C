#include <windows.h>
#include <tchar.h>

#define R 6 
#define C 7 
#define GRID_SIZE 70 
#define WINDOW_EXTRA_HEIGHT 80 
#define BUTTON_ID_BASE 100

// Global Game State
char board[R][C]; 
char current_player = 'X'; 
int move_count = 0; // Added to track total moves for Draw detection

// Logic Functions
void initialize_board() {
    for (int r = 0; r < R; r++) 
        for (int c = 0; c < C; c++) 
            board[r][c] = ' ';
    current_player = 'X';
    move_count = 0; // Reset counter
}

int drop(int c, char p) {
    for (int r = R - 1; r >= 0; r--) {
        if (board[r][c] == ' ') {
            board[r][c] = p;
            move_count++; // Increment every time a piece is successfully placed
            return r; 
        }
    }
    return -1; 
}

// (check_win function remains the same as your original)
int check_win(int r, int c, char p) {
    int count, dr, dc;
    count = 0;
    for (int i = 0; i < C; i++) {
        if (board[r][i] == p) count++; else count = 0;
        if (count == 4) return 1;
    }
    count = 0;
    for (int i = 0; i < R; i++) {
        if (board[i][c] == p) count++; else count = 0;
        if (count == 4) return 1;
    }
    dr = r; dc = c;
    while (dr > 0 && dc > 0) { dr--; dc--; }
    count = 0;
    while (dr < R && dc < C) {
        if (board[dr][dc] == p) count++; else count = 0;
        if (count == 4) return 1;
        dr++; dc++;
    }
    dr = r; dc = c;
    while (dr > 0 && dc < C - 1) { dr--; dc++; }
    count = 0;
    while (dr < R && dc >= 0) {
        if (board[dr][dc] == p) count++; else count = 0;
        if (count == 4) return 1;
        dr++; dc--;
    }
    return 0;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_CREATE:
            initialize_board();
            for (int i = 0; i < C; i++) {
                CreateWindow(_T("BUTTON"), _T("V"), WS_CHILD | WS_VISIBLE, 
                             i * GRID_SIZE + 15, 10, 40, 30, hwnd, (HMENU)(BUTTON_ID_BASE + i), NULL, NULL);
            }
            break;
        case WM_COMMAND: {
            int col = LOWORD(wp) - BUTTON_ID_BASE;
            if (col >= 0 && col < C) {
                int row = drop(col, current_player);
                if (row != -1) {
                    InvalidateRect(hwnd, NULL, TRUE); // Update board visual first
                    
                    if (check_win(row, col, current_player)) {
                        MessageBox(hwnd, current_player == 'X' ? _T("Red Wins!") : _T("Blue Wins!"), _T("Game Over"), MB_OK);
                        initialize_board();
                        InvalidateRect(hwnd, NULL, TRUE);
                    } 
                    // New Draw Detection Logic
                    else if (move_count == R * C) { 
                        MessageBox(hwnd, _T("It's a Draw!"), _T("Game Over"), MB_OK);
                        initialize_board();
                        InvalidateRect(hwnd, NULL, TRUE);
                    } 
                    else {
                        current_player = (current_player == 'X') ? 'O' : 'X';
                    }
                }
            }
            break;
        }
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            HBRUSH hBlue = CreateSolidBrush(RGB(0, 0, 200));
            RECT rect = {0, WINDOW_EXTRA_HEIGHT, C * GRID_SIZE, R * GRID_SIZE + WINDOW_EXTRA_HEIGHT};
            FillRect(hdc, &rect, hBlue);
            DeleteObject(hBlue);
            for (int r = 0; r < R; r++) {
                for (int c = 0; c < C; c++) {
                    COLORREF color = RGB(255, 255, 255);
                    if (board[r][c] == 'X') color = RGB(255, 0, 0);
                    if (board[r][c] == 'O') color = RGB(0, 0, 255);
                    HBRUSH hP = CreateSolidBrush(color);
                    SelectObject(hdc, hP);
                    Ellipse(hdc, c*GRID_SIZE+10, r*GRID_SIZE+WINDOW_EXTRA_HEIGHT+10, (c+1)*GRID_SIZE-10, (r+1)*GRID_SIZE+WINDOW_EXTRA_HEIGHT-10);
                    DeleteObject(hP);
                }
            }
            EndPaint(hwnd, &ps);
            break;
        }
        case WM_DESTROY: PostQuitMessage(0); break;
        default: return DefWindowProc(hwnd, msg, wp, lp);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hI, HINSTANCE hP, LPSTR lp, int nS) {
    WNDCLASSEX wc = {sizeof(WNDCLASSEX), CS_HREDRAW|CS_VREDRAW, WndProc, 0, 0, hI, NULL, LoadCursor(NULL, IDC_ARROW), (HBRUSH)(COLOR_WINDOW+1), NULL, _T("C4"), NULL};
    RegisterClassEx(&wc);
    HWND hwnd = CreateWindow(_T("C4"), _T("4 in a Row - Pure C"), WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, C*GRID_SIZE+20, R*GRID_SIZE+WINDOW_EXTRA_HEIGHT+40, NULL, NULL, hI, NULL);
    ShowWindow(hwnd, nS);
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) { TranslateMessage(&msg); DispatchMessage(&msg); }
    return msg.wParam;
}
