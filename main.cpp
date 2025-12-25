#include <iostream>
#include <vector>
#include <string>
#include <fstream>

#include "bank.hpp"

void select_account(std::vector<BankAccount>& accounts)
{
    /*rather than displaying all info here, could potentially just make it display name until account is chosen and password is entered or something*/
    for(size_t i{}; i < accounts.size(); i++){
        std::cout << i << ": " << accounts[i].name << "," << accounts[i].bal << std::endl;
    }

    int account_number{};
    std::cout << "Enter relevant number to manage account: ";
    std::cin >> account_number;
    while(!std::isdigit(account_number)){
        std::cout << "That's not a valid account number." << '\n';
        std::cout << "Enter relevant number to manage account: ";
        std::cin >> account_number;
    }
}

/*maybe this should be called like append_file or something as thats technically what it does*/
void write_file(std::vector<BankAccount>& accounts)
{
    std::ofstream out_file{};
    /*https://en.cppreference.com/w/cpp/io/ios_base/openmode*/
    out_file.open("accounts.csv", std::ios::out | std::ios::app);
    for(auto& account : accounts){
        out_file << account.name << "," << account.bal << std::endl;
    }
    out_file.close();
}

/*could potentially split this into two functions. one for checking if the file exists and one for reading it/writing its contents to the accounts vector*/
void create_file(std::vector<BankAccount>& accounts)
{
    std::ifstream existing_file{"accounts.csv"};
    /*check if file already exists to prevent overwriting it*/
    /*if the file exits, populate account vector with its contents*/
    if(existing_file.is_open()){
        std::string line{};
        while(std::getline(existing_file, line)){
            auto comma_index{line.find(',')};
            std::string name{line.substr(0, comma_index)}; /*start at index 0 and stop at comma index*/
            std::string bal_str{line.substr(comma_index + 1)}; /*get everything after comma index*/
            double bal{std::stod(bal_str)};
            accounts.push_back(BankAccount(name, bal));
        }
    }
    else{
        /*create file*/
        std::ofstream out_file{};
        out_file.open("accounts.csv");
        if(!out_file.is_open()){
            std::cerr << "Error creating file!" << std::endl;
        }
        out_file.close();
    }
}

void create_account(std::vector<BankAccount>& accounts)
{
    std::string name{};
    double bal{};
    std::cout << "Name: ";
    std::cin >> name;
    std::cout << "Balance: ";
    std::cin >> bal;
    accounts.push_back(BankAccount(name, bal));
}

int main(){
    std::vector<BankAccount> accounts{};  
    create_file(accounts); /*probably good idea to rename create_file to something more suitable*/
    if(accounts.empty()){
        create_account(accounts); 
        write_file(accounts);
    }
    else{
        select_account(accounts);
    }
    return 0;
}
