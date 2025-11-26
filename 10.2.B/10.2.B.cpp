#include <iostream>
#include <iomanip>
#include <string>
#include <Windows.h>

using namespace std;

enum Specialnist { KN, INF, ME, FI, TN };
string specStr[] = { "KN", "INF", "ME", "FI", "TN" };

union ThirdSubject {
    int prog;
    int chys_met;
    int ped;
};

struct Student {
    string prizv;
    int kurs;
    Specialnist spec;
    int physic;
    int math;
    ThirdSubject third;
};

// Прототипи
void Create(Student* p, const int N);
void Print(Student* p, const int N);
void Sort(Student* p, const int N);
int* IndexSort(Student* p, const int N);
void PrintIndexSorted(Student* p, int* I, const int N);
int BinSearch(Student* p, const int N, const string prizv, const Specialnist spec, const int kurs);

#ifndef UNIT_TEST
int main()
{
    SetConsoleCP(1251); SetConsoleOutputCP(1251);
    int N;
    cout << "Введіть кількість студентів N: ";
    while (!(cin >> N)) { // Захист від введення букв
        cin.clear(); cin.ignore(1000, '\n');
        cout << "Помилка! Введіть число: ";
    }

    Student* p = new Student[N];
    int menuItem;
    do {
        cout << "\n\nМеню (Рівень Б):\n";
        cout << "1. Ввід даних\n2. Вивід таблиці\n3. Сортування (Курс^ Спец^ Прізв v)\n";
        cout << "4. Індексне впорядкування\n5. Бінарний пошук\n0. Вихід\n";
        cout << "Ваш вибір: ";

        // Захист від зациклення меню
        if (!(cin >> menuItem)) {
            cout << "Некоректний ввід! Спробуйте ще раз.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        switch (menuItem) {
        case 1: Create(p, N); break;
        case 2: Print(p, N); break;
        case 3: Sort(p, N); cout << "Масив відсортовано!\n"; break;
        case 4: PrintIndexSorted(p, IndexSort(p, N), N); break;
        case 5: {
            cout << "=== Бінарний пошук ===\n";
            int k, s;
            string pr;

            cout << "Введіть Курс: ";
            cin >> k;

            cout << "Введіть Спеціальність (0-KN, 1-INF, 2-ME, 3-FI, 4-TN): ";
            cin >> s;

            // Очищення буфера перед введенням рядка
            cin.ignore(1000, '\n');

            cout << "Введіть Прізвище: ";
            getline(cin, pr);

            Sort(p, N); // Сортуємо перед пошуком

            int idx = BinSearch(p, N, pr, (Specialnist)s, k);

            if (idx != -1)
                cout << "--> Студента знайдено під номером: " << idx + 1 << endl;
            else
                cout << "--> Студента НЕ знайдено." << endl;
        } break;
        case 0: break;
        default: cout << "Невідома команда.\n";
        }
    } while (menuItem != 0);

    delete[] p;
    return 0;
}
#endif

void Create(Student* p, const int N)
{
    int spec;
    for (int i = 0; i < N; i++) {
        cout << "\nСтудент № " << i + 1 << ":" << endl;

        // Коректна очистка буфера
        cin.ignore(1000, '\n');

        cout << " Прізвище: "; getline(cin, p[i].prizv);
        cout << " Курс: "; cin >> p[i].kurs;
        cout << " Спеціальність (0-4): "; cin >> spec;
        p[i].spec = (Specialnist)spec;

        cout << " Оцінки (Фізика Математика): ";
        cin >> p[i].physic >> p[i].math;

        switch (p[i].spec) {
        case KN: cout << " Оцінка з Програмування: "; cin >> p[i].third.prog; break;
        case INF: cout << " Оцінка з Чис. методів: "; cin >> p[i].third.chys_met; break;
        default: cout << " Оцінка з Педагогіки: "; cin >> p[i].third.ped; break;
        }
    }
}

void Print(Student* p, const int N)
{
    cout << "========================================================================" << endl;
    cout << "| No | Prizvysche | Kurs | Spec | Fiz | Mat | Prog | Chis | Ped |" << endl;
    cout << "------------------------------------------------------------------------" << endl;
    for (int i = 0; i < N; i++) {
        cout << "| " << setw(2) << i + 1 << " | "
            << setw(10) << left << p[i].prizv << " | "
            << setw(4) << right << p[i].kurs << " | "
            << setw(4) << left << specStr[p[i].spec] << " | "
            << setw(3) << right << p[i].physic << " | "
            << setw(3) << p[i].math << " | ";

        switch (p[i].spec) {
        case KN: cout << setw(4) << p[i].third.prog << " |      |     |" << endl; break;
        case INF: cout << "     | " << setw(4) << p[i].third.chys_met << " |     |" << endl; break;
        default: cout << "     |      | " << setw(3) << p[i].third.ped << " |" << endl; break;
        }
    }
    cout << "========================================================================" << endl;
}

void Sort(Student* p, const int N) {
    Student tmp;
    for (int i0 = 0; i0 < N - 1; i0++)
        for (int i1 = 0; i1 < N - i0 - 1; i1++)
            if ((p[i1].kurs > p[i1 + 1].kurs) ||
                (p[i1].kurs == p[i1 + 1].kurs && p[i1].spec > p[i1 + 1].spec) ||
                (p[i1].kurs == p[i1 + 1].kurs && p[i1].spec == p[i1 + 1].spec && p[i1].prizv < p[i1 + 1].prizv))
            {
                tmp = p[i1]; p[i1] = p[i1 + 1]; p[i1 + 1] = tmp;
            }
}

int* IndexSort(Student* p, const int N) {
    int* I = new int[N];
    for (int i = 0; i < N; i++) I[i] = i;
    for (int i = 0; i < N - 1; i++)
        for (int j = 0; j < N - i - 1; j++)
            if ((p[I[j]].kurs > p[I[j + 1]].kurs) ||
                (p[I[j]].kurs == p[I[j + 1]].kurs && p[I[j]].spec > p[I[j + 1]].spec) ||
                (p[I[j]].kurs == p[I[j + 1]].kurs && p[I[j]].spec == p[I[j + 1]].spec && p[I[j]].prizv < p[I[j + 1]].prizv))
            {
                int tmp = I[j]; I[j] = I[j + 1]; I[j + 1] = tmp;
            }
    return I;
}

void PrintIndexSorted(Student* p, int* I, const int N) {
    cout << "======= INDEX SORTED =======" << endl;
    cout << "| No | Prizvysche |" << endl;
    for (int i = 0; i < N; i++)
        cout << "| " << setw(2) << i + 1 << " | " << setw(10) << left << p[I[i]].prizv << " |" << endl;
}

int BinSearch(Student* p, const int N, const string prizv, const Specialnist spec, const int kurs) {
    int L = 0, R = N - 1, m;
    do {
        m = (L + R) / 2;
        if (p[m].kurs == kurs && p[m].spec == spec && p[m].prizv == prizv) return m;

        if ((p[m].kurs < kurs) ||
            (p[m].kurs == kurs && p[m].spec < spec) ||
            (p[m].kurs == kurs && p[m].spec == spec && p[m].prizv > prizv)) // Сортування за спаданням прізвища!
            L = m + 1;
        else
            R = m - 1;
    } while (L <= R);
    return -1;
}