#include <iostream>
#include <string>
using namespace std;

int main(){
    while(true){
        cout<<"> ";
        string line;
        // using getline instead of cin because we need to take whole line as input
        getline(cin, line);
        if(line=="exit"){
            return 0;
        }
    }
}