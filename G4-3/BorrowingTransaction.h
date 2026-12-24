#ifndef BorrowingTransaction_H
#define BorrowingTransaction_H
#include <iostream>
#include <ctime>
#include <sstream>
using namespace std;
class BorrowingTransaction
{
    int transactionId;
    string memberId;
    string resourceId;
    string issueDate;
    string dueDate;
    string returnDate;
    double fine;

public:
    BorrowingTransaction();
    BorrowingTransaction(int t_id, string m_id, string r_id, string i_dt, string d_dt, string re_dt, double f);
    int getTransactionId();
    string getMemberId();
    string getResourceId();
    string getIssueDate();
    string getDueDate();
    string getReturnDate();
    double getFine();
    void setReturnDate(string re_dt);
    void setFine(double f);
    time_t convert_to_time(string date);
    double calulateFine();
    bool isOverdue();
    void display_borrow_transaction_details();
};
#endif