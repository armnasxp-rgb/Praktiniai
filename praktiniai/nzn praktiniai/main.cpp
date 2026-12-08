#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
using namespace std;

// Tik konstantos (ne duomenu kintamieji), todel globalus duomenys nenaudojami
const int MAX_PREKIU = 100;
const int KAT_SK = 3;

// ---------- 1. Patikrina, ar kategorija yra viena is triju leidziamu ----------
bool arTinkamaKategorija(const string& kat, const string leidziamos[]) {
    for (int i = 0; i < KAT_SK; i++) {
        if (kat == leidziamos[i]) {
            return true;
        }
    }
    return false;
}

// ---------- 2. Patikrina vienos prekes duomenis ----------
bool arTinkamiDuomenys(const string& kat, const string& pav, double kaina, int kiekis,
                       const string leidziamos[]) {
    if (!arTinkamaKategorija(kat, leidziamos)) return false;
    if (pav.empty()) return false;
    if (kaina <= 0) return false;
    if (kiekis <= 0) return false;
    return true;
}

// ---------- 3. Nuskaito duomenis is failo ----------
// Grazina nuskaitytu irasu skaiciu arba 0, jei ivyko klaida.
int nuskaityti(const string& failas, string kat[], string pav[], double kaina[],
               int kiekis[], const string leidziamos[]) {
    ifstream fin(failas);
    if (!fin) {
        cout << "KLAIDA: nepavyko atidaryti failo " << failas << "\n";
        return 0;
    }

    int n;
    fin >> n;
    if (fin.fail() || n < 1 || n > MAX_PREKIU) {
        cout << "KLAIDA: irasu skaicius turi buti nuo 1 iki " << MAX_PREKIU << "\n";
        return 0;
    }

    string eilute;
    getline(fin, eilute); // praleidziam likusia pirmos eilutes dali

    for (int i = 0; i < n; i++) {
        if (!getline(fin, eilute)) {
            cout << "KLAIDA: faile maziau irasu nei nurodyta\n";
            return 0;
        }

        // Eilute: kategorija;pavadinimas;kaina;kiekis
        stringstream ss(eilute);
        char kabl = ' ';
        kaina[i] = 0;
        kiekis[i] = 0;
        getline(ss, kat[i], ';');
        getline(ss, pav[i], ';');
        ss >> kaina[i] >> kabl >> kiekis[i];

        bool gerai = !ss.fail() && kabl == ';';
        ss >> ws;
        if (!ss.eof()) gerai = false; // po kiekio liko perteklinis tekstas (pvz. 12.5)

        if (gerai) {
            gerai = arTinkamiDuomenys(kat[i], pav[i], kaina[i], kiekis[i], leidziamos);
        }
        if (!gerai) {
            cout << "KLAIDA: netinkami duomenys faile, eilute " << i + 2 << "\n";
            return 0;
        }
    }
    return n;
}

// ---------- 4. Eilutes suma pries nuolaida ----------
double eilutesSuma(double kaina, int kiekis) {
    return kaina * kiekis;
}

// ---------- 5. Nuolaida: 10 %, jei kiekis >= 10 ----------
double nuolaida(double suma, int kiekis) {
    if (kiekis >= 10) {
        return suma * 0.10;
    }
    return 0;
}

// ---------- 6. Vienos kategorijos moketina suma po nuolaidu ----------
double kategorijosSuma(const string& kategorija, const string kat[], const double kaina[],
                       const int kiekis[], int n) {
    double suma = 0;
    for (int i = 0; i < n; i++) {
        if (kat[i] == kategorija) {
            double s = eilutesSuma(kaina[i], kiekis[i]);
            suma += s - nuolaida(s, kiekis[i]);
        }
    }
    return suma;
}

// ---------- 7. Spausdina prekiu lentele ----------
// kategorija = "" reiskia, kad rodomos visos prekes
void spausdintiPrekes(ostream& out, const string& kategorija, const string kat[],
                      const string pav[], const double kaina[], const int kiekis[], int n) {
    out << fixed << setprecision(2);
    out << left << setw(4) << "Nr." << setw(12) << "Kategorija" << setw(50) << "Pavadinimas"
        << right << setw(9) << "Kaina" << setw(7) << "Kiekis" << setw(11) << "Suma"
        << setw(10) << "Nuolaida" << setw(11) << "Moketina" << "\n";
    out << string(114, '-') << "\n";

    int rodoma = 0;
    for (int i = 0; i < n; i++) {
        if (kategorija == "" || kat[i] == kategorija) {
            double suma = eilutesSuma(kaina[i], kiekis[i]);
            double nuol = nuolaida(suma, kiekis[i]);
            out << left << setw(4) << i + 1 << setw(12) << kat[i] << setw(50) << pav[i]
                << right << setw(9) << kaina[i] << setw(7) << kiekis[i] << setw(11) << suma
                << setw(10) << nuol << setw(11) << suma - nuol << "\n";
            rodoma++;
        }
    }
    if (rodoma == 0) {
        out << "Siai kategorijai prekiu uzsakyme nera.\n";
    }
}

// ---------- 8. Viso uzsakymo sumos ----------
void spausdintiBendrasSumas(ostream& out, const double kaina[], const int kiekis[], int n) {
    double pries = 0;
    double nuol = 0;
    for (int i = 0; i < n; i++) {
        double suma = eilutesSuma(kaina[i], kiekis[i]);
        pries += suma;
        nuol += nuolaida(suma, kiekis[i]);
    }
    out << fixed << setprecision(2);
    out << "Suma pries nuolaidas:  " << pries << " Eur\n";
    out << "Nuolaidu suma:         " << nuol << " Eur\n";
    out << "Galutine moketina:     " << pries - nuol << " Eur\n";
}

