#pragma once
#include <string>

class Date {
private:
	int dzien;
	int miesiac;
	int rok;

public:
	// konstruktory
	Date();
	Date(int dzien, int miesiac, int rok);
	Date(const std::string& data); // uzytkownik wpisuje date, jest ona walidowana

	int getDzien() const { return dzien; }
	int getMiesiac() const { return miesiac; }
	int getRok() const { return rok; }

	std::string toString() const;

	bool operator==(const Date& other) const;
	bool operator<(const Date& other) const;
	bool operator>(const Date& other) const;
	bool operator<=(const Date& other) const;
	bool operator>=(const Date& other) const;

	bool czyWZakresie(const Date& od, const Date& do_) const;

	static bool czyPoprawne(int dzien, int miesiac, int rok);

};