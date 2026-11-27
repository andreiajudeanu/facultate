#include<iostream>
using namespace std;


class Produs {
	string denumire = " ";
	int stoc = 0;
	float pret = 0.0f;


public:
	Produs() {};
	Produs(string _denumire, int _stoc, float _pret) {
		this->denumire = _denumire;
		this->stoc = _stoc;
		this->pret = _pret;
	}
	void afisare() {
		cout << "\nDenumire: " << this->denumire;
		cout << "\nStoc: " << this->stoc;
		cout << "\nPret: " << this->pret;
	}

	float operator+(float x) const{
		return this->pret + x;
	}
	
	Produs operator-(float x) const {
		Produs rez = *this;
		rez.pret -= x;
		return rez;
	}

	explicit operator float() const {
		return this->pret;
	}

	friend ostream operator<<(ostream& out, const Produs& p) {
		
	}

	friend float operator+(float x, const Produs& p);
};

float operator+(float x, const Produs& p) {
	//return x + p.pret;
	//return x + p.getPret();
	//return p.operator+(x);
	//return p + x;
	return x + p.pret;
}

ostream operator<<(ostream& out, const Produs& p) {

}

int main() {
	Produs p1("stilou", 10, 450);

	float pret;
	//p1 += 100.0f;
	pret = p1 + 100.f;
	cout << "\nPret= " << pret;
	p1.afisare();

	Produs rez;
	rez = p1 - 100.0f;
	
	pret = 100.0f + p1;
	cout << endl << pret;

	float pretNou = (float)p1;
	int stoc = (int)p1;
	//string denumireNoua = p1;
	cout << p1;
	// cout este obj de tipul ostream / este declarat in namespace 
	

}
// comparatii ==; <=
// ! negatie
// += / -=
// +
// ++ pre si post
// << , >>
// []
// cast / conversie
// friend