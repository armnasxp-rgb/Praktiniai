
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

struct menuItemType {
    string menuItem;
    double menuPrice;
};

void getData(vector<menuItemType>& menuList) {
    ifstream failas("menu.txt");
    menuItemType patiekalas;
    string antraste;

    getline(failas, antraste);

    while (getline(failas, patiekalas.menuItem, ',') && failas >> patiekalas.menuPrice) {
        failas.ignore(1000, '\n');
        menuList.push_back(patiekalas);
    }

    failas.close();
}

void showMenu(vector<menuItemType>& menuList) {
    cout << "Pusryciu meniu" << endl;
    cout << fixed << setprecision(2);

    for (int i = 0; i < menuList.size(); i++) {
        cout << i + 1 << ". " << menuList[i].menuItem << " " << menuList[i].menuPrice << " EUR" << endl;
    }

    cout << "0 - Baigti uzsakyma" << endl;
}

void printCheck(vector<menuItemType>& menuList, vector<int>& porcijos) {
    ofstream failas("receipt.txt");

    double suma = 0;

    cout << fixed << setprecision(2);
    failas << fixed << setprecision(2);

    cout << endl << "Sveiki atvyke i restorana" << endl;
    failas << endl << "Sveiki atvyke i restorana" << endl;

    for (int i = 0; i < menuList.size(); i++) {
        if (porcijos[i] > 0) {
            double kaina = porcijos[i] * menuList[i].menuPrice;
            suma += kaina;

            cout << porcijos[i] << " " << menuList[i].menuItem << " " << kaina << " EUR" << endl;
            failas << porcijos[i] << " " << menuList[i].menuItem << " " << kaina << " EUR" << endl;
        }
    }

    double pvm = suma * 0.21;
    double galutine = suma + pvm;

    cout << endl << "Tarpine suma: " << suma << " EUR" << endl;
    cout << "PVM (21%): " << pvm << " EUR" << endl;
    cout << "Galutine suma: " << galutine << " EUR" << endl;

    failas << endl << "Tarpine suma: " << suma << " EUR" << endl;
    failas << "PVM (21%): " << pvm << " EUR" << endl;
    failas << "Galutine suma: " << galutine << " EUR" << endl;

    failas.close();
}

int main() {
    vector<menuItemType> menuList;
    getData(menuList);

    if (menuList.size() == 0) {
        cout << "Meniu nerastas" << endl;
        return 1;
    }

    vector<int> porcijos(menuList.size(), 0);

    int pasirinkimas = -1;
    int kiekis;

    showMenu(menuList);

    while (pasirinkimas != 0) {
        cout << endl << "Pasirinkite patiekala: ";
        cin >> pasirinkimas;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            pasirinkimas = -1;
        }

        if (pasirinkimas < 0 || pasirinkimas > menuList.size()) {
            cout << "Iveskite numeri nuo 0 iki " << menuList.size() << endl;
        }
        else if (pasirinkimas != 0) {
            kiekis = 0;

            while (kiekis < 1 || kiekis > 1000) {
                cout << "Iveskite porciju kieki: ";
                cin >> kiekis;

                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    kiekis = 0;
                }

                if (kiekis < 1 || kiekis > 1000) {
                    cout << "Iveskite kieki nuo 1 iki 1000" << endl;
                }
            }

            porcijos[pasirinkimas - 1] += kiekis;
        }
    }

    printCheck(menuList, porcijos);

    return 0;
}
