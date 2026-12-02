#include <iostream>
#include <iomanip>
#include <string>
#include <windows.h>

using namespace std;

enum Spec { KN, INF, ME, FI, TN };

string specStr[] = { "Комп'ютерні науки", "Інформатика", "Математика та економіка",
                     "Фізика та інформатика", "Трудове навчання" };

struct Student
{
    string   prizv;
    unsigned kurs;
    Spec     spec;
    int      fizyka;
    int      matematyka;
    int      informatyka;
};

void Create(Student* s, const int N);
void Print(Student* s, const int N);
void Sort(Student* s, const int N);
int* IndexSort(Student* s, const int N);
void PrintIndexSorted(Student* s, int* I, const int N);
int BinSearch(Student* s, const int N, const string prizv, const unsigned kurs, const int third);
int ThirdMark(const Student& st);
int ReadInt(const string prompt, const int lo, const int hi);
void PrintHeader();
void PrintRow(const Student& st, const int number);
void PrintFooter();

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int N = ReadInt("Введіть кількість студентів N", 1, 1000);
    Student* s = new Student[N]();

    int menuItem;
    int* I;
    string prizv;
    unsigned kurs;
    int third;
    int found;

    do {
        cout << endl << endl;
        cout << "Виберіть дію:" << endl << endl;
        cout << " [1] - введення даних з клавіатури" << endl;
        cout << " [2] - вивід даних на екран" << endl;
        cout << " [3] - фізичне впорядкування даних" << endl;
        cout << " [4] - індексне впорядкування та вивід даних" << endl;
        cout << " [5] - бінарний пошук студента за прізвищем, курсом та оцінкою" << endl;
        cout << "       (виконується лише після фізичного впорядкування - пункт 3)" << endl << endl;
        cout << " [0] - вихід та завершення роботи програми" << endl << endl;
        menuItem = ReadInt("Введіть значення", 0, 5);
        cout << endl;

        switch (menuItem)
        {
        case 1:
            Create(s, N);
            break;
        case 2:
            Print(s, N);
            break;
        case 3:
            Sort(s, N);
            cout << "Масив фізично впорядковано." << endl;
            break;
        case 4:
            I = IndexSort(s, N);
            PrintIndexSorted(s, I, N);
            delete[] I;
            break;
        case 5:
            cout << "Введіть ключі пошуку:" << endl;
            cout << "   Прізвище: "; getline(cin, prizv);
            kurs = ReadInt("   Курс", 1, 6);
            third = ReadInt("   Оцінка з інформатики", 1, 5);
            if ((found = BinSearch(s, N, prizv, kurs, third)) != -1)
                cout << "Студента знайдено: це студент № " << found + 1
                << " у фізично впорядкованому масиві." << endl;
            else
                cout << "Такого студента немає." << endl;
            break;
        case 0:
            break;
        }
    } while (menuItem != 0);

    delete[] s;
    return 0;
}

int ReadInt(const string prompt, const int lo, const int hi)
{
    int v;
    bool ok;
    do {
        cout << prompt << " (" << lo << "-" << hi << "): ";
        ok = (bool)(cin >> v);
        if (!ok)
            cin.clear();
        cin.ignore(10000, '\n');
        ok = ok && v >= lo && v <= hi;
        if (!ok)
            cout << "   Помилка введення! Введіть ціле число від "
            << lo << " до " << hi << "." << endl;
    } while (!ok);
    return v;
}

int ThirdMark(const Student& st)
{
    return st.informatyka;
}

void Create(Student* s, const int N)
{
    for (int i = 0; i < N; i++)
    {
        cout << "Студент № " << i + 1 << ":" << endl;
        cout << "   Прізвище: "; getline(cin, s[i].prizv);
        s[i].kurs = ReadInt("   Курс", 1, 6);
        s[i].spec = (Spec)ReadInt("   Спеціальність (0 - Комп'ютерні науки, 1 - Інформатика, "
            "2 - Математика та економіка, 3 - Фізика та інформатика, "
            "4 - Трудове навчання)", 0, 4);
        s[i].fizyka = ReadInt("   Оцінка з фізики", 1, 5);
        s[i].matematyka = ReadInt("   Оцінка з математики", 1, 5);
        s[i].informatyka = ReadInt("   Оцінка з інформатики", 1, 5);
        cout << endl;
    }
}

