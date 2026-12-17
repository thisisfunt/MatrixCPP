// Реализация работы с консолью через WinAPI.

#include "Console.h"

#include <atomic>

#include "ArrayList.h"
#include "Params.h"
#include <iostream>
#include <string>

#include <conio.h>
#include <windows.h>

namespace {
std::atomic<bool> g_exitRequested{false};
HANDLE g_outputHandle = INVALID_HANDLE_VALUE;
short g_windowOffsetX = 0;
short g_windowOffsetY = 0;
ConsoleSize g_frameSize{0, 0};
ArrayList<CHAR_INFO> g_frame;
bool g_buildingFrame = false;
WORD g_currentAttribute = static_cast<WORD>((static_cast<WORD>(ConsoleColor::Black) << 4) |
                                            static_cast<WORD>(ConsoleColor::LightGray));

BOOL WINAPI ConsoleCtrlHandler(DWORD controlType) {
    if (controlType == CTRL_C_EVENT) {
        g_exitRequested.store(true, std::memory_order_relaxed);
        return TRUE;
    }
    return FALSE;
}

HANDLE GetCachedHandle() {
    if (g_outputHandle == INVALID_HANDLE_VALUE || g_outputHandle == nullptr) {
        g_outputHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    }
    return g_outputHandle;
}
}  // namespace

bool Console::Initialize() {
    if (g_outputHandle != INVALID_HANDLE_VALUE && g_outputHandle != nullptr) {
        return true;
    }

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    g_outputHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    if (g_outputHandle == INVALID_HANDLE_VALUE || g_outputHandle == nullptr) {
        return false;
    }

    DWORD mode = 0;
    if (!GetConsoleMode(g_outputHandle, &mode)) {
        return false;
    }

    g_currentAttribute = static_cast<WORD>((static_cast<WORD>(ConsoleColor::Black) << 4) |
                                           static_cast<WORD>(ConsoleColor::LightGray));
    return true;
}

void Console::Restore() {
    SetConsoleCtrlHandler(ConsoleCtrlHandler, FALSE);
    const HANDLE handle = GetCachedHandle();
    if (handle == INVALID_HANDLE_VALUE || handle == nullptr) {
        return;
    }

    SetColor(ConsoleColor::LightGray, ConsoleColor::Black);
    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.dwSize = 100;
    cursorInfo.bVisible = TRUE;
    SetConsoleCursorInfo(handle, &cursorInfo);
    Clear();
    GotoXY(0, 0);
    g_exitRequested.store(false, std::memory_order_relaxed);
}

void Console::EnterAnimationMode() {
    const HANDLE handle = GetCachedHandle();
    if (handle == INVALID_HANDLE_VALUE || handle == nullptr) {
        return;
    }

    SetConsoleCtrlHandler(ConsoleCtrlHandler, TRUE);
    g_exitRequested.store(false, std::memory_order_relaxed);

    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.dwSize = 100;
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(handle, &cursorInfo);
    Clear();
}

ConsoleSize Console::GetSize() {
    // Сохраняем смещение окна, чтобы координаты были относительно видимой области, а не всего буфера.
    const HANDLE handle = GetCachedHandle();
    ConsoleSize result{0, 0};
    CONSOLE_SCREEN_BUFFER_INFO info {};

    if (GetConsoleScreenBufferInfo(handle, &info) == FALSE) {
        return result;
    }

    g_windowOffsetX = info.srWindow.Left;
    g_windowOffsetY = info.srWindow.Top;
    result.width = static_cast<short>(info.srWindow.Right - info.srWindow.Left + 1);
    result.height = static_cast<short>(info.srWindow.Bottom - info.srWindow.Top + 1);

    if (result.width < 1) {
        result.width = 1;
    }
    if (result.height < 1) {
        result.height = 1;
    }

    return result;
}

void Console::SetColor(ConsoleColor text, ConsoleColor background) {
    const HANDLE handle = GetCachedHandle();
    if (handle == INVALID_HANDLE_VALUE || handle == nullptr) {
        return;
    }

    const WORD attribute = static_cast<WORD>((static_cast<WORD>(background) << 4) |
        static_cast<WORD>(text));
    if (g_currentAttribute == attribute) {
        return;
    }

    g_currentAttribute = attribute;
    SetConsoleTextAttribute(handle, attribute);
}

