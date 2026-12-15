# Magazin online - Proiect POO in C++

## Descrierea proiectului

Proiectul reprezinta un magazin online realizat in C++.
Programul permite gestionarea produselor alimentare si electronice.

---

## Clasele utilizate

- **Produs** - clasa de baza.
- **ProdusAlimentar** - mosteneste clasa Produs.
- **ProdusElectronic** - mosteneste clasa Produs.
- **Magazin** - contine un vector de pointeri catre produse.

---

## Functionalitatile programului

1. Afisarea produselor
2. Adaugarea produselor
3. Cautarea produselor
4. Modificarea produselor
5. Stergerea produselor
6. Afisarea statisticilor
7. Salvarea unui raport

---

## Fisierele proiectului

| Fisier | Descriere |
|---|---|
| main.cpp | Codul sursa al programului |
| date.in | Datele initiale ale magazinului |
| raport.out | Raportul generat de program |
| README.md | Descrierea proiectului |
| AI.md | Documentarea utilizarii AI |
| .gitignore | Excluderea fisierelor inutile |

---

## Compilare si rulare

Programul se poate rula in Code::Blocks folosind tasta F9.

Fisierul `date.in` trebuie sa se afle in directorul de lucru al programului.

Compilarea din terminal:

```bash
g++ main.cpp -o magazin.exe
```

Rularea in Windows:

```powershell
.\magazin.exe
```

---

## Exemplu de utilizare

La pornirea programului se afiseaza urmatorul meniu:

```text
MAGAZIN ONLINE

1. Afisare
2. Adaugare
3. Cautare
4. Modificare
5. Stergere
6. Statistici
7. Salvare raport
0. Iesire
```

Utilizatorul alege optiunea dorita prin introducerea
numarului corespunzator.

---

## Utilizarea inteligentei artificiale

Modul in care am utilizat asistentul AI pe parcursul
realizarii proiectului este prezentat in fisierul [AI.md](AI.md).
