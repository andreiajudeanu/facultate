#include <iostream>
#include <string>

using namespace std;

class Produs {
	string denumire = "-";
	float pret = 0;
	int stoc = 0;
public:
	Produs(string _denumire, float _pret, int _stoc) {
		this->denumire = _denumire;
		if (_pret > 0) {
			this->pret = _pret;
		}
		if (_stoc > 0) {
			this->stoc = _stoc;
		}
	}
	Produs() {

	}

	void afisare() {
		cout << "\nProdus " << this->denumire << ", pret " << this->pret << ", stoc " << this->stoc;
	}

	bool operator>(int x) const{
		/*if (this->pret > x)
			return true;
		return false;*/
		return this->pret > x;
	}

	Produs& operator+=(int x) {
		this->stoc += x;
		return *this;
	}

	Produs& operator+=(const Produs& p) {
		//this->operator+=(p.stoc);// apelez operator+=(int x)
		*this += p.stoc;
		return *this;
	}

	// forma de preincrementare
	Produs& operator++() {
		this->stoc++;
		return *this;
	}

	//forma de postincrementare
	Produs operator++(int) {
		Produs copie = *this;
		this->stoc++;
		return copie;
	}
	//this-ul nu se distruge sub orice forma, return copie imi va distruge obiectul dupa ce iese din metoda
	Produs(Produs* pp) {
		//to do
	}

	bool operator!() const{
		return this->stoc == 0;
	}

	explicit operator float() const{
		return this->pret;
	}

	explicit operator string() const {
		//mecanism de transformare a float in char
		char* p;
		return this->denumire + ", " + to_string(this->pret) + ", " + to_string(this->stoc);
	}

	Produs operator+(const Produs& p) {
		Produs rez;
		rez.denumire = this->denumire + "-" + p.denumire;
		rez.stoc = this->stoc;
		if (p.stoc < this->stoc) rez.stoc = p.stoc;
		rez.pret = this->pret + p.pret;
		return rez;
	}

	char operator[] (int index) const{
		return this->denumire[index];
	}
	
	friend float operator+(float x, Produs p);
	friend istream& operator>>(istream& in, Produs& p);
	friend ostream& operator<<(ostream& out, const Produs& p);//ajuta sa avem acces la zona private din clasa
};

ostream& operator<<(ostream& out, const Produs& p) { // nu punem const ca nu avem this
	return out << "\nProdus " << p.denumire << ", pret " << p.pret << ", stoc " << p.stoc;
}

//float operator=(float& x, Produs p) { // nu putem accesa clasa float, daca era p1 = x puteam
	// deoarece avem access la p

float operator+(float x, Produs p) {
	float rez;
	rez = x + p.pret;
	return rez;
}

istream& operator>>(istream& in, Produs& p) {
	// daca clasa produs are si alocare dinamica
	// at se dezaloca inainte de citire
	cout << "\nIntroduceti denumire: ";
	in >> p.denumire;
	cout << "\nIntroduceti pret: ";
	in >> p.pret;
	cout << "\nIntroduceti stoc: ";
	in >> p.stoc;
	return in;
}

bool operator>=(int x, Produs p) {
	return !(p > x);
}

int main() {
	Produs p1("stilou", 450, 10);
	p1.afisare();
	Produs p2 = p1;
	p2.afisare();
	Produs p3;
	p3 = p2;
	p3.afisare();

	p1 = p3 = p2;
	p1.afisare();

	if (p1 > 10) { // operator binar / operator de comparatie
		cout << "\nProdusul este mai mare ca 10";
	}
	else {
		cout << "\nAltceva";
	}
	p1 += 5; // o sa adaug 5 la stoc
	p1.afisare();

	p1 = p2 += 10; 
	p1 += p2 += 10; // Produs += Produs

	p1.afisare();
	++p1; // se adauga o unitate la stoc
	p1.afisare();

	cout << "\n----------------------------------";

	p2 = ++p1; // nu se poate egala cu (void)
	p2.afisare();
	p1.afisare();
	p2 = p1++;
	p2.afisare();
	p1.afisare();

	cout << "\n----------------------------------";
	if (!p1) {
		cout << "\nCeva";
	}
	else {
		cout << "\nAltceva";
	}

	//------------------------------------------------Seminar 9--------------------
	float pret;
	pret = (float)p1; // cast / conversie la float
	cout << endl << pret;

	string s = (string)p1; // echivalent toString din Java
	//----------------
	p1 = p2 + p3;
	//------------
	char c = p1[2]; // extrage caracterul de pe poz 2 din denumire;
	cout << endl << c;
	//p1[2] = 'd';
	p1.afisare();

	//-----------------------
	cout << p1; // ostream << Produs
	pret = pret + p1;
	cout << endl << pret;
	//----------------------
	cin >> p1;
	cout << p1;

	return 0;
}