void PrintHeader()
{
    cout << string(93, '=') << endl;
    cout << "| " << setw(3) << right << "№"
        << " | " << setw(13) << left << "Прізвище"
        << " | " << setw(5) << right << "Курс"
        << " | " << setw(23) << left << "Спеціальність"
        << " | " << setw(6) << right << "Фізика"
        << " | " << setw(10) << right << "Математика"
        << " | " << setw(11) << right << "Інформатика"
        << " |" << endl;
    cout << string(93, '-') << endl;
}

void PrintRow(const Student& st, const int number)
{
    cout << "| " << setw(3) << right << number
        << " | " << setw(13) << left << st.prizv
        << " | " << setw(5) << right << st.kurs
        << " | " << setw(23) << left << specStr[st.spec]
        << " | " << setw(6) << right << st.fizyka
        << " | " << setw(10) << right << st.matematyka
        << " | " << setw(11) << right << st.informatyka
        << " |" << endl;
}

void PrintFooter()
{
    cout << string(93, '=') << endl;
    cout << endl;
}

void Print(Student* s, const int N)
{
    PrintHeader();
    for (int i = 0; i < N; i++)
        PrintRow(s[i], i + 1);
    PrintFooter();
}

void PrintIndexSorted(Student* s, int* I, const int N)
{
    PrintHeader();
    for (int i = 0; i < N; i++)
        PrintRow(s[I[i]], i + 1);
    PrintFooter();
}

void Sort(Student* s, const int N)
{
    Student tmp;
    for (int i0 = 0; i0 < N - 1; i0++)
        for (int i1 = 0; i1 < N - i0 - 1; i1++)
            if ((s[i1].kurs > s[i1 + 1].kurs)
                ||
                (s[i1].kurs == s[i1 + 1].kurs &&
                    ThirdMark(s[i1]) > ThirdMark(s[i1 + 1]))
                ||
                (s[i1].kurs == s[i1 + 1].kurs &&
                    ThirdMark(s[i1]) == ThirdMark(s[i1 + 1]) &&
                    s[i1].prizv < s[i1 + 1].prizv))
            {
                tmp = s[i1];
                s[i1] = s[i1 + 1];
                s[i1 + 1] = tmp;
            }
}

int* IndexSort(Student* s, const int N)
{
    int* I = new int[N];
    for (int i = 0; i < N; i++)
        I[i] = i;

    int i, j, value;
    for (i = 1; i < N; i++)
    {
        value = I[i];
        for (j = i - 1;
            j >= 0 && ((s[I[j]].kurs > s[value].kurs)
                ||
                (s[I[j]].kurs == s[value].kurs &&
                    ThirdMark(s[I[j]]) > ThirdMark(s[value]))
                ||
                (s[I[j]].kurs == s[value].kurs &&
                    ThirdMark(s[I[j]]) == ThirdMark(s[value]) &&
                    s[I[j]].prizv > s[value].prizv));
            j--)
            I[j + 1] = I[j];
        I[j + 1] = value;
    }
    return I;
}

int BinSearch(Student* s, const int N, const string prizv, const unsigned kurs, const int third)
{
    int L = 0, R = N - 1, m;
    while (L <= R)
    {
        m = (L + R) / 2;
        if (s[m].prizv == prizv && s[m].kurs == kurs && ThirdMark(s[m]) == third)
            return m;
        if ((s[m].kurs < kurs)
            ||
            (s[m].kurs == kurs && ThirdMark(s[m]) < third)
            ||
            (s[m].kurs == kurs && ThirdMark(s[m]) == third && s[m].prizv > prizv))
            L = m + 1;
        else
            R = m - 1;
    }
    return -1;
}