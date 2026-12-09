#include <iostream>
#include <sstream>
#include <string>
#include "ErrorDetector.h"
using namespace std;
bool isInteger(string input)
{
    stringstream ss(input);
    int number;
    char extra;
    if (!(ss >> number))
    {
        return false;
    }
    if (ss >> extra)
    {
        return false;
    }
    return true;
}
void ErrorDetector::checkNumber(string input)
{
    if (!isInteger(input))
    {
        cout << "VIRHE: Syote ei ole kokonaisluku!" << endl;
        return;
    }
    int number = stoi(input);
    if (number < 0)
    {
        cout << "VIRHE: " << getErrorMessage(NEGATIVE_NUMBER) << endl;
    }
    else
    {
        cout << "OK: Luku on kelvollinen." << endl;
    }
}