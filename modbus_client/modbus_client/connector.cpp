#include "connector.h"
#include <modbus/modbus.h>
#include <bitset>
#include <cerrno>

struct Connector::ModbusImpl {
    modbus_t* ctx = nullptr;
};


Connector::Connector(std::string ip, int port, int slave_id) 
    : ip_(std::move(ip)), port_(port), slave_id_(slave_id), modbus_impl_(new ModbusImpl) {}
         // save connection info: ip, port
    
Connector::~Connector() {
    // 1.2 Disconnect
    Disconnect();
    delete modbus_impl_;
}

void Connector::Disconnect() {
    if(modbus_impl_->ctx) {
        modbus_close(modbus_impl_->ctx);
        modbus_free(modbus_impl_->ctx);
        modbus_impl_->ctx = nullptr;
    }
}
//                                     ModbusImpl
// modbus_impl_ ------------------>   | modbus_t*   ctx   |
//                                                   |
//                                                   V
//                                                  ....
// 

int Connector::Connect() {
    // 1.1 Connect!  
     if (modbus_impl_->ctx) {
        Disconnect();
    }

        modbus_impl_->ctx = modbus_new_tcp(ip_.c_str(), port_);
    if (!modbus_impl_->ctx) {
        std::cout << "Unable to allocate libmodbus context\n";
        return -1;
    }

    if (modbus_set_slave(modbus_impl_->ctx, slave_id_) == -1) {
        std::cout << "Invalid slave ID: " << modbus_strerror(errno) << "\n";
        modbus_free(modbus_impl_->ctx);
        modbus_impl_->ctx = nullptr;
        return -1;
    }

    if (modbus_connect(modbus_impl_->ctx) == -1) {
        std::cout << "Connection failed: " << modbus_strerror(errno) << "\n";
        modbus_free(modbus_impl_->ctx);
        modbus_impl_->ctx = nullptr;
        return -1;
    }
    return 0;
}

bool Connector::is_connection_error(int err) const {
    switch (err) {
        // Разрыв и сброс установленного соединения
        case ECONNRESET:    // ПЛК принудительно закрыл сокет
        case ECONNABORTED:  // Программный разрыв соединения
        case EPIPE:         // Запись в уже закрытый сокет (при отключённом SIGPIPE)
        case ENOTCONN:      // Сокет не подключён
        case EBADF:         // Некорректный дескриптор сокета
        case EIO:           // Ошибка ввода-вывода на уровне сокета/драйвера

        // Таймауты и отказы в подключении
        case ETIMEDOUT:     // Истёк таймаут ответа или подключения
        case ECONNREFUSED:  // Порт закрыт (служба Modbus на ПЛК не запущена)

        // Недоступность сети или узла
        case EHOSTUNREACH:  // Нет маршрута до ПЛК
        case ENETUNREACH:   // Сеть недоступна
        //При компиляции проекта на linux машине, убрать ifdef endif!!!
        #ifdef EHOSTDOWN
        case EHOSTDOWN:     // Удалённый узел выключен
        #endif
        case ENETDOWN:      // Локальный сетевой интерфейс отключён
        case ENETRESET:     // Соединение сброшено при сбое сети
            return true;

        default:
            return false;
    }
}

bool Connector::is_config_error(int err) const {
    switch (err) {
        // 1. Ошибки параметров на стороне приложения / libmodbus
        case EINVAL:        // Некорректный аргумент (nullptr, отрицательное кол-во регистров, неверный дескриптор)
        case EMBMDATA:      // Запрошено слишком много регистров за один раз (> 125 для Holding/Input)
        case EMBBADSLAVE:   // Недопустимый slave_id или ответ пришёл от другого устройства

        // 2. Исключения протокола Modbus (ПЛК на связи, но отклонил запрос из-за неверной конфигурации)
        case EMBXILFUN:     // Illegal function: ПЛК не поддерживает код функции (например, 0x03 вместо 0x04)
        case EMBXILADD:     // Illegal data address: в ПЛК нет регистра по указанному адресу или выход за границы области
        case EMBXILVAL:     // Illegal data value: недопустимое значение в запросе или неверная длина данных
        case EMBXGPATH:     // Gateway path unavailable: шлюз неверно настроен и не может пробросить маршрут
            return true;

        default:
            return false;
    }
}

int Connector::Reconnect(int err) {
    if(is_connection_error(err) == true) {
        Disconnect();
        return Connect();
    }
    return -1;
}

Connector::ReadRegisterDataResult Connector::ReadRegisterData(int addr, int nb) {
    ReadRegisterDataResult result;

    //перенести проверки этиъ ошибок в другой метод
    if (!modbus_impl_ || !modbus_impl_->ctx) {
        result.errorCode = ReadRegisterDataResult::ErrorCode::ConnectionError;
        result.errorNo = ENOTCONN;
        return result;
    }

    if (nb <= 0) {
        result.errorCode = ReadRegisterDataResult::ErrorCode::ConfigError;
        result.errorNo = EINVAL;
        return result;
    }

    result.registers.resize(nb);
    result.startAddress = addr;
    int rc = modbus_read_registers(modbus_impl_->ctx, addr, nb, result.registers.data());
    if (rc == -1) {
        int err = errno;
        result.registers.clear();
        result.errorNo = err;

        if (is_connection_error(err)) {
            result.errorCode = ReadRegisterDataResult::ErrorCode::ConnectionError;
        } else if (is_config_error(err)) {
            result.errorCode = ReadRegisterDataResult::ErrorCode::ConfigError;
        } else {
            result.errorCode = ReadRegisterDataResult::ErrorCode::ReadError;
        }
    }

    return result;
}
