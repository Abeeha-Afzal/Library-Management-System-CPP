#include <iostream>
#include "User.h"
using namespace std;

// Default Constructor
User::User()
{
    id = "";
    password = "";
    firstName = "";
    lastName = "";
    email = "";
    phone = "";
    balance = 0.0;
}
// Parameterized Constructor
User::User(string id, string password, string firstName, string lastName, string email, string phone, double balance)
{
    this->id = id;
    this->password = password;
    this->firstName = firstName;
    this->lastName = lastName;
    this->email = email;
    this->phone = phone;
    this->balance = balance;
}
User::~User()
{
}
// Getters
string User::getId() const
{
    return id;
}
string User::getPassword() const
{
    return password;
}
string User::getFirstName() const
{
    return firstName;
}
string User::getLastName() const
{
    return lastName;
}
string User::getEmail() const
{
    return email;
}
string User::getPhone() const
{
    return phone;
}
double User::getBalance() const
{
    return balance;
}
// Setters
void User::setEmail(string Email)
{
    email = Email;
}
void User::setPhone(string PhoneNo)
{
    phone = PhoneNo;
}
void User::setBalance(double Balance)
{
    balance = Balance;
}
// Login Function
bool User::login(string enteredId, string enteredPassword)
{
    if (enteredId == id && enteredPassword == password)
    {
        return true;
    }
    return false;
}
// View Profile
void User::viewProfile() const
{
    cout << "\n====Profile View====\n"
         << endl;
    cout << "ID: " << id << endl;
    cout << "First Name: " << firstName << endl;
    cout << "Last Name: " << lastName << endl;
    cout << "Email: " << email << endl;
    cout << "Phone Number: " << phone << endl;
    cout << "Balance: " << balance << endl;
}
// Update Profile
void User::updateProfile()
{
    cout << "Enter New Email: ";
    cin >> email;
    cout << "Enter New Phone Number: ";
    cin >> phone;
}
// Menu
void User::menu()
{
    cout << "\n==== USER MENU====";
    cout << "1. View Profile" << endl;
    cout << "2. Update Profile" << endl;
    cout << "3. Logout" << endl;
}