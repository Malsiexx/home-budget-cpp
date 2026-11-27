#pragma once
#include "Transaction.h"

class Income : public Transaction { // dziedziczenie
public: 
	Income(double amount, std::string date, std::string description); // przyjmowanie podstawowych danych

	//[polimorfizm
	void displayInfo() override;
	double getBalanceValue() override;
};
