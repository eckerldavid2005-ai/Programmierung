//Ersteller: David Eckerl

#include <iostream>
#include <conio.h>

using namespace std;

class Noten
{
    private:
        string Vorname;
        string Nachname;
        string Matrikelnummer;
        int PunkteproAufgabe[5];
        char Fakultaet;
        
        
    //normalerweise ist auch set methoden und nicht get
    public:
        void getName();
        void getMatrikelnummer();
        void getPunkteproAufgabe();
        void Bildschirmausgabe();
        void AusgabePunkteproAufgabe();
        void Auswerteung();
        void setFakultaet();

        //Konvertierungsfunktion
        operator double();     
        //Überladener Operator
        void Ausgeben(ostream& cout) const;        //ostream ist Datentyp von cout

};

void Noten::setFakultaet()
{
    cout << "geben sie Ihre Fakultaet ein: " << endl;
    cin >> Fakultaet;
}

void Noten::getName()
{
    //Eingabe des Namens
    cout << "Geben sie den Vor- und Nachnamen ein: ";
    cin >> Vorname;
    cin >> Nachname;
}

void Noten::getMatrikelnummer()
{
    //Eingabe Matrikelnummer
    do
    {
        cout << "Geben sie die Matrikelnummer ein: ";
        cin >> Matrikelnummer;

    } 
    while(cin.fail()==0  && Matrikelnummer.length()!=5);
}

void Noten::getPunkteproAufgabe()
{
    
    for(int i=0; i<5; i++)
    {
        do
        {
            cout << "Geben sie die Punkte fuer Aufgabe " << i+1 << " ein: ";
            cin >> PunkteproAufgabe[i];
        }
        while(PunkteproAufgabe[i] > 100);
    }   
}

//Konvertierungsfunktion
//war davor die Methode zur berechnung des Durchschnitts
Noten::operator double()
{
    double werte=0;
    for(int i=0; i<5; i++)
    {
        werte += PunkteproAufgabe[i];
    }

    return double(werte/5);
}

void Noten::Auswerteung()
{
    double werte= (double) (*this);

    if(werte > 90)
    {
        cout << "Mit Bravour" << endl;
    }

    else if (werte >=50 && werte<=90)
    {
        cout << "Mit Erfolg" << endl;
    }
    else if(werte <50)
    {
        cout << "Ohne Erfolg" << endl;
    }

}

ostream& operator<<(ostream& cout, const Noten& n)
//cout wurde einfach so genannt es heißt normalerweise os und ist liks von <<
//rechts von << ist klasse Noten mit n als Objekt
//& steht für kein kopie sondern Referenz also original
//die Funktion ruft Methode Ausgeben des Objekts n auf weil Ausgeben auf Attribute zugreifen darf
//durch return cout kann man mehrere Sachen hintereinander schreiben im main z.B.
{
    n.Ausgeben(cout);
    return cout;
}

void Noten::Ausgeben(ostream& cout) const      
        {
            cout << Nachname << " " << Matrikelnummer << " ";
            for (int i = 0; i < 5; i++)
                cout << PunkteproAufgabe[i] << " ";
        }

int main()
{
    class Noten newNoten;       //Objektvariable newNoten
    while(1)
    {
        char entscheidung;
        cout << "Falls Sie fortfahen wollen druecken Sie y falls nicht n: ";
        cin >> entscheidung;

        if(entscheidung=='y')
        {
            //Eingabe des Namens
            newNoten.getName();
            //Eingabe Matrikelnummer
            newNoten.getMatrikelnummer();

            //Eingabe der Punkte pro Aufgabe
            newNoten.getPunkteproAufgabe();


            //Bildschirmausgabe
            //links ostream und rechts Noten also weiß kompiler das er operator<<(cout, newNoten) 
            //aufrufen muss
            cout << newNoten << "Durchschnitt: " << (double)newNoten << endl;
            newNoten.Auswerteung();
        }
        else 
            {
                break;
            }
    }

    getch();
    return 0;
}

// TF1: y David Eckerl 12345 80 70 60 90 50 -> Durchschnitt: 70 -> Mit Erfolg
// TF2: y David Eckerl 54321 100 100 95 90 95 -> Durchschnitt: 96 -> Mit Bravour
// TF3: y David Eckerl 11111 40 30 50 20 60 -> Durchschnitt: 40 -> Ohne Erfolg
// TF4: y David Eckerl 22222 90 90 90 90 90 -> Durchschnitt: 90 -> Mit Erfolg
// TF5: y David Eckerl 123 -> Matrikelnummer wird erneut abgefragt
// TF6: y David Eckerl 44444 120 80 70 60 50 -> Aufgabe 1 wird erneut abgefragt
// TF7: n -> Programmende
