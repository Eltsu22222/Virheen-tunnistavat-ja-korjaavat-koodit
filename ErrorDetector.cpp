#include <iostream>
#include <iomanip>
#include "ErrorDetector.h"
using namespace std;
void ErrorDetector::checkNumber(int number)
{
    if (number < 0)
    {
        cout << "VIRHE: " << getErrorMessage(NEGATIVE_NUMBER) << endl;
    }
    else
    {
        cout << "OK: Luku on kelvollinen." << endl;
    }
}