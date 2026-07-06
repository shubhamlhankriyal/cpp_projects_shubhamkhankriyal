#include <iostream>
#include <string>
#include <regex>
using namespace std;
bool isvalidEmail(const string& email){
    const regex valid(R"(^[a-zA-Z0-9_.+-]+@[a-zA-Z0-9]+\.[a-zA-Z0-9.]+$)");
return regex_match(email,valid);


}
int main(){
string email;
cout<<"Enter Email Id : ";
getline(cin,email);
if(isvalidEmail(email)){
cout<<"Valid Email";}
else{
    cout<<"Invalid Email" ;
}
}
