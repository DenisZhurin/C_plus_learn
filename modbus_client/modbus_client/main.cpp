#include "connector.h"
#include "parser.h"
#include <iostream>
#include <vector>
#include <cstdint>
#include <csignal>

// README: compile with g++ main.cpp parser.cpp connector.cpp `pkg-config --cflags --libs libmodbus`

int main() {
    //При компиляции проекта на linux машине, убрать ifdef endif!!!
    #ifdef SIGPIPE
    std::signal(SIGPIPE, SIG_IGN); // Игнорировать SIGPIPE, чтобы получать EPIPE в errno
    #endif
    int addr = 0;
    int nb = 20;
    RegisterDescreteConfig descrete_config;
    // RegisterDescreteConfig analogue_config;
    // analogue_config.ReadFromFile("configs/test_ana.csv");
    descrete_config.ReadFromFile("configs/test_bin.csv");

    Connector conn("127.0.0.1", 5020);
    if (conn.Connect() == -1) {
        return 1;
    }

    // 0 - 2500
    // 3000 - 5000
    
    for (int start = 0; start < descrete_config.GetEndAddress(); start += 125) {
        int end = std::min(start + 125, descrete_config.GetEndAddress());
        auto read_reg = conn.ReadRegisterData(start, end - start);
        if (read_reg.errorCode != Connector::ReadRegisterDataResult::ErrorCode::Success) {
            std::cout << "Read failed!\n";
            return 1;
        }
        ParserRegistersBytes parser;
        auto reg_mapping = parser.ParseDicreteSignals(read_reg.registers, addr);
        parser.Print(reg_mapping);
    }
    return 0;
}
