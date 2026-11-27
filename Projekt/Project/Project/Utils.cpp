#include "Utils.h"
#include <iostream>
#include <limits>
#include "Date.h" // Wymagane, bo wczytajDate() u¿ywa obiektu Date

double wczytajKwote() {
    double kwota;
    while (true) {
        std::cin >> kwota;
        // Jesli cin wpadl w blad (bo np. wpisano litere 'A' zamiast '100')
        if (std::cin.fail()) {
            std::cin.clear(); // zdejmujemy flage bledu
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "BLAD: To nie jest liczba! Podaj poprawna kwote: ";
        }
        else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return kwota; // wszystko ok, wychodzimy z petli i zwracamy wartosc
        }
    }
}

int wczytajLiczbe() {
    int liczba;
    while (true) {
        std::cin >> liczba;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "BLAD: Podano nieprawidlowy znak! Wpisz liczbe: ";
        }
        else {
            return liczba;
        }
    }
}

Category wczytajKategorie() {
    int katInt;
    while (true) {
        std::cout << "Kategoria (0-JEDZENIE, 1-PALIWO, 2-RACHUNKI, 3-ZABAWA, 4-INNE): ";
        std::cin >> katInt;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "BLAD: To nie jest cyfra!\n";
        }
        // sprawdzamy czy cyfra miesci sie w naszym enumie (0-4)
        else if (katInt < 0 || katInt > 4) {
            std::cout << "BLAD: Nie ma takiej kategorii! Wybierz liczbe od 0 do 4.\n";
        }
        else {
            return (Category)katInt; // rzutowanie inta na nasz typ Category
        }
    }
}

// Zamiast pisaæ wielkiego if'a, u¿ywamy wyj¹tków rzucanych przez nasz¹ klasê Date!
std::string wczytajDate() {
    std::string data;
    while (true) {
        std::cin >> data;
        try {
            // Próbujemy w pamiêci stworzyæ datê z tego, co wpisa³ u¿ytkownik.
            // Jeœli wpisa³ np. "50-12-2024", konstruktor Date przerwie to, zrobi 'throw'
            // i natychmiast przeskoczymy do sekcji 'catch'.
            Date test(data);

            // Jeœli dotarliœmy do tej linijki, to znaczy, ¿e klasa Date nie znalaz³a b³êdu.
            return data;
        }
        catch (const std::invalid_argument& e) {
            // e.what() wypisze nasz komunikat z pliku Date.cpp (np. "Zly format daty")
            std::cout << "BLAD: " << e.what() << "! Podaj poprawna date (DD-MM-RRRR): ";
        }
    }
}

void wyswietlMenu() {
    std::cout << "\n=== SYSTEM ZARZADZANIA BUDZETEM ===\n";
    std::cout << "1. Dodaj Dochod\n";
    std::cout << "2. Dodaj Wydatek\n";
    std::cout << "3. Pokaz wszystko\n";
    std::cout << "4. Bilans konta\n";
    std::cout << "5. Statystyki wydatkow\n";
    std::cout << "6. Filtruj po zakresie dat (OD - DO)\n";
    std::cout << "7. Zapisz i Wyjdz\n";
    std::cout << "Wybor: ";
}