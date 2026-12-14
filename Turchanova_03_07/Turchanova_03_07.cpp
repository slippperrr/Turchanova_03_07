#include <iostream>
#include <windows.h>

using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian");

    // Создаём семафор: начальный счётчик 2, максимальный 2
    HANDLE semaphore = CreateSemaphore(NULL, 2, 2, L"MySemaphore");

    if (semaphore == NULL)
    {
        cout << "[ОШИБКА] Не удалось создать семафор! Код: "
            << GetLastError() << endl;
        return 1;
    }

    cout << "[OK] Семафор \"MySemaphore\" создан (лимит: 2 процесса).\n\n";

    PROCESS_INFORMATION processes[4];
    int started = 0;

    for (int i = 0; i < 4; i++)
    {
        STARTUPINFO si = {};
        processes[i] = {};
        si.cb = sizeof(si);

        // Получаем полный путь к текущему .exe
        wchar_t selfPath[MAX_PATH];
        GetModuleFileNameW(NULL, selfPath, MAX_PATH);

        // Обрезаем до папки
        wchar_t* lastSlash = wcsrchr(selfPath, L'\\');
        if (lastSlash != NULL) *(lastSlash + 1) = L'\0';

        // Полный путь к child.exe
        wchar_t command[MAX_PATH];
        swprintf_s(command, MAX_PATH, L"%schild.exe", selfPath);

        if (CreateProcessW(NULL, command, NULL, NULL, FALSE,
            0, NULL, NULL, &si, &processes[i]))
        {
            cout << "  [ЗАПУСК] Процесс #" << i + 1 << " | PID: " << processes[i].dwProcessId << endl;
            started++;
        }
        else
        {
            cout << "  [ОШИБКА] Процесс #" << i + 1
                << " не запущен. Код: " << GetLastError() << endl;
            processes[i].hProcess = NULL;
            processes[i].hThread = NULL;
        }
    }

    cout << "\n--------------------------------------------------\n";
    cout << " Всего запущено процессов: " << started << " из 4\n";
    cout << " Ожидание завершения...\n";

    // Ждём завершения
    for (int i = 0; i < 4; i++)
    {
        if (processes[i].hProcess != NULL)
        {
            DWORD waitResult = WaitForSingleObject(processes[i].hProcess, INFINITE);

            if (waitResult == WAIT_OBJECT_0)
            {
                DWORD exitCode = 0;
                GetExitCodeProcess(processes[i].hProcess, &exitCode);

                cout << "  [ЗАВЕРШЁН] Процесс PID: "<< processes[i].dwProcessId
                    << " | Код выхода: " << exitCode << endl;
            }

            CloseHandle(processes[i].hProcess);
            CloseHandle(processes[i].hThread);
        }
    }

    cout << "        ВСЕ ДОЧЕРНИЕ ПРОЦЕССЫ ЗАВЕРШЕНЫ\n";

    CloseHandle(semaphore);
    return 0;
}