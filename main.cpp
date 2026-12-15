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
    Produs(string d, double p, int s)
    {
        denumire = d;
        pret = p;
        stoc = s;
    }

    void afisare()
    {
        cout << denumire << " " << pret
             << " lei, stoc: " << stoc << endl;
    }
};

int main()
{
    Produs p("Lapte", 7.5, 20);
    p.afisare();

    return 0;
}

