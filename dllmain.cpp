#include <windows.h>

// Внешние точки входа читовых модулей — подгони под свои namespace/файлы.
// Если какой-то функции нет — закомментируй строку ниже.
void InitializeHooks();
void InitializeSDK();
void InitializeMenu();
void InitializeRender();
void InitializeConfig();

static HMODULE g_module = nullptr;
static HANDLE  g_init_thread = nullptr;

static DWORD WINAPI InitThread(LPVOID) {
    // Даем игре немного времени после LoadLibrary / ManualMap
    Sleep(1500);

    // Здесь инициализация по порядку.
    // Раскомментируй те, что реально есть в твоих исходниках:
    // InitializeSDK();
    // InitializeConfig();
    // InitializeHooks();
    // InitializeRender();
    // InitializeMenu();

    return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID reserved) {
    switch (reason) {
    case DLL_PROCESS_ATTACH:
        g_module = hModule;
        DisableThreadLibraryCalls(hModule);

        // ВАЖНО: не делаем тяжёлую инициализацию прямо в DllMain —
        // это может привести к deadlock в loader lock.
        g_init_thread = CreateThread(nullptr, 0, InitThread, nullptr, 0, nullptr);
        if (!g_init_thread) {
            return FALSE;
        }
        break;

    case DLL_PROCESS_DETACH:
        if (g_init_thread) {
            WaitForSingleObject(g_init_thread, 1000);
            CloseHandle(g_init_thread);
            g_init_thread = nullptr;
        }
        // Если есть деинициализация — вызови тут:
        // ShutdownHooks();
        break;
    }
    return TRUE;
}
