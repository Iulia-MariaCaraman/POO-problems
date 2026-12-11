#include<iostream>
#include<string>
#include<fstream>

using namespace std;

class Produs {
	const int id;
	string denumire = "-";
	int stoc = 0;
	float pret = 0.0f;
	int vanzari[30];
	int nrZile = 0;
	//nu face parte din ex
	static int contorId;

public:
	Produs(string denumire) :id(++contorId) {
		this->denumire = denumire;
	
			this->stoc = 0;
		
			this->pret =0;
	
			this->nrZile = 0;
		
		for (int i = 0; i < this->nrZile; i++) {
			this->vanzari[i] = 0;
		}
	}

	Produs(string denumire, int stoc, float pret, const int vanzari[], int nrZile) :id(++contorId) {
		this->denumire = denumire;
		if (stoc > 0) {
			this->stoc = stoc;
		}
		else {
			throw "Stocul e negativ!";
		}

		if (pret > 0) {
			this->pret = pret;
		}
		else {
			throw "Pretul este negativ!";
		}
		
		if (nrZile > 0){
			if (nrZile <= 30) {
				this->nrZile = nrZile;
			}
		}

		for (int i = 0; i < this->nrZile; i++) {
			this->vanzari[i] = vanzari[i];
		}
	}

	////NU E IN CERINTA dar facem si un get si set pt vector
	////setter

	//void setVanzari(int nrZile, int vanzari[]) {
	//	if (nrZile > 0 && nrZile <= 30) {
	//		this->nrZile = nrZile;

	//	}
	//	else {
	//		throw "\nNumar invalid de zile!";
	//	}

	//	for (int i = 0; i < this->nrZile; i++) {
	//		this->vanzari[i] = vanzari[i];
	//	}
	//}
	////getter

	//int* getVanzari() {
	//	return this->vanzari;
	//}

	//getter pt nr zile
	// 
	//void getNrZile(){
	//return this->nrZile;
	//}



	friend ostream& operator<<(ostream& out, const Produs& p) {
		out << "\nId ul: " << p.id;
		out << "\nNumele: " << p.denumire;
		out << "\nStoc: " << p.stoc;
		out << "\nNumarul de zile: " << p.nrZile;
		out << "\nVanzarile: ";
		if (p.nrZile == 0) {
			out << "nu exista";
		}
		else {
			for (int i = 0; i < p.nrZile; i++) {
				out << p.vanzari[i] << " ";
			}
		}
		out << endl;

		return out;
	}

	Produs& operator+=(int vanzareNoua){
		if (vanzareNoua > 0) {
			if (vanzareNoua <= this->stoc) {
				this->vanzari[this->nrZile] = vanzareNoua;
				this->nrZile++;
				this->stoc -= vanzareNoua;
			}
			else {
				cout << "Stoc insuficient! Vindem doar stocul disponibil: "<< this->stoc << endl;
					this->vanzari[this->nrZile] = this->stoc;
					this->nrZile++;
					this->stoc = 0;
			}
		}
		else {
			throw "\nIntroduceti o valoare pozitiva nenula! ";
		}
		return *this;

	}


	//am ales valoarea totala a stocului dispoinil = stoc*pret

	operator float() const{
		return this->stoc * this->pret;
    }


	//copy constructor de pus mereu indiferent de sb la test

	Produs(const Produs& p) :id(p.id) {
		this->denumire = p.denumire;
		this->stoc = p.stoc;
		this->pret = p.pret;
		this->nrZile = p.nrZile;
		for (int i = 0; i < p.nrZile; i++) {
			this->vanzari[i] = p.vanzari[i];
		}
	}


	//friend ca prima val din stanga e 10 si nu e din clasa
	//partea de 10+p1 din p2=10+p1

	friend Produs operator+(int suplimentare, const Produs& p) {
		Produs copie = p;
		if (suplimentare > 0) {
			copie.stoc += suplimentare;
		}
		else {
			cout << "\nNr invalid!";
		}
		return copie;
	}

	// partea de p2= din p2=10+p1 

	Produs& operator=(const Produs& p) {
		if (this != &p) {
			this->denumire = p.denumire;
			this->stoc = p.stoc;
			this->pret = p.pret;
			this->nrZile = p.nrZile;
			for (int i = 0; i < p.nrZile; i++) {
				this->vanzari[i] = p.vanzari[i];
			}
		}
		return *this;
	}

};

int Produs::contorId = 0;

int main() {

	//daca foloseam getter ul si setter ul:
	// 
	//int vanzari[]={2,6,1};
	//p1.setVanzari(3, vanzari);
	//int* vanzari=p1.getVanzari();
	//int nr=p1.getNrZile();

	//cout<<"\nVanzarile sunt: ";
	//for(int i=0i<nr;i++){
	//cout<<vanzari[i]<<" ";
	//}
	//}
	//cout<<endl;

	int v[] = { 5, 3, 8 };
	Produs p1("Pix", 100, 2.5, v, 3);
	Produs p2( "Caiet");
	cout << p1<< p2;
	p1 += 7;
	cout << p1;
	cout << "\nValoarea tptala a stocului disponibil: ";
	float valoare = p1;
	cout << valoare;
	p2 = 10 + p1;
	cout << p1 << p2;
	return 0;
}