void Console::GotoXY(short x, short y) {
    const HANDLE handle = GetCachedHandle();
    if (handle == INVALID_HANDLE_VALUE || handle == nullptr) {
        return;
    }

    const COORD position = {
        static_cast<short>(x + g_windowOffsetX),
        static_cast<short>(y + g_windowOffsetY)
    };
    SetConsoleCursorPosition(handle, position);
}

void Console::PutCharAt(short x, short y, char ch, ConsoleColor color) {
    if (g_buildingFrame) {
        if (x >= 0 && y >= 0 && x < g_frameSize.width && y < g_frameSize.height) {
            CHAR_INFO& cell = g_frame[static_cast<std::size_t>(y) * g_frameSize.width + x];
            cell.Char.AsciiChar = ch;
            cell.Attributes = static_cast<WORD>(color);
        }
        return;
    }

    const HANDLE handle = GetCachedHandle();
    if (handle == INVALID_HANDLE_VALUE || handle == nullptr) {
        return;
    }

    if (x < 0 || y < 0) {
        return;
    }

    SetColor(color, ConsoleColor::Black);
    GotoXY(x, y);
    DWORD written = 0;
    WriteConsoleA(handle, &ch, 1, &written, nullptr);
}

void Console::BeginFrame(const ConsoleSize& size) {
    g_frameSize = size;
    CHAR_INFO blank{};
    blank.Char.AsciiChar = ' ';
    blank.Attributes = static_cast<WORD>(ConsoleColor::LightGray);
    const std::size_t cells = static_cast<std::size_t>(size.width) * size.height;
    g_frame.clear();
    g_frame.reserve(cells);
    for (std::size_t i = 0; i < cells; ++i) {
        g_frame.push_back(blank);
    }
    g_buildingFrame = true;
}

bool Console::PresentFrame() {
    g_buildingFrame = false;
    const COORD bufferSize{g_frameSize.width, g_frameSize.height};
    const COORD origin{0, 0};
    SMALL_RECT region{g_windowOffsetX, g_windowOffsetY,
                      static_cast<short>(g_windowOffsetX + g_frameSize.width - 1),
                      static_cast<short>(g_windowOffsetY + g_frameSize.height - 1)};
    return WriteConsoleOutputA(GetCachedHandle(), g_frame.data(), bufferSize, origin, &region) != FALSE;
}

void Console::Clear() {
    const HANDLE handle = GetCachedHandle();
    if (handle == INVALID_HANDLE_VALUE || handle == nullptr) {
        return;
    }

    const ConsoleSize size = GetSize();
    if (size.width <= 0 || size.height <= 0) {
        return;
    }

    const COORD origin = {0, 0};
    const DWORD cells = static_cast<DWORD>(size.width * size.height);
    DWORD written = 0;
    FillConsoleOutputCharacterA(handle, ' ', cells, origin, &written);
    FillConsoleOutputAttribute(handle, g_currentAttribute, cells, origin, &written);
}

bool Console::IsExitRequested() {
    // Проверяем Esc и Ctrl+C, чтобы остановка наступала быстро даже при низкой скорости.
    if (g_exitRequested.load(std::memory_order_relaxed)) {
        return true;
    }

    if (!_kbhit()) {
        return false;
    }

    const int key = _getch();
    if (key == kEscKey) {
        g_exitRequested.store(true, std::memory_order_relaxed);
        return true;
    }

    if (key == 0 || key == 224) {
        _getch();
    }

    return false;
}

std::string Console::ReadLine(const std::string& prompt, bool& isEof) {
    isEof = false;
    std::cout << prompt;
    std::cout.flush();

    std::string input;
    if (!std::getline(std::cin, input)) {
        isEof = true;
        return {};
    }

    return input;
}

void Console::PrintLine(const std::string& text) {
    std::cout << text << '\n';
    std::cout.flush();
}
