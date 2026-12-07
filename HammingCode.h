#pragma once
#ifndef HAMMINGCODE_H
#define HAMMINGCODE_H
#include <array>
#include <string>
class HammingCode
{
public:
    std::array<int, 8> encode(const std::string &message);
    int correct(std::array<int, 8> &received);
    std::string decode(const std::array<int, 8> &codeword);
};
#endif