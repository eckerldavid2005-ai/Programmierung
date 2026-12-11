//Ersteller: David Eckerl

#include <iostream>
#include <conio.h>

using namespace std;

class Polynomial
//inline: Methoden ohne Schleifen sollen inline definiert werden also in der Klasse direkt
//der Rest außerhalb
{
    private:
        int grad_des_Polynoms;
        double *Koeffizienten;

    public:
        Polynomial(int grad, double *werte);                            //Allgemeiner Konstruktor
        ~Polynomial(){delete[] Koeffizienten;}                          //Destruktor
        Polynomial(double n0, double n1=0, double n2=0, double n3=0);   //Allgemeiner Konstruktor
        Polynomial(const Polynomial& quelle);                           //Kopierkonstruktor
        Polynomial& operator= (const Polynomial& quelle);               //Zuweisungsoperator

        //zusätzliche Methoden
        int getDegree(){return grad_des_Polynoms;}
        double evaluate(double x);
        void display();
        Polynomial& operator+=(const Polynomial& quelle);
  


};

void Polynomial::display()
{
    //gib Koeffizienten so lange aus bis i <= grad_des_Polynoms ist und ab dem zweiten Durchgang also
    //dem zweiten Wert schreibe die Potenz hin also x^ und i das hochzählt dahinter
    //füge auch ein + hinzu aber nur bis vor den letzten Koeffizienten also i<grad_des_Polynoms
    for(int i = 0; i <= grad_des_Polynoms; i++)
    {
        cout << Koeffizienten[i];

        if(i > 0)
        {
            cout << "*x^" << i;
           
        }   
        if(i<grad_des_Polynoms)
        {
            cout << " + ";
        }
      
    }
}

//erste Konstruktor der zuerst Wertezuweisung macht für Objektvariable P1 und P2 unten im main
//erster Wert "grad" wird unten gegeben und mit zweiten Wert "*werte" wird double werte1 und werte2 aufgerugen
//und speicher im HEAP für den Zeiger sucht
Polynomial::Polynomial(int grad, double *werte)
{
    grad_des_Polynoms=grad;
    Koeffizienten = new double[grad_des_Polynoms+1];

    for(int i=0; i<=grad; i++)
    {
        Koeffizienten[i] = werte[i];
    }      
}

//zweiter Konstruktor der den allgemeinen Koeffizienten Werte zuweist falls unten im main die werte1 und werte2 nicht alle Koeffizienten belegen
Polynomial::Polynomial(double n0, double n1, double n2, double n3)
{
    Koeffizienten = new double[4];

    Koeffizienten[0]=n0;
    Koeffizienten[1]=n1;
    Koeffizienten[2]=n2;
    Koeffizienten[3]=n3;

    if(n3!=0)       grad_des_Polynoms=3;
    else if(n2 != 0) grad_des_Polynoms=2;
    else if(n1 != 0) grad_des_Polynoms=1;
    else             grad_des_Polynoms=0;

}

//Kopierkonstruktor macht genau das selbe wie der erste Konstruktor nur greift er auf Attribute zu und Kopiert alle Werte mit quelle.
//einfach gesagt hat das Original die Koeffizienten und das Kopierte hat quelle.Koeffizienten
Polynomial::Polynomial(const Polynomial& quelle)
{
    grad_des_Polynoms=quelle.grad_des_Polynoms;
    Koeffizienten = new double[grad_des_Polynoms+1];

    for(int i=0; i<=grad_des_Polynoms; i++)
    {
        Koeffizienten[i] = quelle.Koeffizienten[i];
    }      
}

//erster Zuweisungsoperator
Polynomial& Polynomial::operator= (const Polynomial& quelle)
        {
            if(this==&quelle) 
            {
                return *this;        
            }

             delete[] Koeffizienten;

             grad_des_Polynoms=quelle.grad_des_Polynoms;
             Koeffizienten = new double[grad_des_Polynoms+1];

             for(int i=0; i<=grad_des_Polynoms; i++)
             {
                Koeffizienten[i]=quelle.Koeffizienten[i];
             }
             
             return *this;
             
        }
           
