#include "BorrowingTransaction.h"

BorrowingTransaction::BorrowingTransaction()
{
    transactionId = 0;
    memberId = "";
    resourceId = "";
    issueDate = "";
    dueDate = "";
    returnDate = "";
    fine = 0.0;
}
BorrowingTransaction::BorrowingTransaction(int t_id, string m_id, string r_id, string i_dt, string d_dt, string re_dt, double f) : transactionId(t_id), memberId(m_id), resourceId(r_id), issueDate(i_dt), dueDate(d_dt), returnDate(re_dt), fine(f) {}
int BorrowingTransaction::getTransactionId()
{
    return transactionId;
}
string BorrowingTransaction::getMemberId()
{
    return memberId;
}
string BorrowingTransaction::getResourceId()
{
    return resourceId;
}
string BorrowingTransaction::getIssueDate()
{
    return issueDate;
}
string BorrowingTransaction::getDueDate()
{
    return dueDate;
}
string BorrowingTransaction::getReturnDate()
{
    return returnDate;
}
double BorrowingTransaction::getFine()
{
    return fine;
}
void BorrowingTransaction::setReturnDate(string re_dt)
{
    returnDate = re_dt;
}
void BorrowingTransaction::setFine(double f)
{
    fine = f;
}
time_t BorrowingTransaction::convert_to_time(string date)
{
    tm t = {};
    stringstream ss(date);
    // It will read day
    ss >> t.tm_mday;
    ss.ignore();
    // It will read month
    ss >> t.tm_mon;
    ss.ignore();
    // It will read year
    ss >> t.tm_year;
    // Here i subtracted it by -1 because january is starting from 0 not 1
    t.tm_mon -= 1;
    t.tm_year -= 1900;
    return mktime(&t);
}
double BorrowingTransaction::calulateFine()
{
    if (returnDate == "")
    {
        return false;
    }
    time_t d_dt = convert_to_time(dueDate);
    time_t re_dt = convert_to_time(returnDate);
    double seconds = difftime(re_dt, d_dt);
    int days_exceed = seconds / (24 * 60 * 60);
    if (days_exceed > 0)
    {
        fine = days_exceed * 250;
    }
    else
    {
        fine = 0;
    }
    return fine;
}
bool BorrowingTransaction::isOverdue()
{
    time_t d_dt = convert_to_time(dueDate);
    if (returnDate == "")
    {
        time_t current_time = time(0);
        if (current_time > d_dt)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    time_t re_dt = convert_to_time(returnDate);
    if (re_dt > d_dt)
    {
        return true;
    }
    else
    {
        return false;
    }
}
void BorrowingTransaction::display_borrow_transaction_details()
{
    cout << "=====TRANSACTION DETAILS=====" << endl;
    cout << "TRANSACTION ID: " << transactionId << endl;
    cout << "MEMBER ID: " << memberId << endl;
    cout << "RESOURCE ID: " << resourceId << endl;
    cout << "ISSUE DATE: " << issueDate << endl;
    cout << "DUE DATE: " << dueDate << endl;
    cout << "RETURN DATE: " << returnDate << endl;
    cout << "FINE OF RS: " << fine << endl;
    if (isOverdue())
    {
        cout << "STATUS: OVERDUE" << endl;
    }
    else
    {
        cout << "STATUS: RETURNED ON DUE TIME" << endl;
    }
}
