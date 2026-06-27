#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <stdexcept>

using namespace std;

vector<string> podziel(const string& linia, char separator) {
    vector<string> wynik;
    string element;
    stringstream ss(linia);

    while (getline(ss, element, separator)) {
        wynik.push_back(element);
    }

    return wynik;
}

class IPrzelaczalne {
public:
    virtual void wlacz() = 0;
    virtual void wylacz() = 0;
    virtual ~IPrzelaczalne() {}
};

class IRegulowalne {
public:
    virtual void ustawWartosc(double wartosc) = 0;
    virtual ~IRegulowalne() {}
};

class Urzadzenie {
protected:
    string idUrzadzenia;
    string nazwaPrzyjazna;
    string lokalizacja;
    bool status;

public:
    Urzadzenie(string id, string nazwa, string lok)
        : idUrzadzenia(id), nazwaPrzyjazna(nazwa), lokalizacja(lok), status(false) {
        if (id.empty() || nazwa.empty() || lok.empty()) {
            throw invalid_argument("ID, nazwa i lokalizacja nie moga byc puste.");
        }
    }

    virtual ~Urzadzenie() {}

    string pobierzId() const {
        return idUrzadzenia;
    }

    void ustawStatus(bool s) {
        status = s;
    }

    virtual string pobierzSzczegolowyOpis() const = 0;
    virtual string zapiszDoPliku() const = 0;
};

class Lampa : public Urzadzenie, public IPrzelaczalne, public IRegulowalne {
private:
    int poziomJasnosci;

public:
    Lampa(string id, string nazwa, string lok, int jasnosc)
        : Urzadzenie(id, nazwa, lok), poziomJasnosci(jasnosc) {
        if (jasnosc < 0 || jasnosc > 100) {
            throw invalid_argument("Jasnosc lampy musi byc w zakresie 0-100.");
        }
    }

    void wlacz() override {
        status = true;
    }

    void wylacz() override {
        status = false;
    }

    void ustawWartosc(double wartosc) override {
        if (wartosc < 0 || wartosc > 100) {
            throw out_of_range("Jasnosc musi byc w zakresie 0-100.");
        }
        poziomJasnosci = (int)wartosc;
    }

    string pobierzSzczegolowyOpis() const override {
        return "Lampa | ID: " + idUrzadzenia +
            " | Nazwa: " + nazwaPrzyjazna +
            " | Lokalizacja: " + lokalizacja +
            " | Status: " + (status ? "wlaczona" : "wylaczona") +
            " | Jasnosc: " + to_string(poziomJasnosci) + "%";
    }

    string zapiszDoPliku() const override {
        return "LAMPA;" + idUrzadzenia + ";" + nazwaPrzyjazna + ";" +
            lokalizacja + ";" + to_string(status) + ";" + to_string(poziomJasnosci);
    }
};

class Termostat : public Urzadzenie, public IRegulowalne {
private:
    double temperatura;

public:
    Termostat(string id, string nazwa, string lok, double temp)
        : Urzadzenie(id, nazwa, lok), temperatura(temp) {
        if (temp < 5 || temp > 35) {
            throw invalid_argument("Temperatura musi byc w zakresie 5-35 stopni.");
        }
        status = true;
    }

    void ustawWartosc(double wartosc) override {
        if (wartosc < 5 || wartosc > 35) {
            throw out_of_range("Temperatura musi byc w zakresie 5-35 stopni.");
        }
        temperatura = wartosc;
    }

    string pobierzSzczegolowyOpis() const override {
        return "Termostat | ID: " + idUrzadzenia +
            " | Nazwa: " + nazwaPrzyjazna +
            " | Lokalizacja: " + lokalizacja +
            " | Status: " + (status ? "aktywny" : "nieaktywny") +
            " | Temperatura: " + to_string(temperatura) + " C";
    }

    string zapiszDoPliku() const override {
        return "TERMOSTAT;" + idUrzadzenia + ";" + nazwaPrzyjazna + ";" +
            lokalizacja + ";" + to_string(status) + ";" + to_string(temperatura);
    }
};