// ---------- 9. Sumos pagal kategorijas ----------
void spausdintiKategorijuSumas(ostream& out, const string leidziamos[], const string kat[],
                               const double kaina[], const int kiekis[], int n) {
    out << fixed << setprecision(2);
    for (int k = 0; k < KAT_SK; k++) {
        out << left << setw(12) << leidziamos[k] << right << setw(10)
            << kategorijosSuma(leidziamos[k], kat, kaina, kiekis, n) << " Eur\n";
    }
}

// ---------- 10. Pilna ataskaita (tinka ir ekranui, ir failui) ----------
void spausdintiAtaskaita(ostream& out, const string leidziamos[], const string kat[],
                         const string pav[], const double kaina[], const int kiekis[], int n) {
    out << "=== DVIRACIU PARDUOTUVES UZSAKYMO ATASKAITA ===\n\n";
    spausdintiPrekes(out, "", kat, pav, kaina, kiekis, n);
    out << "\n--- Viso uzsakymo sumos ---\n";
    spausdintiBendrasSumas(out, kaina, kiekis, n);
    out << "\n--- Sumos pagal kategorijas (po nuolaidu) ---\n";
    spausdintiKategorijuSumas(out, leidziamos, kat, kaina, kiekis, n);
}

// ---------- 11. Issaugo ataskaita i faila ----------
bool issaugotiAtaskaita(const string& failas, const string leidziamos[], const string kat[],
                        const string pav[], const double kaina[], const int kiekis[], int n) {
    ofstream fout(failas); // senas turinys perrasomas
    if (!fout) {
        cout << "KLAIDA: nepavyko atidaryti failo " << failas << "\n";
        return false;
    }
    spausdintiAtaskaita(fout, leidziamos, kat, pav, kaina, kiekis, n);
    fout.close();
    if (fout.fail()) {
        cout << "KLAIDA: nepavyko irasyti ataskaitos\n";
        return false;
    }
    return true;
}

// ---------- 12. Nuskaito sveika skaiciu nuo min iki max, kartoja kol ivesta teisingai ----------
int skaitytiSkaiciu(const string& tekstas, int min, int max) {
    while (true) {
        cout << tekstas;
        string eil;
        if (!getline(cin, eil)) {
            return max; // ivestis baigesi (EOF) - kad ciklas nebutu begalinis
        }
        stringstream ss(eil);
        int v;
        bool gerai = (ss >> v) ? true : false;
        if (gerai) {
            ss >> ws;
            if (!ss.eof()) gerai = false; // pvz. "5abc"
        }
        if (gerai && v >= min && v <= max) {
            return v;
        }
        cout << "Netinkamas pasirinkimas, bandykite dar karta.\n";
    }
}

int main() {
    const string leidziamos[KAT_SK] = {"Dviraciai", "Dalys", "Aksesuarai"};

    // Susieti vienmaciai masyvai: vienos prekes duomenys visur turi ta pati indeksa
    string kat[MAX_PREKIU];
    string pav[MAX_PREKIU];
    double kaina[MAX_PREKIU];
    int kiekis[MAX_PREKIU];

    int n = nuskaityti("uzsakymas.txt", kat, pav, kaina, kiekis, leidziamos);
    if (n == 0) {
        cout << "Programa baigia darba.\n";
        return 1;
    }
    cout << "Nuskaityta irasu: " << n << "\n";

    int pasirinkimas;
    do {
        cout << "\n===== MENIU =====\n"
             << "1. Visos prekes\n"
             << "2. Pasirinktos kategorijos prekes\n"
             << "3. Viso uzsakymo sumos\n"
             << "4. Sumos pagal kategorijas\n"
             << "5. Visa ataskaita\n"
             << "6. Issaugoti ataskaita i faila\n"
             << "7. Iseiti\n";
        pasirinkimas = skaitytiSkaiciu("Pasirinkimas (1-7): ", 1, 7);
        cout << "\n";

        switch (pasirinkimas) {
        case 1:
            spausdintiPrekes(cout, "", kat, pav, kaina, kiekis, n);
            break;
        case 2: {
            for (int k = 0; k < KAT_SK; k++) {
                cout << k + 1 << ". " << leidziamos[k] << "\n";
            }
            int k = skaitytiSkaiciu("Kategorija (1-3): ", 1, KAT_SK) - 1;
            cout << "\n";
            spausdintiPrekes(cout, leidziamos[k], kat, pav, kaina, kiekis, n);
            cout << fixed << setprecision(2) << "Kategorijos moketina suma: "
                 << kategorijosSuma(leidziamos[k], kat, kaina, kiekis, n) << " Eur\n";
            break;
        }
        case 3:
            spausdintiBendrasSumas(cout, kaina, kiekis, n);
            break;
        case 4:
            spausdintiKategorijuSumas(cout, leidziamos, kat, kaina, kiekis, n);
            break;
        case 5:
            spausdintiAtaskaita(cout, leidziamos, kat, pav, kaina, kiekis, n);
            break;
        case 6:
            if (issaugotiAtaskaita("ataskaita.txt", leidziamos, kat, pav, kaina, kiekis, n)) {
                cout << "Ataskaita issaugota faile ataskaita.txt\n";
            }
            break;
        case 7:
            cout << "Viso gero!\n";
            break;
        }
    } while (pasirinkimas != 7);

    return 0;
}
