#pragma once
#include <string>
#include "Date.h"

class Transaction {
protected: // hermetyzacja (dostep dla pochodnych klas Income i Expense)
	double amount;
	Date date; 
	std::string description;

public:
	Transaction(); // kontruktor domyslny zeruje na poczatku zmienne. Chroni przed smieciami z pamieci RAM

	Transaction(double amount, std::string date, std::string description); // konstruktor parametryczny (glowny kontruktor ktorego wywolujemy przy np new Income(kwota,data,opis)

	Transaction(const Transaction& other); // kopiujacy, robi klona z obiektu other

	Transaction(Transaction&& other); // przenoszacy, optymalizacja - kradnie z other dane a obiekt other zeruje

	virtual ~Transaction(); // BudgetManager robi delete t na wskazniku Transaction, bez virtual usunalby tylko Transaction a nie jego pochodne Income i Expense co byloby wyciekiem pamieci

	// polimorfizmy dla klas pochodnych
	virtual void displayInfo() = 0;
	virtual double getBalanceValue() = 0;

	Date getDate() const { return date; }
	std::string getDescription() const { return description; }
};