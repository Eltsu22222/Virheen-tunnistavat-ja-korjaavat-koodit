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
std::string HammingCode::decode(
    const std::array<int, 8> &codeword)
{
    std::string message;
    message += char('0' + codeword[3]);
    message += char('0' + codeword[5]);
    message += char('0' + codeword[6]);
    message += char('0' + codeword[7]);
    return message;
}