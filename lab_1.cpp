#include <iostream> // (cin, cout)
#include <fstream>  // (ifstream, ofstream)
#include <cstring>  // (char[])
#include <iomanip>  // (setw, left)

using namespace std; // Чтобы не писать std:: перед каждым cout, cin и т.д.

const int MAX_BOOKS = 100; // Максимальное количество книг, которые можем сохранить

struct Book
{
    char name[100];    // книги
    char author[50];   // автора
    int date;     // дата
    float mark;        // оценка
};

Book books[MAX_BOOKS];
int booksCount = 0; 



void loadBooks(const char *filename)
{
    ifstream fin(filename);

    if (!fin)
        return; 

    while (fin >> books[booksCount].name >> books[booksCount].author >> books[booksCount].date >> books[booksCount].mark)
    {
        booksCount++;
    }

    fin.close();
}

void saveBookToFile(const char *filename,Book e)
{
    ofstream fout(filename, ios::app); // Открываем файл в режиме добавления (append)

    if (!fout)
    {
        cout << "Ошибка при сохранении файла!" << endl;
        return;
    }

    
    fout << e.name << " " << e.author << " " << e.date << " " << e.mark << endl;

    fout.close();
}

void addBook()
{
    
    if (booksCount >= MAX_BOOKS)
    {
        cout << "Превышен лимит книг!" << endl;
        return;
    }

    Book e; 

    cin.ignore(1000, '\n'); //очистка буфера после предыдущего cin

    cout << "Введите название книги: ";
    cin.getline(e.name,100);
    
    cout << "Введите автора книги: ";
    cin.getline(e.author,50);


    do
    {
        cout << "Введите год прочтения книги: ";
        cin >> e.date;
    }
    while (e.date > 2025 or e.date <= 0);

    do
    {
        cout << "Введите оценку по 10-бальной шкале: ";
        cin >> e.mark;
    }
    while (e.mark>=10.0 or e.mark <=0);

    books[booksCount++] = e;
    saveBookToFile("books.txt", e);

    cout << "Книга добавлена!\n";
}

void showAllBooks()
{
    if (booksCount == 0)
    {
        cout << "Нет данных о книгах.\n";
        return;
    }
    cout << "\n--- Все книги ---\n";
    cout << left << setw(58) << "Название"
         << setw(55) << "Автор"
         << setw(39) << "Год прочтения"
         << setw(13) << "Оценка\n";
    cout << "----------------------------------------------------------------------------------------\n";
    for (int i = 0; i < booksCount; i++)
    {
        if (books[i].name[0] <= 'Z' and books[i].name[0] >= 'A')
        {
            cout << left << setw(50) << books[i].name
                 << setw(50) << books[i].author
                 << setw(26) << books[i].date
                 << setw(14) << books[i].mark 
                 << "\n";
        }
        else 
        {
            cout << left << setw(50 + strlen(books[i].name)/2) << books[i].name
                 << setw(50 + strlen(books[i].author)/2) << books[i].author
                 << setw(26) << books[i].date
                 << setw(14) << books[i].mark 
                 << "\n";
        }
    }
}
void showStats()
{
    if (booksCount == 0)
    {
        cout << "Нет данных для анализа.\n";
        return;
    }

    float midMark = 0; // средняя оценка
    char favourite[100] = ""; // любимая книга
    float total = 0; // сумма оценок
    float max = 0; // максимальная оценка

    for (int i = 0; i < booksCount; i++)
    {
        total += books[i].mark;

        if (books[i].mark > max)
        {
            max = books[i].mark;
            strcpy(favourite, books[i].name); // Копируем название
        }
    }
    float average = total / booksCount; // Средняя оценка

    // статистика
    cout << "\n--- Статистика ---\n";
    cout << "Количество прочитанных книг: " << booksCount << "\n";
    cout << "Средняя оценка: " << average << "\n";
    cout << "Самая высоко оценённая книга: " << favourite << ". Оценка: " << max << "\n";
    
}

// --- Функция для отображения меню пользователя ---
void showMenu()
{
    cout << "\n=== Трекер книг ===\n";
    cout << "1. Добавить книгу\n";
    cout << "2. Показать все книги\n";
    cout << "3. Показать статистику\n";
    cout << "4. Выход\n";
    cout << "Выберите пункт: ";
}

// --- Главная функция программы ---
int main()
{
    loadBooks("books.txt"); // Загружаем данные из файла (если он есть)

    int choice; // Переменная для хранения выбора пользователя

    // Основной цикл меню
    do
    {
        showMenu();    // Показываем меню
        cin >> choice; // Считываем выбор

        switch (choice)
        {
        case 1:
            addBook();
            break;
        case 2:
            showAllBooks();
            break;
        case 3:
            showStats();
            break;
        case 4:
            cout << "Выход из программы.\n";
            break;
        default:
            cout << "Неверный выбор.\n";
        }

    } while (choice != 4); 

    return 0; 
}
