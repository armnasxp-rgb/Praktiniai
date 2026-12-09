
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

const int MAX = 100;

bool tinkamaKategorija(string kategorija)
{
    if (kategorija == "Dviraciai" || kategorija == "Dalys" || kategorija == "Aksesuarai")
    {
        return true;
    }

    return false;
}

bool tusciasLikutis(string tekstas)
{
    for (int i = 0; i < tekstas.size(); i++)
    {
        if (tekstas[i] != ' ' && tekstas[i] != '\t' && tekstas[i] != '\r')
        {
            return false;
        }
    }

    return true;
}

bool skaitytiDuomenis(int &n, string kategorija[], string pavadinimas[], double kaina[], int kiekis[])
{
    ifstream failas("uzsakymas.txt");

    if (!failas.is_open())
    {
        cout << "Nepavyko atidaryti failo!" << endl;
        return false;
    }

    failas >> n;

    if (failas.fail() || n < 1 || n > MAX)
    {
        cout << "Netinkamas prekiu skaicius!" << endl;
        return false;
    }

    string likutis;
    getline(failas, likutis);

    if (!tusciasLikutis(likutis))
    {
        cout << "Netinkama pirmoji eilute!" << endl;
        return false;
    }

    for (int i = 0; i < n; i++)
    {
        char skirtukas;

        getline(failas, kategorija[i], ';');
        getline(failas, pavadinimas[i], ';');

        bool klaida = false;

        for (int j = 0; j < pavadinimas[i].size(); j++)
        {
            if (pavadinimas[i][j] == '\n')
            {
                klaida = true;
            }
        }

        while (failas.peek() == ' ' || failas.peek() == '\t')
        {
            failas.ignore(1);
        }

        if (failas.peek() == '\n' || failas.peek() == '\r')
        {
            klaida = true;
        }

        if (!klaida)
        {
            failas >> kaina[i];
            failas.get(skirtukas);

            while (failas.peek() == ' ' || failas.peek() == '\t')
            {
                failas.ignore(1);
            }

            if (failas.peek() == '\n' || failas.peek() == '\r')
            {
                klaida = true;
            }
            else
            {
                failas >> kiekis[i];
            }
        }

        if (klaida || failas.fail() || skirtukas != ';' || !tinkamaKategorija(kategorija[i]) || pavadinimas[i] == "" || kaina[i] <= 0 || kiekis[i] <= 0)
        {
            cout << "Klaida " << i + 1 << " prekes eiluteje!" << endl;
            return false;
        }

        likutis = "";

        if (!failas.eof())
        {
            getline(failas, likutis);
        }

        if (!tusciasLikutis(likutis))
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

double kategorijosSuma(string pasirinkta, int n, string kategorija[], double kaina[], int kiekis[])
{
    double suma = 0;

    for (int i = 0; i < n; i++)
    {
        if (kategorija[i] == pasirinkta)
        {
            suma += sumaPoNuolaidos(kaina[i], kiekis[i]);
        }
    }

    return suma;
}

void spausdintiPrekes(ostream &out, int n, string kategorija[], string pavadinimas[], double kaina[], int kiekis[], string pasirinkta)
{
    out << fixed << setprecision(2);

    out << endl;
    out << left << setw(12) << "Kategorija" << setw(55) << "Pavadinimas";
    out << right << setw(10) << "Kaina" << setw(8) << "Kiekis" << setw(12) << "Suma" << setw(12) << "Nuolaida" << setw(12) << "Moketina" << endl;

    int kiek = 0;

    for (int i = 0; i < n; i++)
    {
        if (pasirinkta == "" || kategorija[i] == pasirinkta)
        {
            out << left << setw(12) << kategorija[i] << setw(55) << pavadinimas[i];
            out << right << setw(10) << kaina[i] << setw(8) << kiekis[i] << setw(12) << eilutesSuma(kaina[i], kiekis[i]) << setw(12) << nuolaida(kaina[i], kiekis[i]) << setw(12) << sumaPoNuolaidos(kaina[i], kiekis[i]) << endl;

            kiek++;
        }
    }

    if (kiek == 0)
    {
        out << "Sioje kategorijoje prekiu nera." << endl;
    }
}

void spausdintiBendrasSumas(ostream &out, int n, double kaina[], int kiekis[])
{
    double pradineSuma = 0;
    double nuolaiduSuma = 0;
    double galutineSuma = 0;

    for (int i = 0; i < n; i++)
    {
        pradineSuma += eilutesSuma(kaina[i], kiekis[i]);
        nuolaiduSuma += nuolaida(kaina[i], kiekis[i]);
        galutineSuma += sumaPoNuolaidos(kaina[i], kiekis[i]);
    }

    out << fixed << setprecision(2);

    out << endl << "Suma pries nuolaidas: " << pradineSuma << " EUR" << endl;
    out << "Bendra nuolaidu suma: " << nuolaiduSuma << " EUR" << endl;
    out << "Galutine moketina suma: " << galutineSuma << " EUR" << endl;
}

void spausdintiKategorijuSumas(ostream &out, int n, string kategorija[], double kaina[], int kiekis[])
{
    out << fixed << setprecision(2);

    out << endl << "Sumos pagal kategorijas:" << endl;
    out << "Dviraciai: " << kategorijosSuma("Dviraciai", n, kategorija, kaina, kiekis) << " EUR" << endl;
    out << "Dalys: " << kategorijosSuma("Dalys", n, kategorija, kaina, kiekis) << " EUR" << endl;
    out << "Aksesuarai: " << kategorijosSuma("Aksesuarai", n, kategorija, kaina, kiekis) << " EUR" << endl;
}

void spausdintiAtaskaita(ostream &out, int n, string kategorija[], string pavadinimas[], double kaina[], int kiekis[])
{
    out << endl << "DVIRACIU PARDUOTUVES UZSAKYMO ATASKAITA" << endl;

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

    if (failas.fail())
    {
        cout << "Nepavyko issaugoti ataskaitos!" << endl;
    }
    else
    {
        cout << "Ataskaita issaugota faile ataskaita.txt" << endl;
    }
}

int skaitytiPasirinkima(int maziausias, int didziausias)
{
    int pasirinkimas;

    while (true)
    {
        cout << "Pasirinkite: ";
        cin >> pasirinkimas;

        if (cin.eof())
        {
            return 0;
        }

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
        }
        else
        {
            string likutis;
            getline(cin, likutis);

            if (pasirinkimas >= maziausias && pasirinkimas <= didziausias && tusciasLikutis(likutis))
            {
                return pasirinkimas;
            }
        }

        cout << "Iveskite skaiciu nuo " << maziausias << " iki " << didziausias << endl;
    }
}

int main()
{
    int n;

    string kategorija[MAX];
    string pavadinimas[MAX];
    double kaina[MAX];
    int kiekis[MAX];

    if (!skaitytiDuomenis(n, kategorija, pavadinimas, kaina, kiekis))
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

        pasirinkimas = skaitytiPasirinkima(1, 7);

        if (pasirinkimas == 0)
        {
            break;
        }

        switch (pasirinkimas)
        {
            case 1:
                spausdintiPrekes(cout, n, kategorija, pavadinimas, kaina, kiekis, "");
                break;

            case 2:
            {
                cout << "1. Dviraciai" << endl;
                cout << "2. Dalys" << endl;
                cout << "3. Aksesuarai" << endl;

                int k = skaitytiPasirinkima(1, 3);

                if (k == 0)
                {
                    pasirinkimas = 7;
                    break;
                }

                spausdintiPrekes(cout, n, kategorija, pavadinimas, kaina, kiekis, kat[k - 1]);

                cout << fixed << setprecision(2);
                cout << "Kategorijos suma: " << kategorijosSuma(kat[k - 1], n, kategorija, kaina, kiekis) << " EUR" << endl;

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
        }
    }

    return 0;
}
