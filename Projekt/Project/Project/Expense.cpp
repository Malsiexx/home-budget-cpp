#include "Expense.h"
#include <iostream>

Expense::Expense(double amount, std::string date, std::string description, Category category) : Transaction(amount, date, description) { // lista inicjalizacyjna
	this->category = category;
}

void Expense::displayInfo() { // nadpisanie funkcji wirtualnej
	std::cout << "[WYDATEK] "
		<< date.toString() << " | " 
		<< amount << " zl | "
		<< description << " | Kat: ";

	switch (category) { // zamiana numerek na tekst
	case JEDZENIE: std::cout << "Jedzenie"; break;
	case PALIWO: std::cout << "Paliwo"; break;
	case RACHUNKI: std::cout << "Rachunki"; break;
	case ZABAWA: std::cout << "Zabawa"; break;
	case INNE: std::cout << "Inne"; break;
	}
	std::cout << std::endl;
}

double Expense::getBalanceValue() { // dla managera ktory liczy balans, wydatek sam z siebie zwraca ujemna kwote dzieki czemu manager moze po prostu dodawac
	return amount * -1;
}

Category Expense::getCategory() { // getter dla managera w generateStats()
	return category;
}