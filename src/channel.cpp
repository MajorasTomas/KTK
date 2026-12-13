#include "../include/channel.h"
#include <ctime>

using namespace std;

// Sukuria kanala, kurio atistiktiniu skaiciu generatorius priklauso nuo paleidejo laiko
Channel::Channel(double ep) : ep(ep), mt(time(nullptr)) {};

// Sukuria kanala, kurio atistiktiniu skaiciu generatorius su sekla, gauta is parametru
Channel::Channel(double ep, unsigned int seed) : ep(ep), mt(seed) {};

// Grazina kanalo klaidos tikimybe ep
double Channel::getEp() {
    return ep;
}

// Simuliuoja vektoriaus siuntima simetriniu nepatikimu kanalu su klaidos tikimybe ep ir grazina vektoriu kuriame gali buti padaryta klaidu 
vector<int> Channel::sendCode(const std::vector<int>& inputVector) {
    uniform_real_distribution<double> distribution(0.0, 1.0);
    vector<int> outputVector;
    for(auto symbol : inputVector) {
        if(distribution(mt) < ep) {
            outputVector.push_back((symbol + 1) % 2);
        } else {
            outputVector.push_back(symbol);
        }
    }
    return outputVector;
}