class CzujnikRuchu : public Urzadzenie {
private:
    bool wykrytoRuch;

public:
    CzujnikRuchu(string id, string nazwa, string lok)
        : Urzadzenie(id, nazwa, lok), wykrytoRuch(false) {
        status = true;
    }

    void ustawRuch(bool ruch) {
        wykrytoRuch = ruch;
    }

    string pobierzSzczegolowyOpis() const override {
        return "Czujnik ruchu | ID: " + idUrzadzenia +
            " | Nazwa: " + nazwaPrzyjazna +
            " | Lokalizacja: " + lokalizacja +
            " | Status: " + (status ? "aktywny" : "nieaktywny") +
            " | Ruch: " + (wykrytoRuch ? "wykryto" : "brak");
    }

    string zapiszDoPliku() const override {
        return "CZUJNIK;" + idUrzadzenia + ";" + nazwaPrzyjazna + ";" +
            lokalizacja + ";" + to_string(status) + ";" + to_string(wykrytoRuch);
    }
};

class InteligentnyDom {
private:
    string nazwaDomu;
    vector<Urzadzenie*> listaUrzadzen;

public:
    InteligentnyDom(string nazwa) : nazwaDomu(nazwa) {}

    ~InteligentnyDom() {
        wyczysc();
    }

    void wyczysc() {
        for (Urzadzenie* u : listaUrzadzen) {
            delete u;
        }
        listaUrzadzen.clear();
    }

    Urzadzenie* znajdzUrzadzenie(string id) const {
        for (Urzadzenie* u : listaUrzadzen) {
            if (u->pobierzId() == id) {
                return u;
            }
        }
        return nullptr;
    }

    void dodajUrzadzenie(Urzadzenie* urzadzenie) {
        if (znajdzUrzadzenie(urzadzenie->pobierzId()) != nullptr) {
            delete urzadzenie;
            throw invalid_argument("Urzadzenie o takim ID juz istnieje.");
        }

        listaUrzadzen.push_back(urzadzenie);
    }

    void wyswietlStatusWszystkichUrzadzen() const {
        cout << "\n=== Status urzadzen w domu: " << nazwaDomu << " ===\n";

        if (listaUrzadzen.empty()) {
            cout << "Brak urzadzen.\n";
            return;
        }

        for (Urzadzenie* u : listaUrzadzen) {
            cout << u->pobierzSzczegolowyOpis() << endl;
        }
    }

    void zapiszStan(string nazwaPliku) const {
        ofstream plik(nazwaPliku);

        if (!plik.is_open()) {
            throw runtime_error("Nie udalo sie otworzyc pliku do zapisu.");
        }

        for (Urzadzenie* u : listaUrzadzen) {
            plik << u->zapiszDoPliku() << endl;
        }

        plik.close();
        cout << "Zapisano stan do pliku: " << nazwaPliku << endl;
    }

    void wczytajStan(string nazwaPliku) {
        ifstream plik(nazwaPliku);

        if (!plik.is_open()) {
            throw runtime_error("Nie udalo sie otworzyc pliku do odczytu.");
        }

        wyczysc();

        string linia;

        while (getline(plik, linia)) {
            if (linia.empty()) {
                continue;
            }

            vector<string> dane = podziel(linia, ';');

            if (dane.size() != 6) {
                throw runtime_error("Nieprawidlowy format danych w pliku.");
            }

            string typ = dane[0];
            string id = dane[1];
            string nazwa = dane[2];
            string lokalizacja = dane[3];
            bool status = stoi(dane[4]);

            if (typ == "LAMPA") {
                int jasnosc = stoi(dane[5]);

                Lampa* lampa = new Lampa(id, nazwa, lokalizacja, jasnosc);
                lampa->ustawStatus(status);

                dodajUrzadzenie(lampa);
            }
            else if (typ == "TERMOSTAT") {
                double temperatura = stod(dane[5]);

                Termostat* termostat = new Termostat(id, nazwa, lokalizacja, temperatura);
                termostat->ustawStatus(status);

                dodajUrzadzenie(termostat);
            }
            else if (typ == "CZUJNIK") {
                bool ruch = stoi(dane[5]);

                CzujnikRuchu* czujnik = new CzujnikRuchu(id, nazwa, lokalizacja);
                czujnik->ustawStatus(status);
                czujnik->ustawRuch(ruch);

                dodajUrzadzenie(czujnik);
            }
            else {
                throw runtime_error("Nieznany typ urzadzenia w pliku.");
            }
        }

        plik.close();
        cout << "Wczytano stan z pliku: " << nazwaPliku << endl;
    }
};

