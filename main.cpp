#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
using namespace std;

class Produs
{
protected:
    string denumire;
    double pret;
    int stoc;
    static int nrProduse;

public:
    Produs()
    {
        denumire = "Necunoscut";
        pret = 0;
        stoc = 0;
        nrProduse++;
    }

    Produs(string d, double p, int s)
    {
        this->denumire = d;
        pret = 0;
        stoc = 0;
        setPret(p);
        setStoc(s);
        nrProduse++;
    }

    Produs(const Produs &p)
    {
        denumire = p.denumire;
        pret = p.pret;
        stoc = p.stoc;
        nrProduse++;
    }

    virtual ~Produs()
    {
        cout << "Produs distrus: " << denumire << endl;
    }

    string getDenumire()
    {
        return denumire;
    }
    double getPret()
    {
        return pret;
    }
    int getStoc()
    {
        return stoc;
    }

    void setDenumire(string d)
    {
        if(d != "")
            denumire = d;
    }

    void setPret(double p)
    {
        if(p >= 0)
            pret = p;
    }

    void setStoc(int s)
    {
        if(s >= 0)
            stoc = s;
    }

    static int getNrProduse()
    {
        return nrProduse;
    }

    virtual void afisare()
    {
        cout << denumire << " " << pret
             << " lei, stoc: " << stoc << endl;
    }
};

int Produs::nrProduse = 0;

class ProdusAlimentar : public Produs
{
public:
    ProdusAlimentar(string d, double p, int s)
        : Produs(d, p, s) {}

    void afisare()
    {
        cout << "Aliment: ";
        Produs::afisare();
    }
};

class ProdusElectronic : public Produs
{
public:
    ProdusElectronic(string d, double p, int s)
        : Produs(d, p, s) {}

    void afisare()
    {
        cout << "Electronic: ";
        Produs::afisare();
    }
};

class Magazin
{
private:
    vector<Produs*> produse;

public:
    void adauga(char tip, string d, double p, int s)
    {
        if(p < 0 || s < 0)
            cout << "Date invalide!" << endl;
        else if(tip == 'A')
            produse.push_back(new ProdusAlimentar(d,p,s));
        else if(tip == 'E')
            produse.push_back(new ProdusElectronic(d,p,s));
        else
            cout << "Tip invalid!" << endl;
    }

    void afisare()
    {
        for(int i = 0; i < produse.size(); i++)
            produse[i]->afisare();
    }

    int cauta(string d)
    {
        for(int i = 0; i < produse.size(); i++)
            if(produse[i]->getDenumire() == d)
                return i;

        return -1;
    }

    void afisare(string d)
    {
        int i = cauta(d);

        if(i == -1)
            cout << "Produs inexistent!" << endl;
        else
            produse[i]->afisare();
    }

    void modifica(string d, double p, int s)
    {
        int i = cauta(d);

        if(i == -1)
            cout << "Produs inexistent!" << endl;
        else if(p < 0 || s < 0)
            cout << "Date invalide!" << endl;
        else
        {
            produse[i]->setPret(p);
            produse[i]->setStoc(s);
        }
    }

    void sterge(string d)
    {
        int i = cauta(d);

        if(i == -1)
            cout << "Produs inexistent!" << endl;
        else
        {
            delete produse[i];
            produse.erase(produse.begin() + i);
        }
    }

    void statistici()
    {
        double total = 0;

        for(int i = 0; i < produse.size(); i++)
            total += produse[i]->getPret() *
                     produse[i]->getStoc();

        cout << "Numar produse: " << produse.size() << endl;
        cout << "Valoare totala: " << total << " lei" << endl;
        cout << "Produse create: " << Produs::getNrProduse() << endl;
    }

    void citire()
    {
        ifstream f("date.in");

        if(!f)
        {
            cout << "Fisier inexistent!" << endl;
            return;
        }

        char tip;
        string d, linie;
        double p;
        int s;

        while(getline(f, linie))
        {
            istringstream r(linie);
            if(r >> tip >> d >> p >> s)
                adauga(tip,d,p,s);
        }

        f.close();
    }

    void salvare()
    {
        ofstream g("raport.out");

        if(!g)
        {
            cout << "Eroare la salvare!" << endl;
            return;
        }

        for(int i = 0; i < produse.size(); i++)
            g << produse[i]->getDenumire() << " "
              << produse[i]->getPret() << " "
              << produse[i]->getStoc() << endl;

        g.close();
        cout << "Raport salvat!" << endl;
    }

    ~Magazin()
    {
        for(int i = 0; i < produse.size(); i++)
            delete produse[i];
    }
};

int main()
{
    Magazin m;
    m.citire();

    int op, s;
    double p;
    string d;
    char tip;

    while(true)
    {
        cout << "\nMAGAZIN ONLINE\n";
        cout << "1. Afisare\n";
        cout << "2. Adaugare\n";
        cout << "3. Cautare\n";
        cout << "4. Modificare\n";
        cout << "5. Stergere\n";
        cout << "6. Statistici\n";
        cout << "7. Salvare raport\n";
        cout << "0. Iesire\n";
        cout << "Optiune: ";

        if(cin >> op)
        {
            if(op == 0)
                break;

            else if(op == 1)
                m.afisare();

            else if(op == 2)
            {
                cout << "Tip, denumire, pret, stoc: ";
                if(cin >> tip >> d >> p >> s)
                    m.adauga(tip,d,p,s);
            }

            else if(op == 3)
            {
                cout << "Denumire: ";
                if(cin >> d)
                    m.afisare(d);
            }

            else if(op == 4)
            {
                cout << "Denumire, pret, stoc: ";
                if(cin >> d >> p >> s)
                    m.modifica(d,p,s);
            }

            else if(op == 5)
            {
                cout << "Denumire: ";
                if(cin >> d)
                    m.sterge(d);
            }

            else if(op == 6)
                m.statistici();

            else if(op == 7)
                m.salvare();

            else
                cout << "Optiune invalida!" << endl;
        }

        if(cin.eof())
            break;

        if(cin.fail())
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Date invalide!" << endl;
        }
    }

    return 0;
}
