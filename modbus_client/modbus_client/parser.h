#include <iostream>
#include <vector>
#include <bitset>
#include <cstdint>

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
*/
class RegisterDescreteConfig {
public:
    RegisterDescreteConfig();

    void ReadFromFile(const std::string& file_path);
    int GetStartAddress() const;
    int GetEndAddress() const;
private:
    int start_address_ = 0;
    int end_address_ = 0;
};



enum class RegKind { NotSet, Float, Bits };

// 1. Register
//    - bits
//    - int
//    - sec
//    - milisec

// 2. Two registers
//    - float


// 2. Signal
//    a) analog
//       - float
//       - quality
//       - time

// Discrete signal - bit
// Analogue signal:

struct AnalogueSignal {
    float value = 0.0f;
    std::bitset<16> bool_reg_;

    int Quality() {
        // bool_reg_ ?
        return 0;
    }
};

class Data_type {
public:
//  arguments: RegKind::Float, addr + i, &read_reg[i] = &uint16_t);
    Data_type(RegKind regkind, int reg_addr, const uint16_t* register_bytes);

    int GetRegAddr() const;
    float GetFloatReg() const;
    int GetIntReg() const;
    RegKind GetRegKind() const;
    std::bitset<16> GetBoolReg() const;


private:
    int reg_addr_ = 0;                     // Адрес начального регистра
    RegKind kind_ = RegKind::NotSet;        // Тип данных в этом элементе
    float float_reg_ = 0.0f;
    int int_reg_ = 0;
    std::bitset<16> bool_reg_;
};



class ParserRegistersBytes {
    // 3. Parse Bytes
    // TODO
    // std::vector<uint16_t> read_reg -> std::vector<Data_type> reg_mapping;
public:
    std::vector<Data_type> ParseDicreteSignals(const std::vector<uint16_t>& read_reg, int addr) {
        return {};
    }
    std::vector<AnalogueSignal> ParseAnalogueSignals(const std::vector<uint16_t>& read_reg) {
        AnalogueSignal as;
        return {};
    }
    // std::vector<Data_type> ParseBytes(const std::vector<uint16_t>& read_reg, int addr = 0) const {
    //     std::vector<Data_type> reg_mapping;
    //     //минимальный размер вектора = 11
    //     if (read_reg.size() < 11) {
    //         return reg_mapping;
    //     }

    //     // заполняем float-значения (reg 0...5)
    // for (int i = 0; i <= 4; i += 2) {
    //     Data_type item(RegKind::Float, addr + i, &read_reg[i]);
    //     reg_mapping.push_back(item);
    // }
    // // заполняем битовые маски (reg 6...10)
    // for (int i = 6; i <= 10; ++i) {
    //     Data_type item(RegKind::Bits, addr + i, &read_reg[i]);
    //     reg_mapping.push_back(item);
    // } 
    //     return reg_mapping;
    // }

    void Print(const std::vector<Data_type>& reg_mapping) const {
        // вывод элементов из reg_mapping
    for (const auto& entry : reg_mapping) {
        if (entry.GetRegKind() == RegKind::Float) {
            std::cout << "reg[" << entry.GetRegAddr() << "] = " << entry.GetFloatReg() << "\n";
        } else if (entry.GetRegKind() == RegKind::Bits) {
            for (int j = 0; j < 16; ++j) {
                std::cout << "reg[" << entry.GetRegAddr() << "] bit[" << j << "] = "
                            << entry.GetBoolReg()[j] << "\n";
            }
        }
    }
    }
};
