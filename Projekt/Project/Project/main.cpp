#include <iostream>
#include <string>
#include "BudgetManager.h"
#include "Income.h"
#include "Expense.h"
#include "Date.h"
#include <limits>
#include <stdexcept>
#include "Utils.h"

int main() {
   
    try {
        BudgetManager manager; // tworzenie managera zarzadzajacego wskaznikami i pamiecia
       
        manager.loadFromFile(); // ladowanie danych z plikow

        int wybor;
        double kwota;
        std::string data, opis;

        do {
            wyswietlMenu();
            wybor = wczytajLiczbe();

            switch (wybor) {
            case 1: {
                std::cout << "Kwota: "; kwota = wczytajKwote();
                std::cout << "Data (DD-MM-RRRR): "; data = wczytajDate();
                std::cout << "Opis (bez spacji): "; std::cin >> opis;
                // tworzenie obiektu (new) i oddanie wskaznika do managera, manager przyjmuje go jako Transaction* (polimorfizm) a przy zamykaniu zrobi delete aby zapobiec wycieku
                manager.addTransaction(new Income(kwota, data, opis));
                std::cout << "Dodano dochod.\n";
                break;
            }
            case 2: {
                std::cout << "Kwota: "; kwota = wczytajKwote();
                std::cout << "Data (DD-MM-RRRR): ";  data = wczytajDate();
                std::cout << "Opis (bez spacji): "; std::cin >> opis;

                std::cout << "Kategoria (0-JEDZENIE, 1-PALIWO, 2-RACHUNKI, 3-ZABAWA, 4-INNE): ";
                Category cat = wczytajKategorie();
                manager.addTransaction(new Expense(kwota, data, opis, cat));
                std::cout << "Dodano wydatek.\n";
                break;
            }
            case 3: {
                manager.showAll();
                break;
            }
            case 4: {
                std::cout << "Aktualny stan konta: " << manager.calculateBalance() << " zl\n";
                break;
            }
            case 5: {
                manager.generateStats(); // uzycie dynamic_cast
                break;
            }
            case 6: {
                std::cout << "Podaj date POCZATKOWA (DD-MM-RRRR): ";
                std::string odStr = wczytajDate();
                std::cout << "Podaj date KONCOWA (DD-MM-RRRR): ";
                std::string doStr = wczytajDate();

                // Tworzymy nasze obiekty dat do przekazania
                Date dataOd(odStr);
                Date dataDo(doStr);

                manager.showByRange(dataOd, dataDo);
                break;
            }
            case 7: {
                manager.saveToFile();
                std::cout << "Zamykanie programu...\n";
                break;
            }
            default:
                std::cout << "Nieprawidlowy wybor!\n";
            }
        } while (wybor != 7);
    }
    catch (const std::exception& e) {
        // Lepiej u¿ywaæ std::exception& zamiast (...), bo pozwala wyci¹gn¹æ konkretny b³¹d
        std::cout << "\nCRITICAL ERROR: " << e.what() << "\nProgram zostanie zamkniety.\n";
    }
    catch (...) {
        std::cout << "\nWystapil nieznany blad krytyczny.\n";
    }

    return 0;
}