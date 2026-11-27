#pragma once
#include "Transaction.h" 
enum Category { JEDZENIE, PALIWO, RACHUNKI, ZABAWA, INNE }; // jedzenie = 0 paliwo = 1 rachunki 2 zabawa = 3 inne = 4

class Expense : public Transaction { // dizedziczenie po transaction
private:
	Category category; // zmienna nalezaca tylko do expense

public:
	Expense(double amount, std::string date, std::string description, Category category); // dodajemy category ktorego nie bylo w transaction

	//polimorfizm
	void displayInfo() override;
	double getBalanceValue() override;

	Category getCategory(); //getter dla category dla managera w budgemanager
};