#include "HammingCode.h"
const int G[4][7] =
    {
        {1, 1, 1, 0, 0, 0, 0},
        {1, 0, 0, 1, 1, 0, 0},
        {0, 1, 0, 1, 0, 1, 0},
        {1, 1, 0, 1, 0, 0, 1}};
std::array<int, 8> HammingCode::encode(const std::string &message)
{
    std::array<int, 8> code{};
    for (int j = 0; j < 7; j++)
    {
        int result = 0;
        for (int i = 0; i < 4; i++)
        {
            result ^= (message[i] - '0') * G[i][j];
        }
        code[j + 1] = result;
    }
    return code;
}
int HammingCode::correct(std::array<int, 8> &received)
{
    int errorPosition = 0;
    for (int i = 1; i <= 7; i++)
    {
        if (received[i] == 1)
        {
            errorPosition ^= i;
        }
    }
    if (errorPosition != 0)
    {
        received[errorPosition] ^= 1;
    }
    return errorPosition;
}
std::string HammingCode::decode(const std::array<int, 8> &codeword)
{
    std::string message;
    message += char('0' + codeword[3]);
    message += char('0' + codeword[5]);
    message += char('0' + codeword[6]);
    message += char('0' + codeword[7]);
    return message;
}
int HammingCode::calculateWeight(const std::array<int, 8> &codeword)
{
    int weight = 0;
    for (int i = 1; i <= 7; i++)
    {
        if (codeword[i] == 1)
        {
            weight++;
        }
    }
    return weight;
}
int HammingCode::calculateDistance(const std::array<int, 8> &first, const std::array<int, 8> &second)
{
    int distance = 0;
    for (int i = 1; i <= 7; i++)
    {
        if (first[i] != second[i])
        {
            distance++;
        }
    }
    return distance;
}
int HammingCode::calculateMinimumDistance()
{
    int minimumDistance = 7;
    std::array<std::array<int, 8>, 16> codewords{};
    for (int i = 0; i < 16; i++)
    {
        std::string message = "";
        for (int bit = 3; bit >= 0; bit--)
        {
            message += char('0' + ((i >> bit) & 1));
        }
        codewords[i] = encode(message);
    }
    for (int i = 0; i < 16; i++)
    {
        for (int j = i + 1; j < 16; j++)
        {
            int distance = calculateDistance(codewords[i], codewords[j]);
            if (distance < minimumDistance)
            {
                minimumDistance = distance;
            }
        }
    }
    return minimumDistance;
}