#include <iostream>
#include "Library.h"
#include "Book.h"
#include "Member.h"
#include "Admin.h"

using namespace std;

int main()
{
    Library lib;

    // Load data from files (if they exist)
    try
    {
        lib.loadData();
        cout << "Data loaded successfully.\n";
    }
    catch (const exception &e)
    {
        cout << "Error loading data: " << e.what() << "\nStarting with empty library.\n";
    }

    // If no admin exists, ask user to create the first admin account
    if (!lib.hasAdmins())
    {
        cout << "\n===== FIRST TIME SETUP: CREATE ADMIN ACCOUNT =====\n";
        string id, pass, fName, lName, email, phone;
        double balance = 0.0; // default balance for admin

        cout << "Enter Admin ID: ";
        cin >> id;
        cout << "Enter Password: ";
        cin >> pass;
        cout << "First Name: ";
        cin >> fName;
        cout << "Last Name: ";
        cin >> lName;
        cout << "Email: ";
        cin >> email;
        cout << "Phone: ";
        cin >> phone;
        cout << "Initial Balance (optional, default 0): ";
        cin >> balance;

        Admin *firstAdmin = new Admin(id, pass, fName, lName, email, phone, balance);
        firstAdmin->setLibrary(&lib);
        lib.addAdmin(firstAdmin); // now admin is stored in library
        cout << "Admin account created. Please remember your credentials.\n";
    }

    // Run the main loop (which now allows login with the created admin)
    lib.run();

    // Save data before exit
    try
    {
        lib.saveData();
        cout << "Data saved.\n";
    }
    catch (const exception &e)
    {
        cout << "Error saving data: " << e.what() << endl;
    }

    return 0;
}