//zweiter Zuweisungsoperator
Polynomial& Polynomial::operator+=(const Polynomial& quelle)
{
    //den Maximalen Grad herausfinden
    int maxGrad;
    if(grad_des_Polynoms>quelle.grad_des_Polynoms)
    {
        maxGrad=grad_des_Polynoms;
    }
    else
    {
        maxGrad=quelle.grad_des_Polynoms;
    }

    //Erstellen der zeigervariable welche die additionswerte speichert
    double* neu = new double [maxGrad+1];
    //Addition des ersten (Koeffizienten) und des zweiten (quelle.Koeffizienten) 
    //so lange wie das erste Polynom (grad_des_Polynoms) und so lange wie das zweite (quelle.grad_des_Polynoms)
    for(int i=0; i<=maxGrad; i++)
    {
        neu[i]=0;       

        if(i<=grad_des_Polynoms)
        {
            neu[i]+=Koeffizienten[i];
        }
        if(i<=quelle.grad_des_Polynoms)
        {
            neu[i]+=quelle.Koeffizienten[i];
        }
    }

    delete[] Koeffizienten;
    Koeffizienten = neu;
    grad_des_Polynoms = maxGrad;
    return *this;
}

double Polynomial::evaluate(double x)
{
    //Hornaschema
    //ergebnis startet mit dem höchsten Koeffizienten 
    double ergebnis = Koeffizienten[grad_des_Polynoms];

    //Die Schleife läuft von n-1 abwärts bis 0
    for(int i = grad_des_Polynoms - 1; i >= 0; i--)

    {   //In jedem Durchlauf wird ergebnis mit x multipliziert und der Koeffizient a_i addiert
        ergebnis = ergebnis * x + Koeffizienten[i];
    }

    //Nach dem letzten Schritt (i = 0) steht das fertige y in ergebnis
    return ergebnis;
}

int main()
{
    //meine zweit werte arrays
    double werte1[]={2.5, -1.8, 4.2, -0.9, 1.7};
    double werte2[]={-1.5, 2.0, -0.5};

    //Objektvariable P1 und P2 die ersten Konstruktor aufruft
    Polynomial P1(4, werte1);
    Polynomial P2(-1.5, 2.0, -0.5);


    //Optik

    cout << "****  Klasse Polynomial  ****" << endl << endl;
    cout << "Das erste Polynom P1:" << endl;
    cout << "y = ";
    P1.display();
    cout << endl << endl;

    cout << "Einige Werte des Polynoms:" << endl;
    cout << "    x      |    y = P1(x)" << endl;
    cout << "-------------------------" << endl;
    //Oben evaluate(x)        für x diese Werte einsetzen
    cout << " -1.00     |    " << P1.evaluate(-1.0) << endl;
    cout << " -0.50     |    " << P1.evaluate(-0.5) << endl;
    cout << "  0.00     |    " << P1.evaluate(0.0) << endl;
    cout << "  0.50     |    " << P1.evaluate(0.5) << endl;
    cout << "  1.00     |    " << P1.evaluate(1.0) << endl << endl;

    cout << "Das zweite Polynom: " << endl;
    cout << "y = ";
    P2.display();
    cout << endl << endl; 


    cout << "Die Summe der Polynome P1 + P2:" << endl;
    cout << "y = ";
    Polynomial Summe1=P1;
    Summe1 +=P2;
    Summe1.display();
    cout << endl << endl;

    cout << "und die Summe P2 += P1:" << endl;
    cout << "y = ";
    Polynomial Summe2=P2;
    Summe2 +=P1;
    Summe2.display();
    cout << endl << endl;

     cout << "P2 hat jetzt den Grad: "
          << Summe2.getDegree() << endl;
    cout << "Druecken Sie eine beliebige Taste. . . " << endl;

    getch();
    return 0;
}
