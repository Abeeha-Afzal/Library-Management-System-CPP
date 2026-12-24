#include<iostream>
#include "Member.h"
using namespace std;

//Default Constructor
Member::Member():User(){
    borrowedCount = 0;
    membershipType = "";
}
//Parameterized Constructor
Member::Member(string id, string password, string firstName, string lastName, string email, string phone, double balance, int borrowedCount,string membershipType) :User(id, password, firstName, lastName,email, phone, balance){
    this->borrowedCount = borrowedCount;
    this->membershipType = membershipType;
}

Member::~Member(){

}
//Getters
int Member::getBorrowedCount()const{
    return borrowedCount;
}
string Member::getMembershipType()const{
    return membershipType;
}
//Setters
 void Member::setMembershipType(string MembershipType){
    membershipType = MembershipType;
 }
 //CanBorrow Function
 void Member::canBorrow(){
    if(borrowedCount<2){
        cout<<"Member can borrow more resources."<<endl;
    }
    else{
        cout<<"Borrowing Limit Reached."<<endl;
    }
 }
 //Pay Fine Function
 void Member::payFine(){
    double amount;
    cout<<"Enter the fine amount: ";
    cin>>amount;
    if(amount<=balance){
        balance = balance-amount;
        cout<<"Fine paid successfully";
    }else{
        cout<<"Insufficient Balance.";
    }
 }
 //View History
 void Member::viewHistory()const{
    cout<<"\n====BORROW HISTORY====\n";

    for(int i=0;i<borrowedCount;i++){
        cout<<borrowedResources[i]<<endl;
    }
 }
 //Menu
 void Member::menu(){
    cout << "\n===== MEMBER MENU =====\n";
    cout << "1. View Profile" << endl;
    cout << "2. Update Profile" << endl;
    cout << "3. Borrow Resource" << endl;
    cout << "4. Return Resource" << endl;
    cout << "5. View Borrow History" << endl;
    cout << "6. Pay Fine" << endl;
    cout << "7. Logout" << endl;
 }
 void Member::addBorrowedResource(const string& resId) {
    if (borrowedCount < 2) {
        borrowedResources[borrowedCount++] = resId;
    }
}

void Member::removeBorrowedResource(const string& resId) {
    for (int i = 0; i < borrowedCount; i++) {
        if (borrowedResources[i] == resId) {
            for (int j = i; j < borrowedCount - 1; j++)
                borrowedResources[j] = borrowedResources[j + 1];
            borrowedCount--;
            break;
        }
    }
}