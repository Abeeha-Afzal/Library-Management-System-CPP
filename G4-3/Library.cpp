#include "Library.h"
#include "Book.h"
#include <fstream>
#include <sstream>
#include <ctime>
#include <iomanip>
#include <limits>

// Constructor / Destructor
Library::Library()
{
    resourceCapacity = 5;
    resources = new Resource *[resourceCapacity];
    resourceCount = 0;

    memberCapacity = 5;
    members = new Member *[memberCapacity];
    memberCount = 0;

    adminCapacity = 2;
    admins = new Admin *[adminCapacity];
    adminCount = 0;

    transactionCapacity = 10;
    transactions = new BorrowingTransaction *[transactionCapacity];
    transactionCount = 0;
}

Library::~Library()
{
    for (int i = 0; i < resourceCount; i++)
        delete resources[i];
    delete[] resources;
    for (int i = 0; i < memberCount; i++)
        delete members[i];
    delete[] members;
    for (int i = 0; i < adminCount; i++)
        delete admins[i];
    delete[] admins;
    for (int i = 0; i < transactionCount; i++)
        delete transactions[i];
    delete[] transactions;
}

// Private Helpers
void Library::resizeResources()
{
    resourceCapacity *= 2;
    Resource **newArr = new Resource *[resourceCapacity];
    for (int i = 0; i < resourceCount; i++)
        newArr[i] = resources[i];
    delete[] resources;
    resources = newArr;
}
void Library::resizeMembers()
{
    memberCapacity *= 2;
    Member **newArr = new Member *[memberCapacity];
    for (int i = 0; i < memberCount; i++)
        newArr[i] = members[i];
    delete[] members;
    members = newArr;
}
void Library::resizeAdmins()
{
    adminCapacity *= 2;
    Admin **newArr = new Admin *[adminCapacity];
    for (int i = 0; i < adminCount; i++)
        newArr[i] = admins[i];
    delete[] admins;
    admins = newArr;
}
void Library::resizeTransactions()
{
    transactionCapacity *= 2;
    BorrowingTransaction **newArr = new BorrowingTransaction *[transactionCapacity];
    for (int i = 0; i < transactionCount; i++)
        newArr[i] = transactions[i];
    delete[] transactions;
    transactions = newArr;
}
int Library::findResourceIndex(const string &id)
{
    for (int i = 0; i < resourceCount; i++)
        if (resources[i]->getId() == id)
            return i;
    return -1;
}
int Library::findMemberIndex(const string &id)
{
    for (int i = 0; i < memberCount; i++)
        if (members[i]->getId() == id)
            return i;
    return -1;
}

// Private Admin-Only Methods
void Library::addResourceInternal(Resource *res)
{
    if (resourceCount >= resourceCapacity)
        resizeResources();
    resources[resourceCount++] = res;
}
bool Library::removeResourceInternal(const string &id)
{
    int idx = findResourceIndex(id);
    if (idx == -1)
        return false;
    delete resources[idx];
    for (int i = idx; i < resourceCount - 1; i++)
        resources[i] = resources[i + 1];
    resourceCount--;
    return true;
}
void Library::updateResourceInternal(Resource *res)
{
    int idx = findResourceIndex(res->getId());
    if (idx != -1)
    {
        delete resources[idx];
        resources[idx] = res;
    }
}
void Library::addMemberInternal(Member *mem)
{
    if (memberCount >= memberCapacity)
        resizeMembers();
    members[memberCount++] = mem;
}
bool Library::removeMemberInternal(const string &id)
{
    int idx = findMemberIndex(id);
    if (idx == -1)
        return false;
    delete members[idx];
    for (int i = idx; i < memberCount - 1; i++)
        members[i] = members[i + 1];
    memberCount--;
    return true;
}
void Library::addAdminInternal(Admin *admin)
{
    if (adminCount >= adminCapacity)
        resizeAdmins();
    admins[adminCount++] = admin;
    admin->setLibrary(this); // CRITICAL: set back‑pointer
}
void Library::addTransactionInternal(BorrowingTransaction *trans)
{
    if (transactionCount >= transactionCapacity)
        resizeTransactions();
    transactions[transactionCount++] = trans;
}

