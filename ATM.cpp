#include <iostream>
#include <iomanip>
#include <string>

class ATM {
private:
    std::string pin;
    double balance;

public:
    ATM() : pin("1234"), balance(1000.0) {}

    bool login() {
        std::string input;
        int attempts = 3;
        while (attempts--) {
            std::cout << "Введите PIN (осталось попыток: " << attempts + 1 << "): ";
            std::cin >> input;
            if (input == pin) {
                std::cout << "Доступ разрешён.\n";
                return true;
            }
            std::cout << "Неверный PIN!\n";
        }
        std::cout << "Карта заблокирована.\n";
        return false;
    }

    void show_balance() const {
        std::cout << "Баланс: $" << std::fixed << std::setprecision(2) << balance << "\n";
    }

    void withdraw() {
        double amount;
        std::cout << "Сумма для снятия: $";
        std::cin >> amount;
        if (amount <= 0) {
            std::cout << "Сумма должна быть > 0\n";
        } else if (amount > balance) {
            std::cout << "Недостаточно средств\n";
        } else {
            balance -= amount;
            std::cout << "Снято: $" << amount << "\n";
            show_balance();
        }
    }

    void deposit() {
        double amount;
        std::cout << "Сумма для внесения: $";
        std::cin >> amount;
        if (amount <= 0) {
            std::cout << "Сумма должна быть > 0\n";
        } else {
            balance += amount;
            std::cout << "Внесено: $" << amount << "\n";
            show_balance();
        }
    }

    void menu() {
        char choice;
        do {
            std::cout << "\n--- Банкомат ---\n";
            std::cout << "1. Баланс\n2. Снятие\n3. Пополнение\n4. Выход\n";
            std::cout << "Выбор: ";
            std::cin >> choice;
            switch (choice) {
                case '1': show_balance(); break;
                case '2': withdraw(); break;
                case '3': deposit(); break;
                case '4': std::cout << "До свидания!\n"; break;
                default: std::cout << "Неверный выбор.\n";
            }
        } while (choice != '4');
    }
};

int main() {
    ATM atm;
    if (atm.login()) {
        atm.menu();
    }
    return 0;
}
