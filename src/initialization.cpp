#include "../include/initialization.h"
#include "../include/channel.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <random>

using namespace std;

// Leidzia ivesti kodo dimensija
void Initialization::inputK() {
    while(true){
        cout<<"Įveskite tiesinio kodo dimensiją k (k > 0): ";
        string input;
        cin>>input;
        cout<<endl;
        int value = atoi(input.c_str());
        if(to_string(value) == input && value > 0) {
            k = value;
            break;
        }
    }
}

// Leidzia ivesti kodo ilgi
void Initialization::inputN() {
    while(true){
        cout<<"Įveskite tiesinio kodo ilgį n (n >= k): ";
        string input;
        cin>>input;
        cout<<endl;
        int value = atoi(input.c_str());
        if(to_string(value) == input && value >= k) {
            n = value;
            break;
        }
    }
}

// Leidzia ivesti standartines matricos stulpelius po vienetiniu stulpeliu (arbasugeneruoti juos automatiskai)
void Initialization::inputA() {
    if(n > k) {
        string check;
        cout<<"Jei norite patys įvesti standartinio pavidalo generuojančios matricos narius, įveskite 1. Jei norite ją sugeneruoti automatiškai, įveskite bet kokį kitą simbolį: ";
        cin>>check;
        if(check == "1") {
            cout<<"Įveskite standartinio pavidalo generuojančios matricos paskutinių " << n-k << " stulpelių narius (0 arba 1)" << endl;
            for(int i=0; i<k; i++) {
                vector<int> row;
                for(int j=k; j<n; j++) {
                    string val;
                    while(true) {
                        cout<<"Įveskite " << i+1 << "-osios eilutės " << j+1 << "-ąjį narį: ";
                        cin>>val;
                        cout<<endl;
                        if(val == "0" || val == "1") break;
                    }
                    row.push_back(val == "1" ? 1 : 0);
                }
                A.push_back(row);
            }
        } else {
            mt19937 mt(time(nullptr));
            uniform_int_distribution<> distribution(0, q - 1);
            for(int i=0; i<k; i++) {
                vector<int> row;
                for(int j=k; j<n; j++) {
                    int val = distribution(mt);
                    row.push_back(val);
                }
                A.push_back(row);
            }
        }
        cout<<endl;
    }
}

// Leidzia ivesti ep 
void Initialization::inputEp() {
    while(true){
        cout<<"Įveskite simbolio iškraipymo kanale tikimybę ep (0 <= ep <= 1): ";
        string input;
        cin>>input;
        cout<<endl;

        for(auto& symbol : input) {
            if(symbol == ',') symbol = '.';
        }

        bool isNumber = true;
        int dotCount = 0;
        for(auto symbol : input) {
            if(symbol == '.') {
                dotCount++;
            } else if(symbol < '0' || symbol > '9') {
                isNumber = false;
            }
        }

        double value = atof(input.c_str());
        if(isNumber && dotCount <= 1 && input != "." && value >= 0 && value <= 1) {
            ep = value;
            break;
        }

        cout<<"Neteisinga reikšmė. ep turi būti skaičius nuo 0 iki 1 (pvz., 0.05 arba 0,05)"<<endl;
    }
}

// Atspausdina generuojancia matrica, kontroline matrica ir sindromu lentele po tiesinio kodo inicializacijos 
void Initialization::printLinearCodeInitializationStatus(LinearCode& linearCode) {
    cout<<"Jūsų " << linearCode.getK() << " × " << linearCode.getN() << " standartinio pavidalo generuojanti matrica: "<<endl;

    for(int i=0; i<linearCode.getK(); i++) {
        for(int j=0; j<linearCode.getN(); j++) {
            cout << linearCode.getGenerationMatrixEntry(i, j) << " ";
        }
        cout<<endl;
    }

    cout<<"Jūsų " << linearCode.getN() - linearCode.getK() << " × " << linearCode.getN() << " kontrolinė matrica: "<<endl;
     
    for(int i=0; i<n-k; i++) {
        for(int j=0; j<n; j++) {
            cout << linearCode.getControlMatrixEntry(i, j) << " ";
        }
        cout<<endl;
    }

    cout<<"Jūsų kodo sindromų lentelė (sindromas, svoris): " << endl;
    for(const auto& [syndrome, weight] : linearCode.getSyndromeTable()) {
        for(auto symbol : syndrome) {
            cout<<symbol;
        }
        cout<<", ";
        cout<<weight;
        cout<<endl;
    }
}

// Atspausdina ep reiksme po kanalo inicializacijos 
void Initialization::printChannelInitializationStatus(Channel& channel) {
    cout<<"Simbolio iškraipymo kanale tikimybė: "<< channel.getEp() << endl;
    cout<<endl;
}

// Ivykdo tiesinio kodo inicializacija (parametru ivedima) ir grazina sukurta objekta
LinearCode Initialization::initializeLinearCode() {
    inputK();
    inputN();
    inputA();
    LinearCode linearCode(k, n, q, A);
    return linearCode;
}

// Ivykdo kanalo inicializacija (klaidos tikimybes ivedima) ir grazina sukurta objekta
Channel Initialization::initializeChannel() {
    inputEp();
    Channel channel(ep);
    return channel;
}
