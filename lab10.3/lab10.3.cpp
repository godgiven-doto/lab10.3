#include <iostream>
#include <string>
#include <fstream>
using namespace std;

struct Route {
    string start;
    string end;
    int number;
};

int getInt(const string& msg) {
    int x;
    while (true) {
        cout << msg;
        if (cin >> x) return x;
        cout << "Error! Enter a valid number.\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

void inputRoute(Route& r) {
    cin.ignore(10000, '\n');
    cout << "Start point: ";
    getline(cin, r.start);
    cout << "End point: ";
    getline(cin, r.end);
    r.number = getInt("Route number: ");
}

void inputArray(Route* arr, int size) {
    for (int i = 0; i < size; i++) {
        cout << "\nRoute #" << i + 1 << "\n";
        inputRoute(arr[i]);
    }
}

void printRoute(const Route& r) {
    cout << r.number << ": " << r.start << " → " << r.end << '\n';
}

void printArray(const Route* arr, int size) {
    if (size == 0) {
        cout << "No data available.\n";
        return;
    }
    for (int i = 0; i < size; i++)
        printRoute(arr[i]);
}

void sortArray(Route* arr, int size) {
    for (int i = 0; i < size - 1; i++)
        for (int j = i + 1; j < size; j++)
            if (arr[i].number > arr[j].number)
                swap(arr[i], arr[j]);
}

void searchRoute(const Route* arr, int size) {
    int n = getInt("Enter route number to search: ");
    for (int i = 0; i < size; i++)
        if (arr[i].number == n) {
            printRoute(arr[i]);
            return;
        }
    cout << "Route not found.\n";
}

bool saveToFile(const string& filename, Route* arr, int size) {
    ofstream f(filename);
    if (!f) return false;

    f << size << "\n";
    for (int i = 0; i < size; i++) {
        f << arr[i].start << "\n";
        f << arr[i].end << "\n";
        f << arr[i].number << "\n";
    }
    return true;
}

bool loadFromFile(const string& filename, Route*& arr, int& size) {
    ifstream f(filename);
    if (!f) return false;

    f >> size;
    f.ignore(10000, '\n');

    delete[] arr;
    arr = new Route[size];

    for (int i = 0; i < size; i++) {
        getline(f, arr[i].start);
        getline(f, arr[i].end);
        f >> arr[i].number;
        f.ignore(10000, '\n');
    }
    return true;
}

void menu() {
    cout << "\n--- M E N U ---\n"
        << "1. Enter routes\n"
        << "2. Show all routes\n"
        << "3. Sort routes\n"
        << "4. Search route by number\n"
        << "5. Save to file\n"
        << "6. Load from file\n"
        << "0. Exit\n";
}

int main() {
    Route* arr = nullptr;
    int size = 0;

    while (true) {
        menu();
        int choice = getInt("Your choice: ");

        if (choice == 0) break;

        if (choice == 1) {
            size = getInt("How many routes?: ");
            delete[] arr;
            arr = new Route[size];
            inputArray(arr, size);
        }
        else if (choice == 2) printArray(arr, size);
        else if (choice == 3) {
            sortArray(arr, size);
            cout << "Routes sorted.\n";
        }
        else if (choice == 4) searchRoute(arr, size);
        else if (choice == 5) {
            cin.ignore(10000, '\n');
            string name;
            cout << "Enter file name: ";
            getline(cin, name);
            if (saveToFile(name, arr, size)) cout << "Saved successfully!\n";
            else cout << "Saving error!\n";
        }
        else if (choice == 6) {
            cin.ignore(10000, '\n');
            string name;
            cout << "Enter file name: ";
            getline(cin, name);
            if (loadFromFile(name, arr, size)) cout << "Loaded successfully!\n";
            else cout << "Loading error!\n";
        }
        else cout << "Invalid option.\n";
    }

    delete[] arr;
    return 0;
}