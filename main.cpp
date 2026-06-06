#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>

using namespace std;

struct automobilis {
    int id;
    string marke;
    string modelis;
    int metai;
    double variklis;
    double kaina;
};

vector<string> isskaidyti(const string &eilute, char skirtukas) {
    vector<string> dalys;
    string dalis;
    stringstream ss(eilute);

    while (getline(ss, dalis, skirtukas)) {
        dalys.push_back(dalis);
    }

    return dalys;
}

void nuskaitytiisfailo(vector<automobilis> &automobiliai, const string &failopavadinimas) {
    ifstream fin(failopavadinimas);
    string eilute;

    automobiliai.clear();

    if (!fin) {
        cout << "Nepavyko atidaryti duomenu failo." << endl;
        return;
    }

    while (getline(fin, eilute)) {
        if (eilute.empty()) {
            continue;
        }

        vector<string> dalys = isskaidyti(eilute, ';');

        if (dalys.size() == 6) {
            automobilis a;
            a.id = stoi(dalys[0]);
            a.marke = dalys[1];
            a.modelis = dalys[2];
            a.metai = stoi(dalys[3]);
            a.variklis = stod(dalys[4]);
            a.kaina = stod(dalys[5]);

            automobiliai.push_back(a);
        }
    }

    fin.close();
}

void issaugotiifaila(const vector<automobilis> &automobiliai, const string &failopavadinimas) {
    ofstream fout(failopavadinimas);

    if (!fout) {
        cout << "Nepavyko issaugoti duomenu i faila." << endl;
        return;
    }

    for (const automobilis &a : automobiliai) {
        fout << a.id << ";" << a.marke << ";" << a.modelis << ";"
             << a.metai << ";" << a.variklis << ";" << a.kaina << endl;
    }

    fout.close();
    cout << "Duomenys issaugoti faile: " << failopavadinimas << endl;
}

void rodytiviena(const automobilis &a) {
    cout << left << setw(5) << a.id
         << setw(12) << a.marke
         << setw(15) << a.modelis
         << setw(8) << a.metai
         << setw(10) << fixed << setprecision(1) << a.variklis
         << fixed << setprecision(2) << a.kaina << " EUR" << endl;
}

void rodytivisus(const vector<automobilis> &automobiliai) {
    if (automobiliai.empty()) {
        cout << "Automobiliu sarasas tuscias." << endl;
        return;
    }

    cout << endl;
    cout << left << setw(5) << "ID"
         << setw(12) << "Marke"
         << setw(15) << "Modelis"
         << setw(8) << "Metai"
         << setw(10) << "Variklis"
         << "Kaina" << endl;
    cout << "------------------------------------------------------------" << endl;

    for (const automobilis &a : automobiliai) {
        rodytiviena(a);
    }
}

int rastipagalid(const vector<automobilis> &automobiliai, int id) {
    for (int i = 0; i < (int)automobiliai.size(); i++) {
        if (automobiliai[i].id == id) {
            return i;
        }
    }

    return -1;
}

int gautinaujaid(const vector<automobilis> &automobiliai) {
    int maxid = 0;

    for (const automobilis &a : automobiliai) {
        if (a.id > maxid) {
            maxid = a.id;
        }
    }

    return maxid + 1;
}

void prideti(vector<automobilis> &automobiliai) {
    automobilis a;

    a.id = gautinaujaid(automobiliai);

    cout << "Iveskite marke: ";
    cin >> a.marke;

    cout << "Iveskite modeli: ";
    cin >> a.modelis;

    cout << "Iveskite metus: ";
    cin >> a.metai;

    cout << "Iveskite variklio turi: ";
    cin >> a.variklis;

    cout << "Iveskite kaina: ";
    cin >> a.kaina;

    automobiliai.push_back(a);
    cout << "Automobilis pridetas. Naujas ID: " << a.id << endl;
}

void perziuretiviena(const vector<automobilis> &automobiliai) {
    int id;
    cout << "Iveskite automobilio ID: ";
    cin >> id;

    int vieta = rastipagalid(automobiliai, id);

    if (vieta == -1) {
        cout << "Automobilis nerastas." << endl;
        return;
    }

    cout << endl;
    cout << left << setw(5) << "ID"
         << setw(12) << "Marke"
         << setw(15) << "Modelis"
         << setw(8) << "Metai"
         << setw(10) << "Variklis"
         << "Kaina" << endl;
    cout << "------------------------------------------------------------" << endl;
    rodytiviena(automobiliai[vieta]);
}

void redaguoti(vector<automobilis> &automobiliai) {
    int id;
    cout << "Iveskite redaguojamo automobilio ID: ";
    cin >> id;

    int vieta = rastipagalid(automobiliai, id);

    if (vieta == -1) {
        cout << "Automobilis nerastas." << endl;
        return;
    }

    cout << "Nauja marke: ";
    cin >> automobiliai[vieta].marke;

    cout << "Naujas modelis: ";
    cin >> automobiliai[vieta].modelis;

    cout << "Nauji metai: ";
    cin >> automobiliai[vieta].metai;

    cout << "Naujas variklio turis: ";
    cin >> automobiliai[vieta].variklis;

    cout << "Nauja kaina: ";
    cin >> automobiliai[vieta].kaina;

    cout << "Automobilio duomenys atnaujinti." << endl;
}

