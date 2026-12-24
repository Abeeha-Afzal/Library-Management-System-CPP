#include "Admin.h"
#include "Library.h"  // for Library methods
#include "Resource.h" // full definition of Resource
#include "Member.h"   // full definition of Member

// Default Constructor
Admin::Admin() : User()
{
    library = nullptr;
}

// Parameterized Constructor
Admin::Admin(string id, string password, string firstName, string lastName,
             string email, string phone, double balance)
    : User(id, password, firstName, lastName, email, phone, balance)
{
    library = nullptr;
}

// Destructor
Admin::~Admin() {}

// Set library pointer
void Admin::setLibrary(Library *lib)
{
    library = lib;
}

// Resource management
void Admin::addResource(Resource *res)
{
    if (library)
        library->addResourceInternal(res);
}

bool Admin::removeResource(string id)
{
    return library ? library->removeResourceInternal(id) : false;
}

void Admin::updateResource(Resource *res)
{
    if (library)
        library->updateResourceInternal(res);
}

// Member management
void Admin::addMember(Member *mem)
{
    if (library)
        library->addMemberInternal(mem);
}

bool Admin::removeMember(string id)
{
    return library ? library->removeMemberInternal(id) : false;
}

// Reports
void Admin::generateAllMembersReport()
{
    if (library)
        library->generateAllMembersReport();
}

void Admin::generateOverdueResourcesReport()
{
    if (library)
        library->generateOverdueResourcesReport();
}

// Menu
void Admin::menu()
{
    cout << "\n===== ADMIN MENU =====\n";
    cout << "1. View Profile\n";
    cout << "2. Update Profile\n";
    cout << "3. Add Resource\n";
    cout << "4. Remove Resource\n";
    cout << "5. Update Resource\n";
    cout << "6. Add Member\n";
    cout << "7. Remove Member\n";
    cout << "8. Generate All Members Report\n";
    cout << "9. Generate Overdue Resources Report\n";
    cout << "10. Logout\n";
}