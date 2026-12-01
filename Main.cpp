#include <iostream>
#include <iomanip>
#include <limits>
#include <clocale>
#include "ErrorDetector.h"
using namespace std;
int main()
{
    setlocale(LC_ALL, "Finnish");
    while (true)
    {
    int luku;
    cout << "=== VIRHEENTUNNISTUS DEMO ===" << endl;
    cout << "Anna kokonaisluku (nolla lopettaa): ";
    if (!(cin >> luku))
    {
        cout << "VIRHE: Syöte ei ole kokonaisluku!" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        continue;
    }
    if (luku == 0)
    {
        break;
    }
    ErrorDetector detector;
    detector.checkNumber(luku);
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    continue;
    }
}