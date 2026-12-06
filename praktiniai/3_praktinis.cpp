#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <limits>

using namespace std;

const int MAX = 100;

bool tinkamaKategorija(string kategorija)
{
    if (kategorija == "Dviraciai" ||
        kategorija == "Dalys" ||
        kategorija == "Aksesuarai")
    {
        return true;
    }

    return false;
}

bool skaitytiDuomenis(string failoPavadinimas, int & n, string kategorija[], string pavadinimas[], double kaina[], int kiekis[])
{
    ifstream failas(failoPavadinimas);

    if (!failas.is_open())
    {
        cout << "Nepavyko atidaryti failo!" << endl;
        return false;
    }

    failas >> n;
    failas.ignore(numeric_limits<streamsize>::max(), '\n');

    if (failas.fail() || n < 1 || n > MAX)
    {
        cout << "Netinkamas prekiu kiekis faile!" << endl;
        return false;
    }

    for (int i = 0; i < n; i++)
    {
        string eilute;
        char skirtukas = 0;

        getline(failas, eilute);

        stringstream ss(eilute);

        getline(ss, kategorija[i], ';');
        getline(ss, pavadinimas[i], ';');

        ss >> kaina[i] >> skirtukas >> kiekis[i];

        bool klaida = ss.fail();

        if (!klaida && !ss.eof())
        {
            ss >> ws;
            klaida = !ss.eof();
        }

        if (klaida || skirtukas != ';' || !tinkamaKategorija(kategorija[i]) || pavadinimas[i] == "" || kaina[i] <= 0 || kiekis[i] <= 0)
        {
            cout << "Klaida " << i + 1 << " prekes eiluteje!" << endl;
            return false;
        }
    }

    failas.close();

    return true;
}

double eilutesSuma(double kaina, int kiekis)
{
    return kaina * kiekis;
}

double nuolaida(double kaina, int kiekis)
{
    if (kiekis >= 10)
    {
        return eilutesSuma(kaina, kiekis) * 0.10;
    }

    return 0;
}

double sumaPoNuolaidos(double kaina, int kiekis)
{
    return eilutesSuma(kaina, kiekis) - nuolaida(kaina, kiekis);
}

double kategorijosSuma(string ieskomaKategorija, int n, string kategorija[], double kaina[], int kiekis[])
{
    double suma = 0;

    for (int i = 0; i < n; i++)
    {
        if (kategorija[i] == ieskomaKategorija)
        {
            suma += sumaPoNuolaidos(kaina[i], kiekis[i]);
        }
    }

    return suma;
}

void apskaiciuotiSumas(int n, double kaina[], int kiekis[], double & pradineSuma, double & nuolaiduSuma, double & galutineSuma)
{
    pradineSuma = 0;
    nuolaiduSuma = 0;
    galutineSuma = 0;

    for (int i = 0; i < n; i++)
    {
        pradineSuma += eilutesSuma(kaina[i], kiekis[i]);
        nuolaiduSuma += nuolaida(kaina[i], kiekis[i]);
        galutineSuma += sumaPoNuolaidos(kaina[i], kiekis[i]);
    }
}

void spausdintiPrekes(ostream & out, int n, string kategorija[], string pavadinimas[], double kaina[], int kiekis[], string pasirinktaKategorija)
{
    out << fixed << setprecision(2);

    out << endl;
    out << left << setw(4) << "Nr.";
    out << setw(12) << "Kategorija";
    out << setw(50) << "Pavadinimas";
    out << right << setw(10) << "Kaina";
    out << setw(7) << "Kiekis";
    out << setw(14) << "Suma";
    out << setw(12) << "Nuolaida";
    out << setw(14) << "Moketina";
    out << endl;

    out << string(123, '-') << endl;

    for (int i = 0; i < n; i++)
    {
        if (pasirinktaKategorija == "" ||
            kategorija[i] == pasirinktaKategorija)
        {
            out << left << setw(4) << i + 1;
            out << setw(12) << kategorija[i];
            out << setw(50) << pavadinimas[i];

            out << right << setw(10) << kaina[i];
            out << setw(7) << kiekis[i];
            out << setw(14) << eilutesSuma(kaina[i], kiekis[i]);
            out << setw(12) << nuolaida(kaina[i], kiekis[i]);
            out << setw(14) << sumaPoNuolaidos(kaina[i], kiekis[i]);

            out << endl;
        }
    }
}

void spausdintiKategorija(ostream & out, int n, string kategorija[], string pavadinimas[], double kaina[], int kiekis[], string pasirinkta)
{
    int kiek = 0;

    for (int i = 0; i < n; i++)
    {
        if (kategorija[i] == pasirinkta)
        {
            kiek++;
        }
    }

    if (kiek == 0)
    {
        out << endl << "Kategorijoje " << pasirinkta << " prekiu uzsakyme nera." << endl;
        return;
    }

    spausdintiPrekes(out, n, kategorija, pavadinimas, kaina, kiekis, pasirinkta);

    out << fixed << setprecision(2);
    out << endl << "Kategorijos " << pasirinkta << " moketina suma: "
        << kategorijosSuma(pasirinkta, n, kategorija, kaina, kiekis) << " Eur" << endl;
}

