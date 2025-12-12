#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

enum Speciality {
    ComputerScience,
    Informatics,
    MathEconomics,
    PhysicsInformatics,
    LaborTraining
};

string specialityToString(Speciality s) {
    switch (s) {
    case ComputerScience:     return "CS";
    case Informatics:         return "Info";
    case MathEconomics:       return "Math-Econ";
    case PhysicsInformatics:  return "Phys-Info";
    case LaborTraining:       return "Labor";
    default:                  return "N/A";
    }
}

union ThirdGrade {
    int programming;
    int numericalMethods;
    int pedagogy;
};

struct Student {
    int number;
    string surname;
    int course;
    Speciality spec;

    int physics;
    int math;

    ThirdGrade third;
};

void inputStudent(Student& s, int idx)
{
    s.number = idx;

    cout << "Surname: ";
    cin >> s.surname;

    cout << "Course (1-4): ";
    cin >> s.course;

    int sp;
    cout << "Speciality (0-CS, 1-Info, 2-MathEcon, 3-PhysInfo, 4-Labor): ";
    cin >> sp;
    s.spec = static_cast<Speciality>(sp);

    cout << "Physics grade: ";
    cin >> s.physics;

    cout << "Mathematics grade: ";
    cin >> s.math;

    if (s.spec == ComputerScience) {
        cout << "Programming grade: ";
        cin >> s.third.programming;
    }
    else if (s.spec == Informatics) {
        cout << "Numerical Methods grade: ";
        cin >> s.third.numericalMethods;
    }
    else {
        cout << "Pedagogy grade: ";
        cin >> s.third.pedagogy;
    }

    cout << endl;
}

void inputArray(Student* arr, int n)
{
    for (int i = 0; i < n; i++) {
        cout << "=== Enter data for Student #" << (i + 1) << " ===" << endl;
        inputStudent(arr[i], i + 1);
    }
}

void printHeader()
{
    cout << "---------------------------------------------------------------------------------------------------------------\n";
    cout << "                                               STUDENT TABLE (LEVEL B)                                         \n";
    cout << "---------------------------------------------------------------------------------------------------------------\n";

    cout << left
        << setw(6) << "No"
        << setw(15) << "Surname"
        << setw(8) << "Course"
        << setw(15) << "Speciality"
        << setw(10) << "Physics"
        << setw(10) << "Math"
        << setw(15) << "Programming"
        << setw(20) << "Num.Methods"
        << setw(12) << "Pedagogy"
        << endl;

    cout << "---------------------------------------------------------------------------------------------------------------\n";
}

void printStudent(const Student& s)
{
    cout << left
        << setw(6) << s.number
        << setw(15) << s.surname
        << setw(8) << s.course
        << setw(15) << specialityToString(s.spec)
        << setw(10) << s.physics
        << setw(10) << s.math;

    // Show only correct third grade
    if (s.spec == ComputerScience)
        cout << setw(15) << s.third.programming
        << setw(20) << "-"
        << setw(12) << "-";
    else if (s.spec == Informatics)
        cout << setw(15) << "-"
        << setw(20) << s.third.numericalMethods
        << setw(12) << "-";
    else
        cout << setw(15) << "-"
        << setw(20) << "-"
        << setw(12) << s.third.pedagogy;

    cout << endl;
}

void printArray(const Student* arr, int n)
{
    printHeader();
    for (int i = 0; i < n; i++)
        printStudent(arr[i]);
}

double calcAveragePhysics(const Student* arr, int n) {
    double sum = 0;
    for (int i = 0; i < n; i++) sum += arr[i].physics;
    return sum / n;
}

double calcAverageMath(const Student* arr, int n) {
    double sum = 0;
    for (int i = 0; i < n; i++) sum += arr[i].math;
    return sum / n;
}

double calcAverageProgramming(const Student* a, int n) {
    int count = 0; double sum = 0;
    for (int i = 0; i < n; i++)
        if (a[i].spec == ComputerScience) {
            sum += a[i].third.programming;
            count++;
        }
    return (count == 0) ? 0 : sum / count;
}

double calcAverageNumericalMethods(const Student* a, int n) {
    int count = 0; double sum = 0;
    for (int i = 0; i < n; i++)
        if (a[i].spec == Informatics) {
            sum += a[i].third.numericalMethods;
            count++;
        }
    return (count == 0) ? 0 : sum / count;
}

double calcAveragePedagogy(const Student* a, int n) {
    int count = 0; double sum = 0;
    for (int i = 0; i < n; i++)
        if (a[i].spec != ComputerScience && a[i].spec != Informatics) {
            sum += a[i].third.pedagogy;
            count++;
        }
    return (count == 0) ? 0 : sum / count;
}

int countGoodPhysics(const Student* arr, int n) {
    int c = 0;
    for (int i = 0; i < n; i++)
        if (arr[i].physics == 4 || arr[i].physics == 5)
            c++;
    return c;
}

int main()
{
    int n;
    cout << "Enter number of students: ";
    cin >> n;

    Student* arr = new Student[n];

    inputArray(arr, n);
    printArray(arr, n);

    cout << "\nAVERAGE GRADES:\n";
    cout << "Physics: " << calcAveragePhysics(arr, n) << endl;
    cout << "Math: " << calcAverageMath(arr, n) << endl;
    cout << "Programming: " << calcAverageProgramming(arr, n) << endl;
    cout << "Numerical Methods: " << calcAverageNumericalMethods(arr, n) << endl;
    cout << "Pedagogy: " << calcAveragePedagogy(arr, n) << endl;

    cout << "\nStudents with Physics grade 4 or 5: "
        << countGoodPhysics(arr, n) << endl;

    delete[] arr;
    return 0;
}
