#include <iostream>
#include <string>


class MyExeption : public std::runtime_error {
public:
    enum class ErrorCode { NegativeWithdrawAmount, ZeroWithdrawAmount, NoEnoughBalance};
private:
    ErrorCode error_code_;
public:
    MyExeption(ErrorCode code, const std::string& message) 
    : std::runtime_error(message), error_code_(code) {}
    
    ErrorCode code() const {
        return error_code_;
    }
};

int main() {
    try {
        throw MyExeption(MyExeption::ErrorCode::NoEnoughBalance, "error!");

    } catch (const MyExeption& ex) {
        std::cout << "ex.what(): " << ex.what() << '\n';
        
        if (ex.code() == MyExeption::ErrorCode::NoEnoughBalance) {
            std::cout << "Not enough balance for withdrawal!\n";
        }
    }
}


// class BankAccount {
// private: 
//     int balance_ = 0;
// public:
//     BankAccount(int balance) :balance_(balance) { }

//     int GetBalance() {
//         return balance_;
//     }

//     void Withdraw(int amount) {
//         if (amount == 0 ){
//             //"Balance: " + std::to_string(balance_)
//             throw std::invalid_argument("WithdrawErrorZeroAmount");
//         }
//         else if (amount < 0) {
//             throw std::invalid_argument("Error! Amount < 0. Function Withdraw.");
//         }
//         else if (amount > balance_) {
//             throw std::runtime_error("Error! Insufficient funds. Function Withdraw. amount = " + 
//                 std::to_string(amount) + " " + "balance = " + std::to_string(balance_));
//         }
//         balance_ -= amount; 
//     } 
// };

// Errors:
// 1. If amount <= 0, throw std::invalid_argument.
// 2. If amount > balance, throw std::runtime_error.

// int main() {
//     BankAccount ba(100);
//     std::cout << ba.GetBalance() << '\n';
    
//     try{
//         ba.Withdraw(150);
//         std::cout << ba.GetBalance() << '\n';
//     } catch (const std::invalid_argument& ex) {
//         std::cout << "Catch: invalid_argument\n";
        
//         if (std::string(ex.what()) == "WithdrawErrorZeroAmount") {
//             std::cout << ex.what() << ". Amount == 0" << "\n";
//         }
//         if (std::string(ex.what()) == "Error! Amount < 0. Function Withdraw.") {
//             std::cout << ex.what() << "\n";
//         }
//     } catch (const std::runtime_error& ex) {
//         std::cout << "Catch: runtime_error\n";
//         std::cout << ex.what() << "\n";        
//     }
// }


// int Divide(int a, int b) {
//     int result;

//     if (b == 0) {
//         throw std::logic_error("Divide by zero. Function: Divide. a= " + std::to_string(a) + ", b = " + std::to_string(b));
//     }

//     result = a / b;

//     return result;
// }

// exception 
//     |                  |                |
//     V                  V                V
//  runtime_error     logic_error          ...

// https://en.cppreference.com/cpp/error/exception

// int main() {
//     try {
//         std::cout << Divide(10, 0) << '\n';
//     } catch (const std::logic_error& ex) {
//         std::cout << "Logic_error: divide by zero.\n";
//     } catch (const std::runtime_error& ex) {
//         std::cout << "Runtime_error: divide by zero.\n";
//         std::cout << "Message: " << ex.what() << '\n';
//     }
// }

// SPOSOB 1

// struct DivideResult {
//     int error = 0; // error = 1 -> b == 0, error = 2 -> ???
//     int result = 0;
// };

// DivideResult Divide(int a, int b) {
//     DivideResult result;
    
//     if (b == 0) {
//         result.error = 1;
//         return result;
//     }
    
//     result.result = a / b;
//     result.error = 0;
//     return result;
// }

// int main() {
//     auto result = Divide(10, 5);

//     if (result.error != 0) {
//         std::cout << "Cant divide! b == 0\n";
//     } else {
//         std::cout << result.result << '\n';
//     }
// }
