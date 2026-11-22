#include <iostream>
#include <string>

using namespace std;

enum ZONA { BUCURESTI = 1, IASI = 2 };

class ExceptieCustom : public exception {
public:
	ExceptieCustom(const char* mesaj) : exception(mesaj) {}
};

class Operatie {
public:
	virtual int adunare(int a, int b) = 0;
	virtual int scadere(int a, int b) = 0;
};

class Calculator : public Operatie {
public:
	Calculator() {}

	int adunare(int a, int b) {
		return a + b;
	}

	int scadere(int a, int b) {
		return a - b;
	}
};

class AngajatBancar {
protected:
	const int id;
	string nume_agent;
	ZONA zona;
	int nr_agenti;
	float* clienti;
public:
	static const float PRAG_MINIM;
	static int nr_echipe;

	AngajatBancar() : id(++nr_echipe) {
		this->nume_agent = "GENERIC";
		this->zona = BUCURESTI;
		this->nr_agenti = 0;
		this->clienti = nullptr;
	}

	AngajatBancar(int id, string nume_agent, ZONA zona, int nr_agenti, float* clienti) : id(id) {
		this->nume_agent = nume_agent;
		this->zona = zona;
		this->nr_agenti = nr_agenti;
		if (nr_agenti < 0) {
			throw ExceptieCustom("Numar agenti invalid!");
		}
		this->clienti = new float[nr_agenti];
		for (int i = 0; i < this->nr_agenti; i++)
			this->clienti[i] = clienti[i];
	}

	AngajatBancar(const AngajatBancar& B) : id(++nr_echipe) {
		this->nume_agent = B.nume_agent;
		this->zona = B.zona;
		this->nr_agenti = B.nr_agenti;
		if (B.clienti != nullptr) {
			this->clienti = new float[B.nr_agenti];
			for (int i = 0; i < B.nr_agenti; i++)
				this->clienti[i] = B.clienti[i];
		}
		else {
			this->clienti = nullptr;
		}
	}

	void operator=(const AngajatBancar& B) {
		this->nume_agent = B.nume_agent;
		this->zona = B.zona;
		this->nr_agenti = B.nr_agenti;
		if (this->clienti != nullptr) {
			delete[] this->clienti;
			this->clienti = nullptr;
		}
		if (B.clienti != nullptr) {
			this->clienti = new float[B.nr_agenti];
			for (int i = 0; i < B.nr_agenti; i++)
				this->clienti[i] = B.clienti[i];
		}
		else {
			this->clienti = nullptr;
		}
	}

	virtual void afisare() {
		cout << "ID: " << this->id << endl;
		cout << "NUME AGENT: " << this->nume_agent << endl;
		if (zona == 1)
			cout << "ZONA: BUCURESTI" << endl;
		else
			cout << "ZONA: IASI" << endl;
		cout << "NUMAR AGENTI IN ECHIPA: " << this->nr_agenti << endl;
		if (this->nr_agenti > 0 && this->clienti != nullptr) {
			cout << "NUMAR CLIENTI PE ORA: ";
			for (int i = 0; i < this->nr_agenti; i++) {
				cout << this->clienti[i] << " CLIENTI, ";
			}
			cout << endl;
		}
	}

	virtual float getProcentEficienta() = 0;

	int getnr_agenti() {
		return this->nr_agenti;
	}

	void setnr_agenti(int nr_agenti_nou) {
		if (nr_agenti_nou > 0)
			this->nr_agenti = nr_agenti_nou;
		else
			throw 404;
	}

	float* getclienti() {
		float* clienti_nou = new float[this->nr_agenti];
		for (int i = 0; i < this->nr_agenti; i++)
			clienti_nou[i] = clienti[i];
		return clienti_nou;
	}

	void setclienti(int NR, float* vector) {
		setnr_agenti(NR);
		if (this->clienti != nullptr) {
			delete[] this->clienti;
		}
		this->clienti = new float[this->nr_agenti];
		for (int i = 0; i < this->nr_agenti; i++) {
			this->clienti[i] = vector[i];
		}
		delete[] vector;
	}

	bool operator<(const AngajatBancar& B) {
		return this->nr_agenti < B.nr_agenti;
	}

	virtual ~AngajatBancar() {
		if (this->clienti != nullptr)
			delete[] this->clienti;
	}
};

const float AngajatBancar::PRAG_MINIM = 1;
int AngajatBancar::nr_echipe = 0;

class BRD : public AngajatBancar {
private:
	float procentBonus;
public:
	BRD() : AngajatBancar() {
		this->procentBonus = 0;
	}

	BRD(int id, string nume_agent, ZONA zona, int nr_agenti, float* clienti, float procentBonus)
		: AngajatBancar(id, nume_agent, zona, nr_agenti, clienti) {
		this->procentBonus = procentBonus;
	}

	void afisare() {
		this->AngajatBancar::afisare();
		cout << "Procent bonus: " << this->procentBonus << endl;
	}

	float getProcentEficienta() {
		return this->procentBonus;
	}
};

void main() {
	try {
		float* clienti = new float[3] { 10, 20, 30 };
		BRD testExceptie(1, "Test", BUCURESTI, -1, clienti, 5);
	}
	catch (exception& e) {
		cout << endl << e.what();
	}
	catch (int e) {
		cout << endl << "Erore cod: " << e;
	}

	BRD Ancuta;
	Ancuta.afisare();

	float* clienti = new float[12] {30, 50, 70, 60, 55, 54, 63, 76, 43, 32, 67, 71};
	BRD* Oana = new BRD(2, "Oana", BUCURESTI, 12, clienti, 15);
	Oana->afisare();

	Ancuta = *Oana;
	Ancuta.afisare();

	BRD Elena = *Oana;
	Elena.afisare();

	AngajatBancar* vectorAngajati[3];
	float* c1 = new float[2] { 10, 15 };
	float* c2 = new float[2] { 20, 25 };
	float* c3 = new float[2] { 30, 35 };

	vectorAngajati[0] = new BRD(10, "Agent1", BUCURESTI, 2, c1, 10);
	vectorAngajati[1] = new BRD(11, "Agent2", IASI, 2, c2, 12);
	vectorAngajati[2] = new BRD(12, "Agent3", BUCURESTI, 2, c3, 14);

	for (int i = 0; i < 3; i++) {
		cout << endl;
		vectorAngajati[i]->afisare();
		delete vectorAngajati[i];
	}

	AngajatBancar* pAngajat = new BRD();
	cout << endl;
	pAngajat->afisare();
	delete pAngajat;

	Operatie* calcul = new Calculator();
	cout << endl << "Adunare: " << calcul->adunare(4, 7);
	delete calcul;
}