//  Public Helpers
void Library::addAdmin(Admin *admin) { addAdminInternal(admin); }
bool Library::hasAdmins() const { return adminCount > 0; }

// Authentication & Search
User *Library::authenticate(const string &id, const string &pass)
{
    for (int i = 0; i < memberCount; i++)
        if (members[i]->getId() == id && members[i]->login(id, pass))
            return members[i];
    for (int i = 0; i < adminCount; i++)
        if (admins[i]->getId() == id && admins[i]->login(id, pass))
            return admins[i];
    return nullptr;
}
Resource **Library::searchByTitle(const string &title, int &outCount)
{
    outCount = 0;
    for (int i = 0; i < resourceCount; i++)
        if (resources[i]->getTitle().find(title) != string::npos)
            outCount++;
    Resource **res = new Resource *[outCount];
    int idx = 0;
    for (int i = 0; i < resourceCount; i++)
        if (resources[i]->getTitle().find(title) != string::npos)
            res[idx++] = resources[i];
    return res;
}
Resource **Library::searchByAuthor(const string &author, int &outCount)
{
    outCount = 0;
    for (int i = 0; i < resourceCount; i++)
        if (resources[i]->getAuthor().find(author) != string::npos)
            outCount++;
    Resource **res = new Resource *[outCount];
    int idx = 0;
    for (int i = 0; i < resourceCount; i++)
        if (resources[i]->getAuthor().find(author) != string::npos)
            res[idx++] = resources[i];
    return res;
}
Resource **Library::searchByCategory(const string &category, int &outCount)
{
    outCount = 0;
    for (int i = 0; i < resourceCount; i++)
        if (resources[i]->getCategory() == category)
            outCount++;
    Resource **res = new Resource *[outCount];
    int idx = 0;
    for (int i = 0; i < resourceCount; i++)
        if (resources[i]->getCategory() == category)
            res[idx++] = resources[i];
    return res;
}
Resource **Library::getAvailableResources(int &outCount)
{
    outCount = 0;
    for (int i = 0; i < resourceCount; i++)
        if (resources[i]->isResourceAvailable())
            outCount++;
    Resource **res = new Resource *[outCount];
    int idx = 0;
    for (int i = 0; i < resourceCount; i++)
        if (resources[i]->isResourceAvailable())
            res[idx++] = resources[i];
    return res;
}
bool Library::checkAvailability(const string &title)
{
    for (int i = 0; i < resourceCount; i++)
        if (resources[i]->getTitle() == title && resources[i]->isResourceAvailable())
            return true;
    return false;
}

