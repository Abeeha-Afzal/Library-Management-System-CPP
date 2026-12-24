#ifndef USER_H
#define USER_H

#include<iostream>
#include<string>
using namespace std;

class User{
    protected:
    string id;
    string password;
    string firstName;
    string lastName;
    string email;
    string phone;
    double balance;

    public:
    User();
    User(string id, string password, string firstName, string lastName, string email, string phone, double balance);

    virtual ~User();

    //Getters
    string getId() const;
    string getPassword() const;
    string getFirstName() const;
    string getLastName() const;
    string getEmail() const;
    string getPhone() const;
    double getBalance() const;

    //Setters
    void setEmail(string Email);
    void setPhone(string PhoneNo);
    void setBalance(double Balance);

    //Other Functions:
    bool login(string enteredId, string enteredPassword);
    void viewProfile()const;
    void updateProfile();
    virtual void menu();

};

#endif