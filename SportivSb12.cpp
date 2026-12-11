#include<iostream>
#include<string>
#include<fstream>

using namespace std;

class Sportiv {
	const int cod;
	string nume = " ";
	string proba = " ";
	float timpi[30];
	int nrCurse = 0;
	static int nrSportivi;

public: 
	Sportiv(string nume, string proba, float timpi[], int nrCurse) :cod(++nrSportivi) {
		if (nume.length() > 3) {
			this->nume = nume;
		}
		else {
			throw "Nume invalid";
		}

		this->proba = proba;
		if (nrCurse > 0 && nrCurse <= 30) {
			this->nrCurse=nrCurse;
		}
		else {
			throw "Nr invalid de curse!";
		}
		for (int i = 0; i < this->nrCurse; i++) {
			this->timpi[i] = timpi[i];
		}
	}

	Sportiv(float timp) :cod(++nrSportivi) {
		string nume = " ";
		string proba = " ";
		if (timp > 0.0f) {
			this->nrCurse = 1;
			this->timpi[0] = timp;
		}
		else {
			throw "Timp invalid!";
		}
	}

	Sportiv(const Sportiv& s) :cod(s.cod) {
		this->nume = s.nume;
		this->proba = s.proba;
		this->nrCurse = s.nrCurse;
		for (int i = 0; i < s.nrCurse; i++) {
			this->timpi[i] = s.timpi[i];
		}
	}

	Sportiv& operator=(const Sportiv& s) {
		if (this != &s) {
			this->nume = s.nume;
			this->proba = s.proba;
			this->nrCurse = s.nrCurse;
			for (int i = 0; i < s.nrCurse; i++) {
				this->timpi[i] = s.timpi[i];
			}
		}
		return *this;
	}

	friend ostream& operator<<(ostream& out, const Sportiv& s) {
		out << "\ncod: " << s.cod;
		out << "\nnume: " << s.nume;
		out << "\nproba" << s.proba;
		out << "\nnr curse: " << s.nrCurse;
		out << "\ncurse: ";
		for (int i = 0; i < s.nrCurse; i++) {
			out<< s.timpi[i]<<" ";
		}
		out << endl;
		return out;
	}

	Sportiv& operator--() {
		if (this->nrCurse > 0) {
			float min = this->timpi[0];
			for (int i = 0; i < this->nrCurse; i++) {
				if (min < this->timpi[i]) {
					min = this->timpi[i];
				}
			}
			int k = 0;
			for (int i = 0; i < this->nrCurse; i++) {

				if (this->timpi[i] != min) {
					this->timpi[k++] = this->timpi[i];
				}
			}
			this->nrCurse = k;
		}
		return *this;
	}

	//operator de cast pt a afisa o valoare reala pentru nr total de timpi

	explicit operator float() const {
		float sum = 0.0f;
		for (int i = 0; i < this->nrCurse; i++) {
			sum += this->timpi[i];
		}
		return sum;
	}

	//pentru s3=s1+s2 alegem sa creem un obiect nou punand toti timpii la un loc daca nu se depasesc parametrii dati

	Sportiv operator+(const Sportiv& s)const {
		if (this->nrCurse + s.nrCurse > 30) {
			throw "Cpacitate depasita";
		}
		else {
			//timpii din primu obiect 
			Sportiv copie = *this;
			copie.nrCurse = this->nrCurse + s.nrCurse;

			for (int i = 0; i < this->nrCurse; i++) {
				copie.timpi[i] = this->timpi[i];
			}
			//timpii din al doilea obiect coopiati de pe ultima poz a primului obiect
			for (int j = 0; j < s.nrCurse; j++) {
				copie.timpi[this->nrCurse + j] = s.timpi[j];
			}
			return copie;
		}


	}


	Sportiv operator+(float adaos) const {
		Sportiv copie = *this;
		if (adaos > 0.0f) {
			for (int i = 0; i < copie.nrCurse; i++) {
				copie.timpi[i] += adaos;
			}
		}
		return copie;
	}

};

int Sportiv::nrSportivi = 0;

int main(){

	float t[] = { 10.9,11.4,10.7,11.4,11.1 };

	Sportiv s1("Marin", "100m", t, 5);
	Sportiv s2 = 11.8f;

	cout << s1 << s2;

	--s1;
	cout << s1;

	float x = (float)s1;
	cout << "\nTotal timpi: " << x;

	Sportiv s3 = s1 + s2;
	cout << s3;
	cout << s1 + 0.5;
	return 0;
}