// Borrow / Return
bool Library::borrowResource(const string &memberId, const string &resourceId)
{
    Member *member = nullptr;
    for (int i = 0; i < memberCount; i++)
        if (members[i]->getId() == memberId)
        {
            member = members[i];
            break;
        }
    if (!member || member->getBorrowedCount() >= 2)
        return false;

    Resource *res = nullptr;
    for (int i = 0; i < resourceCount; i++)
        if (resources[i]->getId() == resourceId)
        {
            res = resources[i];
            break;
        }
    if (!res || !res->isResourceAvailable())
        return false;

    try
    {
        res->borrow();
    }
    catch (...)
    {
        return false;
    }

    member->addBorrowedResource(resourceId);
    time_t now = time(nullptr);
    string issueDate = ctime(&now);
    issueDate.pop_back();
    time_t due = now + 14 * 24 * 60 * 60;
    string dueDate = ctime(&due);
    dueDate.pop_back();
    BorrowingTransaction *trans = new BorrowingTransaction(transactionCount + 1, memberId, resourceId,
                                                           issueDate, dueDate, "", 0.0);
    addTransactionInternal(trans);
    return true;
}
bool Library::returnResource(const string &memberId, const string &resourceId)
{
    BorrowingTransaction *active = nullptr;
    for (int i = 0; i < transactionCount; i++)
    {
        if (transactions[i]->getMemberId() == memberId &&
            transactions[i]->getResourceId() == resourceId &&
            transactions[i]->getReturnDate().empty())
        {
            active = transactions[i];
            break;
        }
    }
    if (!active)
        return false;
    time_t now = time(nullptr);
    string returnDate = ctime(&now);
    returnDate.pop_back();
    active->setReturnDate(returnDate);
    double fine = active->calulateFine();
    if (fine > 0)
    {
        active->setFine(fine);
        for (int i = 0; i < memberCount; i++)
            if (members[i]->getId() == memberId)
                members[i]->setBalance(members[i]->getBalance() - fine);
    }
    for (int i = 0; i < resourceCount; i++)
        if (resources[i]->getId() == resourceId)
        {
            resources[i]->returnitem();
            break;
        }
    for (int i = 0; i < memberCount; i++)
        if (members[i]->getId() == memberId)
        {
            members[i]->removeBorrowedResource(resourceId);
            break;
        }
    return true;
}
double Library::calculateFine(int transactionId)
{
    for (int i = 0; i < transactionCount; i++)
        if (transactions[i]->getTransactionId() == transactionId)
            return transactions[i]->calulateFine();
    return 0.0;
}
BorrowingTransaction **Library::getTransactionsByMember(const string &memberId, int &outCount)
{
    outCount = 0;
    for (int i = 0; i < transactionCount; i++)
        if (transactions[i]->getMemberId() == memberId)
            outCount++;
    BorrowingTransaction **res = new BorrowingTransaction *[outCount];
    int idx = 0;
    for (int i = 0; i < transactionCount; i++)
        if (transactions[i]->getMemberId() == memberId)
            res[idx++] = transactions[i];
    return res;
}
BorrowingTransaction **Library::getOverdueTransactions(int &outCount)
{
    outCount = 0;
    for (int i = 0; i < transactionCount; i++)
        if (transactions[i]->isOverdue())
            outCount++;
    BorrowingTransaction **res = new BorrowingTransaction *[outCount];
    int idx = 0;
    for (int i = 0; i < transactionCount; i++)
        if (transactions[i]->isOverdue())
            res[idx++] = transactions[i];
    return res;
}
void Library::generateAllMembersReport()
{
    cout << "\n========== ALL MEMBERS REPORT ==========\n";
    for (int i = 0; i < memberCount; i++)
    {
        members[i]->viewProfile();
        int tCount;
        BorrowingTransaction **trans = getTransactionsByMember(members[i]->getId(), tCount);
        cout << "  Borrowing History:\n";
        for (int j = 0; j < tCount; j++)
        {
            trans[j]->display_borrow_transaction_details();
            cout << "  -----------------\n";
        }
        delete[] trans;
        cout << "----------------------------------------\n";
    }
}
void Library::generateOverdueResourcesReport()
{
    cout << "\n========== OVERDUE RESOURCES REPORT ==========\n";
    for (int i = 0; i < resourceCount; i++)
    {
        if (!resources[i]->isResourceAvailable())
        {
            resources[i]->displayDetails();
            for (int j = 0; j < transactionCount; j++)
            {
                if (transactions[j]->getResourceId() == resources[i]->getId() &&
                    transactions[j]->getReturnDate().empty() &&
                    transactions[j]->isOverdue())
                {
                    cout << "  ** OVERDUE **\n";
                    break;
                }
            }
        }
    }
}

