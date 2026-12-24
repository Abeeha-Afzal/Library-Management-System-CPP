#ifndef Book_H
#define Book_H
#include"Resource.h"
class Book:public Resource{
public:
Book();
Book(string i,string t,string a,string c,string p);
void displayDetails()override;
};
#endif
