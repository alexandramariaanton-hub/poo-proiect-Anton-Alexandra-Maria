#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Produs
{
protected:
    string denumire;
    double pret;
    int stoc;

public:
    Produs()
    {
        denumire = "Necunoscut";
        pret = 0;
        stoc = 0;
    }

    Produs(string denumire, double pret, int stoc)
    {
        this->denumire = denumire;
        this->pret = 0;
        this->stoc = 0;
        setPret(pret);
        setStoc(stoc);
    }

    Produs(const Produs &p)
    {
        denumire = p.denumire;
        pret = p.pret;
        stoc = p.stoc;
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

    ~Magazin()
    {
        for(int i = 0; i < produse.size(); i++)
            delete produse[i];
    }
};

int main()
{
    Magazin m;

    m.adauga(new ProdusAlimentar("Lapte", 7.5, 20));
    m.adauga(new ProdusElectronic("Telefon", 1500, 5));

    m.afisare();

    return 0;
}