//  File I/O
void Library::saveData()
{
    ofstream resFile("resources.txt");
    if (resFile.is_open())
    {
        for (int i = 0; i < resourceCount; i++)
            resFile << resources[i]->getId() << "|" << resources[i]->getTitle() << "|"
                    << resources[i]->getAuthor() << "|" << resources[i]->getCategory() << "|"
                    << resources[i]->getPublisher() << "|" << resources[i]->isResourceAvailable() << "\n";
        resFile.close();
    }
    ofstream memFile("members.txt");
    if (memFile.is_open())
    {
        for (int i = 0; i < memberCount; i++)
            memFile << members[i]->getId() << "|" << members[i]->getPassword() << "|"
                    << members[i]->getFirstName() << "|" << members[i]->getLastName() << "|"
                    << members[i]->getEmail() << "|" << members[i]->getPhone() << "|"
                    << members[i]->getBalance() << "|" << members[i]->getBorrowedCount() << "|"
                    << members[i]->getMembershipType() << "\n";
        memFile.close();
    }
    ofstream admFile("admins.txt");
    if (admFile.is_open())
    {
        for (int i = 0; i < adminCount; i++)
            admFile << admins[i]->getId() << "|" << admins[i]->getPassword() << "|"
                    << admins[i]->getFirstName() << "|" << admins[i]->getLastName() << "|"
                    << admins[i]->getEmail() << "|" << admins[i]->getPhone() << "|"
                    << admins[i]->getBalance() << "\n";
        admFile.close();
    }
    ofstream trFile("transactions.txt");
    if (trFile.is_open())
    {
        for (int i = 0; i < transactionCount; i++)
            trFile << transactions[i]->getTransactionId() << "|" << transactions[i]->getMemberId() << "|"
                   << transactions[i]->getResourceId() << "|" << transactions[i]->getIssueDate() << "|"
                   << transactions[i]->getDueDate() << "|" << transactions[i]->getReturnDate() << "|"
                   << transactions[i]->getFine() << "\n";
        trFile.close();
    }
    cout << "Data saved.\n";
}

void Library::loadData()
{
    ifstream resFile("resources.txt");
    if (resFile.is_open())
    {
        string line;
        while (getline(resFile, line))
        {
            stringstream ss(line);
            string id, title, author, category, publisher;
            bool avail;
            getline(ss, id, '|');
            getline(ss, title, '|');
            getline(ss, author, '|');
            getline(ss, category, '|');
            getline(ss, publisher, '|');
            ss >> avail;
            Resource *r = new Book(id, title, author, category, publisher);
            r->setAvailability(avail);
            addResourceInternal(r);
        }
        resFile.close();
    }
    ifstream memFile("members.txt");
    if (memFile.is_open())
    {
        string line;
        while (getline(memFile, line))
        {
            stringstream ss(line);
            string id, pass, fName, lName, email, phone, memType;
            double bal;
            int bCount;
            getline(ss, id, '|');
            getline(ss, pass, '|');
            getline(ss, fName, '|');
            getline(ss, lName, '|');
            getline(ss, email, '|');
            getline(ss, phone, '|');
            ss >> bal;
            ss.ignore();
            ss >> bCount;
            ss.ignore();
            getline(ss, memType);
            Member *m = new Member(id, pass, fName, lName, email, phone, bal, bCount, memType);
            addMemberInternal(m);
        }
        memFile.close();
    }
    ifstream admFile("admins.txt");
    if (admFile.is_open())
    {
        string line;
        while (getline(admFile, line))
        {
            stringstream ss(line);
            string id, pass, fName, lName, email, phone;
            double bal;
            getline(ss, id, '|');
            getline(ss, pass, '|');
            getline(ss, fName, '|');
            getline(ss, lName, '|');
            getline(ss, email, '|');
            getline(ss, phone, '|');
            ss >> bal;
            Admin *a = new Admin(id, pass, fName, lName, email, phone, bal);
            addAdminInternal(a); // sets library pointer automatically
        }
        admFile.close();
    }
    ifstream trFile("transactions.txt");
    if (trFile.is_open())
    {
        string line;
        while (getline(trFile, line))
        {
            stringstream ss(line);
            int tid;
            string mid, rid, iDate, dDate, rDate;
            double fine;
            ss >> tid;
            ss.ignore();
            getline(ss, mid, '|');
            getline(ss, rid, '|');
            getline(ss, iDate, '|');
            getline(ss, dDate, '|');
            getline(ss, rDate, '|');
            ss >> fine;
            BorrowingTransaction *t = new BorrowingTransaction(tid, mid, rid, iDate, dDate, rDate, fine);
            addTransactionInternal(t);
        }
        trFile.close();
    }
}