void pasalinti(vector<automobilis> &automobiliai) {
    int id;
    cout << "Iveskite salinamo automobilio ID: ";
    cin >> id;

    int vieta = rastipagalid(automobiliai, id);

    if (vieta == -1) {
        cout << "Automobilis nerastas." << endl;
        return;
    }

    automobiliai.erase(automobiliai.begin() + vieta);
    cout << "Automobilis pasalintas." << endl;
}

void ieskotipagalmarke(const vector<automobilis> &automobiliai) {
    string marke;
    bool rasta = false;

    cout << "Iveskite ieskoma marke: ";
    cin >> marke;

    cout << endl;
    cout << "Paieskos rezultatai:" << endl;

    for (const automobilis &a : automobiliai) {
        if (a.marke == marke) {
            rodytiviena(a);
            rasta = true;
        }
    }

    if (!rasta) {
        cout << "Automobiliu su tokia marke nerasta." << endl;
    }
}

void rikiuotipagalkaina(vector<automobilis> &automobiliai) {
    sort(automobiliai.begin(), automobiliai.end(), [](const automobilis &a, const automobilis &b) {
        return a.kaina < b.kaina;
    });

    cout << "Automobiliai surikiuoti pagal kaina nuo maziausios." << endl;
}

void rodytistatistika(const vector<automobilis> &automobiliai) {
    if (automobiliai.empty()) {
        cout << "Automobiliu sarasas tuscias." << endl;
        return;
    }

    double suma = 0.0;
    int pigiausias = 0;
    int brangiausias = 0;

    for (int i = 0; i < (int)automobiliai.size(); i++) {
        suma = suma + automobiliai[i].kaina;

        if (automobiliai[i].kaina < automobiliai[pigiausias].kaina) {
            pigiausias = i;
        }

        if (automobiliai[i].kaina > automobiliai[brangiausias].kaina) {
            brangiausias = i;
        }
    }

    double vidurkis = suma / automobiliai.size();

    cout << endl;
    cout << "Automobiliu kiekis: " << automobiliai.size() << endl;
    cout << "Vidutine kaina: " << fixed << setprecision(2) << vidurkis << " EUR" << endl;
    cout << "Pigiausias automobilis: " << automobiliai[pigiausias].marke << " "
         << automobiliai[pigiausias].modelis << " - " << automobiliai[pigiausias].kaina << " EUR" << endl;
    cout << "Brangiausias automobilis: " << automobiliai[brangiausias].marke << " "
         << automobiliai[brangiausias].modelis << " - " << automobiliai[brangiausias].kaina << " EUR" << endl;
}

void generuotiataskaita(const vector<automobilis> &automobiliai) {
    ofstream fout("ataskaita.txt");

    if (!fout) {
        cout << "Nepavyko sukurti ataskaitos failo." << endl;
        return;
    }

    fout << "AUTOMOBILIU ATASKAITA" << endl;
    fout << "Automobiliu kiekis: " << automobiliai.size() << endl;
    fout << endl;

    for (const automobilis &a : automobiliai) {
        fout << a.id << ";" << a.marke << ";" << a.modelis << ";"
             << a.metai << ";" << a.variklis << ";" << a.kaina << endl;
    }

    fout.close();
    cout << "Ataskaita sugeneruota faile ataskaita.txt" << endl;
}

void rodytimeniu() {
    cout << endl;
    cout << "=== AUTOMOBILIU DUOMENU VALDYMO SISTEMA ===" << endl;
    cout << "1. Perziureti visus automobilius" << endl;
    cout << "2. Perziureti viena automobili" << endl;
    cout << "3. Prideti nauja automobili" << endl;
    cout << "4. Redaguoti automobili" << endl;
    cout << "5. Pasalinti automobili" << endl;
    cout << "6. Ieskoti pagal marke" << endl;
    cout << "7. Rikiuoti pagal kaina" << endl;
    cout << "8. Rodyti statistika" << endl;
    cout << "9. Generuoti ataskaita" << endl;
    cout << "10. Issaugoti duomenis" << endl;
    cout << "0. Baigti darba" << endl;
    cout << "Pasirinkimas: ";
}

int main() {
    vector<automobilis> automobiliai;
    string duomenufailas = "automobiliai.txt";
    int pasirinkimas;

    nuskaitytiisfailo(automobiliai, duomenufailas);

    do {
        rodytimeniu();
        cin >> pasirinkimas;

        switch (pasirinkimas) {
            case 1:
                rodytivisus(automobiliai);
                break;
            case 2:
                perziuretiviena(automobiliai);
                break;
            case 3:
                prideti(automobiliai);
                break;
            case 4:
                redaguoti(automobiliai);
                break;
            case 5:
                pasalinti(automobiliai);
                break;
            case 6:
                ieskotipagalmarke(automobiliai);
                break;
            case 7:
                rikiuotipagalkaina(automobiliai);
                break;
            case 8:
                rodytistatistika(automobiliai);
                break;
            case 9:
                generuotiataskaita(automobiliai);
                break;
            case 10:
                issaugotiifaila(automobiliai, duomenufailas);
                break;
            case 0:
                issaugotiifaila(automobiliai, duomenufailas);
                cout << "Programa baigta." << endl;
                break;
            default:
                cout << "Neteisingas pasirinkimas." << endl;
        }

    } while (pasirinkimas != 0);

    return 0;
}
