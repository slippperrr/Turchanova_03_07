#include <iostream>
#include <windows.h>

using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian");

    DWORD pid = GetCurrentProcessId();

    // Открываем семафор
    HANDLE semaphore = OpenSemaphore(SEMAPHORE_ALL_ACCESS, FALSE, L"MySemaphore");

    if (semaphore == NULL)
    {
        cout << "[PID " << pid << "] Ошибка открытия семафора! Код: "
            << GetLastError() << endl;
        return 1;
    }

    WaitForSingleObject(semaphore, INFINITE);

    DWORD startTime = GetTickCount();

    cout << "  [СТАРТ] PID: " << pid << endl;
    cout << "  Начало вычислений (сумма 1..100000000)...\n";

    long long sum = 0;
    for (int i = 1; i <= 100000000; i++)
        sum += i;

    // Вычисляем затраченное время
    DWORD elapsed = GetTickCount() - startTime;

    cout << "  [ГОТОВО] PID: " << pid << endl;
    cout << "  Сумма:  " << sum << endl;
    cout << "  Время:  " << elapsed << " мс\n";
    cout << "--------------------------------------------------\n\n";

    ReleaseSemaphore(semaphore, 1, NULL);
    CloseHandle(semaphore);

    return 0;
}