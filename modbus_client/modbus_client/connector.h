#include <iostream>
#include <vector>
#include <bitset>
#include <cstdint>


// Sposob 1
// #include <modbus/modbus.h>
// Sposob 2
// struct _modbus;
// typedef struct _modbus modbus_t; // или: using modbus_t = struct _modbus;
// Sposob 3


class Connector {
public:
    struct ReadRegisterDataResult {
        enum class ErrorCode { Success, ConfigError, ConnectionError, ReadError };
        ErrorCode errorCode = ErrorCode::Success;
        int errorNo = 0;
        int startAddress = 0;
        std::vector<uint16_t> registers;
    };

    Connector(std::string ip, int port, int slave_id = 1);
    ~Connector();

    ReadRegisterDataResult ReadRegisterData(int addr, int nb);
    void Disconnect();
    int Connect();
    int Reconnect(int err);
    bool is_connection_error(int err) const;
    bool is_config_error(int err) const;

private:
    struct ModbusImpl;
    std::string ip_;
    int port_;
    int slave_id_;
    ModbusImpl* modbus_impl_ = nullptr; 
    //int addr = 0; // регистр, с которого начинаем чтение
    //int nb = 20;  // количество регистров для чтения за один запрос
};
