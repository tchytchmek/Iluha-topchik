#include <iostream>
#include <iomanip>
#define MAX 100

using namespace std;

/// <summary>
/// Структура для зберігання інформації про студента
/// </summary>
struct Student
{
    char surname[MAX];
    int course;            
    double mark;        
    bool contest;        
    int payment;           
    int scholarship;        
};

/// <summary>
/// Зчитує інформацію про студентів з клавіатури
/// </summary>
/// <param name="s">Масив структур Student для збереження даних</param>
/// <param name="size">Кількість студентів для введення</param>
void getInfo(Student s[], int size)
{
    for (int i = 0; i < size; i++)
    {
        cout << "Fill in students surname:" << endl;
        cin >> s[i].surname;
        cout << "Indicate students university year:" << endl;
        cin >> s[i].course;
        cout << "Put " << s[i].surname << "'s average mark" << endl;
        cin >> s[i].mark;
        cout << "Is " << s[i].surname << " (1.on education contract) or (0.on state budget)" << endl;
        cin >> s[i].contest;

        if (s[i].contest)
        {
            cout << "Point out how much money " << s[i].surname << " is paying for education" << endl;
            cin >> s[i].payment;
            s[i].scholarship = 0;
        }
        else
        {
            cout << "Indicate a size of " << s[i].surname << "'s scholarship" << endl;
            cin >> s[i].scholarship;
            s[i].payment = 0;
        }
    }
}

/// <summary>
/// Виводить на екран таблицю з інформацією про всіх студентів
/// </summary>
/// <param name="s">Масив структур Student з даними студентів</param>
/// <param name="size">Кількість студентів у масиві</param>
void printStudent(Student s[], int size)
{
    cout << left;
    cout << setfill('-') << setw(80) << "" << setfill(' ') << endl;
    cout << "| " << setw(15) << "Surname"
        << "| " << setw(5) << "Course"
        << "| " << setw(12) << "Average mark"
        << "| " << setw(12) << "Form"
        << "| " << setw(15) << "Sum" << "|" << endl;
    cout << setfill('-') << setw(80) << "" << setfill(' ') << endl;

    for (int i = 0; i < size; i++)
    {
        cout << "| " << setw(15) << s[i].surname
            << "| " << setw(5) << s[i].course
            << "| " << setw(12) << fixed << setprecision(2) << s[i].mark;

        if (s[i].contest)
        {
            cout << "| " << setw(12) << "Contract"
                << "| " << setw(15) << s[i].payment << "|" << endl;
        }
        else
        {
            cout << "| " << setw(12) << "Budget"
                << "| " << setw(15) << s[i].scholarship << "|" << endl;
        }
    }
    cout << setfill('-') << setw(80) << "" << setfill(' ') << endl;
}

/// <summary>
/// Знаходить та виводить список студентів-відмінників (середній бал > 4.0),
/// розділяючи їх на бюджетників та контрактників
/// </summary>
/// <param name="s">Масив структур Student з даними студентів</param>
/// <param name="size">Кількість студентів у масиві</param>
void findExcellent(Student s[], int size)
{
    cout << "\n" << left;
    cout << setfill('-') << setw(60) << "" << setfill(' ') << endl;
    cout << "| " << setw(56) << "Excellent students" << "|" << endl;
    cout << setfill('-') << setw(60) << "" << setfill(' ') << endl;
    cout << "| " << setw(25) << "Budget"
        << "| " << setw(25) << "Contract" << "|" << endl;
    cout << setfill('-') << setw(60) << "" << setfill(' ') << endl;

    for (int i = 0; i < size; i++)
    {
        if (s[i].mark > 4.0)
        {
            cout << "| ";
            if (!s[i].contest)
                cout << setw(25) << s[i].surname;
            else
                cout << setw(25) << "";

            cout << "| ";
            if (s[i].contest)
                cout << setw(25) << s[i].surname;
            else
                cout << setw(25) << "";

            cout << "|" << endl;
        }
    }
    cout << setfill('-') << setw(60) << "" << setfill(' ') << endl;
}

/// <summary>
/// Видаляє з масиву всіх студентів-бюджетників, у яких середній бал менше 3.0.
/// Виводить оновлений список студентів після видалення.
/// </summary>
/// <param name="s">Масив структур Student з даними студентів</param>
/// <param name="size">Посилання на змінну з кількістю студентів (буде зменшено після видалення)</param>
void deleteStudent(Student s[], int& size)
{
    for (int i = 0; i < size;) 
    {
        if (s[i].contest == false && s[i].mark < 3.0)
        {
            for (int j = i; j < size - 1; j++)
            {
                s[j] = s[j + 1];
            }
            size--;

        }
        else
        {
            i++;
        }
    }
    cout << "Students successfully deleted from class" << endl;
    printStudent(s, size);

}

/// <summary>
/// Виводить список всіх студентів, які навчаються на контрактній основі,
/// разом з сумами їх оплати за навчання
/// </summary>
/// <param name="s">Масив структур Student з даними студентів</param>
/// <param name="size">Кількість студентів у масиві</param>
void showContract(Student s[], int size)
{
    cout << "\n" << left;
    cout << setfill('-') << setw(50) << "" << setfill(' ') << endl;
    cout << "| " << setw(20) << "Surname"
        << "| " << setw(20) << "Payment" << "|" << endl;
    cout << setfill('-') << setw(50) << "" << setfill(' ') << endl;

    bool found = false;

    for (int i = 0; i < size; i++)
    {
        if (s[i].contest == true)
        {
            cout << "| " << setw(20) << s[i].surname
                << "| " << setw(20) << s[i].payment << "|" << endl;
            found = true;
        }
    }

    if (!found)
    {
        cout << "| " << setw(46) << "No students on contract" << "|" << endl;
    }

    cout << setfill('-') << setw(50) << "" << setfill(' ') << endl;
}

/// <summary>
/// Відображає головне меню програми та обробляє вибір користувача.
/// Надає можливість пошуку відмінників, видалення неуспішних студентів,
/// перегляду студентів-контрактників та виходу з програми.
/// </summary>
/// <param name="s">Масив структур Student з даними студентів</param>
/// <param name="size">Посилання на змінну з кількістю студентів (може змінюватися при видаленні)</param>
void showMenu(Student s[], int& size)
{
    int choice;
    do
    {
        cout << "\n=== MENU ===" << endl;
        cout << "1. Show all students that have average mark higher than 4.5" << endl;
        cout << "2. Delete all students that have average mark less than 3" << endl;
        cout << "3. Show all students on education contract" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            findExcellent(s, size);
            break;
        case 2:
            deleteStudent(s, size);
            break;
        case 3:
            showContract(s, size);
            break;
        case 4:
            cout << "Exiting program" << endl;
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 4);
}

/// <summary>
/// Головна функція програми. Ініціалізує масив студентів,
/// зчитує дані, виводить їх та запускає меню роботи з даними.
/// </summary>
/// <returns>Код завершення програми: 0 - успішне виконання, 1 - помилка введення</returns>
int main()
{
    int size;
    cout << "How many students are in your group: ";
    cin >> size;

    if (size <= 0 || size > MAX)
    {
        cout << "Invalid number of students!" << endl;
        return 1;
    }

    Student student[MAX];
    getInfo(student, size);
    printStudent(student, size);
    showMenu(student, size);

    return 0;
}