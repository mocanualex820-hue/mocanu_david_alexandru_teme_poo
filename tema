#include <iostream>
#include <string>
using namespace std;

enum ZONA { BUCURESTI=1, IASI=2};

class BRD {
private:
	const int id;
	string nume_agent;
	ZONA zona;
	int nr_agenti;
	float* clienti;
public:
	static int nr_echipe;
	BRD() :id(++nr_echipe) {
		this->nume_agent = " GENERIC ";
		this->zona = BUCURESTI;
		this->nr_agenti = 0;
		this->clienti = nullptr;
	}
	BRD(int id, string nume_agent, ZONA zona, int nr_agenti, float* clienti) :id(id) {
		this->nume_agent = nume_agent;
		this->zona = zona;
		this->nr_agenti = nr_agenti;
		this->clienti = new float[nr_agenti];
		for (int i = 0; i < this->nr_agenti; i++)
			this->clienti[i] = clienti[i];
	}
	BRD(const BRD& B) : id(++nr_echipe)
	{
		this->nume_agent = B.nume_agent;
		this->zona = B.zona;
		this->nr_agenti = B.nr_agenti;
		if (B.clienti != nullptr)
		{
			this->clienti = new float[B.nr_agenti];
			for (int i = 0; i < B.nr_agenti; i++)
				this->clienti[i] = B.clienti[i];
		}
		else
			this->clienti = nullptr;
	}
	void operator=(const BRD& B) {
		this->nume_agent = B.nume_agent;
		this->zona = B.zona;
		this->nr_agenti = B.nr_agenti;
		if (this->clienti != nullptr)
		{
			delete[] this->clienti;
			this->clienti = nullptr;
		}
		if (B.clienti != nullptr) {
			this->clienti = new float[B.nr_agenti];
			for (int i = 0; i < B.nr_agenti; i++)
				this->clienti[i] = B.clienti[i];
		}
		else
			this->clienti = nullptr;
	}
	void afisare()
	{
		cout << " ID " << this->id << endl;
		cout << " NUME AGENT " << this->nume_agent << endl;
		if (zona == 1)
			cout << " BUCURESTI " << endl;
		else
			cout << " IASI " << endl;
		cout << " NUMAR AGENTI IN ECHIPA " << this->nr_agenti << endl;
		if (this->nr_agenti > 0)
		{
			cout << " NUMAR CLIENTI PE ORA ";
			for (int i = 0; i < this->nr_agenti; i++)
			{
				cout << this->clienti[i] << " CLIENTI , ";
			}
			cout << endl;
		}
	}
	int getnr_agenti() {
		return this->nr_agenti;
	}
	void setnr_agenti(int nr_agenti_nou) {
		if (nr_agenti_nou > 0)
			this->nr_agenti = nr_agenti_nou;
		else
			throw 404;
	}
	float* getclienti()
	{
		float* clienti_nou = new float[this->nr_agenti];
		for (int i = 0; i < this->nr_agenti; i++)
			clienti_nou[i] = clienti[i];
		return clienti_nou;
	}
	void setclienti(int NR, float* vector)
	{
		setnr_agenti(NR);
		if (this->clienti != nullptr)
		{
			delete[] this->clienti;
		}
	    this->clienti = new float[this->nr_agenti];
		for (int i = 0; i < this->nr_agenti; i++)
		{
			this->clienti[i] = vector[i];
		}
		delete[] vector;
	}
	bool operator<(const BRD& B)
	{
		return this->nr_agenti < B.nr_agenti;
	}
	~BRD() {
		if (this->clienti != nullptr)
			delete[] this->clienti;
	}
};
int BRD::nr_echipe = 0;
void main()
{
	BRD Ancuta;
	Ancuta.afisare();

	float* clienti = new float[12] {30, 50, 70, 60, 55, 54, 63, 76, 43, 32, 67, 71};
	BRD* Oana = new BRD(2, "Oana", BUCURESTI, 12, clienti);
	Oana->afisare();

	Ancuta = *Oana;
	Ancuta.afisare();

	BRD Elena = *Oana;
	Elena.afisare();
}
