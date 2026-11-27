#include "Transaction.h"

Transaction::Transaction() { // kontruktor domyslny chronimy dane przed smieciami z RAM
	amount = 0.0;

	// Wywo³ujemy domyœlny konstruktor daty (ustawi bezpieczne 01-01-2000)
	date = Date();
	description = "";
}

Transaction::Transaction(double amount, std::string date, std::string description) { // parametryczny uzywamyt this-> bo argumenty w nawiasie nazywaja sie tak samo jak zmienne w klasie 
	this->amount = amount;
	// Tutaj 'date' po lewej to obiekt Date, a 'date' po prawej to string z nawiasu. 
	// Kompilator jest sprytny i sam w tle odpali tutaj Date(std::string) ¿eby to przekonwertowaæ!
	this->date = date;
	this->description = description;
}

Transaction::Transaction(const Transaction& other) { // kopiujacy
	amount = other.amount;
	date = other.date;
	description = other.description;
}

Transaction::Transaction(Transaction&& other) { // przenoszacy
	amount = other.amount;
	date = other.date;
	description = other.description;

	// zerujemy stary obiekt
	other.amount = 0.0;
	// POPRAWKA: Znowu, u¿ywamy pustego konstruktora Date zamiast "", ¿eby nie zawiesiæ programu
	other.date = Date();
	other.description = "";
}

Transaction::~Transaction() { // musi tu byc przez oznaczenie go virtual w .h

}