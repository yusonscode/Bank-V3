#include <iostream>
#include <cstdio>
#include <vector>

int account_searcher(std::vector<int>* user_pin, int inputs, int array_size);
double deposit_money(double current_balance, double cash_sender);
double withdraw_money(double current_balance, double withdraw_ammount);

int main() {

    std::vector<std::string> account_names = {"Hanabi", "Kazuya", "Kaguya", "Naruto"};
    std::vector<int> account_pins = {4324, 8899, 2012, 2013};
    std::vector<double> account_balance = {120.59, 300.50, 59.8, 40.00};

    int user_input = 0;
    
    int attemps = 5;
    int account_finder = 0;

    std::cout << "=========Welcome to Clima banks=========\n";
    while (attemps > 0){
        std::cout << "Enter your pin: ";
        std::cin >> user_input;

        account_finder = account_searcher(&account_pins, user_input, account_pins.size());
        if(account_finder == -1) {
            printf("PIN not found. You have %d remaining\n", attemps);
            attemps--;
            continue;
        }
        
        std::cout << "\nWelcome " << account_names[account_finder] << "!\n";
        int menu_choice = 0;
        double amount = 0;

        do {
            std::cout << "[1] Check Balance \n";
            std::cout << "[2] Deposit money\n";
            std::cout << "[3] Withdraw money \n";
            std::cout << "Press 0 to logout \n";

            std::cout << "Enter your choices: ";
            std::cin >> menu_choice;

            if(menu_choice == 0) {
                std::cout << "Thank you for choosing our service!\n\n";
                attemps = attemps * 0 + 5;
                break;
            } else {
                switch (menu_choice) {
                case 1:
                    std::cout << "Your balance is " << account_balance[account_finder] << "\n\n";
                    break;
                case 2:
                    std::cout << "Enter the cash to deposit: ";
                    std::cin >> amount;

                    account_balance[account_finder] = deposit_money(account_balance[account_finder], amount);
                    break;
                case 3:
                        std::cout << "Enter the amount to withdraw: ";
                        std::cin >> amount;

                        account_balance[account_finder] = withdraw_money(account_balance[account_finder], amount);
                    break;
                default:
                    break;
                }

            }

        } while(true);

    }
    
    return 0;
}

int account_searcher(std::vector<int>* user_pin, int inputs, int array_size) {
    for(int user_searcher = 0; user_searcher < array_size; user_searcher++) {
        if(inputs == (*user_pin)[user_searcher]) {
            return user_searcher;
        }

    }

    return -1;
}

double deposit_money(double current_balance, double cash_sender) {
    if(cash_sender >= 500000 || current_balance + cash_sender >= 500000) {
        std::cout << "The amount to send is exceeding to the limit\n\n";
        return 0;
    } else if(cash_sender <= 100) {
        std::cout << "The amount is insufficient\n";
        return 0;
    }

    printf("Your current balance is %.2f\n\n", current_balance + cash_sender);
    return current_balance + cash_sender;
}

double withdraw_money(double current_balance, double withdraw_ammount) {
    if(withdraw_ammount > current_balance) {
        std::cout << "insufficient funds\n\n";
        return 0;
    } else if(withdraw_ammount <= 0) {
        std::cout << "The amount is invalid\n\n";
        return 0;
    }

    printf("Your current balance is %.2f\n\n", current_balance - withdraw_ammount);
    return current_balance - withdraw_ammount;
}