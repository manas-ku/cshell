#include "parser.h"
#include <sstream>

std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\n\r");
    if(std::string::npos==first){
        return str;
    }
    size_t last=str.find_last_not_of(" \t\n\r");
    return str.substr(first, (last-first+1));
}

std::vector<Command> parse(const std::string& input) {
    std::vector<Command> commands;
    // using stringstream because it's more commonly used when need to cut the string on whitespace
    std::stringstream ss(input);
    std::string segment;
    
    // splitting the input string by the '|' pipe character
    while(std::getline(ss,segment,'|')){
        //Trim whitespace from the segment
        std::string trimmed_segment = trim(segment);
        if(trimmed_segment.empty()){
            continue;
        }
        // for each segment splitting on white space and storing
        std::stringstream segment_ss(trimmed_segment);
        std::string token;

        Command current_command;

        segment_ss >> current_command.executable;
        while(segment_ss >> token){
            current_command.arguments.push_back(token);
        }
        std::vector<std::string> final_arguments;
        for(size_t i=0;i<current_command.arguments.size();i++){
            if(current_command.arguments[i]=="<"){
                if(i+1<current_command.arguments.size()){
                    current_command.stdin_file=current_command.arguments[i+1];
                    i++;
                }
            }
            else if(current_command.arguments[i]==">"){
                if(i+1<current_command.arguments.size()){
                    current_command.stdout_file=current_command.arguments[i+1];
                    i++;
                }
            }
            else{
                final_arguments.push_back(current_command.arguments[i]);
            }
        }
        current_command.arguments=final_arguments;
        if(!current_command.executable.empty()){
            commands.push_back(current_command);
        }
    }
    return commands;
}