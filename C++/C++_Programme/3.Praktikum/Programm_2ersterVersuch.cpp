//Ersteller: David Eckerl

#include <iostream>
#include <new>
#include <conio.h>


using namespace std;

class Polynomial
{
    private:
        double *Koeffizienten;
        int grad_des_Polynoms;

    public:
        Polynomial(int grad, double *wert)             //erster Konstruktor ist allgemein weil grad_des_Polynoms und wert übergeben wird
        {
            grad_des_Polynoms = grad;
            Koeffizienten = new (nothrow) double[grad+1];         //Speicher für ptr freigeben, +1 wegen c (ax²+bx+c)

            if (Koeffizienten == nullptr)             
            {
                exit(EXIT_FAILURE);                 
            }

            for(int i=0; i<=grad; i++)                  //übergabe der Koeffizienten in werte
            {
                Koeffizienten[i] = wert[i];
            }
        }

        ~Polynomial()                                   //Destruktor um reservierten Speicher wieder frei zugeben
        {
            delete[] Koeffizienten;
        }

        Polynomial(double n0, double n1=0, double n2=0, double n3=0)      //zweiter Konstruktor der die einzelnen Koeffizienten enthält
        {
            Koeffizienten = new double[4];              //Platz reservieren für 4 Werte

            Koeffizienten[0] = n0;
            Koeffizienten[1] = n1;
            Koeffizienten[2] = n2;                      
            Koeffizienten[3] = n3;

            if(n3!=0)
            {
                grad_des_Polynoms=3;
            }

            else if(n2!=0)                              
            {
                grad_des_Polynoms=2;
            }

            else if(n1!=0)
            {
                grad_des_Polynoms=1;
            }

            else 
            {                                          
                grad_des_Polynoms=0;
            }
        }

        //const Polynomial& p: ein bereits vorhandenes Polynom wird übergeben
        //& bedeutet dass keine Kopie sondern eine Referenz auf das Original
        Polynomial(const Polynomial& p)                 //Kopierkonstruktor der Klasse Polynomial
        
        {
            grad_des_Polynoms = p.grad_des_Polynoms;
            Koeffizienten = new double[grad_des_Polynoms + 1];

            for(int i=0; i<=grad_des_Polynoms; i++)
            {
                Koeffizienten[i]=p.Koeffizienten[i];
            }
        }

      

                        
        int getDegree();
        double evaluate(double x);
        void display();

};

int Polynomial::getDegree()
{
    return grad_des_Polynoms;
};

double Polynomial::evaluate(double x)
{
    
};

void Polynomial::display()
{
    
}

int main()
{
    double werte1[] = {2.5, -1.8, 4.2, -0.9, 1.7};
    double werte2[] = {-1.5, 2.0, -0.5};

    Polynomial P1(4, werte1);           //Polynomial(int grad, double *wert) wird dabei ausgeführt
    Polynomial P2(2, werte2);

    cout << "         **** Klasse Polynomial ****" << endl << endl;

    cout << "Das erste Polynom P1:" << endl;
    cout << "y = ";
    P1.display();
    cout << endl;

    cout << "Einige Werte des Polynoms:" << endl;
    cout << "    x      |    y = P1(x)" << endl;
    cout << "-------------------------" << endl;

    cout << " -1.00     |    "  ;
    cout << " -0.50     |    "  ;
    cout << "  0.00     |    "  ;
    cout << "  0.50     |    "  ;
    cout << "  1.00     |    "  ;

    cout << endl;

    cout << "Das zweite Polynom P2:" << endl;
    cout << "y = ";
    P2.display();
    cout << endl;

    

    getch();
    return 0;
}
