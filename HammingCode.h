#pragma once
#ifndef HAMMINGCODE_H
#define HAMMINGCODE_H
#include <array>
#include <string>
class HammingCode
{
public:
    std::array<int, 8> encode(const std::string &message);
    std::array<int, 4> calculateSyndrome(const std::array<int, 8> &received);
    int correct(std::array<int, 8> &received);

    std::string decode(const std::array<int, 8> &codeword);
    int calculateWeight(const std::array<int, 8> &codeword);
    int calculateDistance(const std::array<int, 8> &first, const std::array<int, 8> &second);
    int calculateMinimumDistance();
};
#endif