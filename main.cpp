#include <iostream>
#include <string>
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

int main()
{
    ProdusAlimentar p1("Lapte", 7.5, 20);
    ProdusElectronic p2("Telefon", 1500, 5);

    p1.afisare();
    p2.afisare();

    return 0;
}