int main() {
    InteligentnyDom dom("Dom");
    int wybor = -1;

    try {
        dom.dodajUrzadzenie(new Lampa("1", "Lampa salon", "Salon", 0));
        dom.dodajUrzadzenie(new Lampa("2", "Lampa biurko", "Pokoj", 30));
        dom.dodajUrzadzenie(new Termostat("3", "Termostat glowny", "Korytarz", 21.5));
        dom.dodajUrzadzenie(new CzujnikRuchu("4", "Czujnik wejscie", "Przedpokoj"));
    }
    catch (exception& e) {
        cout << "Blad inicjalizacji: " << e.what() << endl;
    }

    do {
        cout << "\n===== MENU INTELIGENTNEGO DOMU =====\n";
        cout << "1. Wyswietl wszystkie urzadzenia\n";
        cout << "2. Ustaw wartosc urzadzenia regulowalnego\n";
        cout << "3. Wlacz urzadzenie\n";
        cout << "4. Wylacz urzadzenie\n";
        cout << "5. Zapisz stan do pliku\n";
        cout << "6. Wczytaj stan z pliku\n";
        cout << "0. Wyjscie\n";
        cout << "Wybor: ";

        cin >> wybor;

        try {
            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                throw invalid_argument("Wybor musi byc liczba.");
            }

            if (wybor == 1) {
                dom.wyswietlStatusWszystkichUrzadzen();
            }
            else if (wybor == 2) {
                string id;
                double wartosc;

                cout << "Podaj ID urzadzenia: ";
                cin >> id;

                Urzadzenie* u = dom.znajdzUrzadzenie(id);

                if (u == nullptr) {
                    throw runtime_error("Nie znaleziono urzadzenia.");
                }

                IRegulowalne* r = dynamic_cast<IRegulowalne*>(u);

                if (r == nullptr) {
                    throw runtime_error("To urzadzenie nie jest regulowalne.");
                }

                cout << "Podaj nowa wartosc: ";
                cin >> wartosc;

                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    throw invalid_argument("Wartosc musi byc liczba.");
                }

                r->ustawWartosc(wartosc);
                cout << "Zmieniono wartosc.\n";
            }
            else if (wybor == 3) {
                string id;

                cout << "Podaj ID urzadzenia: ";
                cin >> id;

                Urzadzenie* u = dom.znajdzUrzadzenie(id);

                if (u == nullptr) {
                    throw runtime_error("Nie znaleziono urzadzenia.");
                }

                IPrzelaczalne* p = dynamic_cast<IPrzelaczalne*>(u);

                if (p == nullptr) {
                    throw runtime_error("Tego urzadzenia nie mozna wlaczyc.");
                }

                p->wlacz();
                cout << "Urzadzenie wlaczone.\n";
            }
            else if (wybor == 4) {
                string id;

                cout << "Podaj ID urzadzenia: ";
                cin >> id;

                Urzadzenie* u = dom.znajdzUrzadzenie(id);

                if (u == nullptr) {
                    throw runtime_error("Nie znaleziono urzadzenia.");
                }

                IPrzelaczalne* p = dynamic_cast<IPrzelaczalne*>(u);

                if (p == nullptr) {
                    throw runtime_error("Tego urzadzenia nie mozna wylaczyc.");
                }

                p->wylacz();
                cout << "Urzadzenie wylaczone.\n";
            }
            else if (wybor == 5) {
                dom.zapiszStan("stan_urzadzen.txt");
            }
            else if (wybor == 6) {
                dom.wczytajStan("stan_urzadzen.txt");
            }
            else if (wybor == 0) {
                cout << "Koniec programu.\n";
            }
            else {
                cout << "Nieprawidlowy wybor.\n";
            }
        }
        catch (exception& e) {
            cout << "Blad: " << e.what() << endl;
        }

    } while (wybor != 0);

    return 0;
}