#include "BudgetManager.h"
#include <iostream>
#include "Expense.h"
#include "Income.h"
#include <fstream>

// Destruktor, w main dodawalismy new wiec musimy zrobic delete
BudgetManager::~BudgetManager() {
	for (Transaction* t : history) {
		delete t;
	}
	history.clear(); // czysty wektor
}

void BudgetManager::addTransaction(Transaction* t) { // Wskaznik na Transaction* przez co mozemy wrzucic expense i income
	history.push_back(t);
}

void BudgetManager::showAll() {
	std::cout << "\n --- HISTORIA TRANSAKCJI --- \n";
	if (history.empty()) {
		std::cout << "Brak transakcji w historii. \n";
	}
	else {
		for (Transaction* t : history) {
			t->displayInfo(); // polimorfizm, t to ogolny wskaznik, ale program wie czy wywolac displaInfo() dla expense czy income
		}
	}
	std::cout << "----------------------- \n";
}

double BudgetManager::calculateBalance() {
	double sum = 0.0;
	for (Transaction* t : history) {
		sum += t->getBalanceValue(); // wydatki zaprogramowane sa tak, ze zwracaja ujemna wartosc wiec zwykle dodawanie zalatwia sprawe (dochody dodaja, wydatki odejmuja)
	}
	return sum;
}

void BudgetManager::showByRange(const Date& od, const Date& do_) {
	std::cout << "\n --- TRANSKAKCJE OD OKRESU: " << od.toString() << " DO: " << do_.toString() << " --- \n";
	bool foundAny = false;

	for (Transaction* t : history) {
		if (t->getDate().czyWZakresie(od, do_)) {
			t->displayInfo();
			foundAny = true;
		}
	} 

	if (!foundAny) {
		std::cout << "Brak transakcji w podanym okresie. \n";
	}
	std::cout << "------------------\n";
}

void BudgetManager::generateStats() {
	double sumJedzenie = 0, sumPaliwo = 0, sumRachunki = 0, sumZabawa = 0, sumInne = 0;;

	for (Transaction* t : history) {
		Expense* exp = dynamic_cast<Expense*>(t); // sprawdzenie czy dany wskaznik to wydatek

		if (exp != nullptr) { // jesli to wydatek dostajemy jego adres, jesli dochod to if ignoruje bo zwraca nullptr
			Category cat = exp->getCategory();
			double kwota = exp->getBalanceValue() * -1; // wydatek zwraca ujemna kwote wiec mnozymy przez -1 zeby do statystyk dodac na plusie

			switch (cat) {

			case JEDZENIE: sumJedzenie += kwota; break;
			case PALIWO: sumPaliwo += kwota; break;
			case RACHUNKI:sumRachunki += kwota; break;
			case ZABAWA: sumZabawa += kwota; break;
			case INNE: sumInne += kwota; break;
			}
		}
	}
	std::cout << "\n--- STATYSTYKI WYDATKOW ---\n";
	std::cout << "Jedzenie: " << sumJedzenie << " zl\n";
	std::cout << "Paliwo: " << sumPaliwo << " zl\n";
	std::cout << "Rachunki: " << sumRachunki << " zl\n";
	std::cout << "Zabawa: " << sumZabawa << " zl\n";
	std::cout << "Inne: " << sumInne << " zl\n";
	std::cout << "---------------------------\n";
}

void BudgetManager::saveToFile() {
	std::ofstream file("budget_data.txt");

	if (!file.is_open()) {
		std::cout << "Blad! Nie udalo sie otworzyc pliku do zapisu! \n";
		return;
	}

	for (Transaction* t : history) {
		// w pliku tekstowym nie ma polimorfizmu wiec musimy dodac flagê (E - Expense, I- Income) zeby potem wiedziec co wczytujemy
		Expense* exp = dynamic_cast<Expense*>(t);
		if (exp != nullptr) {
			
			file << "E " << (exp->getBalanceValue() * -1) << " "
				<< exp->getDate().toString() << " " << exp->getDescription() << " "
				<< (int)exp->getCategory() << "\n";
		}
		else {
			// POPRAWKA: Tutaj równie¿ dodano .toString()
			file << "I " << t->getBalanceValue() << " "
				<< t->getDate().toString() << " " << t->getDescription() << "\n";
		}
	}
	file.close();
	std::cout << "Dane zostaly pomyslnie zapisane do pliku. \n";
}
void BudgetManager::loadFromFile() {
	std::ifstream file("budget_data.txt");

	if (!file.is_open()) {
		return; // jesli plik nie istnieje to przerywamy
	}

	char type;
	double amount;
	std::string date;
	std::string description;
	int categoryInt;

	// file >> type czyta pierwsza literke z linijki ('E' lub 'I') petla kreci sie tak dlugo az nie dojdzie do konca
	while (file >> type) {
		file >> amount >> date >> description;

		if (type == 'E') {
			file >> categoryInt;
			Category cat = (Category)categoryInt;

			// Konstruktor Expense automatycznie zamieni string 'date' na Twój obiekt Date
			history.push_back(new Expense(amount, date, description, cat));
		}
		else if (type == 'I') {
			history.push_back(new Income(amount, date, description));
		}
	}
	file.close();
	std::cout << "Dane zostaly wczytane z pliku. \n";
}