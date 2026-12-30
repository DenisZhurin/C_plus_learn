#include "parser.h"

#include <modbus/modbus.h>
#include <fstream>
#include <sstream>
#include <string>


RegisterDescreteConfig::RegisterDescreteConfig() { }

void RegisterDescreteConfig::ReadFromFile(const std::string& file_path) {
    std::ifstream config_bin(file_path);
    if(!config_bin.is_open()){
        throw std::runtime_error("Falied open config file: " + file_path);
    }
    std::string line;
    if(!std::getline(config_bin, line)) {
        throw std::runtime_error("Failed to read header line from " + file_path);
    }
    // Skip headers
    if(!std::getline(config_bin, line)) {
        throw std::runtime_error("Failed to read address line from " + file_path);
    }
    // line = "0,59"
    std::stringstream line_stream(line);
    line_stream >> start_address_;
    char comma;
    line_stream >> comma;
    line_stream >> end_address_;

}

int RegisterDescreteConfig::GetStartAddress() const {
    return start_address_;
}

int RegisterDescreteConfig::GetEndAddress() const {
    return end_address_;
}


Data_type::Data_type(RegKind regkind, int reg_addr, const uint16_t* register_bytes) {
    reg_addr_ = reg_addr;
    kind_ = regkind;
        if(kind_ == RegKind::Float) {
           float_reg_ = modbus_get_float_abcd(register_bytes);
         }
        else if (kind_ == RegKind::Bits){
            bool_reg_ = std::bitset<16>(*register_bytes);
        }
}

int Data_type::GetRegAddr() const {
    return reg_addr_;
}

float Data_type::GetFloatReg() const {
    return float_reg_;
}

int Data_type::GetIntReg() const {
    return int_reg_;
}

RegKind Data_type::GetRegKind() const {
    return kind_;
}

std::bitset<16> Data_type::GetBoolReg() const {
    return bool_reg_;
}
