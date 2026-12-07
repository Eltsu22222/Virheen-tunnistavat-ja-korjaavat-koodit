#include "HammingCode.h"
std::array<int, 8> HammingCode::encode(const std::string &message)
{
    std::array<int, 8> code{};
    code[3] = message[0] - '0';
    code[5] = message[1] - '0';
    code[6] = message[2] - '0';
    code[7] = message[3] - '0';
    code[1] = code[3] ^ code[5] ^ code[7];
    code[2] = code[3] ^ code[6] ^ code[7];
    code[4] = code[5] ^ code[6] ^ code[7];
    return code;
}
int HammingCode::correct(std::array<int, 8> &received)
{
    int s1 = received[1] ^ received[3] ^ received[5] ^ received[7];
    int s2 = received[2] ^ received[3] ^ received[6] ^ received[7];
    int s4 = received[4] ^ received[5] ^ received[6] ^ received[7];
    int errorPosition = s1 + (s2 * 2) + (s4 * 4);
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