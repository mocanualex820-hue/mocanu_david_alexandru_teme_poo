# mocanu_david_alexandru_teme_poo
#include <iostream>
#include <string>
using namespace std;

class Biblioteca {
private:
	const int id;
	string nume;
	int nr_sali;
	int* nr_carti_per_sala;

public:
	static int nr_biblioteci;
	Biblioteca() : id(++nr_biblioteci)
	{
		this->nume = "DA";
		this->nr_sali = 0;
		this->nr_carti_per_sala = nullptr;

	}
	Biblioteca(int id, string nume, int nr_sali, int* nr_carti_per_sala) : id(id)
	{
		this->nume = nume;
		this->nr_sali = nr_sali;
		if (this->nr_sali > 0 && nr_carti_per_sala != nullptr)
		{
			this->nr_carti_per_sala = new int[this->nr_sali];
			for (int i = 0; i < this->nr_sali; i++)
			{
				this->nr_carti_per_sala[i] = nr_carti_per_sala[i];
			}
		}
		else
		{
			nr_sali = 0;
			nr_carti_per_sala = nullptr;
		}
		nr_biblioteci++;
	}

	void afisare()
	{
		cout << "---------------------" << endl;
		cout << "ID biblioteca:" << this->id << endl;
		cout << " NUME: " << this->nume << endl;
		cout << "NUMAR SALI:" << this->nr_sali << endl;
		if (this->nr_sali > 0 && this->nr_carti_per_sala != nullptr)
		{
			cout << "NR CARTI PER SALA: ";
			for (int i = 0; i < this->nr_sali - 1; i++)
			{
				cout << this->nr_carti_per_sala[i] << ";";
			}
			cout << this->nr_carti_per_sala[this->nr_sali - 1] << "carti";

		}
		cout << endl;

	}
	~Biblioteca()
	{
		if (this->nr_carti_per_sala != nullptr)
		{
			delete[] this->nr_carti_per_sala;
			this->nr_carti_per_sala = nullptr;
		}
	}
};
int Biblioteca::nr_biblioteci = 0;
int main()
{
	Biblioteca b1;
	b1.afisare();

	int carti_sali[3] = { 200, 476, 223 };
	Biblioteca* b2 = new Biblioteca(10, "Biblioteca Sector 4", 3, carti_sali);
	b2->afisare();

	delete b2;

	cout << "\nTOTAL BIBLIOTECI CREATE " << Biblioteca::nr_biblioteci << endl;
	return 0;

}
