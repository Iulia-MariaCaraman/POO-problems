#include<iostream>
#include<string>
#include<fstream>

using namespace std;

class ContEconomii {
	const int cod;
	static int nrConturi;
	string titular;
	double dobandaAnuala;
	double depuneri[12];
	int nrDepuneri;

public:

	ContEconomii(string titular, double dobandaAnuala, double depuneri[], int nrDepuneri) :cod(++nrConturi) {

		this->titular = titular;
		if (dobandaAnuala >= 0) {
			this->dobandaAnuala = dobandaAnuala;
		}
		else {
			throw "Dobanda invalida! ";
		}

		if (nrDepuneri >= 1 && nrDepuneri <= 12) {
			this->nrDepuneri = nrDepuneri;
		}
		else {
			throw "Numar invalid! ";
		}

		for (int i = 0; i < this->nrDepuneri; i++) {
			this->depuneri[i] = depuneri[i];
		}


	}


	ContEconomii(const ContEconomii& c) :cod(c.cod) {
		this->titular = c.titular;
	
			this->dobandaAnuala = c.dobandaAnuala;
	
			this->nrDepuneri = c.nrDepuneri;
	

		for (int i = 0; i < c.nrDepuneri; i++) {
			this->depuneri[i] = c.depuneri[i];
		}
	}

	ContEconomii& operator=(const ContEconomii& c) {
		if (this != &c) {
			this->titular = c.titular;

			this->dobandaAnuala = c.dobandaAnuala;
			this->nrDepuneri = c.nrDepuneri;

			for (int i = 0; i < c.nrDepuneri; i++) {
				this->depuneri[i] = c.depuneri[i];
			}
	
		}
		return *this;
	}

	void setDobandaAnuala(double dobandaNoua) {
		if (dobandaNoua >= 0) {
			this->dobandaAnuala = dobandaNoua;
		}
		else {
			throw "Dobanda invalida! ";
		}
	}


	double getDobandaAnuala() const {
		return this->dobandaAnuala;
	}

	friend ostream& operator<<(ostream& out, const ContEconomii& c) {
		out << "\nCod: " << c.cod;
		out << "\nTitular: " << c.titular;
		out << "\nDobanda: " << c.dobandaAnuala;
		out << "\nNr depuneri: " << c.nrDepuneri;
		out << "\nDepunerile: ";
		for (int i = 0; i < c.nrDepuneri; i++) {
			out << c.depuneri[i] << " ";
		}

		out << endl;
		return out;
	}

	ContEconomii& operator-=(int pragMinim) {
		if (pragMinim > 0) {
			int k = 0;
			for (int i = 0; i < this->nrDepuneri; i++) {
				if (this->depuneri[i] >= pragMinim) {
					this->depuneri[k++] = this->depuneri[i];
				}
			}
			this->nrDepuneri = k;
		}
		else {
			throw "Prag invalid! ";
		}
		return *this;
	}

	double operator[](int index) const {
		if (index<0 || index>=this->nrDepuneri) {
			throw "Index invalid";
		}
		else {
			return this->depuneri[index];
		}
	}
 

	//ca sa compari un c si c2 pt primul ai THIS->obiect iar pt al doilea ai C.obiect!!!!!!!

	bool operator>(const ContEconomii& c) const {
		double suma1 = 0.0;
		for (int i = 0; i < this->nrDepuneri; i++) {
			suma1 += this->depuneri[i];
		}

		double suma2 = 0.0;
		for (int i = 0; i < c.nrDepuneri; i++) {
			suma2 += c.depuneri[i];
		}

		if (suma1 > suma2) {
			return true;
		}
		else {
			return false;
		}
	}

	ContEconomii operator++(int) {
		ContEconomii copie = *this;
		this->dobandaAnuala=this->dobandaAnuala+0.01; 
		return copie;

	}

    explicit operator double() const {
		double suma = 0.0;
		for (int i = 0; i < this->nrDepuneri; i++) {
			suma += this->depuneri[i];
		}
		return suma;
	}


	explicit operator bool() const {
		if (this->nrDepuneri > 0 && (double)(*this) > 0) {
			return true;
		}
		else {
			return false;
		}
	}

	void operator()(string nume) {
		cout << "\nObiectivul " << nume << " " << "are titularul si suma stransa " << this->titular << ", " << (double)(*this);
		cout << endl;
	}

};

int ContEconomii::nrConturi = 0;

int main() {

	double depuneri[] = { 50.0,70.7,45.0 };
	double depuneri2[] = { 100.0,45.8,70.9 };
	ContEconomii c("Iulia", 180.0, depuneri, 3);
	ContEconomii c2("Maria", 200.0, depuneri2, 3);
	cout << c<<c2;

	cout << "\nComaparam din punct de vedere al sumei doua contur: ";

	if (c > c2) {
		cout << "\nPrimul cont are mai multi bani decat al doilea";

	}
	else {
		cout << "\nAl doilea cont are mai multi bani decat primul";
	}

	c.setDobandaAnuala(199.5);
	cout<<"\nDobanda anuala schimbata este: "<<c.getDobandaAnuala();

	cout << c;

	//ContEconomii cc = c;
	cout << "\nValorile peste pragul impus: ";
	c -= 50.0;

	//cout << cc;
	cout << c;
	cout << "\n----------";

	c++;
	cout << "\n---------";
	cout << c;

	cout << "\nSuma este: " << (double)c;

	if (c) {
		c("vacanta");
	}

	return 0;
}