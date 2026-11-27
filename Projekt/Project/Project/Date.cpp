#include "Date.h"
#include <string>
#include <stdexcept>

Date::Date() : dzien(1), miesiac(1), rok(2000) {}

Date::Date(int dzien, int miesiac, int rok) {
	if (!czyPoprawne(dzien, miesiac, rok)) {
		throw::std::invalid_argument("Nie poprawna data");
	}
	this->dzien = dzien;
	this->miesiac = miesiac;
	this->rok = rok;
}

Date::Date(const std::string& data) {
	if (data.length() != 10 || data[2] != '-' && data[5] != '-') {
		throw std::invalid_argument("Zly format daty");
	}
	dzien = std::stoi(data.substr(0, 2));
	miesiac = std::stoi(data.substr(3, 2));
	rok = std::stoi(data.substr(6, 4));

	if (!czyPoprawne(dzien, miesiac, rok)) {
		throw::std::invalid_argument("Niepoprawna data");
	}
}

// konwersja na string
std::string Date::toString() const {
	// dodanie 0 jesli jedynocyfrowa
	std::string d = (dzien < 10 ? "0" : "") + std::to_string(dzien);
	std::string m = (miesiac < 10 ? "0" : "") + std::to_string(miesiac);
	std::string r = std::to_string(rok);

	return d + "-" + m + "-" + r;
}

bool Date::czyPoprawne(int dzien, int miesiac, int rok) {
	if (miesiac < 1 || miesiac > 12) return false;
	if (rok < 2000 || rok > 2100) return false;

	int dniWMiesiacu[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
	if ((rok % 4 == 0 && rok % 100 != 0) || rok % 400 == 0) {
		dniWMiesiacu[1] = 29;
	}
	if (dzien < 1 || dzien > dniWMiesiacu[miesiac - 1]) return false;
	return true;

}

bool Date::operator==(const Date& other) const {
	return rok == other.rok && miesiac == other.miesiac && dzien == other.dzien;
}
bool Date::operator>(const Date& other) const {
	return other < *this;
}
bool Date::operator<(const Date& other) const {
	if (rok != other.rok) return rok < other.rok;
	if (miesiac != other.miesiac) return miesiac < other.miesiac;
	return dzien < other.dzien;
}
bool Date::operator>=(const Date& other) const {
	return !(*this < other);
}
bool Date::operator<=(const Date& other) const {
	return !(*this > other);
}
bool Date::czyWZakresie(const Date& od, const Date& do_) const {
	return *this >= od && *this <= do_;
}