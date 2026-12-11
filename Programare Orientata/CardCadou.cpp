#include<iostream>
#include<fstream>
#include<string>

using namespace std;

class CardCadou {
	string detinator="-";
	double tranzactii[10];
	int nrValori=0;
	const int cod;
	static int nrCadouri;

public:

	CardCadou(string detinator, double tranzactii[], int nrValori) :cod(++nrCadouri) {

		this->detinator = detinator;

		if (nrValori > 0&&nrValori<=10) {
			this->nrValori = nrValori;
		}
		else {
			throw "Nr invalid!";
		}

		for (int i = 0; i < this->nrValori; i++) {
			this->tranzactii[i] = tranzactii[i];
		}

	}

	CardCadou(const CardCadou& c):cod(c.cod) {
		this->detinator = c.detinator;

			this->nrValori = c.nrValori;
		

		for (int i = 0; i < c.nrValori; i++) {
			this->tranzactii[i] = c.tranzactii[i];
		}

	}

	friend ostream& operator<<(ostream& out, const CardCadou& c) {
		out << "\nCod: " << c.cod;
		out << "\nDetinatorul: " << c.detinator;
		out << "\nNr valori: " << c.nrValori;
		out << "\nVector: ";
		for (int i = 0; i < c.nrValori; i++) {
			out << c.tranzactii[i]<<" ";
		}
		out << endl;
		return out;
}


	CardCadou& operator+=(int valoareNoua) {
		if (valoareNoua > 0) {
			if (this->nrValori < 10) {
				this->tranzactii[this->nrValori] = valoareNoua;
				this->nrValori++;
			}
			else {
				cout << "\nS a atins limita! ";
			}
		}
		else {
			throw "\nValoare noua invalida!";
		}
		return *this;
	}

	double operator[](int index) const {
		if (index < 0 || index > 10) {
			throw "Index invalid! ";
		}
		else {
			return this->tranzactii[index];
		}
	}


	void setNrValori(int nrValoriNou) {
		if (nrValoriNou > 0 && nrValoriNou <= 10) {
			this->nrValori = nrValoriNou;
		}
		else {
			throw "Nu e numar bun! ";
		}

	}

	int getNrValori() const{
		return this->nrValori;
	}

	//suma totala de pe card

	explicit operator double() const {
		double suma = 0;
		for (int i = 0; i < this->nrValori; i++) {
			suma += this->tranzactii[i];
		}
		return suma;
	}

	explicit operator int() const{
		return (int)(double)(*this);
	}

	explicit operator bool() const {
		if (this->nrValori > 0 && (double)(int)(*this) > 0) {
			return true;
		}
		else {
			return false;
		}
	}
};

int CardCadou::nrCadouri = 0;

int main() {

	double t[] = { 50.5,25.25 };
	CardCadou c("Iulia", t, 2);
	cout << c;

	c += 19.23;
	cout << "-------------";
	cout << "\nvaloare noua adaugata: ";
	cout << c;

	cout << "\na doua tranzactie: " << c[1];
	cout << "\nSuma este: " << double(c); //merge si double(c) si (double)c
	cout << "\ntotal: " << (int)c;

	//bool(c)
	if (c) {
		cout << "\nCard e activ! ";
	}

	//apelare setter
	c.setNrValori(1);
	cout<<"\nr de valori este: "<<c.getNrValori();
	return 0;
}