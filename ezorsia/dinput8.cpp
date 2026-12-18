// Ezorsia DInput8 proxy DLL - dinput8.cpp
// WASD / portal support:
//  - forwards the dinput8.dll exports (DirectInput8Create / GetdfDIJoystick)
//    to the real system DirectInput8 with plain naked jmp forwarders;
//  - hooks CInputSystem::IsKeyPressed (0x0059a25a) so held arrow-key state
//    queries fall back to W/A/S/D (character movement);
//  - hooks CUserLocal::OnKey (0x0094c856) so that a single press of W enters
//    portals: inside OnKey, nKey == 0x26 (VK_UP) routes directly into
//    CUserLocal::TryEnterPortal (0x0094df9b) which sends the portal-enter
//    packet. When WASD is enabled, an incoming 'W' key event is therefore
//    rewritten to VK_UP (with the DIK_UP scan code patched into lParam)
//    before the original call, natively triggering portal entry / ladder
//    climbs.

#include "stdafx.h"
#include "dinput8.h"
#include "detours.h"
#include <windows.h>

FARPROC DirectInput8Create_Proc = nullptr;
FARPROC GetdfDIJoystick_Proc = nullptr;

// Enable WASD movement by default (can be disabled via [controls] -> enableWASD=0 in config.ini)
bool g_enableWASD = true;

// GMS v83 CInputSystem::IsKeyPressed (0x0059a25a)
typedef unsigned int(__thiscall* CInputSystem_IsKeyPressed_t)(uintptr_t pThis, int nVirtKey);
CInputSystem_IsKeyPressed_t Real_IsKeyPressed = reinterpret_cast<CInputSystem_IsKeyPressed_t>(0x0059a25a);

unsigned int __fastcall Hooked_IsKeyPressed(uintptr_t pThis, void* edx, int nVirtKey) {
	unsigned int res = Real_IsKeyPressed(pThis, nVirtKey);
	if (res != 0 || !g_enableWASD) {
		return res;
	}

	// Map real-time arrow key state queries to W / A / S / D
	switch (nVirtKey) {
	case VK_UP:    return Real_IsKeyPressed(pThis, 'W');
	case VK_LEFT:  return Real_IsKeyPressed(pThis, 'A');
	case VK_DOWN:  return Real_IsKeyPressed(pThis, 'S');
	case VK_RIGHT: return Real_IsKeyPressed(pThis, 'D');
	default:       return 0;
	}
}

// GMS v83 CUserLocal::OnKey (0x0094c856)
// void __thiscall OnKey(unsigned int nKey, unsigned int lParam) - emulated as
// __fastcall. When nKey == VK_UP (0x26), OnKey calls CUserLocal::TryEnterPortal
// (0x0094df9b) and sends the portal-enter packet.
typedef void(__thiscall* CUserLocal_OnKey_t)(uintptr_t pThis, unsigned int nKey, unsigned int lParam);
CUserLocal_OnKey_t Real_UserLocal_OnKey = reinterpret_cast<CUserLocal_OnKey_t>(0x0094c856);

void __fastcall Hooked_UserLocal_OnKey(uintptr_t pThis, void* edx, unsigned int nKey, unsigned int lParam) {
	if (g_enableWASD && nKey == 'W') {
		nKey = VK_UP; // 0x26 -> routes into TryEnterPortal (0x0094df9b)
		lParam = (lParam & 0xFF00FFFFu) | (0xC8u << 16); // DIK_UP scan code
	}
	Real_UserLocal_OnKey(pThis, nKey, lParam);
}

DWORD WINAPI DelayedHookThread(LPVOID lpParam) {
	// Read config.ini setting (1 = enabled, 0 = disabled, defaults to enabled)
	g_enableWASD = (GetPrivateProfileIntA("controls", "enableWASD", 1, ".\\config.ini") != 0);
	if (!g_enableWASD) {
		return 0;
	}

	// Wait for the client (including Themida-packed builds) to unpack in memory and initialize global CWndMan (0x00BEC20C)
	while (true) {
		__try {
			if (*reinterpret_cast<uintptr_t*>(0x00BEC20C) != 0) {
				break;
			}
		}
		__except (EXCEPTION_EXECUTE_HANDLER) {}
		Sleep(100);
	}

	// Attach both hooks in a single transaction:
	//  - IsKeyPressed: held-state fallback for WASD movement (A/S/D too);
	//  - UserLocal::OnKey: single-press W -> VK_UP for portal / ladder entry.
	DetourTransactionBegin();
	DetourUpdateThread(GetCurrentThread());
	DetourAttach(&(PVOID&)Real_IsKeyPressed, Hooked_IsKeyPressed);
	DetourAttach(&(PVOID&)Real_UserLocal_OnKey, Hooked_UserLocal_OnKey);
	DetourTransactionCommit();
	return 0;
}

void dinput8::CreateHook() {
	char szPath[MAX_PATH];
	if (GetSystemDirectoryA(szPath, sizeof(szPath))) {
		strcat_s(szPath, "\\dinput8.dll");
	}
	else {
		Sleep(20);
		SuspendThread(MainMain::mainTHread);
		MessageBox(NULL, L"Failed to load original dinput8.dll from system location", L"systems directory inaccessible", 0);
		ExitProcess(0);
	}

	HMODULE hModule = LoadLibraryA(szPath);
	if (hModule) {
		DirectInput8Create_Proc = GetProcAddress(hModule, "DirectInput8Create");
		GetdfDIJoystick_Proc = GetProcAddress(hModule, "GetdfDIJoystick");
	}
	else {
		Sleep(20);
		SuspendThread(MainMain::mainTHread);
		MessageBox(NULL, L"Failed to find original dinput8.dll", L"Missing file", 0);
		ExitProcess(0);
	}

	HANDLE hThread = CreateThread(nullptr, 0, DelayedHookThread, nullptr, 0, nullptr);
	if (hThread) {
		CloseHandle(hThread);
	}
}

extern "C" __declspec(dllexport) __declspec(naked) void DirectInput8Create()
{
	__asm jmp dword ptr[DirectInput8Create_Proc]
}

extern "C" __declspec(dllexport) __declspec(naked) void GetdfDIJoystick()
{
	__asm jmp dword ptr[GetdfDIJoystick_Proc]
}