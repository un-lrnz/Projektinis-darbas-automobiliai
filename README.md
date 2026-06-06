# Automobiliu duomenu valdymo sistema

## Projekto tikslas

Sukurti C++ konsoline programa, kuri leidzia valdyti automobiliu duomenis, naudojant strukturinio programavimo principus.

## Temos aprasymas

Pasirinkta tema - automobiliu duomenu valdymo sistema. Programa leidzia perziureti, prideti, redaguoti ir pasalinti automobilius. Duomenys saugomi tekstiniame faile `automobiliai.txt`.

## Programos funkcionalumas

Programa turi meniu principu veikiancia konsoline sasaja. Vartotojas gali pasirinkti veiksmus:

1. Perziureti visus automobilius
2. Perziureti viena automobili pagal ID
3. Prideti nauja automobili
4. Redaguoti automobilio duomenis
5. Pasalinti automobili
6. Ieskoti automobilio pagal marke
7. Rikiuoti automobilius pagal kaina
8. Rodyti statistika
9. Generuoti ataskaita
10. Issaugoti duomenis i faila
0. Baigti programa

## CRUD operacijos

- Create - naujo automobilio pridejimas.
- Read - visu arba vieno automobilio perziura.
- Update - automobilio duomenu redagavimas pagal ID.
- Delete - automobilio pasalinimas pagal ID.

## Papildomos funkcijos

Programa turi papildomas funkcijas:

- Paieska pagal automobilio marke.
- Rikiavimas pagal kaina nuo maziausios.
- Statistikos skaiciavimas: vidutine kaina, pigiausias ir brangiausias automobilis.
- Ataskaitos generavimas i `ataskaita.txt` faila.

## Naudojami failai

- `main.cpp` - pagrindinis programos kodas.
- `automobiliai.txt` - pradinis duomenu failas, kuriame yra ne maziau kaip 15 irasu.
- `ataskaita.txt` - programos sugeneruojama ataskaita.

## Duomenu failo formatas

Duomenys faile `automobiliai.txt` rasomi naudojant kabliataski kaip skirtuka:

```txt
ID;Marke;Modelis;Metai;Variklis;Kaina
```

Pavyzdys:

```txt
1;BMW;320d;2016;2.0;8500
```

## Programos paleidimas
`Naudojant MSYS2 kompiletoriu`
1. Atsidaryti terminala projekto aplanke.
2. Sukompiliuoti programa:

```bash
g++ main.cpp -o programa
```

3. Paleisti programa:

```bash
./programa
```

Windows PowerShell aplinkoje:

```bash
.\programa.exe
```

## Naudojamos C++ priemones

Projekte naudojama:

- kintamieji ir pagrindiniai duomenu tipai;
- `if`, `else`, `switch`;
- `for`, `while`, `do while`;
- funkcijos;
- `struct`;
- `vector`;
- duomenu nuskaitymas is failo;
- duomenu irasymas i faila.
