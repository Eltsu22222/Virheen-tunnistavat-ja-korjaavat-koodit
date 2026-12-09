#include <iostream>
#include <iomanip>
#include <limits>
#include <clocale>
#include <string>
#include <array>
#include <algorithm>
#include "ErrorDetector.h"
#include "HammingCode.h"
using namespace std;
bool isValidBits(const string &bits, int expectedLength)
{
    return bits.length() == expectedLength && all_of(bits.begin(), bits.end(), [](char bit)
                                                     { return bit == '0' || bit == '1'; });
}
array<int, 8> stringToArray(const string &bits)
{
    array<int, 8> result{};
    for (int i = 0; i < 7; i++)
    {
        result[i + 1] = bits[i] - '0';
    }
    return result;
}
void printCodeword(const array<int, 8> &codeword)
{
    for (int i = 1; i <= 7; i++)
    {
        cout << codeword[i];
    }
    cout << endl;
}
void printSyndrome(const array<int, 4> &syndrome)
{
    for (int i = 1; i <= 3; i++)
    {
        cout << syndrome[i];
    }
    cout << endl;
}
void integerValidation()
{
    int luku;
    cout << "\n=== KOKONAISLUVUN VIRHEENTUNNISTUS ===\n";
    while (true)
    {
        cout << "Anna kokonaisluku (0 lopettaa): ";
        if (!(cin >> luku))
        {
            if (cin.eof())
            {
                return;
            }
            cout << "VIRHE: Syote ei ole kokonaisluku!\n";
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
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
void hammingDemo()
{
    HammingCode hamming;
    string message;
    string receivedBits;
    cout << "\n=== HAMMING (7,4) ===\n";
    cout << "Anna 4-bittinen viesti: ";
    cin >> message;
    if (!isValidBits(message, 4))
    {
        cout << "VIRHE: Anna tasan 4 bittia (0 tai 1)!\n";
        return;
    }
    array<int, 8> codeword = hamming.encode(message);
    cout << "\nAlkuperainen viesti: " << message << endl;
    cout << "Koodisana: ";
    printCodeword(codeword);
    cout << "\nAnna vastaanotettu 7-bittinen koodisana: ";
    cin >> receivedBits;
    if (!isValidBits(receivedBits, 7))
    {
        cout << "VIRHE: Anna tasan 7 bittia (0 tai 1)!\n";
        return;
    }
    array<int, 8> received = stringToArray(receivedBits);
    cout << "\nVastaanotettu koodisana: ";
    printCodeword(received);
    array<int, 4> syndrome = hamming.calculateSyndrome(received);
    cout << "\nSyndrooma: ";
    printSyndrome(syndrome);
    int errorPosition = hamming.correct(received);
    if (errorPosition == 0)
    {
        cout << "Virhetta ei havaittu.\n";
    }
    else
    {
        cout << "Virhe havaittiin bitissa: " << errorPosition << endl;
        cout << "Korjattu koodisana: ";
        printCodeword(received);
    }
    string decoded = hamming.decode(received);
    cout << "Purettu viesti: " << decoded << endl;
}
void hammingMetrics()
{
    HammingCode hamming;
    string firstBits;
    string secondBits;
    cout << "\n=== HAMMING-METRIIKAT ===\n";
    cout << "Anna ensimmainen 7-bittinen jono: ";
    cin >> firstBits;
    if (!isValidBits(firstBits, 7))
    {
        cout << "VIRHE: Anna tasan 7 bittia!\n";
        return;
    }
    cout << "Anna toinen 7-bittinen jono: ";
    cin >> secondBits;
    if (!isValidBits(secondBits, 7))
    {
        cout << "VIRHE: Anna tasan 7 bittia!\n";
        return;
    }
    array<int, 8> first = stringToArray(firstBits);
    array<int, 8> second = stringToArray(secondBits);
    int firstWeight = hamming.calculateWeight(first);
    int secondWeight = hamming.calculateWeight(second);
    int distance = hamming.calculateDistance(first, second);
    int minimumDistance = hamming.calculateMinimumDistance();
    cout << "\nEnsimmainen jono: " << firstBits << endl;
    cout << "Hamming-paino: " << firstWeight << endl;
    cout << "\nToinen jono: " << secondBits << endl;
    cout << "Hamming-paino: " << secondWeight << endl;
    cout << "\nHamming-etaisyys: " << distance << endl;
    cout << "Hamming (7,4) minimietaisyys: " << minimumDistance << endl;
    cout << "Virheiden tunnistuskyky: " << minimumDistance - 1 << endl;
    cout << "Virheiden korjauskyky: " << (minimumDistance - 1) / 2 << endl;
}
int main()
{
    setlocale(LC_ALL, "Finnish");
    int valinta;
    while (true)
    {
        cout << "\n====================================\n";
        cout << "   VIRHEENTUNNISTUS JA -KORJAUS\n";
        cout << "====================================\n";
        cout << "1. Kokonaisluvun virheentunnistus\n";
        cout << "2. Hamming (7,4) -koodaus ja korjaus\n";
        cout << "3. Hamming-metriikat\n";
        cout << "0. Lopeta\n";
        cout << "\nValitse toiminto: ";
        if (!(cin >> valinta))
        {
            if (cin.eof())
            {
                break;
            }
            cout << "VIRHE: Anna numero!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        switch (valinta)
        {
        case 1:
            integerValidation();
            break;
        case 2:
            hammingDemo();
            break;
        case 3:
            hammingMetrics();
            break;
        case 0:
            cout << "Ohjelma lopetetaan.\n";
            return 0;
        default:
            cout << "Tuntematon valinta!\n";
            break;
        }
    }
    return 0;
}