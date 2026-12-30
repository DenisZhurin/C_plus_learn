#include <modbus/modbus.h>
#include <iostream>
#include <vector>
#include <bitset>
#include <cstdint>

enum class RegKind { NotSet, Float, Bits };

class Data_type {
public:
//  arguments: RegKind::Float, addr + i, &read_reg[i] = &uint16_t);
    Data_type(RegKind regkind, int reg_addr, uint16_t* register_bytes) {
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


// log.info -> log_2026_12_09.info
// log.info - new empty

// #include <cstdlib>

// int main() {
//     if (const char* env_p = std::getenv("USER")) {
//         std::cout << "USER is: " << env_p << '\n';
//     } else {
//         std::cout << "Environment variable not found.\n";
//     }
// }


int main() {
    modbus_t *ctx = modbus_new_tcp("127.0.0.1", 5020);
    if (!ctx) {
        std::cout << "Unable to allocate libmodbus context\n";
        return -1;
    }

    modbus_set_slave(ctx, 1);

    if (modbus_connect(ctx) == -1) {
        std::cout << "Connection failed: " << modbus_strerror(errno) << "\n";
        modbus_free(ctx);
        return -1;
    }

    int addr = 0; // регистр, с которого начинаем чтение
    int nb = 20;  // количество регистров для чтения за один запрос

    std::vector<uint16_t> read_reg(nb);
    std::vector<Data_type> reg_mapping;

    int readR = modbus_read_registers(ctx, addr, nb, read_reg.data());
    if (readR == -1) {
        std::cout << "Read error: " << modbus_strerror(errno) << "\n";
        modbus_close(ctx);
        modbus_free(ctx);
        return -1;
    }

    // заполняем float-значения
    for (int i = 0; i <= 4; i += 2) {
        Data_type item(RegKind::Float, addr + i, &read_reg[i]);
        reg_mapping.push_back(item);
    }

    // заполняем битовые маски 
    for (int i = 6; i <= 10; ++i) {
        Data_type item(RegKind::Bits, addr + i, &read_reg[i]);
        reg_mapping.push_back(item);
    }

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

    modbus_close(ctx);
    modbus_free(ctx);
    return 0;
}


