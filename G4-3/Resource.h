#ifndef Resource_H
#define Resource_H

#include <iostream>
using namespace std;
class Resource{
protected:
string id;
string title;
string author;
string category;
string publisher;
bool isAvailable;
public:
Resource();
Resource(string i,string t,string a,string c,string p);
virtual void inputDetails();
string getId();
string getTitle();
string getAuthor();
string getCategory();
string getPublisher();
bool isResourceAvailable();
void setId(string i);
void setTitle(string t);
void setAuthor(string a);
void setCategory(string c);
void setPublisher(string p);
void setAvailability(bool status);
virtual void displayDetails();
void borrow();
void returnitem();
virtual ~Resource(){}
};
#endif