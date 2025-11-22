#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
using namespace std;

class CartelaTransport {
private:
	const string serieCartela;
	string numePosesor;
	char* producatorCartela;
	int nrZileUtilizare; //numărul total de zile de când utilizatorul folosește cartela
	float sumaPortofel; //cantitatea de bani rămasă pe cartelă
	int nrCalatorii; //numarul de calatorii efectuate de utilizator
	float* valoriCalatorii; //valorile fiecărei călătorii efectuate
	static float valoareMinCalatorie;

public:

	//constructori
	CartelaTransport() :serieCartela("0") {
		numePosesor = "Necunoscut";
		producatorCartela = nullptr;
		nrZileUtilizare = 0;
		sumaPortofel = 0.00;
		nrCalatorii = 0;
		valoriCalatorii = nullptr;
	}

	CartelaTransport(string numePosesor, float sumaPortofel, int nrCalatorii, float* valoriCalatorii) :serieCartela("0") {
		this->numePosesor = numePosesor;
		producatorCartela = nullptr;
		nrZileUtilizare = 0;
		if (sumaPortofel < 0) {
			cout << "Suma nu poate fi negativa, se va atribui valoarea default" << endl;
			sumaPortofel = 0.00;
		}
		else {
			this->sumaPortofel = sumaPortofel;
		}
		if (nrCalatorii < 0) {
			cout << "Numarul de calatorii nu poate fi negativ, se va atribui 0" << endl;
			nrCalatorii = 0;
		}
		else {
			this->nrCalatorii = nrCalatorii;
		}
		if (valoriCalatorii != nullptr) {
			this->valoriCalatorii = new float[nrCalatorii];
			for (int i = 0; i < nrCalatorii; i++) {
				this->valoriCalatorii[i] = valoriCalatorii[i];
			}
		}
		else {
			valoriCalatorii = nullptr;
		}
	}

	CartelaTransport(const CartelaTransport& c) :serieCartela("0") {
		this->numePosesor = c.numePosesor;
		this->producatorCartela = new char[strlen(c.producatorCartela) + 1];
		strcpy_s(this->producatorCartela, strlen(c.producatorCartela) + 1, c.producatorCartela);
		this->nrZileUtilizare = c.nrZileUtilizare;
		this->sumaPortofel = c.sumaPortofel;
		this->nrCalatorii = c.nrCalatorii;
		if (c.valoriCalatorii != nullptr) {
			this->valoriCalatorii = new float[c.nrCalatorii];
			for (int i = 0; i < c.nrCalatorii; i++) {
				this->valoriCalatorii[i] = c.valoriCalatorii[i];
			}
		}
		else {
			this->valoriCalatorii = nullptr;
		}
	}

	//destructor
	~CartelaTransport() {
		if (this->producatorCartela != nullptr) {
			delete[] this->producatorCartela;
		}
		if (this->valoriCalatorii != nullptr) {
			delete[] this->valoriCalatorii;
		}
	}

	//getters si setters
	string getNumePosesor() {
		return this->numePosesor;
	}

	void setNumePosesor(string numePosesor) {
		this->numePosesor = numePosesor;
	}

	float* getValoriCalatorii() {
		return this->valoriCalatorii;
	}

	float getValoareCalatorie(int pozitie) {
		if (pozitie >= 0 && pozitie < nrCalatorii) {
			return this->valoriCalatorii[pozitie];
		}
		else {
			cout << "Pozitie inafara intervalului vectorului" << endl;
		}
	}

	void setValoriCalatorii(int nrCalatorii, float* valoriCalatorii) {
		if (nrCalatorii > 0) {
			this->nrCalatorii = nrCalatorii;
			if (this->valoriCalatorii != nullptr) {
				delete[] this->valoriCalatorii;
			}
			this->valoriCalatorii = new float[nrCalatorii];
			for (int i = 0; i < nrCalatorii; i++) {
				this->valoriCalatorii[i] = valoriCalatorii[i];
			}
		}
	}

	//operatori
	void operator=(const CartelaTransport& c) {
		this->numePosesor = c.numePosesor;
		this->producatorCartela = new char[strlen(c.producatorCartela) + 1];
		strcpy_s(this->producatorCartela, strlen(c.producatorCartela) + 1, c.producatorCartela);
		//this->producatorCartela = c.producatorCartela;
		this->nrZileUtilizare = c.nrZileUtilizare;
		this->sumaPortofel = c.sumaPortofel;
		this->nrCalatorii = c.nrCalatorii;
		
		if (this->valoriCalatorii != nullptr) {
			delete[] this->valoriCalatorii;
			this->valoriCalatorii = nullptr;
		}

		if (c.valoriCalatorii != nullptr) {
			this->valoriCalatorii = new float[c.nrCalatorii];
			for (int i = 0; i < c.nrCalatorii; i++) {
				this->valoriCalatorii[i] = c.valoriCalatorii[i];
			}
		}
		else {
			this->valoriCalatorii = nullptr;
		}
	}

	friend ostream& operator<< (ostream& out, const CartelaTransport& c) {
		out << "Nume posesor: " << c.numePosesor << endl;
		if (c.producatorCartela != nullptr) {
			out << "Producator cartela: " << c.producatorCartela << endl;
		}
		out << "Nr zile utilizare: " << c.nrZileUtilizare << endl;
		out << "Suma ramasa in portofel: " << c.sumaPortofel << endl;
		out << "Nr calatorii efectuate: " << c.nrCalatorii << endl;
		if (c.valoriCalatorii != nullptr) {
			out << "Valorile calatoriilor: ";
			for (int i = 0; i < c.nrCalatorii - 1; i++) {
				out << c.valoriCalatorii[i] << ", ";
			}
			out << c.valoriCalatorii[c.nrCalatorii - 1];
		}
		return out;
	}
};
float CartelaTransport::valoareMinCalatorie = 0;

void main() {
	CartelaTransport f1;
	cout << f1 << endl;
	cout << "=======================" << endl;

	float valoriCalatorii[] = { 6.00, 2.50, 3, 5 };
	CartelaTransport f2("Laura", 300.00, 4, valoriCalatorii);
	cout << f2 << endl;
	cout << "=======================" << endl;
}