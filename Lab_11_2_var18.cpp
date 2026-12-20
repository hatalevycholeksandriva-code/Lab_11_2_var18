#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

enum Specialty { CS, INFORMATICS, MATH_ECON, PHYS_INF, LABOR };

struct Student
{
    char prizv[30];
    int kurs;
    Specialty spec;
    int physics;
    int math;
    union
    {
        int programming;
        int numerical_methods;
        int pedagogy;
    };
};

// Створює бінарний файл студентів
void CreateFile(const string& filename)
{
    ofstream file(filename, ios::binary);
    if (!file)
    {
        cout << "Помилка створення файлу.\n";
        return;
    }

    int n;
    cout << "Кількість студентів: ";
    cin >> n;

    Student s;
    for (int i = 0; i < n; i++)
    {
        cout << "Студент " << i + 1 << ":\n";
        cout << "Прізвище: ";
        cin.ignore();
        cin.getline(s.prizv, 30);
        cout << "Курс: ";
        cin >> s.kurs;
        int sp;
        cout << "Спеціальність (0-CS 1-Інф 2-МатЕкон 3-ФізІнф 4-Труд): ";
        cin >> sp;
        s.spec = (Specialty)sp;
        cout << "Фізика: ";
        cin >> s.physics;
        cout << "Математика: ";
        cin >> s.math;
        if (s.spec == CS) { cout << "Програмування: "; cin >> s.programming; }
        else if (s.spec == INFORMATICS) { cout << "Чис. методи: "; cin >> s.numerical_methods; }
        else { cout << "Педагогіка: "; cin >> s.pedagogy; }
        file.write((char*)&s, sizeof(s));
    }
    file.close();
}

// Виводить файл у вигляді таблиці
void PrintFile(const string& filename)
{
    ifstream file(filename, ios::binary);
    if (!file)
    {
        cout << "Файл порожній.\n";
        return;
    }

    cout << "\nТаблиця студентів:\n";
    Student s;
    int num = 1;
    while (file.read((char*)&s, sizeof(s)))
    {
        cout << setw(3) << num++ << " | " << left << setw(15) << s.prizv
             << " | " << s.kurs << " | " << s.physics << " | " << s.math << " | ";
        int third = (s.spec == CS) ? s.programming :
                    (s.spec == INFORMATICS) ? s.numerical_methods : s.pedagogy;
        cout << third << endl;
    }
    file.close();
}

// Знаходить найменший середній бал
double FindMinAverage(const string& filename)
{
    ifstream file(filename, ios::binary);
    double minAvg = 100.0;
    Student s;
    while (file.read((char*)&s, sizeof(s)))
    {
        int third = (s.spec == CS) ? s.programming :
                    (s.spec == INFORMATICS) ? s.numerical_methods : s.pedagogy;
        double avg = (s.physics + s.math + third) / 3.0;
        if (avg < minAvg) minAvg = avg;
    }
    file.close();
    return minAvg;
}

// Підраховує кількість оцінок «4» з кожного предмету
void CountGoodGrades(const string& filename, int& phys, int& math, int& third)
{
    phys = math = third = 0;
    ifstream file(filename, ios::binary);
    Student s;
    while (file.read((char*)&s, sizeof(s)))
    {
        if (s.physics == 4) phys++;
        if (s.math == 4) math++;
        int t = (s.spec == CS) ? s.programming :
                (s.spec == INFORMATICS) ? s.numerical_methods : s.pedagogy;
        if (t == 4) third++;
    }
    file.close();
}

int main()
{
    string filename;
    cout << "Ім’я файлу: ";
    cin >> filename;

    CreateFile(filename);
    PrintFile(filename);

    double minAvg = FindMinAverage(filename);
    cout << "\nНайменший середній бал: " << fixed << setprecision(2) << minAvg << endl;

    int p, m, t;
    CountGoodGrades(filename, p, m, t);
    cout << "Кількість оцінок «4»: фізика=" << p << ", математика=" << m << ", третій предмет=" << t << endl;

    return 0;
}
