#include "../include/linearCode.h"
#include "../include/channel.h"
#include <iostream>
#include <fstream>
#include <random>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

const vector<double> eps = {0.01, 0.05, 0.1};
const int max_n = 15;
const int matrices_number = 30;
const int message_bits_number = 100000;
const unsigned int seed = 1234;

mt19937 mt(seed);

// Sugeneruoja 'length' ilgio vektoriu kuriame yra 1 ir 0
vector<int> randomBits(int length) {
    uniform_int_distribution<int> distribution(0, 1);
    vector<int> bits;
    for(int i = 0; i < length; i++) {
        bits.push_back(distribution(mt));
    }
    return bits;
}

// Apskaiciuoja padarytu klaidu santyki uzkodavus teksta klaidas taisanciu kodu ir ji dekodavus 
double measureErrorRate(LinearCode& code, Channel& channel, int k) {
    long long blocks = (message_bits_number + k - 1) / k;
    long long wrongBits = 0;
    for(int b = 0; b < blocks; b++) {
        vector<int> message = randomBits(k);
        vector<int> received = channel.sendCode(code.encodeVector(message));
        vector<int> decoded = code.decodeVectorToMessage(code.decodeVector(received));
        for(int i = 0; i < k; i++) {
            if(decoded[i] != message[i]) {
                wrongBits++;
            }
        }
    }
    return (double)wrongBits / (blocks * k);
}

// Apskaiciuoja vektoriaus mediana
double median(vector<double> values) {
    sort(values.begin(), values.end());
    int size = values.size();
    if(size % 2 == 1) {
        return values[size / 2];
    } else {
        return (values[size / 2 - 1] + values[size / 2]) / 2;
    }
}

int main() {
    ofstream fout("experiments/results.csv");
    fout << "ep,n,k,median,min,max" << endl;

    for(double ep : eps) {
        Channel channel(ep, seed);
        vector<vector<string>> heatmap(max_n + 1, vector<string>(max_n + 1, ""));

        for(int n = 1; n <= max_n; n++) {
            for(int k = 1; k <= n; k++) {
                vector<double> errorRates;

                for(int m = 0; m < matrices_number; m++) {
                    vector<vector<int>> A;
                    for(int i = 0; i < k; i++) {
                        A.push_back(randomBits(n - k));
                    }
                    LinearCode code(k, n, 2, A);
                    errorRates.push_back(measureErrorRate(code, channel, k));
                }

                sort(errorRates.begin(), errorRates.end());
                double med = median(errorRates);
                double minRate = errorRates[0];
                double maxRate = errorRates[errorRates.size() - 1];

                heatmap[n][k] = to_string(med);
                fout << to_string(ep) << "," << n << "," << k << "," << to_string(med) << ","
                         << to_string(minRate) << "," << to_string(maxRate) << endl;

                cout << "ep=" << ep << " n=" << n << " k=" << k << " median=" << med << endl;
            }
        }

        string epName = to_string(ep);
        for(int i = epName.size() - 1; i >= 0; i--) {
            if(epName[i] == '0') {
                epName.pop_back();
            } else {
                break;
            }
        }
        string fileName = "experiments/heatmap_ep_" + epName + ".csv";
        ofstream heatmapFile(fileName);
        heatmapFile << "n\\k";
        for(int k = 1; k <= max_n; k++) {
            heatmapFile << "," << k;
        }            
        heatmapFile << endl;
        for(int n = 1; n <= max_n; n++) {
            heatmapFile << n;
            for(int k = 1; k <= max_n; k++) heatmapFile << "," << heatmap[n][k];
            heatmapFile << endl;
        }
    }
    return 0;
}
