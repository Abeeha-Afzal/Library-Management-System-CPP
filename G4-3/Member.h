#ifndef MEMBER_H
#define MEMBER_H
#include<iostream>
#include<string>
#include "User.h"
using namespace std;

class Member : public User{
    private:
    int borrowedCount;
    string membershipType;
    string borrowedResources[2];
    public:
    Member();
    Member(string id, string password, string firstName, string lastName, string email, string phone, double balance, int borrowedCount,string membershipType);

    ~Member();

    //Getters
    int getBorrowedCount()const;
    string getMembershipType()const;

    //Setters
    void setMembershipType(string MembershipType);

    //Other Functions
    void canBorrow();
    void payFine();
    void viewHistory() const;
    void menu();
    void addBorrowedResource(const string& resId);
    void removeBorrowedResource(const string& resId);
};
#endif