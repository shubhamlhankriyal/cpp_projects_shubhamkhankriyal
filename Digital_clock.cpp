#include <iostream>
#include <chrono>
#include <thread>
#include <iomanip>
#include <ctime>
using namespace std;
int main(){
    while (true)
    {
        auto now = chrono::system_clock::now();
        time_t currentTime =chrono::system_clock::to_time_t(now);
        tm* localTime= localtime(&currentTime);
        system("cls");
        cout<<put_time(localTime," %H:%M:%S")<<endl;
       std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    
    return 0;
}