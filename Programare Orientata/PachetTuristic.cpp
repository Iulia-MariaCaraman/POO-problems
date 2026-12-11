#include<iostream>
#include<string>
#include<fstream>

using namespace std;

class PachetTuristic{

	string destinatie;
	double pretZi;
	const int codPachet;
	static int nrPachete;
	string excursii[10];
	int nrExcursii;

public:

	PachetTuristic(string destinatie, double pretZi, string excursii[], int nrExcursii) :codPachet(++nrPachete) {

		this->destinatie = destinatie;

		if (pretZi > 0) {
			this->pretZi = pretZi;
		}
		else{
				throw "Pret invalid! ";
		}

		if (nrExcursii > 0 && nrExcursii <= 10) {
			this->nrExcursii = nrExcursii;
		}
		else {
			throw "Nr invalid pt excursii! ";
		}

		for (int i = 0; i < this->nrExcursii; i++) {
			this->excursii[i] = excursii[i];
		}
	}

	PachetTuristic(const PachetTuristic& p):codPachet(p.codPachet) {
		
		this->destinatie = p.destinatie;
		this->pretZi = p.pretZi;
	
			this->nrExcursii = p.nrExcursii;
			for (int i = 0; i < p.nrExcursii; i++) {
				this->excursii[i] = p.excursii[i];
			}
	}

	//& pt ca returnam *this si primim ca parametru ce trb sa copiem

	PachetTuristic& operator=(const PachetTuristic& p) {
		if (this != &p) {
			this->destinatie = p.destinatie;
			this->pretZi = p.pretZi;
			this->nrExcursii = p.nrExcursii;

			for (int i = 0; i < p.nrExcursii; i++) {
				this->excursii[i] = p.excursii[i];
			}
		}
		return *this;
	}

	friend ostream& operator<<(ostream& out, const PachetTuristic& p) {
		out << "\nCod pachet: " << p.codPachet;
		out << "\nDestinatie: " << p.destinatie;
		out << "\nPret pe zi: " << p.pretZi;
		out << "\nNr excursii: " << p.nrExcursii;
		out << "\nExcursii: ";
		for (int i = 0; i < p.nrExcursii; i++) {
			out << p.excursii[i] << " ";
		}
		out << endl;
		return out;
	}

	PachetTuristic& operator+=(string excursie) {
		if (this->nrExcursii < 10) {
			this->excursii[this->nrExcursii] = excursie;
			this->nrExcursii++;
		}
		else {
			throw "S a atins limita ";
		}
		return *this;
	}

	friend PachetTuristic operator+(int valoare, const PachetTuristic& p) {
		PachetTuristic copie = p;
		if (valoare > 0) {
			copie.pretZi += valoare;
		}
		else {
			throw "Valoare invalida ";
		}
		return copie;
	}


	//pentru operator[] avem in fata tipul a ce intoarce!!!! string,int,double

	string operator[](int index) const {
		if (index<0 && index>this->nrExcursii) {
			throw "Index invalid! ";
		}
		else {
			return this->excursii[index];
		}
	}

	explicit operator double() const {
		return this->pretZi * this->nrExcursii;
	}

	explicit operator bool() const {
		if (this->nrExcursii > 0&& this->pretZi>0) {
			return true;
		}
		else {
			return false;
		}
	}

	void setNrExcursii(int nrExcursii) {
		if (nrExcursii > 0&& nrExcursii<=10) {
			this->nrExcursii = nrExcursii;
		}else{
			throw "Nr invalid ";
		}
	}

	int getNrExcursii() {
		return this->nrExcursii;
	}
};


int PachetTuristic::nrPachete = 0;


int main() {

	string ex[] = { "BRAILA","GALATI" };
	PachetTuristic p("RO", 120.0, ex, 2);

	cout << p;

	p += "Croaziera";
	cout << p;

	PachetTuristic p2 = p;
	p2 = 30.0 + p;
	cout << p2;

	cout << "Prima excursie: " << p[0] << endl;
	cout << "Valoare estimata: " << double(p) << endl;


	if (p) {
		cout << "Pachetul este activ!" << endl;
	}

	p.setNrExcursii(2);
	cout << "Nr excursii actualizat: " << p.getNrExcursii() << endl;

	return 0;
}