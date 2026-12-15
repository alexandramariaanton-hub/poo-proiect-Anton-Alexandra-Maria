#include <iostream>
#include <string>
#include <vector>
#include <fstream>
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

    Produs(string denumire, double pret, int stoc)
    {
        this->denumire = denumire;
        this->pret = 0;
        this->stoc = 0;
        setPret(pret);
        setStoc(stoc);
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

    static int getNrProduse()
    {
        return nrProduse;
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
        : Produs(d, p, s)
    {
    }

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
        : Produs(d, p, s)
    {
    }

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
    void adauga(Produs* p)
    {
        produse.push_back(p);
    }

    void afisare()
    {
        for(int i = 0; i < produse.size(); i++)
            produse[i]->afisare();
    }

    void afisare(string d)
    {
        for(int i = 0; i < produse.size(); i++)
            if(produse[i]->getDenumire() == d)
                produse[i]->afisare();
    }

    void citire()
    {
        ifstream f("date.in");

        if(!f)
        {
            cout << "Fisierul nu exista!" << endl;
            return;
        }

        char tip;
        string d;
        double p;
        int s;

        while(f >> tip >> d >> p >> s)
        {
            if(p < 0 || s < 0)
                continue;

            if(tip == 'A')
                adauga(new ProdusAlimentar(d, p, s));

            if(tip == 'E')
                adauga(new ProdusElectronic(d, p, s));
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
        {
            g << produse[i]->getDenumire() << " "
              << produse[i]->getPret() << " "
              << produse[i]->getStoc() << endl;
        }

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
    m.afisare();
    m.salvare();

    cout << "Produse create: "
         << Produs::getNrProduse() << endl;

    return 0;
}
