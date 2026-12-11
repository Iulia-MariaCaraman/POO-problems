#include<iostream>
#include<string>
using namespace std;

const int maxLuni = 12;

class Angajat {
	const int cod;
	string nume;
	float salariu;
	int oreSuplimentare[maxLuni];
	int nrLuni;

public:

	Angajat(int cod, string nume, float salariu) :cod(cod) {
		this->nume = nume;
		if (salariu > 0) {
			this->salariu = salariu;
		}
		else {
			this->salariu = 0.0f;
		}
		this->nrLuni = 0;

		for (int i = 0; i < maxLuni; i++) {
			this->oreSuplimentare[i] = 0;
		}
	}

	Angajat(int cod, string nume, float salariu, const int* oreSuplimentare, int nrLuni) : cod(cod) {
		this->nume = nume;
		if (salariu > 0) {
			this->salariu = salariu;
		}
		else {
			this->salariu = 0.0f;
		}
		this->nrLuni = 0;

		for (int i = 0; i < maxLuni; i++) {
			this->oreSuplimentare[i] = 0;
		}

		if (oreSuplimentare != nullptr && nrLuni > 0) {
			if (nrLuni <= maxLuni) {
				this->nrLuni = nrLuni;
			}
			else {
				this->nrLuni = maxLuni;
			}

			for (int i = 0; i < this->nrLuni; i++) {
				if (oreSuplimentare[i] >= 0) {
					this->oreSuplimentare[i] = oreSuplimentare[i];
				}
				else {
					this->oreSuplimentare[i] = 0;
				}
			}
		}

	}

	friend ostream& operator<<(ostream& out, const Angajat& a) {
		out << "\nCod: " << a.cod;
		out << "\nNume:  " << a.nume;
		out << "\nsalariu: " << a.salariu;
		out << "\nnrluni: " << a.nrLuni;
		out << "\nore suplimentare: ";

		if (a.nrLuni == 0) {
			out << "-";
		}
		else {
			for (int i = 0; i < a.nrLuni; i++) {
				out << a.oreSuplimentare[i] << " ";
			}
		}
		return out;
	}

	Angajat& operator-=(int pragOre) {
		int k = 0;
		for (int i = 0; i < this->nrLuni; i++) {
			if (this->oreSuplimentare[i] >= pragOre) {
				this->oreSuplimentare[k] = this->oreSuplimentare[i];
				k++;
			}
		}
		this->nrLuni = k;
	return *this;
 }

	bool operator>(const Angajat& a) const {
		int suma = 0;
		for (int i = 0; i < this->nrLuni; i++) {
			suma += this->oreSuplimentare[i];
		}

		int sumaA = 0;
		for (int i = 0; i < a.nrLuni; i++) {
			sumaA += a.oreSuplimentare[i];
		}

		if (suma > sumaA) {
			return true;
		}
		else {
			return false;
		}
	}

	
	Angajat(const Angajat& a) : cod(a.cod) {
		this->nume = a.nume;
		this->salariu = a.salariu;
		this->nrLuni = a.nrLuni;
		for (int i = 0; i < this->nrLuni; i++) {
			this->oreSuplimentare[i] = a.oreSuplimentare[i];
		}
	}


	Angajat& operator=(const Angajat& a) {
		if (this != &a) {
			this->nume = a.nume;
			this->salariu = a.salariu;
			this->nrLuni = a.nrLuni;
			for (int i = 0; i < this->nrLuni; i++) {
				this->oreSuplimentare[i] = a.oreSuplimentare[i];
			}
		}
		return *this;
	}


	Angajat operator++(int) {
		Angajat copie = *this;

		if (this->salariu > 0) {
			this->salariu = this->salariu + this->salariu * 0.1f;
		}

		return copie;
	}
};


int main(){

	int ore[] = { 10, 0, 6, 12 };
	Angajat a1(120, "Costachescu", 12000, ore, 4);

	Angajat a2(121, "Ionescu", 9000);
	cout << a1 << a2;

	a1 -= 5;

	cout << a1;

	if (a1 > a2) //criteriul de comparatie se va alege si justifica
		cout << "\nAngajatul a1 este mai valoros pentru companie";

	a2 = a1++; //cresterea cu 10% a salariului anual
	cout << a1 << a2;

	return 0;
}