#define NOMINMAX
#include <windows.h>
#include <memory>
#include <string>
#include <array>
#include "BoardGame_Framework.h"
#include "Games.h"

HWND cells[6][7]{};
HWND statusText{};
HWND scoreText{};
HFONT cellFont{};
std::unique_ptr<bgf::GameEngine<char>> game;
std::shared_ptr<bgf::Board<char>> activeBoard;
std::array<std::shared_ptr<bgf::Player<char>>, 2> activePlayers;
enum class SelectedGame { SUS, FOUR, OBSTACLES, MEMORY };
SelectedGame selectedGame = SelectedGame::SUS;
int activeRows = 3;
int activeColumns = 3;

void RefreshBoard(HWND window) {
    if (!game) return;
    auto matrix = game->get_board().get_display_matrix();
    bool finished = game->get_status() != bgf::GameStatus::IN_PROGRESS;
    for (int r = 0; r < 6; ++r) {
        for (int c = 0; c < 7; ++c) {
            if (!cells[r][c]) continue;
            if (r < activeRows && c < activeColumns) {
                char label[2] = {matrix[r][c], '\0'};
                SetWindowTextA(cells[r][c], label);
                EnableWindow(cells[r][c], !finished);
                ShowWindow(cells[r][c], SW_SHOW);
            } else {
                ShowWindow(cells[r][c], SW_HIDE);
            }
        }
    }
    std::string message = finished ? game->get_status_message()
        : "Turn: " + game->get_current_player().get_name();
    SetWindowTextA(statusText, message.c_str());
    if (selectedGame == SelectedGame::SUS) {
        auto* board = dynamic_cast<SUSBoard*>(activeBoard.get());
        std::string scores = "S score: " + std::to_string(board->get_score('S')) +
            "    U score: " + std::to_string(board->get_score('U'));
        SetWindowTextA(scoreText, scores.c_str());
    } else if (selectedGame == SelectedGame::OBSTACLES) {
        SetWindowTextA(scoreText, "Obstacle cells are marked with #");
    } else if (selectedGame == SelectedGame::MEMORY) {
        SetWindowTextA(scoreText, "Marks are hidden (?) - remember them! Three in a row wins");
    } else {
        SetWindowTextA(scoreText, "Four consecutive marks win");
    }
    if (finished) MessageBoxA(window, message.c_str(), "Game Over", MB_OK);
}

void StartGame(HWND window, SelectedGame kind, bool versusAI) {
    selectedGame = kind;
    bool small = kind == SelectedGame::SUS || kind == SelectedGame::MEMORY;
    activeRows = small ? 3 : 6;
    activeColumns = small ? 3 : (kind == SelectedGame::FOUR ? 7 : 6);

    if (kind == SelectedGame::SUS) {
        activeBoard = std::make_shared<SUSBoard>();
        activePlayers[0] = std::make_shared<bgf::Player<char>>("Player S", 'S', bgf::PlayerType::HUMAN);
        activePlayers[1] = versusAI
            ? std::static_pointer_cast<bgf::Player<char>>(std::make_shared<SUSAIPlayer>("Smart AI", 'U'))
            : std::make_shared<bgf::Player<char>>("Player U", 'U', bgf::PlayerType::HUMAN);
    } else if (kind == SelectedGame::FOUR) {
        activeBoard = std::make_shared<FourBoard>();
        activePlayers[0] = std::make_shared<bgf::Player<char>>("Player X", 'X', bgf::PlayerType::HUMAN);
        activePlayers[1] = versusAI
            ? std::static_pointer_cast<bgf::Player<char>>(std::make_shared<FourAIPlayer>("Smart AI", 'O'))
            : std::make_shared<bgf::Player<char>>("Player O", 'O', bgf::PlayerType::HUMAN);
    } else if (kind == SelectedGame::MEMORY) {
        activeBoard = std::make_shared<MemoryBoard>();
        activePlayers[0] = std::make_shared<bgf::Player<char>>("Player X", 'X', bgf::PlayerType::HUMAN);
        activePlayers[1] = versusAI
            ? std::static_pointer_cast<bgf::Player<char>>(std::make_shared<MemoryAIPlayer>("Smart AI", 'O'))
            : std::make_shared<bgf::Player<char>>("Player O", 'O', bgf::PlayerType::HUMAN);
    } else {
        activeBoard = std::make_shared<ObstaclesBoard>();
        activePlayers[0] = std::make_shared<bgf::Player<char>>("Player X", 'X', bgf::PlayerType::HUMAN);
        activePlayers[1] = versusAI
            ? std::static_pointer_cast<bgf::Player<char>>(std::make_shared<ObstaclesAIPlayer>("Smart AI", 'O'))
            : std::make_shared<bgf::Player<char>>("Player O", 'O', bgf::PlayerType::HUMAN);
    }

    game = std::make_unique<bgf::GameEngine<char>>(activeBoard, activePlayers, nullptr);
    RefreshBoard(window);
}

LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_CREATE) {
        CreateWindowA("BUTTON", "SUS vs AI", WS_VISIBLE | WS_CHILD, 10, 10, 90, 30, window, (HMENU)1, nullptr, nullptr);
        CreateWindowA("BUTTON", "Four vs AI", WS_VISIBLE | WS_CHILD, 105, 10, 90, 30, window, (HMENU)2, nullptr, nullptr);
        CreateWindowA("BUTTON", "Obstacles vs AI", WS_VISIBLE | WS_CHILD, 200, 10, 115, 30, window, (HMENU)3, nullptr, nullptr);
        CreateWindowA("BUTTON", "Memory vs AI", WS_VISIBLE | WS_CHILD, 320, 10, 105, 30, window, (HMENU)7, nullptr, nullptr);
        CreateWindowA("BUTTON", "SUS 2P", WS_VISIBLE | WS_CHILD, 430, 10, 70, 30, window, (HMENU)4, nullptr, nullptr);
        CreateWindowA("BUTTON", "Four 2P", WS_VISIBLE | WS_CHILD, 505, 10, 70, 30, window, (HMENU)5, nullptr, nullptr);
        CreateWindowA("BUTTON", "Obstacles 2P", WS_VISIBLE | WS_CHILD, 580, 10, 95, 30, window, (HMENU)6, nullptr, nullptr);
        CreateWindowA("BUTTON", "Memory 2P", WS_VISIBLE | WS_CHILD, 680, 10, 90, 30, window, (HMENU)8, nullptr, nullptr);
        statusText = CreateWindowA("STATIC", "", WS_VISIBLE | WS_CHILD | SS_CENTER, 10, 45, 760, 25, window, nullptr, nullptr, nullptr);
        scoreText = CreateWindowA("STATIC", "", WS_VISIBLE | WS_CHILD | SS_CENTER, 10, 70, 760, 25, window, nullptr, nullptr, nullptr);
        cellFont = CreateFontA(28, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        for (int r = 0; r < 6; ++r) {
            for (int c = 0; c < 7; ++c) {
                int id = 100 + r * 7 + c;
                cells[r][c] = CreateWindowA("BUTTON", " ", WS_VISIBLE | WS_CHILD, 10 + c * 87, 105 + r * 70, 82, 65, window, (HMENU)(INT_PTR)id, nullptr, nullptr);
                SendMessageA(cells[r][c], WM_SETFONT, (WPARAM)cellFont, TRUE);
            }
        }
        StartGame(window, SelectedGame::SUS, true);
        return 0;
    }

    if (message == WM_COMMAND) {
        int id = LOWORD(wParam);
        if (id == 1) StartGame(window, SelectedGame::SUS, true);
        else if (id == 2) StartGame(window, SelectedGame::FOUR, true);
        else if (id == 3) StartGame(window, SelectedGame::OBSTACLES, true);
        else if (id == 4) StartGame(window, SelectedGame::SUS, false);
        else if (id == 5) StartGame(window, SelectedGame::FOUR, false);
        else if (id == 6) StartGame(window, SelectedGame::OBSTACLES, false);
        else if (id == 7) StartGame(window, SelectedGame::MEMORY, true);
        else if (id == 8) StartGame(window, SelectedGame::MEMORY, false);
        else if (id >= 100 && id < 142 && game) {
            int r = (id - 100) / 7;
            int c = (id - 100) % 7;
            if (r < activeRows && c < activeColumns) {
                int moveRow = selectedGame == SelectedGame::FOUR ? 0 : r;
                char symbol = game->get_current_player().get_symbol();
                if (game->submit_move(bgf::Move<char>(moveRow, c, symbol))) {
                    game->step_ai();
                    RefreshBoard(window);
                }
            }
        }
        return 0;
    }

    if (message == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(window, message, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int show) {
    WNDCLASSA windowClass{};
    windowClass.lpfnWndProc = WindowProc;
    windowClass.hInstance = instance;
    windowClass.lpszClassName = "ThreeBoardGamesWindow";
    windowClass.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClassA(&windowClass);
    HWND window = CreateWindowA("ThreeBoardGamesWindow", "SUS, Four-in-a-row and Obstacles",
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 800, 585, nullptr, nullptr, instance, nullptr);
    ShowWindow(window, show);
    MSG msg{};
    while (GetMessageA(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}
