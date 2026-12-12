#include<iostream>
#include<string>
#include<fstream>

using namespace std;

class TrusaCosmetice {
	const int cod;
	static int nrTrusa;
	string proprietara = "-";
	float buget=0.0f;
	string produse[25];
	float preturi[25];
	int nrProduse = 0;

public: 
	TrusaCosmetice(string proprietara, float buget, string produse[], float preturi[], int nrProduse) :cod(++nrTrusa) {
		if (proprietara.length() > 3) {
			this->proprietara = proprietara;
		}
		else {
			throw "Nume prea scurt!";
		}
		if (buget > 0.0f) {
			this->buget = buget;
		}
		else {
			throw "Buget inexistent!";
		}

		if (nrProduse > 0&& nrProduse<=25) {
			this->nrProduse = nrProduse;
		}
		else {
			throw "Nr invalid de produse!";
		}
		for (int i = 0; i < this->nrProduse; i++) {
			this->produse[i] = produse[i];
			if (preturi[i] > 0.0f) {
				this->preturi[i] = preturi[i];
			}
			else {
				throw "Pret invalid!";
			}
		}
	}

	TrusaCosmetice(string proprietara, float buget) :cod(++nrTrusa) {
		if (proprietara.length() > 3) {
			this->proprietara = proprietara;
		}
		else {
			throw "Nume prea scurt!";
		}
		if (buget > 0.0f) {
			this->buget = buget;
		}
		else {
			throw "Buget inexistent!";
		}
	}

	TrusaCosmetice(const TrusaCosmetice& t) :cod(t.cod) {
		this->proprietara = t.proprietara;
		this->buget = t.buget;
		this->nrProduse = t.nrProduse;
		for (int i = 0; i < t.nrProduse; i++) {
			this->preturi[i] = t.preturi[i];
		}
		for (int i = 0; i < t.nrProduse; i++) {
			this->produse[i] = t.produse[i];
		}
	}

	TrusaCosmetice& operator=(const TrusaCosmetice& t) {
		if (this != &t) {
			this->proprietara = t.proprietara;
			this->buget = t.buget;
			this->nrProduse = t.nrProduse;
			for (int i = 0; i < t.nrProduse; i++) {
				this->preturi[i] = t.preturi[i];
				this->produse[i] = t.produse[i];
			}
		}
		return *this;
	}

	friend ostream& operator<<(ostream& out, const TrusaCosmetice& t) {
		out << "\nCod trusa: " << t.cod;
		out << "\nProprietar: " << t.proprietara;
		out << "\nBuget ramas: " << t.buget;
		out << "\nNr produse: " << t.nrProduse;
		out << "\nProduse: ";
		for (int i = 0; i < t.nrProduse; i++) {
			out << t.produse[i] << " cu pretul " << t.preturi[i] << " ";
		}
		out << endl;
		return out;
	}

	friend istream& operator>>(istream& in, TrusaCosmetice& t) {
		cout << "\nProprietara: ";
		in >> t.proprietara;
		cout << "\nBuget: ";
		in >> t.buget;
		cout << "\nNr produse: ";
		int nr;
		in >> nr;

		if (nr > 0 && nr <= 25) {
			t.nrProduse = nr;
			cout << "\nProdusele sunt: ";
			for (int i = 0; i < t.nrProduse; i++) {
				getline(in >> ws, t.produse[i]);
			}
			cout << "\nPreturile sunt: ";
			for (int i = 0; i < t.nrProduse; i++) {
				in >> t.preturi[i];
				if (t.preturi[i] <= 0.0f) {
					throw "Pret invalid!";
				}
			}
		}
		else {
			throw "Nr invalid";
		}

		return in;
	}

	TrusaCosmetice& operator-=(string text) {
		int k = 0;
		for (int i = 0; i < this->nrProduse; i++) {
			int poz = this->produse[i].find(text);
			if (poz == -1) {
				this->produse[k] = this->produse[i];
				this->preturi[k] = this->preturi[i];
				k++;
			}
		
		}
		this->nrProduse = k;
		return *this;
	}

	float operator[](string text)const {
		for (int i = 0; i < this->nrProduse; i++) {
			if (this->produse[i] == text) {
				return this->preturi[i];
			}
		}
		return -1.0f;
	}

	//pre incrementare buget

	TrusaCosmetice& operator++() {
		this->buget += 20.5f;
		return *this;
	}

	//post

	TrusaCosmetice operator++(int) {
		TrusaCosmetice copie = *this;
		this->buget += 20.5f;
		return copie;
	}

	bool operator==(const TrusaCosmetice& t) const{
		if (this->nrProduse == t.nrProduse && this->buget == t.buget) {
			return true;
		}
		else {
			return false;
		}
	}

	bool operator!=(const TrusaCosmetice& t) const {
		return !(*this == t);
	}

	bool operator()(string text) const{
		for (int i = 0; i < this->nrProduse; i++) {
			int poz = this->produse[i].find(text);
			if (poz != -1) {
				return true;
			}
		}
		return false;
	}

	explicit operator bool()const {
		if (this->buget > 0 && this->nrProduse >= 1) {
			return true;
		}
		else {
			return false;
		}
	}

};

int TrusaCosmetice::nrTrusa = 0;

int main() {
	string prod[] = { "Creion de ochi","Rimel","Creion de buze" };
	float preturi[] = { 45.5,67.8,30.9 };
	TrusaCosmetice t1("Maria", 1000);
	TrusaCosmetice t2("Iulia", 2500, prod, preturi, 3);

	cout << t2;
	cin >> t1;
	cout << t1;

	t1 -= "Ruj";
	cout << t1;

	cout << "\nPretul produsului cu denumirea Balsam buze este: " << t1["Balsam buze"];

	cout << "\nModificam bugetul: ";
	TrusaCosmetice t3 = ++t1;
	t1++;
	TrusaCosmetice t4 = t1;
	cout << t3 << t4;

	if (t1 == t2) {
		cout << "\nsunt egale";
	}
	else {
		cout << "\nnu sunt";
	}

	if (t1 != t2) {
		cout << "\nnu sunt egale";
	}
	else {
		cout << "\n sunt";
	}

	if (t1("Luciu")) {
		cout << "\nExista luciu";
	}
	else {
		cout << "\nnu exista luciu";
	}

	if ((bool)t1) {
		cout << "\nTrusa are un produs cel putin si bugetul nenul pozitiv";
	}

	return 0;
}