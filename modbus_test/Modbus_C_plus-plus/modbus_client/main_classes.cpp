#include <modbus/modbus.h>
#include <iostream>
#include <vector>
#include <bitset>
#include <cstdint>

enum class RegKind { NotSet, Float, Bits };

class Data_type {
public:
//  arguments: RegKind::Float, addr + i, &read_reg[i] = &uint16_t);
    Data_type(RegKind regkind, int reg_addr, const uint16_t* register_bytes) {
        reg_addr_ = reg_addr;
        kind_ = regkind;
        if(kind_ == RegKind::Float) {
            float_reg_ = modbus_get_float_abcd(register_bytes);
        }
        else if (kind_ == RegKind::Bits){
            bool_reg_ = std::bitset<16>(*register_bytes);
        }
    }

    int GetRegAddr() const {
        return reg_addr_;
    }

    float GetFloatReg() const {
        return float_reg_;
    }

    int GetIntReg() const {
        return int_reg_;
    }

    RegKind GetRegKind() const {
        return kind_;
    }

    std::bitset<16> GetBoolReg() const {
        return bool_reg_;
    }

    // 1. std::vector<std::bitset<16>>
    // {{0...15}, {0...15},}
    // 2. std::vector<float> 
    
    // 1. std::bitset<16>
    // 2. float
    // std::vector<Data_type>
private:
    int reg_addr_ = 0;                     // Адрес начального регистра
    RegKind kind_ = RegKind::NotSet;        // Тип данных в этом элементе
    float float_reg_ = 0.0f;
    int int_reg_ = 0;
    std::bitset<16> bool_reg_;
};

class Connector {
public:
    Connector(std::string ip, int port, int slave_id = 1) : ip_(std::move(ip)), port_(port), slave_id_(slave_id) {}
        // save connection info: ip, port
    
    ~Connector() {
        // 1.2 Disconnect
        if(ctx_){
            modbus_close(ctx_);
            modbus_free(ctx_);
        }
    }
    int Connect() {
        // 1.1 Connect!
        ctx_ = modbus_new_tcp(ip_.c_str(), port_);
        if (!ctx_) {
            std::cout << "Unable to allocate libmodbus context\n";
            return -1;
        }

        modbus_set_slave(ctx_, 1);

        if (modbus_connect(ctx_) == -1) {
            std::cout << "Connection failed: " << modbus_strerror(errno) << "\n";
            modbus_free(ctx_);
            ctx_ = nullptr;
            return -1;
        }
        return 0;
    }

    std::vector<uint16_t> ReadRegisterData(int addr, int nb) {
        // addr - регистр, с которого начинаем чтение
        // nb - количество регистров для чтения за один запрос
        // 2.
        std::vector<uint16_t> read_reg(nb);
        // TODO!
         int readR = modbus_read_registers(ctx_, addr, nb, read_reg.data());
        if (readR == -1) {
            std::cout << "Read error: " << modbus_strerror(errno) << "\n";
        }
        return read_reg;
    }
private:
    std::string ip_;
    int port_;
    int slave_id_;
    modbus_t *ctx_ = nullptr; 
    //int addr = 0; // регистр, с которого начинаем чтение
    //int nb = 20;  // количество регистров для чтения за один запрос
};

class ParserRegistersBytes {
    // 3. Parse Bytes
    // TODO
    // std::vector<uint16_t> read_reg -> std::vector<Data_type> reg_mapping;
public:
    std::vector<Data_type> Parse(const std::vector<uint16_t>& read_reg, int addr = 0) const
    {
        std::vector<Data_type> reg_mapping;
        //минимальный размер вектора = 11
        if (read_reg.size() < 11) {
            return reg_mapping;
        }

        // заполняем float-значения (reg 0...5)
    for (int i = 0; i <= 4; i += 2) {
        Data_type item(RegKind::Float, addr + i, &read_reg[i]);
        reg_mapping.push_back(item);
    }
    // заполняем битовые маски (reg 6...10)
    for (int i = 6; i <= 10; ++i) {
        Data_type item(RegKind::Bits, addr + i, &read_reg[i]);
        reg_mapping.push_back(item);
    } 
    return reg_mapping;
    }
    void Print(const std::vector<Data_type>& reg_mapping) const 
    {
        // вывод элементов из reg_mapping
    for (const auto& entry : reg_mapping) {
        if (entry.GetRegKind() == RegKind::Float) {
            std::cout << "reg[" << entry.GetRegAddr() << "] = " << entry.GetFloatReg() << "\n";
        } else if (entry.GetRegKind() == RegKind::Bits) {
            for (int j = 0; j < 16; ++j) {
                std::cout << "reg[" << (entry.GetRegAddr() + j) << "] bit[" << j << "] = "
                            << entry.GetBoolReg()[j] << "\n";
            }
        }
    }
    }
};
/*
class Config {
    void ReadFromFile() {
        //...
    }
    std::string GetSwitchIp() {
        return ip_;
    }
private:
    std::string ip_ = "127.0.0.1";
    int port_ = 5020;
};

class RegisterConfig {
    // ??????
};
*/
int main() {
    int addr = 0;
    int nb = 20;

    Connector conn("127.0.0.1", 5020);
    if (conn.Connect() == -1) {
        return 1;
    }

    auto read_reg = conn.ReadRegisterData(addr, nb);

    ParserRegistersBytes parser;
    auto reg_mapping = parser.Parse(read_reg, addr);
    parser.Print(reg_mapping);

    return 0;

    // 1.2 Disconnect (Destructor)
    //modbus_close(ctx);
    //modbus_free(ctx);
    return 0;
}
