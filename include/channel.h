#pragma once
#include <vector>
#include <random>

class Channel {
    private:
        double ep;
        std::mt19937 mt;

    public:
        Channel(double ep);
        Channel(double ep, unsigned int seed);
        double getEp();
        std::vector<int> sendCode(const std::vector<int>& inputVector);
};