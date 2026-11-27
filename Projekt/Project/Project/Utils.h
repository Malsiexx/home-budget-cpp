#pragma once
#include <string>
#include "BudgetManager.h" // Wymagane, bo funkcja zwraca typ 'Category'
#include "Expense.h"

// Zapowiedzi funkcji:
double wczytajKwote();
int wczytajLiczbe();
Category wczytajKategorie();
std::string wczytajDate();
void wyswietlMenu();
