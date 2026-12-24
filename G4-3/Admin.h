#ifndef ADMIN_H
#define ADMIN_H

#include <iostream>
#include <string>
#include "User.h"

// Forward declarations (prevents circular includes)
class Resource;
class Member;
class Library;

class Admin : public User
{
private:
    // Association/Aggregation with Library
    Library *library; 

public:
    Admin();
    Admin(string id, string password, string firstName, string lastName,
          string email, string phone, double balance);
    ~Admin();

    void setLibrary(Library *lib);

    void addResource(Resource *res);
    bool removeResource(string id);
    void updateResource(Resource *res);

    void addMember(Member *mem);
    bool removeMember(string id);

    void generateAllMembersReport();
    void generateOverdueResourcesReport();

    void menu() override;
};

#endif