#ifndef BANK
#define BANK

#include <iostream>
#include <string>

class BankAccount{
public:

    /*constructor*/
    BankAccount(std::string n, double b) : name(n), bal(b){}
    
    /*public variables*/
    std::string name;
    double bal;

    /*methods*/
    void deposit();
    void withdraw();
    void display_balance();
};

#endif
