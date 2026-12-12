#include<iostream>
#include<string>
#include<fstream>

using namespace std;

class Biblioteca {
	string cititor = "-";
	const int id;
	static int nrBiblioteca;
	float obiectivZilnic = 0.0f;
	int paginiZi[30];
	int nrZile = 0;

public: 
	Biblioteca(string cititor, float obiectivZilnic, int paginiZi[], int nrZile) :id(++nrBiblioteca) {
		this->cititor = cititor;
		this->obiectivZilnic = obiectivZilnic;
		if (nrZile > 0 && nrZile <= 30) {
			this->nrZile = nrZile;
		}
		else {
			throw "Nr invalid de zile";

		}

		for (int i = 0; i < this->nrZile; i++) {
			this->paginiZi[i] = paginiZi[i];
		}
	}

	Biblioteca(string cititor, float obiectivZilnic) :id(++nrBiblioteca)
	{
		this->cititor = cititor;
		this->obiectivZilnic = obiectivZilnic;
	}

	Biblioteca(const Biblioteca& b) :id(b.id) {
		this->cititor = b.cititor;
		this->obiectivZilnic = b.obiectivZilnic;
		this->nrZile = b.nrZile;
		for (int i = 0; i < b.nrZile; i++) {
			this->paginiZi[i] = b.paginiZi[i];
		}
	}

	Biblioteca& operator=(const Biblioteca& b) {
		if (this != &b) {
			this->cititor = b.cititor;
			this->obiectivZilnic = b.obiectivZilnic;
			this->nrZile = b.nrZile;
			for (int i = 0; i < b.nrZile; i++) {
				this->paginiZi[i] = b.paginiZi[i];
			}
		}
		return *this;
	}

	friend ostream& operator<<(ostream& out, const Biblioteca& b) {
		out << "\nID biblioteca: " << b.id;
		out << "\nCititor: " << b.cititor;
		out << "\nObiectiv zilnic: " << b.obiectivZilnic;
		out << "\nNr zile: " << b.nrZile;
		out << "\nPagini pe zile: ";
		for (int i = 0; i < b.nrZile; i++) {
			out << b.paginiZi[i] << " ";
		}
		out << endl;
		return out;
	}

	friend istream& operator>>(istream& in, Biblioteca& b) {
		cout << "\nCititor: ";
		in >> b.cititor;
		cout << "\nObiectiv zilnic: ";
		in >> b.obiectivZilnic;
		cout << "\n Nr zile: ";
		int nr = 0;
		in >> nr;
		if (nr > 0 && nr <= 30) {
			b.nrZile = nr;
			cout << "\nPaginile citite: ";
			for (int i = 0; i < b.nrZile; i++) {
				in >> b.paginiZi[i];
			}

		}
		cout << endl;
		return in;
	}

	Biblioteca& operator--() {
		if (this->obiectivZilnic - 5.0f >= 0) {
			this->obiectivZilnic -= 5.0f;
		}
		else {
			throw "Nu se poate realiza modificarea";
		}
		 return *this;
	}

	Biblioteca operator--(int) {
		Biblioteca copie = *this;
		if (this->obiectivZilnic - 5.0f >= 0) {
			this->obiectivZilnic -= 5.0f;
		}
		else {
			throw "Nu se poate realiza modificarea";
		}
		return copie;
	}

	Biblioteca operator+(int val) const{
		Biblioteca copie = *this;
		if (this->nrZile < 30 && val >= 0) {
			copie.paginiZi[copie.nrZile] = val;
			copie.nrZile++;
		}
		else {
			throw "Nu se poate adauga valoarea noua!";
		}
		return copie;
	}

	friend Biblioteca operator+(int val,const Biblioteca& b) {
		Biblioteca copie = b;
		if (b.nrZile < 30 && val >= 0) {
			copie.paginiZi[copie.nrZile] = val;
			copie.nrZile++;
		}
		else {
			throw "Nu se poate adauga valoarea noua!";
		}
		return copie;
	}

	Biblioteca& operator+=(int val) {
		if (this->nrZile < 30 && val >= 0) {
			this->paginiZi[this->nrZile] = val;
			this->nrZile++;
		}
		else {
			throw "Nu se poate adauga valoarrea!";
		}
		return *this;
	}

	bool operator>(const Biblioteca& b)const {
		float sum1 = 0;
		for (int i = 0; i < this->nrZile; i++) {
			sum1 += this->paginiZi[i];
		}

		float sum2 = 0;
		for (int i = 0; i < b.nrZile; i++) {
			sum2 += b.paginiZi[i];
		}

		if (sum1 > sum2) {
			return true;
		}
		else {
			return false;
		}
	}

	operator int() const {
		int suma = 0;
		for (int i = 0; i < this->nrZile; i++) {
			suma += this->paginiZi[i];
		}
		return suma;
	}

	explicit operator float() const {
		if (this->nrZile > 0) {
			float medie = 0.0f;
			medie = ((float)(int)(*this)) / this->nrZile;
			return medie;
		}
		else {
			return 0.0f;
		}
	}
};

int Biblioteca::nrBiblioteca = 0;

int main() {
	 
	int pag[] = { 30,4,10 };
	Biblioteca b1("Iulia",30);
	Biblioteca b2("Maria", 25, pag, 3);
	cout << b1;
	cin >> b1;
	cout << b1 << b2;
	 
	cout << "\nModificam obiectivul Iuliei: ";
	
	--b1;
	cout << b1;
	b1--;
	cout << b1;

	Biblioteca b3 = b1 + 10;
	Biblioteca b4 = 10 + b1;

	cout << b3 << b4;
	cout << "\nAdaugam pagini noi in cele citite de Maria";
	b2 += 55;
	cout << b2;

	cout << "\nCine a citit mai multe pagini?";
	if (b1 > b2) {
		cout << "\nIulia a citit mai mult";
	}
	else {
		cout << "\nMaria a citit mai mult";
	}

	cout << "\nTotalul paginilor citite de Iulia este: " << (int)b1;
	cout << "\nMedia paginilor citite pe zi de Maria este: " << (float)b2;







	return 0;
}