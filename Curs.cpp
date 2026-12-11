#include<iostream>
#include<string>
#include<fstream>


using namespace std;

class Curs {
	const int cod;
	string denumire="-";
	float taxa=0.0f;
	string studenti[30];
	int nrStudenti=0;

public:

	Curs(int cod,string denumire) :cod(cod) {
		this->denumire = denumire;
		
	}

	Curs(int cod, string denumire, float taxa, string studenti[], int nrStudenti) :cod(cod) {
		this->denumire = denumire;
		if (taxa > 0.0f) {
			this->taxa = taxa;
		}
		else {
			throw "Taxa invalida! ";
		}

		if (nrStudenti > 0 && nrStudenti <= 30) {
			this->nrStudenti = nrStudenti;
		}
		else {
			throw "Nr invalid de studenti!";
		}

		for (int i = 0; i < this->nrStudenti; i++) {
			this->studenti[i] = studenti[i];
		}
	}

	friend ostream& operator<<(ostream& out, const Curs& c) {
		out << "\ncod: " << c.cod;
		out << "\ndenumire curs: " << c.denumire;
		out << "\ntaxa: " << c.taxa;
		out << "\nnr studenti: " << c.nrStudenti;
		out << "\nstudentii: ";
		for (int i = 0; i < c.nrStudenti; i++) {
			out << c.studenti[i]<<" ";
		}
		out << endl;
		return out;
	}

	//copyconstructor si operator = sa nu crape la id diferit+ne trb dupa la cast in main

	Curs(const Curs& c):cod(c.cod) {
		this->denumire = c.denumire;
		this->taxa = c.taxa;
		this->nrStudenti = c.nrStudenti;
		for (int i = 0; i < c.nrStudenti; i++) {
			this->studenti[i] = c.studenti[i];
		}
	
	}

	Curs& operator=(const Curs& c) {
		if (this != &c) {
			this->denumire = c.denumire;
			this->taxa = c.taxa;
			this->nrStudenti = c.nrStudenti;
			for (int i = 0; i < c.nrStudenti; i++) {
				this->studenti[i] = c.studenti[i];
			}
		}
		return *this;
	}

	//operator -=

	Curs& operator-=(string continut) {
		int cnt = 0;
		for (int i = 0; i < this->nrStudenti; i++) {
			//cautam continut in numele studentului

			int gasit = this->studenti[i].find(continut);

			if (gasit == -1) //nu a gasit mihai deci pastram 
			{
				this->studenti[cnt++] = this->studenti[i];
			}
			
		}
		this->nrStudenti = cnt;
		return *this;
	}

	//primul operator va returna taxa in valoare intreaga in loc de val reala si al doilea va returna venitul total= taxa * nr studenti in val reala

	operator int()const {
		return this->taxa;
	}

	explicit operator float() const {
		return this->taxa * this->nrStudenti;
	}

	string operator[](int index) const{
		if (index < 0 || index >= this->nrStudenti) {
			throw "Index invalid!";
		}
		else {
			return this->studenti[index];
		}
	}

	//verificam daca un curs are suficienti studenti pt a fi tinut adica >1 student

	bool operator>(int prag)const {
		if (prag > 0) {
			if (this->nrStudenti > prag) {
				return true;
			}
			else {
				return false;
			}
		}
		else {
			throw "Prag invalid!";
		}
	}
};


int main() {

	string st[] = { "Ana","Mihai Pop","Ioana","Mihai" };
	Curs c1(7, "POO", 350, st, 4);
	Curs c2(8, "Baze de date");

	cout << c1 << c2;

	c1 -= "Mihai";
	cout << c1;

	int n = c1;
	float venit = (float)c1;

	cout << "\nTaxa in valoare reala: " << n;
	cout << "\nVenitul generat de curs: " << venit;

	cout <<"\nNumele celui de al doilea student este: "<< c1[1];

	if (c1 > 1) {
		cout << "\nCursul c1 are suficienti studenti";
		
	}
	cout << c1;
	return 0;
}