// Main Loop
void Library::run()
{
    int choice;
    string id, pass;
    User *currentUser = nullptr;

    while (true)
    {
        if (currentUser == nullptr)
        {
            cout << "\n===== LIBRARY MANAGEMENT SYSTEM =====\n";
            cout << "1. Login\n2. Register New Member\n3. Exit\nChoice: ";
            cin >> choice;

            if (choice == 1)
            {
                cout << "ID: ";
                cin >> id;
                cout << "Password: ";
                cin >> pass;
                currentUser = authenticate(id, pass);
                if (!currentUser)
                    cout << "Invalid credentials.\n";
            }
            else if (choice == 2)
            {
                string fName, lName, email, phone;
                double bal;
                cout << "First Name: ";
                cin >> fName;
                cout << "Last Name: ";
                cin >> lName;
                cout << "Email: ";
                cin >> email;
                cout << "Phone: ";
                cin >> phone;
                cout << "Initial Balance: ";
                cin >> bal;
                string newId = "M" + to_string(memberCount + 100);
                string defaultPass = "pass123";
                Member *newMem = new Member(newId, defaultPass, fName, lName, email, phone, bal, 0, "Basic");
                addMemberInternal(newMem);
                cout << "Member registered! ID: " << newId << ", Password: " << defaultPass << endl;
            }
            else
                break;
        }
        else
        {
            currentUser->menu();
            cout << "Enter choice: ";
            cin >> choice;

            Admin *admin = dynamic_cast<Admin *>(currentUser);
            Member *member = dynamic_cast<Member *>(currentUser);

            if (admin)
            {
                switch (choice)
                {
                case 1:
                    currentUser->viewProfile();
                    break;
                case 2:
                    currentUser->updateProfile();
                    break;
                case 3:
                {
                    string rId, title, author, category, publisher;
                    cout << "ID: ";
                    cin >> rId;
                    cout << "Title: ";
                    cin.ignore();
                    getline(cin, title);
                    cout << "Author: ";
                    getline(cin, author);
                    cout << "Category: ";
                    getline(cin, category);
                    cout << "Publisher: ";
                    getline(cin, publisher);
                    admin->addResource(new Book(rId, title, author, category, publisher));
                    cout << "Resource added.\n";
                    break;
                }
                case 4:
                {
                    string rId;
                    cout << "Resource ID: ";
                    cin >> rId;
                    if (admin->removeResource(rId))
                        cout << "Removed.\n";
                    else
                        cout << "Resource not found.\n";
                    break;
                }
                case 5:
                {
                    string rId;
                    cout << "Resource ID to update: ";
                    cin >> rId;

                    // Verify existence
                    int index = findResourceIndex(rId);
                    if (index == -1)
                    {
                        cout << "Resource not found. No update performed.\n";
                        break;
                    }

                    // Also double-check that the resource at that index exists
                    if (index >= resourceCount)
                    {
                        cout << "Internal error: invalid index.\n";
                        break;
                    }

                    string title, author, category, publisher;
                    cout << "New Title: ";
                    cin.ignore();
                    getline(cin, title);
                    cout << "New Author: ";
                    getline(cin, author);
                    cout << "New Category: ";
                    getline(cin, category);
                    cout << "New Publisher: ";
                    getline(cin, publisher);

                    // Create updated resource and replace
                    Resource *updatedRes = new Book(rId, title, author, category, publisher);
                    // Keep the same availability status as the old resource
                    updatedRes->setAvailability(resources[index]->isResourceAvailable());
                    admin->updateResource(updatedRes);
                    cout << "Resource updated successfully.\n";
                    break;
                }
                case 6:
                {
                    string fName, lName, email, phone;
                    double bal;
                    cout << "First Name: ";
                    cin >> fName;
                    cout << "Last Name: ";
                    cin >> lName;
                    cout << "Email: ";
                    cin >> email;
                    cout << "Phone: ";
                    cin >> phone;
                    cout << "Balance: ";
                    cin >> bal;
                    string newId = "M" + to_string(memberCount + 100);
                    admin->addMember(new Member(newId, "pass123", fName, lName, email, phone, bal, 0, "Basic"));
                    cout << "Member added. ID: " << newId << ", Password: pass123\n";
                    break;
                }
                case 7:
                {
                    string mId;
                    cout << "Member ID: ";
                    cin >> mId;
                    if (admin->removeMember(mId))
                        cout << "Removed.\n";
                    else
                        cout << "Member not found.\n";
                    break;
                }
                case 8:
                    admin->generateAllMembersReport();
                    break;
                case 9:
                    admin->generateOverdueResourcesReport();
                    break;
                case 10:
                    currentUser = nullptr;
                    break;
                default:
                    cout << "Invalid choice.\n";
                }
            }
            else if (member)
            {
                switch (choice)
                {
                case 1:
                    currentUser->viewProfile();
                    break;
                case 2:
                    currentUser->updateProfile();
                    break;
                case 3:
                {
                    string title;
                    cout << "Enter title keyword: ";
                    cin.ignore();
                    getline(cin, title);
                    int count;
                    Resource **results = searchByTitle(title, count);
                    if (count == 0)
                    {
                        cout << "No matching resources.\n";
                    }
                    else
                    {
                        for (int i = 0; i < count; i++)
                            cout << i + 1 << ". " << results[i]->getId() << " - " << results[i]->getTitle() << endl;
                        cout << "Select number (0 to cancel): ";
                        int idx;
                        cin >> idx;
                        if (cin.fail())
                        {
                            cin.clear();
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            cout << "Invalid input.\n";
                        }
                        else if (idx >= 1 && idx <= count)
                        {
                            if (borrowResource(currentUser->getId(), results[idx - 1]->getId()))
                                cout << "Resource borrowed successfully.\n";
                            else
                                cout << "Borrow failed (limit reached, unavailable, or invalid).\n";
                        }
                        else if (idx != 0)
                        {
                            cout << "Invalid selection.\n";
                        }
                    }
                    delete[] results;
                    break;
                }
                case 4:
                {
                    string rId;
                    cout << "Enter resource ID to return: ";
                    cin >> rId;
                    if (returnResource(currentUser->getId(), rId))
                        cout << "Resource returned successfully.\n";
                    else
                        cout << "Return failed (resource not borrowed or invalid).\n";
                    break;
                }
                case 5:
                {
                    int tCount;
                    BorrowingTransaction **trans = getTransactionsByMember(currentUser->getId(), tCount);
                    if (tCount == 0)
                        cout << "No borrowing history.\n";
                    else
                    {
                        for (int i = 0; i < tCount; i++)
                            trans[i]->display_borrow_transaction_details();
                    }
                    delete[] trans;
                    break;
                }
                case 6:
                {
                    double amt;
                    cout << "Enter amount to pay: ";
                    cin >> amt;
                    if (amt <= currentUser->getBalance())
                    {
                        currentUser->setBalance(currentUser->getBalance() - amt);
                        cout << "Paid. New balance: " << currentUser->getBalance() << endl;
                    }
                    else
                    {
                        cout << "Insufficient balance.\n";
                    }
                    break;
                }
                case 7:
                    currentUser = nullptr;
                    break;
                default:
                    cout << "Invalid choice.\n";
                }
            }
        }
    }
}