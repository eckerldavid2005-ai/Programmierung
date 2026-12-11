#include <iostream>
#include <conio.h>

using namespace std;


template <typename T>        
//Template Funktion Average vom typennamen T
T Average(int anzahl, T* pArray)        //Aufrufparameter sind Anzahl Elemente des Arrays S und Pointer auf 1.Element des Arrays
{
    T summe=0;
    
    for(int i=0; i<anzahl; i++)
    {
        summe += pArray[i]; 
    }

    return (summe/anzahl);
}

int main()
{
    double zahlen[] = {10.65, 20, 30, 40, 50};          //Bestimmt datentyp

    cout << "Mittelwert: "
         << Average(5, zahlen) << endl;     //hier sind Parameter 5 für Anzahl Elemente und das array zahlen für den Pointer pArray
    
    getch();
    return 0;
}