#include "../include/scenarios.h"
#include <windows.h>
#include <fstream>
#include <filesystem>
#include <sstream>
#include <iostream>
#include <limits>

using namespace std;

// Sukuria tiesinio kodo ir kanalo objektus
Scenarios::Scenarios(LinearCode& linearCode, Channel& channel) : linearCode(linearCode), channel(channel) {}

// Vercia vektoriu sudaryta is 1 ir 0 i atitinkama stringa
string vectorToString(const vector<int>& v) {
    string text = "";
    for(auto symbol : v) {
        text += (symbol == 0) ? '0' : '1';
    }
    return text;
}

// Vercia stringa sudaryta is 1 ir 0 i atitinkama vektoriu
vector<int> stringToVector(const string& text) {
    vector<int> result;
    for(auto symbol : text) {
        if(symbol == '0') {
            result.push_back(0);
        } else {
            result.push_back(1);
        }
    }
    return result;
}

// Suranda kuriuose kanalu siusto vektoriaus bituose buvo padarytos klaidos
vector<int> findMistakesIndexes(const vector<int>& encodedVector, const vector<int>& sentVector) {
    vector<int> result;
    for(int i=0; i<encodedVector.size(); i++) {
        if(encodedVector[i] != sentVector[i]) {
            result.push_back(i);
        }  
    }
    return result;
}

// Suranda kuriuose kanalu siusto vektoriaus bituose buvo padarytos klaidos
vector<int> findMistakesStringIndexes(const string& originalMessage, const string& receivedMessage) {
    vector<int> result;
    for(int i=0; i<originalMessage.length(); i++) {
        if(originalMessage[i] != receivedMessage[i]) {
            result.push_back(i);
        }  
    }
    return result;
}

// Pavercia teksta i vektoriu sudaryta is teksto bitu reprezentacijos (is 1 ir 0)   
vector<int> textToBits(const string& text) {
    vector<int> bits;
    for(char c : text) {
        for(int i=7; i>=0; i--) {
            bits.push_back((c >> i) & 1);
        }
    }
    return bits;
}

// Pavercia vektoriu sudaryta is 1 ir 0 i tekstine reprezentacija
string bitsToText(const vector<int>& bits) {
    string text;
    for(int i=0; i<bits.size(); i+=8) {
        int byte = 0;
        for(int j=0; j<8; j++) {
            byte = byte * 2 + bits[i+j];
        }
        text += (char)byte;
    }
    return text;
}

// Suskaido vektoriu i vektoriu, kuriame issaugoti vektoriai, kuriu ilgis yra 'pieceLength. Kad visi vektoriai butu vienodo ilgio, gale pridedami papildomi 0  
vector<vector<int>> splitIntoPieces(const vector<int>& bits, int pieceLength) {
    vector<vector<int>> output;
    int artificalEndingBitsCount = (pieceLength - bits.size() % pieceLength) % pieceLength;
    vector<int> divisbleVector = bits;
    for(int i=0; i<artificalEndingBitsCount; i++) {
        divisbleVector.push_back(0);
    }
    int parts = divisbleVector.size() / pieceLength;
    for(int i=0; i<parts; i++) {
        vector<int> piece;
        for(int j=0; j<pieceLength; j++) {
            piece.push_back(divisbleVector[i*pieceLength + j]);
        }
        output.push_back(piece);
    }
    return output;
}

// Vektorius sudarytas is vektoriu kuriame yra vienodo ilgio vektoriai sudaryti tik is 1 ir 0 yra sujungiamas i viena ilga vektoriu. Skaidant vektoriu gale dirbtinai prideti liekamieji 0 atgal i sujungta vektoriu neitraukiami
vector<int> joinPieces(const vector<vector<int>>& pieces, int originalLength) {
    vector<int> output;
    for(int i=0; i<pieces.size(); i++) {
        for(int j=0; j<pieces[i].size(); j++) {
            output.push_back(pieces[i][j]);
            if(output.size() == originalLength) break;
        }
    }
    return output;
}

// Vektorius sudarytas is 1 ir 0 issiunciamas kanalu jo nekoduojant
std::vector<int> Scenarios::sendBitsWithoutCode(const std::vector<int>& bits) {
    vector<vector<int>> pieces = splitIntoPieces(bits, linearCode.getK());
    vector<vector<int>> sentPieces;
    for(const auto& piece : pieces) {
        sentPieces.push_back(channel.sendCode(piece));
    }
    return joinPieces(sentPieces, bits.size());
}

