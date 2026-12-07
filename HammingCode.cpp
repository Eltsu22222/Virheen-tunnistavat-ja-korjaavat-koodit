#include "HammingCode.h"
const int G[4][7] =
    {
        {1, 1, 1, 0, 0, 0, 0},
        {1, 0, 0, 1, 1, 0, 0},
        {0, 1, 0, 1, 0, 1, 0},
        {1, 1, 0, 1, 0, 0, 1}};
const int H[3][7] =
    {
        {1, 0, 1, 0, 1, 0, 1},
        {0, 1, 1, 0, 0, 1, 1},
        {0, 0, 0, 1, 1, 1, 1}};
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
    int syndrome[3] = {0, 0, 0};
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 7; j++)
        {
            syndrome[i] ^= received[j + 1] * H[i][j];
        }
    }
    int errorPosition = syndrome[0] + syndrome[1] * 2 + syndrome[2] * 4;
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