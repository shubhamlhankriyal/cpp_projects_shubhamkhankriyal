 #include <iostream>
 #include <string>
 #include <fstream>
 #include <vector>
 #include <ctime>
 #include <cstdlib>
 using namespace std;
 void Red(){cout <<"\003[31m"; }
 void Green(){cout<<" \033[32m ";}
 void Yellow (){cout<<" \033[33m ";}
 void Blue(){cout<<" \033[34m ";}
 void Magenta(){cout<<" \033[35m ";}
 void Cyan(){cout<<" \033[36m ";}
 void White (){cout<<" \033[37m ";}
 void Reset (){cout<<" \033[0m ";}
 string generateCardNumber(){
    string CardNumber;
    srand( time (0));
 }