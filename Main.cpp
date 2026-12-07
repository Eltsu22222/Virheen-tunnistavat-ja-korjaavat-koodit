#include <iostream>
#include <iomanip>
#include <limits>
#include <clocale>
#include <string>
#include <array>
#include "ErrorDetector.h"
#include "HammingCode.h"
using namespace std;
int main()
{
    setlocale(LC_ALL, "Finnish");
    ErrorDetector detector;
    HammingCode hamming;
    while (true)
    {
        cout << "\n=== VIRHEENTUNNISTUS DEMO ===" << endl;
        cout << "1. Tarkista kokonaisluku" << endl;
        cout << "2. Hamming (7,4) -virheenkorjaus" << endl;
        cout << "0. Lopeta" << endl;
        cout << "Valinta: ";
        int valinta;
        if (!(cin >> valinta))
        {
            cout << "VIRHE: Virheellinen syöte!" << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        if (valinta == 0)
        {
            break;
        }
        if (valinta == 1)
        {
            int luku;
            cout << "Anna kokonaisluku: ";
            if (!(cin >> luku))
            {
                cout << "VIRHE: Syöte ei ole kokonaisluku!" << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }
            detector.checkNumber(luku);
        }
        else if (valinta == 2)
        {
            string message;
            cout << "Anna 4-bittinen binääriviesti: ";
            cin >> message;
            if (message.length() != 4 || message.find_first_not_of("01") != string::npos)
            {
                cout << "VIRHE: Anna täsmälleen 4 bittiä (0 tai 1)!" << endl;
                continue;
            }
            array<int, 8> code = hamming.encode(message);
            cout << "Koodisana: ";
            for (int i = 1; i <= 7; i++)
            {
                cout << code[i];
            }
            cout << endl;
            string receivedInput;
            cout << "Anna vastaanotettu 7-bittinen koodisana: ";
            cin >> receivedInput;
            if (receivedInput.length() != 7 || receivedInput.find_first_not_of("01") != string::npos)
            {
                cout << "VIRHE: Anna täsmälleen 7 bittiä (0 tai 1)!" << endl;
                continue;
            }
            array<int, 8> received{};
            for (int i = 1; i <= 7; i++)
            {
                received[i] = receivedInput[i - 1] - '0';
            }
            int errorPosition = hamming.correct(received);
            if (errorPosition == 0)
            {
                cout << "Virheitä ei havaittu." << endl;
            }
            else
                cout << "Virhe havaittu bitissä: " << errorPosition << endl;
            cout << "Korjattu koodisana: ";
            for (int i = 1; i <= 7; i++)
            {
                cout << received[i];
            }
            cout << endl;
            cout << "Palautettu viesti: " << hamming.decode(received) << endl;
        }
        else
        {
            cout << "Tuntematon valinta!" << endl;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cout << "Ohjelma lopetetaan." << endl;
    return 0;
}