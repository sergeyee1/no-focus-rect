// ==WindhawkMod==
// @id              no-focus-rect
// @name            No Focus Rectangle
// @description     Removes the dotted focus rectangle on the desktop and in File Explorer
// @version         1.1
// @author          sergeyee1
// @github          https://github.com/sergeyee1
// @include         explorer.exe
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# No Focus Rectangle

Removes the dotted focus rectangle around desktop icons and File Explorer items when selecting items with `Ctrl` or navigating with the keyboard.
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <windhawk_api.h>

using DrawFocusRect_t = decltype(&DrawFocusRect);
DrawFocusRect_t DrawFocusRect_Orig;

BOOL WINAPI DrawFocusRect_Hook(HDC hDC, const RECT* lprc) {
    return TRUE;
}

using SendMessageW_t = decltype(&SendMessageW);
SendMessageW_t SendMessageW_Orig;

LRESULT WINAPI SendMessageW_Hook(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam) {
    if (Msg == WM_UPDATEUISTATE) {
        WORD action = LOWORD(wParam);
        WORD flags = HIWORD(wParam);
        if (action == UIS_CLEAR && (flags & UISF_HIDEFOCUS)) {
            flags &= ~UISF_HIDEFOCUS;
            if (flags == 0) {
                return 0;
            }
            wParam = MAKEWPARAM(action, flags);
        } else if (action == UIS_INITIALIZE) {
            wParam = MAKEWPARAM(UIS_SET, flags | UISF_HIDEFOCUS);
        }
    }
    return SendMessageW_Orig(hWnd, Msg, wParam, lParam);
}

BOOL Wh_ModInit() {
    Wh_SetFunctionHook((void*)DrawFocusRect, (void*)DrawFocusRect_Hook, (void**)&DrawFocusRect_Orig);
    Wh_SetFunctionHook((void*)SendMessageW, (void*)SendMessageW_Hook, (void**)&SendMessageW_Orig);
    SystemParametersInfoW(SPI_SETKEYBOARDCUES, 0, (PVOID)FALSE, SPIF_SENDCHANGE);
    return TRUE;
}