#include "../include/initialization.h"
#include "../include/scenarios.h"
#include <windows.h>

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    Initialization initialization;
    LinearCode linearCode = initialization.initializeLinearCode();
    Channel channel = initialization.initializeChannel();

    initialization.printLinearCodeInitializationStatus(linearCode);
    initialization.printChannelInitializationStatus(channel);

    Scenarios scenarios(linearCode, channel);
    scenarios.runScenarios();
}
