#include <iostream>
#include <string>
#include "parser.h"
#include "executor.h"
using namespace std;

int main(){
    string line;
    cout<<"> ";
    while(getline(cin, line)){
        vector<Command> commands = parse(line);
        execute(commands);

        cout<<"> ";
    }
}