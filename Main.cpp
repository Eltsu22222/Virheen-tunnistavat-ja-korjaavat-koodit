#include <iostream>
#include <iomanip>
#include <limits>
#include <clocale>
#include "ErrorDetector.h"
using namespace std;
int main()
{
    setlocale(LC_ALL, "Finnish");
    int luku;
    cout << "=== VIRHEENTUNNISTUS DEMO ===" << endl;
    cout << "Anna kokonaisluku: ";
    if (!(cin >> luku))
    {
        cout << "VIRHE: Syöte ei ole kokonaisluku!" << endl;
        return 1;
    }
    ErrorDetector detector;
    detector.checkNumber(luku);
    return 0;
}