// Uzkoduotas Vektorius sudarytas is 1 ir 0 issiunciamas kanalu ir paskui dekoduojamas (grazinamas vektorius neturi gale pridetu papildomu 0)
std::vector<int> Scenarios::sendBitsWithCode(const std::vector<int>& bits) {
    vector<vector<int>> pieces = splitIntoPieces(bits, linearCode.getK());
    vector<vector<int>> encodedPieces;
    for(const auto& piece : pieces) {
        encodedPieces.push_back(linearCode.encodeVector(piece));
    }
    vector<vector<int>> sentPieces;
    for(const auto& encodedPiece : encodedPieces) {
        sentPieces.push_back(channel.sendCode(encodedPiece));
    }
    vector<vector<int>> decodedPieces;
    for(const auto& sentPiece : sentPieces) {
        decodedPieces.push_back(linearCode.decodeVector(sentPiece));
    }
    vector<vector<int>> decodedMessages;
    for(const auto& decodedPiece : decodedPieces) {
        decodedMessages.push_back(linearCode.decodeVectorToMessage(decodedPiece));
    }
    return joinPieces(decodedMessages, bits.size());
}

// Patikrina ar ivestas dvejetainis vektorius yra tinkamo formato (atitinka ilgi ir yrasudarytas tik is 1 ir 0) 
bool checkIsVectorTextCorrectFormat(const string& text, int length) {
    if(text.length() != length) return false;
    for(auto symbol : text) {
        if(symbol != '0' && symbol != '1') return false;
    }
    return true;
}

// Simuliuoja 1 scenariju, kur vartotojas gali kanalu issiusti k ilgio vektoriu
void Scenarios::runVectorScenario() {
    while(true) {
        string messageText;
        cout<<"Įveskite dvejetainį "<<linearCode.getK()<<" simbolių ilgio pranešimą: "<<endl;
        cin>>messageText;
        cout<<endl;
        if(!checkIsVectorTextCorrectFormat(messageText, linearCode.getK())){
            cout<<"Pranešimas turi būti "<<linearCode.getK()<<" simbolių ilgio dvejetainis vektorius"<<endl;
            continue;
        }
        vector<int> message = stringToVector(messageText);
        vector<int> encodedVector = linearCode.encodeVector(message);
        string encodedVectorText = vectorToString(encodedVector);
        vector<int> sentVector = channel.sendCode(encodedVector);
        string sentVectorText = vectorToString(sentVector);

        vector<int> mistakesIndexes = findMistakesIndexes(encodedVector, sentVector);

        cout<<"Pranešimas "<<messageText<<" užkoduotas vektoriumi "<<encodedVectorText<<endl;
        cout<<"Iš kanalo išėjo vektorius: "<<sentVectorText<<", klaidų skaičius: "<<mistakesIndexes.size();

        if(mistakesIndexes.size() > 0) {
            cout<<", klaidų pozicijos: ";
            for(auto index : mistakesIndexes) {
                cout<<index+1<<" ";  
            }
        }
        cout<<endl;
        
        string changedVectorText;
        cout<<"Ar norite pakeisti išsiųstą vektorių? Jei taip, įveskite naują "<<linearCode.getN()<<" simbolių ilgio dvejetainį vektorių. Jei ne, įveskite bet kokį kitą tekstą: "<<endl;
        cin>>changedVectorText;
        cout<<endl;
        if(checkIsVectorTextCorrectFormat(changedVectorText, linearCode.getN())) {
            sentVector = stringToVector(changedVectorText);
            cout<<"Išsiųstas vektorius pakeistas į: "<<changedVectorText<<endl;
        } else {
            cout<<"Išsiųstas vektorius nepakeistas"<<endl;
        }

        cout<<"Išsiųstas pranešimas: "<<messageText<<endl;
        cout<<"Išsiųstas vektorius: "<<sentVectorText<<endl;
        if(checkIsVectorTextCorrectFormat(changedVectorText, linearCode.getN())) {
        cout<<"Pakeistas vektorius: "<<changedVectorText<<endl;
        }
        vector<int> decodedVector = linearCode.decodeVector(sentVector);
        string decodedVectorText = vectorToString(decodedVector);
        cout<<"Dekoduotas vektorius: "<<decodedVectorText<<endl;

        vector<int> decodedMessage = linearCode.decodeVectorToMessage(decodedVector);
        string decodedMessageText = vectorToString(decodedMessage);
        cout<<"Dekoduotas pranešimas: "<<decodedMessageText<<endl;

        vector<int> mistakesStringIndexes = findMistakesStringIndexes(messageText, decodedMessageText);
        cout<<"Klaidų pranešime skaičius: "<< mistakesStringIndexes.size();
        if(mistakesStringIndexes.size() > 0) {
            cout<<", klaidų pozicijos: ";
            for(auto index : mistakesStringIndexes) {
               cout<<index+1<<" ";  
            }
            cout<<endl;
        }
        cout<<endl;
        break;
    }    
}

