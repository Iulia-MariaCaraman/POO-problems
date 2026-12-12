#include<iostream>
#include<fstream>
#include<string>

using namespace std;

class CardTransport {
	const int id;
	static int nrCarduri;
	string titular = "-";
	float sold = 0.0f;
	float calatorii[20];
	int nrCalatorii = 0;

public:

	CardTransport(string titular, float sold, float calatorii[], int nrCalatorii) :id(++nrCarduri) {
		this->titular = titular;
		this->sold = sold;
		if (nrCalatorii > 0 && nrCalatorii <= 20) {
			this->nrCalatorii = nrCalatorii;
		}
		else {
			throw "Nr invalid de calatorii!";
		}
		for (int i = 0; i < this->nrCalatorii; i++) {
			this->calatorii[i] = calatorii[i];
		}
	}

	CardTransport(const CardTransport& c):id(c.id) {
		this->titular = c.titular;
		this->sold = c.sold;
		this->nrCalatorii = c.nrCalatorii;
		for (int i = 0; i < c.nrCalatorii; i++) {
			this->calatorii[i] = c.calatorii[i];
		}
	}

	CardTransport& operator=(const CardTransport& c) {
		if (this != &c) {
			this->titular = c.titular;
			this->sold = c.sold;
			this->nrCalatorii = c.nrCalatorii;
			for (int i = 0; i < c.nrCalatorii; i++) {
				this->calatorii[i] = c.calatorii[i];
			}
		}
		return *this;
	}

	friend ostream& operator<<(ostream& out, const CardTransport& c) {
		out << "\nCod card: " << c.id;
		out << "\nTitular: " << c.titular;
		out << "\nSold: " << c.sold;
		out << "\nNr calatorii: " << c.nrCalatorii;
		out << "\nCalatorii: ";
		for (int i = 0; i < c.nrCalatorii; i++) {
			out << c.calatorii[i] << " ";
		}
		out << endl;
		return out;
	}

	CardTransport(string titular) :id(++nrCarduri) {
		this->titular = titular;
	}

	void setSold(float soldNou) {
		if (soldNou > 0) {
			this->sold = soldNou;
		}
		else {
			throw "Sold invalid!";
		}
	}

	float getSold() {
		return this->sold;
	}

	void setCalatorii(int nrCalatorii, float calatorii[]) {
		if (nrCalatorii > 0 && nrCalatorii <= 20) {
			this->nrCalatorii = nrCalatorii;

			for (int i = 0; i < this->nrCalatorii; i++) {
				this->calatorii[i] = calatorii[i];
			}
		}
		else {
			throw "Nr calatorii invalid!";
		}
	}

	float* getCalatorii() {
		return this->calatorii;
	}

	//sold+suma

	CardTransport operator+(float suma)const {
		CardTransport copie = *this;
		if (suma > 0.0f) {
			copie.sold += suma;
		}

		return copie;
	}

	//suma+sold care necesita friend;

	friend CardTransport operator+(float suma, const CardTransport& c) {
		CardTransport copie = c;
		if (suma > 0.0f) {
			copie.sold += suma;
		}
		return copie;
	}

	//suma totala=c1+c2

	float operator+(const CardTransport& c) const {
		return this->sold + c.sold;
	}

	bool operator!() const{
		if (this->sold == 0) {
			return true;
		}
		else {
			return false;
		}
	}

	bool operator>(const CardTransport& c)const {
		if (this->sold > c.sold) {
			return true;
		}
		else{
			return false;
		}
	}

	bool operator==(const CardTransport& c)const {
		if (this->titular != c.titular&& this->nrCalatorii != c.nrCalatorii) {
			return false;
		}
		else {
			return true;
		}
	}

	bool operator!=(const CardTransport& c)const {
		return !(*this == c);
	}

	operator int()const {
		return this->sold;
	}

	explicit operator float()const {
		return this->sold;
	}

	float operator[](int index)const {
		if (index < 0 || index >= this->nrCalatorii) {
			throw "index invalid!";
		}
		else {
			return this->calatorii[index];
		}
	}

	//inregistram o calatorie noua(costul ei) in obiectul original daca incape si daca soldul e mai mare decat costul total si scade costul din sold

	CardTransport& operator+=(float nou) {
		if (nou > 0.0f){
			if (this->nrCalatorii < 20 && nou<this->sold) {
				this->calatorii[this->nrCalatorii] = nou;
				this->nrCalatorii++;
				this->sold -= nou;
			}
			else {
				throw "Nu se pot efectua noi calatorii!";
			}
		}
		else {
			throw "Calatorie noua invalida!";
		}
		return *this;
	}

};

int CardTransport::nrCarduri = 0;
int main() {

	float cost1[]{ 3.05,4.5,5.0 };
	CardTransport c1("Iulia");
	CardTransport c2("Maria", 100.4f, cost1, 3);

	cout << c1 << c2;

	cout << "\nSetam sold pt Iulia: ";
	c1.setSold(200);
	cout << c1.getSold();

	cout << "\nSetam calatoriile pt Iulia: ";
	float cost2[] = { 4.7,7.0,3.2 };
	c1.setCalatorii(3, cost2);
	float* c3 = c1.getCalatorii();
	for (int i = 0; i < 3; i++) {
		cout << c3[i] << " ";
	}
	cout << endl;

	if (!c1) {
		cout << "\nIulia are sold 0 deocamdata.";
	}
	else {
		cout << "\nIulia are soldul diferit de 0 acum.";
	}
	
	c1 = 20.0f + c1;
	c1 = c1 + 4.0f;
	cout << c1;
	c1 += 3.0f;

	cout << c1 << c2;

	float sumaTotala = c1 + c2;
	cout << "\nSuma totala: " << sumaTotala;

	if (c1 > c2) {
		cout << "\nIulia > Maria";
	}
	else {
		cout << "\nMaria> Iulia";
	}

	cout << "\nSold: " << (float)c2;
	cout << "\nSold valoare intreaga: " << (int)c2;
	cout << "\nValoare celei de a doua calatoriei a Mariei este: " << c2[1];



	return 0;
}