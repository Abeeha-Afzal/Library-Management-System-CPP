#include "Book.h"

Book::Book() : Resource() {}
Book::Book(string i,string t,string a,string c,string p):Resource(i,t,a,c,p){}
void Book::displayDetails(){
    cout<<"\n=====BOOK DETAILS=====\n";
    Resource::displayDetails();
}
