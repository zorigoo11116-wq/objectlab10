#include <iostream>
#include <fstream>
#include <iomanip>
#include "Oyutan.h"
using namespace std;
 
void printTable(Oyutan* list, int n, ostream& out) {
    out << left << setw(4) << "No" << setw(16) << "Ner" << setw(12) << "Dugaar"
        << setw(6) << "Kurs" << "Golch" << endl;
    for (int i = 0; i < n; i++) {
        out << left << setw(4) << i + 1
            << setw(12) << list[i].getName()
            << setw(12) << list[i].getId()
            << setw(6) << list[i].getCourse()
            << fixed << setprecision(2) << list[i].getGpa() << endl;
    }
}
 
void addOyutan(Oyutan*& list, int& n, Oyutan& s) {
    Oyutan* newList = new Oyutan[n + 1];
    for (int i = 0; i < n; i++) {
        newList[i].copy(list[i]);
    }
    newList[n].copy(s);
    delete[] list;
    list = newList;
    n++;
}
 
void readFromKeyboard(Oyutan*& list, int& n) {
    int k;
    cout << "Heden oyutan oruulah ve: ";
    cin >> k;
    char name[100], id[20];
    int course;
    float gpa;
    for (int i = 0; i < k; i++) {
        cout << endl << i + 1 << "-r oyutan" << endl;
        cout << "Ner: ";
        cin >> name;
        cout << "Dugaar: ";
        cin >> id;
        cout << "Kurs: ";
        cin >> course;
        while (course <= 0) {
            cout << "Kurs eyreg baih yostoi. Dahin oruul: ";
            cin >> course;
        }
        cout << "Golch: ";
        cin >> gpa;
        while (gpa < 0 || gpa > 4) {
            cout << "Golch 0-4 hoorond baih yostoi. Dahin oruul: ";
            cin >> gpa;
        }
        Oyutan s(name, id, course, gpa);
        addOyutan(list, n, s);
    }
}
 
void readFromFile(Oyutan*& list, int& n) {
    ifstream fin("oyutnuud.txt");
    if (!fin.is_open()) {
        cout << "oyutnuud.txt file oldsongui." << endl;
        return;
    }
    int k;
    fin >> k;
    char name[100], id[20];
    int course;
    float gpa;
    for (int i = 0; i < k; i++) {
        fin >> name >> id >> course >> gpa;
        Oyutan s(name, id, course, gpa);
        addOyutan(list, n, s);
    }
    fin.close();
    cout << k << " oyutan fileaas unshlaa." << endl;
}
 
void sortByName(Oyutan* list, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (list[j].after(list[j + 1])) {
                Oyutan temp(list[j]);
                list[j].copy(list[j + 1]);
                list[j + 1].copy(temp);
            }
        }
    }
}
 
void sortByCourse(Oyutan* list, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (list[j].lessThan(list[j + 1])) {
                Oyutan temp(list[j]);
                list[j].copy(list[j + 1]);
                list[j + 1].copy(temp);
            }
        }
    }
}
 
void testFunctions() {
    Oyutan a("Bold", "25B1NUM0001", 2, 3.5);
    Oyutan b(a);
    Oyutan c;
    c.copy(a);
    b.setName("Dorj");
    cout << "a: " << a.getName() << " " << a.getId() << " "
         << a.getCourse() << " " << a.getGpa() << endl;
    cout << "b: " << b.getName() << " " << b.getId() << " "
         << b.getCourse() << " " << b.getGpa() << endl;
    cout << "c: " << c.getName() << " " << c.getId() << " "
         << c.getCourse() << " " << c.getGpa() << endl;
 
    Oyutan d("Anar", "25B1NUM0002", 3, 3.9);
    cout << "a.greatThan(d): " << a.greatThan(d) << endl;
    cout << "a.lessThan(d): " << a.lessThan(d) << endl;
    cout << "a.isEqual(b): " << a.isEqual(b) << endl;
    cout << "a.before(d): " << a.before(d) << endl;
    cout << "a.after(d): " << a.after(d) << endl;
    Oyutan::printCount();
}
 
int main() {
    Oyutan* list = nullptr;
    int n = 0;
    int choice;
 
    do {
        cout << endl << "========== MENU ==========" << endl;
        cout << "1. Fileaas oyutan unshih" << endl;
        cout << "2. Garaas oyutan nemeh" << endl;
        cout << "3. Buh oyutniig harah" << endl;
        cout << "4. Nereer erembeleh, filed bichih" << endl;
        cout << "5. Kursees erembeleh, filed bichih" << endl;
        cout << "6. Heden oyutan uussenig harah" << endl;
        cout << "7. Baiguulagch, haritsuulah funkts shalgah" << endl;
        cout << "0. Garah" << endl;
        cout << "Songolt: ";
        cin >> choice;
        cout << endl;
 
        if (choice == 1) {
            readFromFile(list, n);
        } else if (choice == 2) {
            readFromKeyboard(list, n);
        } else if (choice == 3) {
            printTable(list, n, cout);
        } else if (choice == 4) {
            sortByName(list, n);
            printTable(list, n, cout);
            ofstream f1("sorted_by_name.txt");
            printTable(list, n, f1);
            f1.close();
            cout << "sorted_by_name.txt filed bichlee." << endl;
        } else if (choice == 5) {
            sortByCourse(list, n);
            printTable(list, n, cout);
            ofstream f2("sorted_by_course.txt");
            printTable(list, n, f2);
            f2.close();
            cout << "sorted_by_course.txt filed bichlee." << endl;
        } else if (choice == 6) {
            Oyutan::printCount();
        } else if (choice == 7) {
            testFunctions();
            cout << "Funktsees garsnii daraa:" << endl;
            Oyutan::printCount();
        } else if (choice != 0) {
            cout << "Buruu songolt." << endl;
        }
    } while (choice != 0);
 
    delete[] list;
    cout << "Husnegtiig ustgasnii daraa:" << endl;
    Oyutan::printCount();
    return 0;
}
 
