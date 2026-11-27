#include <iostream>
#include "Income.h"

Income::Income(double amount, std::string date, std::string description) // inicjalizacja
	:Transaction(amount, date, description) {

}

void Income::displayInfo() { // nadpisansie funkcji wirtualnej
	std::cout << "[DOCHOD] "
		<< date.toString() << " | "
		<< amount << " zl | "
		<< description << std::endl;
}

double Income::getBalanceValue() { // dochod zwraca kwote dodatnia w odroznieniu od Expense do policzenia w budgetmanager
	return amount;
}