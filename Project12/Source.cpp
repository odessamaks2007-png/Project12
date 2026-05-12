#include <iostream>
using namespace std;
typedef unsigned int uint;
typedef unsigned short ushort;
struct Date
{
    ushort day;
    ushort month;
    ushort year;
};

struct Student
{
    char* name;
    Date birthdayDate;
    uint id;
    float average;
};
enum Menu
{
    ADD_STUDENT,
    DELETE_STUDENT,
    SHOW_ALL_STUDENTS,
    SORT_BY_NAME,
    SORT_BY_AVERAGE,
    FIND_BY_ID,
    SHOW_BEST_STUDENT,
    COUNT_STUDENTS,
    DELETE_ALL,
    EXIT
};
void showMenu()
{
    cout << "\n========== MENU ==========\n";
    cout << ADD_STUDENT << " - Add Student\n";
    cout << DELETE_STUDENT << " - Delete Student\n";
    cout << SHOW_ALL_STUDENTS << " - Show All Students\n";
    cout << SORT_BY_NAME << " - Sort By Name\n";
    cout << SORT_BY_AVERAGE << " - Sort By Average\n";
    cout << FIND_BY_ID << " - Find Student By ID\n";
    cout << SHOW_BEST_STUDENT << " - Show Best Student\n";
    cout << COUNT_STUDENTS << " - Count Students\n";
    cout << DELETE_ALL << " - Delete All Students\n";
    cout << EXIT << " - Exit\n";
}
Student createStudent()
{
    Student std{};

    static uint nextId = 100;
    std.id = nextId++;

    cin.ignore();

    const int N = 50;
    char temp[N];

    cout << "Enter name: ";
    cin.getline(temp, N);

    std.name = new char[strlen(temp) + 1];
    strcpy_s(std.name, strlen(temp) + 1, temp);

    cout << "Enter average: ";
    cin >> std.average;

    cout << "Enter birthday (year month day): ";
    cin >> std.birthdayDate.year;
    cin >> std.birthdayDate.month;
    cin >> std.birthdayDate.day;

    return std;
}
void showStudent(const Student& std)
{
    cout << "\n------------------\n";

    cout << "ID: " << std.id << endl;
    cout << "Name: " << std.name << endl;
    cout << "Average: " << std.average << endl;
    cout << "Birthday: "
        << std.birthdayDate.day << "."
        << std.birthdayDate.month << "."
        << std.birthdayDate.year << endl;

    cout << "------------------\n";

}
void showAllStudents(Student* students, uint size)
{
    if (size == 0)
    {
        cout << "No students\n";
        return;
    }

    for (uint i = 0; i < size; i++)
    {
        showStudent(students[i]);
    }
}
void addStudent(Student*& students, uint& size)
{
    Student* newStudents = new Student[size + 1];

    for (uint i = 0; i < size; i++)
    {
        newStudents[i] = students[i];
    }

    newStudents[size] = createStudent();

    delete[] students;

    students = newStudents;

    size++;

    cout << "Student added!\n";
}
void deleteStudentById(Student*& students, uint& size, uint id)
{
    bool found = false;

    for (uint i = 0; i < size; i++)
    {
        if (students[i].id == id)
        {
            delete[] students[i].name;
            found = true;
            break;
        }
    }

    if (!found)
    {
        cout << "Student not found\n";
        return;
    }

    Student* newStudents = new Student[size - 1];

    for (uint i = 0, k = 0; i < size; i++)
    {
        if (students[i].id != id)
        {
            newStudents[k++] = students[i];
        }
    }

    delete[] students;

    students = newStudents;

    size--;

    cout << "Student deleted!\n";
}
void sortByName(Student* students, uint size)
{
    for (uint i = 0; i < size - 1; i++)
    {
        for (uint j = 0; j < size - 1 - i; j++)
        {
            if (strcmp(students[j].name, students[j + 1].name) > 0)
            {
                swap(students[j], students[j + 1]);
            }
        }
    }

    cout << "Sorted by name!\n";
}
void sortByAverage(Student* students, uint size)
{
    for (uint i = 0; i < size - 1; i++)
    {
        for (uint j = 0; j < size - 1 - i; j++)
        {
            if (students[j].average > students[j + 1].average)
            {
                swap(students[j], students[j + 1]);
            }
        }
    }

    cout << "Sorted by average!\n";
}
void findStudentById(Student* students, uint size, uint id)
{
    for (uint i = 0; i < size; i++)
    {
        if (students[i].id == id)
        {
            showStudent(students[i]);
            return;
        }
    }

    cout << "Student not found\n";
}
void showBestStudent(Student* students, uint size)
{
    if (size == 0)
    {
        cout << "No students\n";
        return;
    }

    uint best = 0;

    for (uint i = 1; i < size; i++)
    {
        if (students[i].average > students[best].average)
        {
            best = i;
        }
    }

    cout << "\nBest student:\n";

    showStudent(students[best]);
}

void countStudents(uint size)
{
    cout << "Students count: " << size << endl;
}
void clear(Student*& students, uint& size)
{
    for (uint i = 0; i < size; i++)
    {
        delete[] students[i].name;
    }

    delete[] students;

    students = nullptr;

    size = 0;

    cout << "All students deleted!\n";
}
void runAcademy()
{
    Student* students = nullptr;

    uint size = 0;

    uint choice;

    do
    {
        showMenu();

        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice)
        {
        case ADD_STUDENT:
            addStudent(students, size);
            break;

        case DELETE_STUDENT:
        {
            uint id;

            cout << "Enter ID: ";
            cin >> id;

            deleteStudentById(students, size, id);

            break;
        }

        case SHOW_ALL_STUDENTS:
            showAllStudents(students, size);
            break;

        case SORT_BY_NAME:
            sortByName(students, size);
            break;

        case SORT_BY_AVERAGE:
            sortByAverage(students, size);
            break;

        case FIND_BY_ID:
        {
            uint id;

            cout << "Enter ID: ";
            cin >> id;

            findStudentById(students, size, id);

            break;
        }

        case SHOW_BEST_STUDENT:
            showBestStudent(students, size);
            break;

        case COUNT_STUDENTS:
            countStudents(size);
            break;

        case DELETE_ALL:
            clear(students, size);
            break;

        case EXIT:
            clear(students, size);
            cout << "Goodbye!\n";
            break;

        default:
            cout << "Wrong choice\n";
        }

    } while (choice != EXIT);
}
int main()
{
    runAcademy();

    return 0;
}