// Simuliuoja 2 scenariju, kur vartotojas gali kanalu issiusti norimo ilgio teksta su keliomis netusciomis eilutemis
void Scenarios::runTextScenario() {
    string text;
    cout<<"Įveskite tekstą (gali būti kelios eilutės). Baigę, įveskite tuščią eilutę:"<<endl;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string line;
    bool firstLine = true;
    while(getline(cin, line) && !line.empty()) {
        if(!firstLine) {
            text += '\n';
        }
        text += line;
        firstLine = false;
    }
    cout<<endl;
    cout<<"Originalus tekstas: "<<endl;
    cout<<text<<endl;
    cout<<endl;
    vector<int> textBits = textToBits(text);
    cout<<"Rezultatas, siunčiant kanalu nekoduojant: "<<endl;
    vector<int> bitsWithoutCode = sendBitsWithoutCode(textBits);
    string textWithoutCode = bitsToText(bitsWithoutCode);
    cout<<textWithoutCode<<endl;
    cout<<endl;
    cout<<"Rezultatas, siunčiant kanalu koduojant: "<<endl;
    vector<int> bitsWithCode = sendBitsWithCode(textBits);
    string textWithCode = bitsToText(bitsWithCode);
    cout<<textWithCode<<endl;
    cout<<endl;
}

// Simuliuoja 3 scenariju, kur vartotojas gali kanalu issiusti nuotrauka, 24 bitu BMP nuotrauka
void Scenarios::runImageScenario() {
    string path;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    while(true) {
        cout<<"Įveskite 24 bitų BMP paveikslėlio adresą jūsų kompiuteryje: ";
        getline(cin, path);
        if(path.size() >= 2 && path.front() == '"' && path.back() == '"') {
            path = path.substr(1, path.size() - 2);
        }
        ifstream file(filesystem::u8path(path), ios::binary);
        if(!file) {
            cout<<"Nepavyko atidaryti failo"<<endl;
            continue;
        }
        stringstream buffer;
        buffer << file.rdbuf();
        string bytes = buffer.str();
        if(bytes.size() < 54 || bytes[0] != 'B' || bytes[1] != 'M') { 
            cout<<"Failas nėra BMP formato"<<endl;
            continue;
        }
        int bitsPerPixel = (unsigned char)bytes[28] + (unsigned char)bytes[29] * 256;
        if(bitsPerPixel != 24) { 
            cout<<"Failas nėra 24 bitų BMP"<<endl;
            continue;
        }
        unsigned int pixelOffset = (unsigned char)bytes[10]
                + (unsigned char)bytes[11] * 256u
                + (unsigned char)bytes[12] * 65536u
                + (unsigned char)bytes[13] * 16777216u;
        if(pixelOffset < 54 || pixelOffset > bytes.size()) {
            cout<<"BMP failo antraštė pažeista"<<endl;
            continue;
        }
        string header = bytes.substr(0, pixelOffset);
        string pixels = bytes.substr(pixelOffset);
        vector<int> pixelBits = textToBits(pixels);
        string pixelsWithoutCode = bitsToText(sendBitsWithoutCode(pixelBits));
        string pixelsWithCode = bitsToText(sendBitsWithCode(pixelBits));
        string basePath = path.substr(0, path.size() - 4);
        string pathWithoutCode = basePath + "_be_kodo.bmp";
        string pathWithCode    = basePath + "_su_kodu.bmp";
        ofstream outWithoutCode(filesystem::u8path(pathWithoutCode), ios::binary);
        outWithoutCode.write(header.data(), header.size());
        outWithoutCode.write(pixelsWithoutCode.data(), pixelsWithoutCode.size());
        outWithoutCode.close();
        ofstream outWithCode(filesystem::u8path(pathWithCode), ios::binary);
        outWithCode.write(header.data(), header.size());
        outWithCode.write(pixelsWithCode.data(), pixelsWithCode.size());
        outWithCode.close();
        ShellExecuteW(NULL, L"open", filesystem::u8path(path).wstring().c_str(), NULL, NULL, SW_SHOWNORMAL);
        ShellExecuteW(NULL, L"open", filesystem::u8path(pathWithoutCode).wstring().c_str(), NULL, NULL, SW_SHOWNORMAL);
        ShellExecuteW(NULL, L"open", filesystem::u8path(pathWithCode).wstring().c_str(), NULL, NULL, SW_SHOWNORMAL);
        cout<<endl;
        cout<<"Originali nuotrauka: "<<path.c_str()<<endl;
        cout<<"Nuotrauka, siųsta nekoduojant: "<<pathWithoutCode.c_str()<<endl;
        cout<<"Nuotrauka, siųsta koduojant: "<<pathWithCode.c_str()<<endl;
        cout<<endl;
        break;
    }
}

// Realizuoja vartotojo sasaja konsoleje, kuri vartotojui leidzia pasirinkti scenarijus ir vykdyti juos kiek nori kartu
void Scenarios::runScenarios() {
    string choice;
    while(true) {
        cout<<"Įveskite, kurį scenarijų (1, 2 ar 3) norite vykdyti. Norėdami baigti, įveskite bet kokį kitą simbolį: ";
        cin>>choice;
        cout<<endl;

        if(choice == "1") {
            runVectorScenario();
        } else if(choice == "2") {
            runTextScenario();
        } else if (choice == "3") {
            runImageScenario();
        } else {
            break;
        }
    }
}