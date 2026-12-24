#ifndef LIBRARY_H
#define LIBRARY_H

#include <iostream>
#include <string>
#include "Resource.h"
#include "Member.h"
#include "Admin.h"
#include "BorrowingTransaction.h"

using namespace std;

class Library
{
private:
    // Dynamic arrays
    Resource **resources;
    int resourceCapacity;
    int resourceCount;

    Member **members;
    int memberCapacity;
    int memberCount;

    Admin **admins;
    int adminCapacity;
    int adminCount;

    BorrowingTransaction **transactions;
    int transactionCapacity;
    int transactionCount;

    // Private helper methods
    void resizeResources();
    void resizeMembers();
    void resizeAdmins();
    void resizeTransactions();
    int findResourceIndex(const string &id);
    int findMemberIndex(const string &id);

    // Private methods – only Admin can call these (friend)
    void addResourceInternal(Resource *res);
    bool removeResourceInternal(const string &id);
    void updateResourceInternal(Resource *res);
    void addMemberInternal(Member *mem);
    bool removeMemberInternal(const string &id);
    void addAdminInternal(Admin *admin);
    void addTransactionInternal(BorrowingTransaction *trans);

public:
    Library();
    ~Library();

    // Public methods
    User *authenticate(const string &id, const string &pass);
    Resource **searchByTitle(const string &title, int &outCount);
    Resource **searchByAuthor(const string &author, int &outCount);
    Resource **searchByCategory(const string &category, int &outCount);
    Resource **getAvailableResources(int &outCount);
    bool checkAvailability(const string &title);
    bool borrowResource(const string &memberId, const string &resourceId);
    bool returnResource(const string &memberId, const string &resourceId);
    double calculateFine(int transactionId);
    BorrowingTransaction **getTransactionsByMember(const string &memberId, int &outCount);
    BorrowingTransaction **getOverdueTransactions(int &outCount);
    void generateAllMembersReport();
    void generateOverdueResourcesReport();
    void loadData();
    void saveData();
    void run();
    bool hasAdmins() const;
    void addAdmin(Admin *admin);
    friend class Admin;
};

#endif