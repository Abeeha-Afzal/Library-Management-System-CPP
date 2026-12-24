#include "Resource.h"
#include<stdexcept>

Resource::Resource() {
    id="";
    title="";
    author="";
    category="";
    publisher="";
    isAvailable=true;
}
Resource::Resource(string i,string t,string a,string c,string p){
    id = i;
    title = t;
    author = a;
    category = c;
    publisher = p;
    isAvailable = true;
}
void Resource::inputDetails(){
    cin.ignore();
    cout<<"ID: "<<endl;
    getline(cin,id);
    cout<<"TITLE: "<<endl;
    getline(cin,title);
    cout<<"AUTHOR: "<<endl;
    getline(cin,author);
    cout<<"CATEGORY: "<<endl;
    getline(cin,category);
    cout<<"PUBLISHER: "<<endl;
    getline(cin,publisher);
    isAvailable=true;
}
string Resource::getId(){
    return id;
}
string Resource::getTitle(){
    return title;
}
string Resource::getAuthor(){
    return author;
}
string Resource::getCategory(){
    return category;
}
string Resource::getPublisher(){
    return publisher;
}
bool Resource::isResourceAvailable(){
    return isAvailable;
}
void Resource::setId(string i){
    id=i;
}
void Resource::setTitle(string t){
    title=t;
}
void Resource::setAuthor(string a){
    author=a;
}
void Resource::setCategory(string c){
    category=c;
}
void Resource::setPublisher(string p){
    publisher=p;
}
void Resource::setAvailability(bool status){
    isAvailable=status;
}
void Resource::displayDetails(){
    cout<<"\n=====DETAILS=====\n";
    cout<<"ID: "<<id<<endl;
    cout<<"TITLE: "<<title<<endl;
    cout<<"AUTHOR: "<<author<<endl;
    cout<<"CATEGORY: "<<category<<endl;
    cout<<"PUBLISHER: "<<publisher<<endl;
    cout<<"AVAILABILITY: ";
    if(isAvailable){
        cout<<"\"RESOURCE IS AVAILABLE\""<<endl;
    }
    else{
        cout<<"\"RESOURCE HAS BEEN ISSUED\""<<endl;
    }
}
void Resource:: borrow(){
    if(!isAvailable){
        throw runtime_error("Resource has already been issued");
    }
    isAvailable=false;
}
void Resource::returnitem(){
    isAvailable=true;
}