#include <windows.h>
#include <tlhelp32.h>
#include <cstdio>

int main(int argc, char* argv[]) {
    if (argc < 2) return 1;
    char fullPath[MAX_PATH];
    GetFullPathNameA(argv[1], MAX_PATH, fullPath, NULL);

    DWORD pid = 0;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    PROCESSENTRY32 pe = { sizeof(pe) };
    while (Process32Next(snap, &pe)) {
        if (_stricmp(pe.szExeFile, "FortniteClient-Win64-Shipping.exe") == 0) {
            pid = pe.th32ProcessID;
            break;
        }
    }
    CloseHandle(snap);
    if (!pid) { printf("Fortnite process not found!\n"); return 1; }

    HANDLE hProc = OpenProcess(PROCESS_ALL_ACCESS, FALSE, pid);
    void* mem = VirtualAllocEx(hProc, NULL, strlen(fullPath) + 1, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    WriteProcessMemory(hProc, mem, fullPath, strlen(fullPath) + 1, NULL);
    HANDLE hThread = CreateRemoteThread(hProc, NULL, 0, (LPTHREAD_START_ROUTINE)LoadLibraryA, mem, 0, NULL);
    WaitForSingleObject(hThread, INFINITE);
    printf("Injected into PID %lu!\n", pid);
    return 0;
}
