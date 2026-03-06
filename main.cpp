#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <windows.h>
using namespace std;

bool fileExists(const string& filename) {
    ifstream file(filename);
    return file.is_open();
}
bool isFileEmpty(const string& filename) {
    ifstream file(filename);
    return file.peek() == ifstream::traits_type::eof();
}

bool flightExists(const string& flightNumber) {
    ifstream file("flights.txt");
    string flight;
    int seats;
    while (file >> flight >> seats) {
        if (flight == flightNumber) {
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

void createFlightsFile() {
    string filename = "flights.txt";
    int n;

    cout << "Сколько рейсов добавить? ";
    cin >> n;

    ofstream fout(filename, ios::app);

    for (int i = 0; i < n; i++) {
        string flight;
        int seats;

        cout << "Рейс " << i + 1 << " (номер рейса и количество мест через пробел): ";
        cin >> flight >> seats;

        while (seats < 0) {
            cout << "Ошибка - кол-во мест не может быть отрицательным.\n";
            cout << "Рейс " << i + 1 << " (номер рейса и количество мест через пробел): ";
            cin >> flight >> seats;
        }

        while (flightExists(flight)) {
            cout << "Ошибка - рейс с таким номером уже существует\n";
            cout << "Рейс " << i + 1 << " (номер рейса и количество мест через пробел): ";
            cin >> flight >> seats;

            while (seats < 0) {
                cout << "Ошибка - кол-во мест не может быть отрицательным\n";
                cout << "Рейс " << i + 1 << " (номер рейса и количество мест через пробел): ";
                cin >> flight >> seats;
            }
        }

        fout << flight << " " << seats << endl;
    }

    fout.close();
    cout << "Данные добавлены в файл " << filename << endl;
}

void viewFlightsFile() {
    string filename = "flights.txt";

    if (!fileExists(filename)) {
        cout << "Файл " << filename << " не существует.\n";
        return;
    }

    if (isFileEmpty(filename)) {
        cout << "Файл " << filename << " пуст.\n";
        return;
    }

    ifstream file(filename);
    string flight;
    int seats;
    int count = 0;

    cout << "\nСодержимое файла " << filename << ":\n";
    cout << "----------------------\n";
    while (file >> flight >> seats) {
        count++;
        cout << count << ". Рейс " << flight << ": " << seats << " мест\n";
    }
    cout << "----------------------\n";
    cout << "Всего рейсов: " << count << endl;

    file.close();
}

void clearAllFiles() {
    ofstream fout1("triangles.txt", ios::trunc);
    fout1.close();

    ofstream fout2("results.txt", ios::trunc);
    fout2.close();

    ofstream fout3("flights.txt", ios::trunc);
    fout3.close();

    cout << "Все файлы очищены\n";
}

void taskTriangles() {
    cout << "\nЗАДАНИЕ 1.\n";
    string inputFile = "triangles.txt";
    string outputFile = "results.txt";
    int n;
    cout << "Сколько треугольников?";
    cin >> n;
    ofstream fout(inputFile);
    for (int i = 0; i < n; i++) {
        double a, b, c;
        cout << "Треугольник " << i + 1 << " (стороны через пробел): ";
        cin >> a >> b >> c;

        while (a <= 0 || b <= 0 || c <= 0) {
            cout << "Ошибка - стороны должны быть положительными числами.\n";
            cout << "Треугольник " << i + 1 << " (стороны через пробел): ";
            cin >> a >> b >> c;
        }

        fout << a << " " << b << " " << c << endl;
    }
    cout << "Данные сохранены в файл" << inputFile << endl;

    fout.close();

    if (!fileExists(inputFile)) {
        cout << "Ошибк, файл " << inputFile << " не создан\n";
        return;
    }

    double sides[100][3];
    int count;
    ifstream file(inputFile);
    count = 0;
    while (file >> sides[count][0] >> sides[count][1] >> sides[count][2]) {
        count++;
        if (count >= 100) break;
    }
    file.close();

    if (count == 0) {
        cout << "Ошибка, файл " << inputFile << " пуст\n";
        return;
    }

    cout << "\nИсходные данные:\n";
    for (int i = 0; i < count; i++) {
        cout << "Треугольник " << i + 1 << ": "
            << sides[i][0] << " " << sides[i][1] << " " << sides[i][2] << endl;
    }

    ofstream outFile(outputFile, ios::app);
    outFile << "\nРезультаты вычислений:\n";
    for (int i = 0; i < count; i++) {
        double a = sides[i][0];
        double b = sides[i][1];
        double c = sides[i][2];
        outFile << "Стороны: " << a << ", " << b << ", " << c;

        if (a + b > c && a + c > b && b + c > a) {
            double perimeter = a + b + c;
            double p = perimeter / 2;
            double area = sqrt(p * (p - a) * (p - b) * (p - c));
            outFile << " - существует, периметр = " << perimeter << ", площадь = " << area;
        }
        else {
            outFile << " - НЕ существует";
        }
        outFile << endl;
    }
    outFile.close();
    cout << "Результаты добавлены в файл " << outputFile << endl;
}

void taskFlights() {
    cout << "\nЗАДАНИЕ 2.\n";

    cout << "Сначала нужно заполнить файл с рейсами.\n";
    createFlightsFile();

    string filename = "flights.txt";

    if (!fileExists(filename)) {
        cout << "Ошибка: Файл " << filename << " не создан!\n";
        return;
    }

    if (isFileEmpty(filename)) {
        cout << "Ошибка: Файл " << filename << " пуст!\n";
        return;
    }

    string flights[100];
    int seats[100];
    int count = 0;

    ifstream file(filename);
    while (file >> flights[count] >> seats[count]) {
        count++;
        if (count >= 100) break;
    }
    file.close();

    cout << "\nДоступные рейсы:\n";
    for (int i = 0; i < count; i++) {
        cout << "  " << flights[i] << " (" << seats[i] << " мест)\n";
    }
    cout << endl;

    string searchFlight;
    cout << "Введите номер рейса: ";
    cin >> searchFlight;

    bool found = false;
    for (int i = 0; i < count; i++) {
        if (flights[i] == searchFlight) {
            found = true;
            cout << "Рейс " << flights[i] << ": " << seats[i] << " свободных мест\n";

            if (seats[i] > 0) {
                cout << "Продать один билет? (1 - да, 0 - нет) ";
                int sell;
                cin >> sell;

                if (sell == 1) {
                    seats[i]--;
                    cout << "Билет продан! Осталось мест: " << seats[i] << endl;

                    ofstream outFile(filename);
                    for (int j = 0; j < count; j++) {
                        outFile << flights[j] << " " << seats[j] << endl;
                    }
                    outFile.close();
                    cout << "Данные обновлены в файле\n";
                }
            }
            else {
                cout << "На этом рейсе нет свободных мест\n";
            }
            break;
        }
    }
    if (!found) {
        cout << "Рейс " << searchFlight << " не найден\n";
    }
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    int mainChoice;
    do {
        cout << "\n=== ГЛАВНОЕ МЕНЮ ===\n";
        cout << "1. Задание 1 (Треугольники)\n";
        cout << "2. Задание 2 (Рейсы)\n";
        cout << "3. Просмотреть все рейсы\n";
        cout << "4. Выход\n";
        cout << "Ваш выбор: ";
        cin >> mainChoice;

        if (mainChoice == 1) {
            taskTriangles();
        }
        else if (mainChoice == 2) {
            taskFlights();
        }
        else if (mainChoice == 3) {
            viewFlightsFile();
        }
    } while (mainChoice != 4);

    clearAllFiles();
    cout << "Программа завершена.\n";
    return 0;
}