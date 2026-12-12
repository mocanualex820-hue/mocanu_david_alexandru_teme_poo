#include <iostream>
#include <string>
using namespace std;

enum Cladire { Madgearu=1, Eminescu=2};

class Cibernetica{
    private:
    
        const int id;
        Cladire cladire;
        string nume_elev;
        int nr_materii;
        float* note;
        float taxa;
    
    public:
        static int nr_elevi;
        Cibernetica() :id(++nr_elevi){
            this->nume_elev=" Elev generic ";
            this->nr_materii=0;
            this->note=nullptr;
            this->cladire=Madgearu;
            this->taxa=0;
        }
        Cibernetica(string nume_elev, Cladire cladire, int nr_materii, float* note,float taxa):id(++nr_elevi){
            this->cladire=cladire;
            this->nume_elev=nume_elev;
            this->nr_materii=nr_materii;
            this->note=new float[nr_materii];
            this->taxa=taxa;
            for(int i=0;i<this->nr_materii;i++)
            {
                this->note[i]=note[i];
            }
        }

       Cibernetica(const Cibernetica& c):id(++nr_elevi){
        this->nume_elev=c.nume_elev;
        this->cladire=c.cladire;
        this->nr_materii=c.nr_materii;
        this->taxa=c.taxa;
        if( c.note!=nullptr)
        {
            this->note=new float[c.nr_materii];
            for(int i=0;i<c.nr_materii;i++)
            {
                this->note[i]=c.note[i];
            }
        }
        else
        this->note=nullptr;
       } 
       void operator=(const Cibernetica& c){
        this->nume_elev=c.nume_elev;
        this->cladire=c.cladire;
        this->nr_materii=c.nr_materii;
        this->taxa=c.taxa;
        if(this->note!=nullptr)
        {
            delete[] this->note;
            this->note=nullptr;
        }
        if(c.note!=nullptr)
        {
            this->note=new float[c.nr_materii];
            for(int i=0;i<c.nr_materii;i++)
            {
                this->note[i]=c.note[i];
            }
        }
        else
        this->note=nullptr;

       }
       int getnr_materii(){
        return this->nr_materii;
       }
       void setnr_materii(int nr_materii_nou){
        if(nr_materii_nou>0)
        {
            this->nr_materii=nr_materii_nou;
        }
        else
        cout<<"NR neg";
       }

       float* getnote(){
        float* note_noi=new float[this->nr_materii];
        for(int i=0;i<this->nr_materii;i++)
        note_noi[i]=this->note[i];
        return note_noi;
       }
       void setnote_noi(float* note_noi,int nr_materii_nou){
         setnr_materii(nr_materii_nou);
         if(this->note!=nullptr)
         {
            delete [] this->note;
            this->note=nullptr;
         }
         this->note=new float[this->nr_materii];
         for(int i=0;i<this->nr_materii;i++)
         this->note[i]=note_noi[i];

         delete[] note_noi;
       }

    void afisare(){
        cout<<"ID: "<<this->id<< endl;
        if(this->cladire==1)
        cout<<"Madgearu"<<endl;
        else
        cout<<"Eminescu"<<endl;
        cout<<"Nume elev: "<<this->nume_elev<<endl;
        cout<<"Taxa: "<<this->taxa<<endl;
        cout<<"Numar materii "<<this->nr_materii<<endl;
        if(this->nr_materii>0)
        for(int i=0;i<nr_materii;i++)
        {
            cout<<"La materia "<<i+1<< " are nota ";
            cout<<this->note[i]<<endl;
        }
        cout<<endl;
    }
    bool operator<(const Cibernetica& c){
        return this->nr_materii < c.nr_materii;
    }    
    void operator+=(float crestere)
    {
        this->taxa+=crestere;
    }
    float operator()(float crestere){
        return this->taxa + crestere;
    }
    float& operator [](int index){
        if(index>0 && index<this->nr_materii)
        {
             return this->note[index];
        }
        else
        cout<<"nu se poate";
    }


};
int Cibernetica::nr_elevi=0;
int main()
{
    Cibernetica gr_1049;
    gr_1049.afisare();

    float* note=new float[5]{6, 10, 8, 5 , 5};
    Cibernetica* gr_1048=new Cibernetica("CLEO",Madgearu,5,note,5000);
    gr_1048->afisare();

    Cibernetica gr_1047=*gr_1048;
    gr_1047.afisare();

    gr_1049=*gr_1048;
    gr_1049.afisare();

    cout<<gr_1049.getnr_materii()<<endl;

    int nr_materii_2=6;
    gr_1049.setnr_materii(nr_materii_2);
    cout<<gr_1049.getnr_materii();

    cout<<endl;

   
    cout<<endl;
    float* note_noi=new float[nr_materii_2]{5, 5, 5, 5, 5, 5};
    gr_1049.setnote_noi(note_noi,nr_materii_2);
    float* copie_note_noi=gr_1049.getnote();
    for(int i=0;i<nr_materii_2;i++)
    cout<<copie_note_noi[i]<<" "<<endl;

    if(gr_1049<*gr_1048)
    cout<<"1049 are mai putine materii"<<endl;
    else
    cout<<"1048 are mai putine materii"<<endl;

    float crestere=2000;
    gr_1049+=crestere;
    gr_1049.afisare();

    float taxa_mare=gr_1049(5000);
    cout<<taxa_mare;


}