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

        Polynomial(const Polynomial& p)                 //Kopierkonstruktor der Klasse Polynomial
                                                        //const Polynomial& p: ein bereits vorhandenes Polynom wird übergeben
                                                        //& bedeutet dass keine Kopie sondern eine Referenz auf das Original
        {
            grad_des_Polynoms = p.grad_des_Polynoms;
            Koeffizienten = new double[grad_des_Polynoms + 1];

            for(int i=0; i<=grad_des_Polynoms; i++)
            {
                Koeffizienten[i]=p.Koeffizienten[i];
            }
        }

        Polynomial& operator= (const Polynomial& p)     //Zuweisungsoperator
        {
            if(this== &p)
            {
                return *this;
            }

            delete[] Koeffizienten;
            grad_des_Polynoms = p.grad_des_Polynoms;

            Koeffizienten = new double[grad_des_Polynoms + 1];

            for (int i=0; i <= grad_des_Polynoms; i++)
            {
                Koeffizienten[i] = p.Koeffizienten[i];
            }
            return *this;
        }


        int getDegree();
        double evaluate(double x);
        void display();


        Polynomial& operator+=(const Polynomial& p)
        {
            int maxGrad;

            if(grad_des_Polynoms > p.grad_des_Polynoms)
                maxGrad = grad_des_Polynoms;
            else
                maxGrad = p.grad_des_Polynoms;

            double* neu = new double[maxGrad + 1];

            for(int i = 0; i <= maxGrad; i++)
            {
                neu[i] = 0;

                if(i <= grad_des_Polynoms)
                    neu[i] += Koeffizienten[i];

                if(i <= p.grad_des_Polynoms)
                    neu[i] += p.Koeffizienten[i];
            }

        delete[] Koeffizienten;

        Koeffizienten = neu;
        grad_des_Polynoms = maxGrad;

        return *this;
}
                        

};

int Polynomial::getDegree()
{
    return grad_des_Polynoms;
};

double Polynomial::evaluate(double x)
{
    double ergebnis = Koeffizienten[grad_des_Polynoms];

    for(int i = grad_des_Polynoms - 1; i >= 0; i--)
    {
        ergebnis = ergebnis * x + Koeffizienten[i];
    }

    return ergebnis;
};

void Polynomial::display()
{
    for(int i = 0; i <= grad_des_Polynoms; i++)
    {
        cout << Koeffizienten[i];

        if(i > 0)
        {
            cout << "x^" << i << " + ";
        }
        if(i < grad_des_Polynoms)
        {
            cout << " + ";
        }
    }


    cout << endl;
}

int main()
{
    double werte1[] = {2.5, -1.8, 4.2, -0.9, 1.7};
    double werte2[] = {-1.5, 2.0, -0.5};

    Polynomial P1(4, werte1);
    Polynomial P2(2, werte2);

    cout << "         **** Klasse Polynomial ****" << endl << endl;

    cout << "Das erste Polynom P1:" << endl;
    cout << "y = ";
    P1.display();
    cout << endl;

    cout << "Einige Werte des Polynoms:" << endl;
    cout << "    x      |    y = P1(x)" << endl;
    cout << "-------------------------" << endl;

    cout << " -1.00     |    " << P1.evaluate(-1.0) << endl;
    cout << " -0.50     |    " << P1.evaluate(-0.5) << endl;
    cout << "  0.00     |    " << P1.evaluate(0.0) << endl;
    cout << "  0.50     |    " << P1.evaluate(0.5) << endl;
    cout << "  1.00     |    " << P1.evaluate(1.0) << endl;

    cout << endl;

    cout << "Das zweite Polynom P2:" << endl;
    cout << "y = ";
    P2.display();
    cout << endl;

    Polynomial Summe = P1;   // Kopierkonstruktor
    Summe += P2;

    cout << "Die Summe der Polynome P1 + P2:" << endl;
    cout << "y = ";
    Summe.display();
    cout << endl;

    P2 += P1;

    cout << "und die Summe P2 += P1:" << endl;
    cout << "y = ";
    P2.display();
    cout << endl;

    cout << "P2 hat jetzt den Grad: "
         << P2.getDegree() << endl;

    getch();
    return 0;
}