void spausdintiBendrasSumas(ostream & out, int n, double kaina[], int kiekis[])
{
    double pradineSuma;
    double nuolaiduSuma;
    double galutineSuma;

    apskaiciuotiSumas(n, kaina, kiekis, pradineSuma, nuolaiduSuma, galutineSuma);

    out << fixed << setprecision(2);

    out << endl << "--- Viso uzsakymo sumos ---" << endl;
    out << left << setw(32) << "Uzsakymo suma pries nuolaidas:" << right << setw(8) << pradineSuma << " Eur" << endl;
    out << left << setw(32) << "Bendra nuolaidu suma:" << right << setw(8) << nuolaiduSuma << " Eur" << endl;
    out << left << setw(32) << "Galutine moketina suma:" << right << setw(8) << galutineSuma << " Eur" << endl;
}

void spausdintiKategorijuSumas(ostream & out, int n, string kategorija[], double kaina[], int kiekis[])
{
    out << fixed << setprecision(2);

    out << endl << "--- Sumos pagal kategorijas (po nuolaidu) ---" << endl;

    string kat[3] = {"Dviraciai", "Dalys", "Aksesuarai"};

    for (int i = 0; i < 3; i++)
    {
        out << left << setw(12) << kat[i] << ":" << right << setw(11) << kategorijosSuma(kat[i], n, kategorija, kaina, kiekis) << " Eur" << endl;
    }
}

void spausdintiAtaskaita(ostream & out, int n, string kategorija[], string pavadinimas[], double kaina[], int kiekis[])
{
    out << "=== DVIRACIU PARDUOTUVES UZSAKYMO ATASKAITA ===" << endl;

    spausdintiPrekes(out, n, kategorija, pavadinimas, kaina, kiekis, "");

    spausdintiBendrasSumas(out, n, kaina, kiekis);

    spausdintiKategorijuSumas(out, n, kategorija, kaina, kiekis);
}

void issaugotiAtaskaita(int n, string kategorija[], string pavadinimas[], double kaina[], int kiekis[])
{
    ofstream failas("ataskaita.txt");

    if (!failas.is_open())
    {
        cout << "Nepavyko sukurti ataskaitos failo!" << endl;
        return;
    }

    spausdintiAtaskaita(failas, n, kategorija, pavadinimas, kaina, kiekis);

    failas.close();

    cout << "Ataskaita issaugota faile ataskaita.txt" << endl;
}

int skaitytiPasirinkima()
{
    int pasirinkimas;

    cout << endl << "Pasirinkite: ";

    cin >> pasirinkimas;

    if (cin.fail())
    {
        if (cin.eof())
        {
            return 7;
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        return 0;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    return pasirinkimas;
}

int skaitytiKategorijosPasirinkima()
{
    int p = 0;

    while (p < 1 || p > 3)
    {
        cout << endl << "1. Dviraciai" << endl;
        cout << "2. Dalys" << endl;
        cout << "3. Aksesuarai" << endl;
        cout << "Pasirinkite kategorija: ";

        cin >> p;

        if (cin.fail())
        {
            if (cin.eof())
            {
                return 0;
            }

            cin.clear();
            p = 0;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (p < 1 || p > 3)
        {
            cout << "Netinkamas pasirinkimas!" << endl;
        }
    }

    return p;
}

int main()
{
    int n;

    string kategorija[MAX];
    string pavadinimas[MAX];
    double kaina[MAX];
    int kiekis[MAX];

    if (!skaitytiDuomenis("uzsakymas.txt", n, kategorija, pavadinimas, kaina, kiekis))
    {
        return 1;
    }

    string kat[3] = {"Dviraciai", "Dalys", "Aksesuarai"};

    int pasirinkimas = 0;

    while (pasirinkimas != 7)
    {
        cout << endl << "===== MENIU =====" << endl;
        cout << "1. Rodyti visas prekes" << endl;
        cout << "2. Rodyti pasirinktos kategorijos prekes" << endl;
        cout << "3. Rodyti bendras sumas" << endl;
        cout << "4. Rodyti sumas pagal kategorijas" << endl;
        cout << "5. Rodyti visa ataskaita" << endl;
        cout << "6. Issaugoti ataskaita faile" << endl;
        cout << "7. Iseiti" << endl;

        pasirinkimas = skaitytiPasirinkima();

        switch (pasirinkimas)
        {
            case 1:
                spausdintiPrekes(cout, n, kategorija, pavadinimas, kaina, kiekis, "");
                break;

            case 2:
            {
                int k = skaitytiKategorijosPasirinkima();

                if (k == 0)
                {
                    pasirinkimas = 7;
                }
                else
                {
                    spausdintiKategorija(cout, n, kategorija, pavadinimas, kaina, kiekis, kat[k - 1]);
                }

                break;
            }

            case 3:
                spausdintiBendrasSumas(cout, n, kaina, kiekis);
               break;

            case 4:
                spausdintiKategorijuSumas(cout, n, kategorija, kaina, kiekis);
                break;

            case 5:
                spausdintiAtaskaita(cout, n, kategorija, pavadinimas, kaina, kiekis);
                break;

            case 6:
                issaugotiAtaskaita(n, kategorija, pavadinimas, kaina, kiekis);
                break;

            case 7:
                cout << "Programa baigta." << endl;
                break;

            default:
                cout << "Netinkamas pasirinkimas!" << endl;
        }
    }

    return 0;
}
