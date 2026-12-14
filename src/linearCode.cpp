#include "../include/linearCode.h"

using namespace std;

// Sukuria generuojancia matrica, kontroline matrica ir sindromu lentele
LinearCode::LinearCode(int k, int n, int q, vector<vector<int>> A) : k(k), n(n), q(q), G(k, vector<int>(n, 0)), H(n-k, vector<int>(n, 0)) {
    createGenerationMatrix(A);
    createControlMatrix();
    createSyndromeTable();
}

// Sukuria generuojancia matrica, A atitinka nevienetinius matricos stulpelius  
void LinearCode::createGenerationMatrix(vector<vector<int>> A) {
    for(int i=0; i<k; i++) {
        for(int j=0; j<k; j++) {
            if(i==j) {
                G[i][j] = 1;
            } else {
                G[i][j] = 0;
            }
        }
    }

    for(int i=0; i<k; i++) {
        for(int j=k; j<n; j++) {
            G[i][j] = A[i][j-k];
        }
    }
}

// Sukuria kontroline matrica, po to kai jau egzistuoja generuojanti matrica
void LinearCode::createControlMatrix() {
    for(int i=0; i<k; i++) {
        for(int j=0; j<n-k; j++) {
            H[j][i] = G[i][j+k];
        }
    }

    for(int i=0; i<n-k; i++) {
        for(int j=0; j<n-k; j++) {
            if(i==j) {
                H[i][j+k] = 1;
            } else {
                H[i][j+k] = 0;
            }         
        }
    }
}

// Apskaiciuoja vektoriaus sindroma, padauginant kontroline matrica is ivesties (ilgio n) vektoriaus 
vector<int> LinearCode::calculateSyndrome(const vector<int>& V) {
    vector<int> output;
    for(int i=0; i<n-k; i++) {
        int sum = 0;
        for(int j=0; j<n; j++) {
            sum += H[i][j] * V[j];
        }
        output.push_back(sum % 2);
    }
    return output;
}

// Uzkoduoja vektoriu padauginant ivesties (ilgio k) vektoriu is generuojancios matricos 
vector<int> LinearCode::encodeVector(const vector<int>& V) {
    vector<int> output;
    for(int i=0; i<n; i++) {
        int sum = 0;
        for(int j=0; j<k; j++) {
            sum += V[j] * G[j][i];
        }
        output.push_back(sum % 2);
    }
    return output;
}

// Dekoduoja vektoriu grandininiu (step-by-step) algoritmu: paeiliui kiekvienai pozicijai i = 1..n prie vektoriaus pridedamas vektorius e_i
// (vienas vienetas i-oje pozicijoje). Jei gauto vektoriaus sindroma atitinkantis lyderio svoris lenteleje mazesnis, vektorius pakeiciamas.
// Baigiama, kai gautas svoris tampa 0 - tada yra grazinamas dekoduota n ilgio kodo zodis
vector<int> LinearCode::decodeVector(const vector<int>& V) {  
    vector<int> decodedVector = V;
    vector<int> syndrome = calculateSyndrome(decodedVector);
    int weight = syndromeTable[syndrome];
    for(int i=0; i<n; i++) {
        vector<int> tempDecodedVector = decodedVector;
        tempDecodedVector[i] = (tempDecodedVector[i] + 1) % 2;
        vector<int> tempSyndrome = calculateSyndrome(tempDecodedVector);
        int tempWeight = syndromeTable[tempSyndrome];
        if(weight > tempWeight) {
            decodedVector = tempDecodedVector;
            weight = tempWeight;
        }
        if(weight == 0) {
            break;
        }
    } 
    return decodedVector;
}

// Dekoduotas vektorius paverciamas i pranesima paliekant pirmus k simboliu (kadangi koduojant vektoriu jis yra dauginamas is vienetines matricos, tai uzkoduojant vektoriu pirmi k simboliu sutampa su pradiniu pranesimu)
std::vector<int> LinearCode::decodeVectorToMessage(std::vector<int> V) {
    V.resize(k);
    return V;
}

// Apskaičiuojami visų dvejetainiu 'weight' svorio (ir 'remaining' ilgio pirmoje iteracijoje) vektorių sindromai. Jei visi sindromai lenteleje turi jiems priskirtus svorius, funkcija nutraukiama 
void LinearCode::recursionWeightN(vector<int> A, int weight, int remaining, int start) {
    if(remaining == 0) {
        vector<int> result = calculateSyndrome(A);
        if(syndromeTable.count(result) == 0) {
            syndromeTable[result] = weight;
        }
        return;
    }
    for(int i=start; i<=n-remaining; i++) {
        if(syndromeTable.size() == syndromeCount) break;
        vector<int> B = A;
        B[i] = 1;
        recursionWeightN(B, weight, remaining-1, i+1);
    }
}

// Suformuojama sindromo lentelėje recursionWeightN() funkcijos pagalba, ją leidžiant su skirtingais svoriais nuo 1 iki n
void LinearCode::createSyndromeTable() {
    syndromeCount = 1;
    for(int i=0; i<n-k; i++) {
        syndromeCount *= q;
    } 

    for(int i=0; i<=n; i++) {
        vector<int> leaderContestant(n, 0);
        recursionWeightN(leaderContestant, i, i, 0);
        if(syndromeTable.size() == syndromeCount) break;
    }
}

// Grazina generuojancios matricos irasa i-oje eiluteje ir j-ame stulpelyje 
int LinearCode::getGenerationMatrixEntry(int i, int j) {
    return G[i][j];
}

// Grazina kontrolines matricos irasa i-oje eiluteje ir j-ame stulpelyje 
int LinearCode::getControlMatrixEntry(int i, int j) {
    return H[i][j];
}

// Grazina kodo ilgi
int LinearCode::getN() {
    return n;
}

// Grazina kodo dimensija
int LinearCode::getK() {
    return k;
}

// Grazina sindromo lenteles dydi
int LinearCode::getSyndromeCount() {
    return syndromeCount;
}

// Grazina sindromo lentele
const map<vector<int>, int>& LinearCode::getSyndromeTable() {
    return syndromeTable;
}