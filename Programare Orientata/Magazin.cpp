#include<iostream>
#include<string>
#include<fstream>

using namespace std;

class BonCumparaturi {
	const int bon;
	static int nrBonuri;
	string magazin = "-";
	float preturi[15];
	int nrProduse = 0;

public:


	class BonCumparaturi(string magazin, float preturi[], int nrProduse) :bon(++nrBonuri) {
		this->magazin = magazin;
		if (nrProduse > 0 && nrProduse <= 15) {
			this->nrProduse = nrProduse;
		}
		else {
			throw "Nr invalid de produse! ";
		}
		for (int i = 0; i < this->nrProduse; i++) {
			this->preturi[i] = preturi[i];
		}
	}


	BonCumparaturi(const BonCumparaturi& b) : bon(b.bon) {
		this->magazin = b.magazin;
		this->nrProduse = b.nrProduse;
		for (int i = 0; i < b.nrProduse; i++) {
			this->preturi[i] = b.preturi[i];
		}

	}

	BonCumparaturi& operator=(const BonCumparaturi& b){
		if (this != &b) {
			this->magazin = b.magazin;
			this->nrProduse = b.nrProduse;
			for (int i = 0; i < b.nrProduse; i++) {
				this->preturi[i] = b.preturi[i];
			}
			
		}
		return *this;
	}

	friend ostream& operator<<(ostream& out, const BonCumparaturi& b) {
		out << b.magazin << " " << b.nrProduse << endl;
		for (int i = 0; i < b.nrProduse; i++) {
			out << b.preturi[i] << " ";
		}
		out << endl;
		return out;
	}

	friend istream& operator>>(istream& in, BonCumparaturi& b) {
		cout << "\nNumele: ";
		in >> b.magazin;

		cout << "\nnr produse: ";
		int nr;
		in >> nr;

		if (nr > 0 && nr <= 15) {
			b.nrProduse = nr;

			cout << "\npreturile: ";

			for (int i = 0; i < nr; i++) {
				in >>b.preturi[i];
			}
		}
		else {
			throw "Nr invalid! ";
		}
		return in;
	}

	bool operator==(const BonCumparaturi& b) const {
		if (this->magazin != b.magazin) {
			return false;

		}

		if (this->nrProduse != b.nrProduse) {
			return false;
		}
		
		for (int i = 0; i < this->nrProduse; i++) {
			if (this->preturi[i] != b.preturi[i]) {
				return false;
			}
		}
		return true;
	}

};

int BonCumparaturi::nrBonuri = 0;

int main() {

	float p1[] = { 10.0f,2.5f,32.0f };
	float p2[] = { 7.7f,7.1f,7.6f };

	BonCumparaturi b1("Carrefour", p1, 3);
	BonCumparaturi b2("Profi", p2, 3);


	cout << b1 << b2;

	cin >> b1;
	cout << b1;

	if (b1 == b2) {
		cout << "\nSunt lfl ";
	}
	else {
		cout << "\nDDIFF";
	}




	return 0;
}
	