#pragma once
#include <string>
#include <vector>
#include "Transaction.h"

// Manager w pliku naglowkowym operuje tylko na ogolnym szkielecie (Transaction)
class BudgetManager {
private:
	std::vector<Transaction*> history; // Segregator, trzyma wskazniki (Transaction*) zeby dzialal polimorfizm, dzieki temu wepchniemy i Dochody i Wydatki

public:
	BudgetManager() = default; // domyslny konstruktor

	~BudgetManager(); // sprzatanie

	// zabranianie kompilatorowi tworzenia kopii managera
	BudgetManager(const BudgetManager&) = delete; 
	BudgetManager& operator = (const BudgetManager&) = delete;

	void addTransaction(Transaction* t);

	double calculateBalance(); // odpala metody getBalanceValue() i sumuje wynik

	void showAll(); // odpala metody showAll() dla wszystkich transakcji

	void showByRange(const Date& od, const Date& do_); // zakres dwoch datk

	void generateStats(); // metoda do statystyk, w srodku uzywamy dynamic_cast zeby rozroznic wydatek od dochodu
	void saveToFile();
	void loadFromFile();
};

