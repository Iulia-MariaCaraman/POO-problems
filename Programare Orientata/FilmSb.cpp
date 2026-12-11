#include<iostream>
#include<string>
#include<fstream>

using namespace std;

class Film {
	string titlu = "-";
	string parti[10];
	int nrParti = 0;
	const int codFilm;
	static int nrFilme;
	int durataMin = 0;

public:

	Film(string titlu, string parti[], int nrParti, int durataMin) :codFilm(++nrFilme) {

		this->titlu = titlu;

		if (nrParti > 0 && nrParti <= 10) {
			this->nrParti = nrParti;
		}
		else {
			throw "Nr invalid! ";
		}
		for (int i = 0; i < this->nrParti; i++) {

			this->parti[i] = parti[i];
		}

		if (durataMin > 0) {
			this->durataMin = durataMin;
		}

	}

	void setParti(int nrParti, string parti[]) {
		if (nrParti > 0 && nrParti <= 10) {
			this->nrParti = nrParti;
		}
		else {
			throw "Nr invalid!";
		}

		for (int i = 0; i < this->nrParti; i++) {

			this->parti[i] = parti[i];
		}
	}

	string* getParti() {
		return this->parti;
	}

	friend ostream& operator<<(ostream& out, const Film& f) {
		out << "\nCod film: " << f.codFilm;
		out << "\nTitlu: " << f.titlu;
		out << "\nNr parti: " << f.nrParti;
		out << "\nPartile: ";
		for (int i = 0; i < f.nrParti; i++) {
			out << f.parti[i] << " ";
		}

		out << "\nDurata: " << f.durataMin;

		return out;
	}

	friend istream& operator>>(istream& in, Film& f) {

		cout << "\nTitlu: ";
		in >> f.titlu;

		cout << "\nNr parti: ";
		int nr;
		in >> nr;
		if (nr > 0 && nr <= 10) {
			f.nrParti = nr;

			for (int i = 0; i < nr; i++) {
				in >> f.parti[i];
			}
		}
		else {
			throw "Numar invalid de parti ";
		}
		cout << "\nDurata: ";
		in >> f.durataMin;

		return in;
	}

	//copyconstructor 

	Film(const Film& f) :codFilm(f.nrFilme) {

		this->titlu = f.titlu;
		this->durataMin = f.durataMin;
		this->nrParti = f.nrParti;

		for (int i = 0; i < f.nrParti; i++) {
			this->parti[i] = f.parti[i];
		}

	}

	Film& operator++() {
		if (this->nrParti < 10) {
			this->parti[this->nrParti] = "Parte Noua";
			this->nrParti++;
		}
		return *this;
	}

	Film operator++(int) {
		Film copie = *this;
		if (this->nrParti < 10) {
			this->parti[this->nrParti] = "Parte Noua";
			this->nrParti++;
		}
		return copie;
	}

	void operator()(string spectator) {
		cout << spectator << " " << "vizioneaza filmul " << this->titlu << endl;
	}


};

int Film::nrFilme = 0;

int main() {

	string parti[] = { "Prima","Adoua","Atreia" };
	Film f("Interstelar", parti, 3, 90);
	cout << f;

	cout << "\n--------";
	cout << "\nValori de la noi: ";
	cin >> f;
	cout << f;

	cout << "\n--------";
	++f;
	cout << f;

	cout << "\n--------";
	cout << f++;
	cout << f;

	cout << "\n--------";
	cout << endl;
	f("Iulia");

	return 0;
}
