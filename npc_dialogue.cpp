#include <iostream> 
#include <sstream>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>
#include <chrono>
#include <thread>
using namespace std;

void npc_parseText(string npc_text);
void textSyntaxCheck(string str_check);

struct lookup_Row{
    int jump_id;
    string spoken_text;
    vector<string> dialogue_options;
    vector<int> lookup_id;
};

int main(){
    string npc_id = "00";
    string filepath = "npc/" + npc_id + ".csv";
    ifstream inputFile(filepath);
    if(inputFile.is_open()){
        cout << "We opened!" << endl;
        string line; // store current read line here
        string introductory_text;
        vector<vector<lookup_Row>> lookupTable;
        getline(inputFile, line); // read and discard header
        getline(inputFile, introductory_text, ';');
        npc_parseText(introductory_text);

    } else{
        cout << "Error loading file." << endl;
    }

    inputFile.close();
    return 0;


}

vector<vector<lookup_Row>> parse_lookupTable(string inputFile){
    string line, cell;
    vector<vector<lookup_Row>> table;
    istringstream ss(inputFile);
    getline(ss, line); // read and discard header
    while(getline(ss, line)){
        vector<int> row;
        istringstream ln_stream(line);
        while(getline(ln_stream, cell, ';')){
            ln_stream >>
        }
        table.push_back(row);

    }

    return table;
}

void create_Text_Options(){

}

void npc_parseText(string npc_text){
    using namespace this_thread;
    using namespace chrono;
    int defaultScrollSpeed = 80; // time in ms
    int scrollSpeed = defaultScrollSpeed;
    char ch;
    string word;
    stringstream ss(npc_text); // Turn the entire text to be read into a stream

    while(ss >> word){ // Going word by word, store the current word in the stream to the var word
        if(word.find("/") != string::npos){ // Check for custom syntax
            istringstream sword(word);
            string syntaxStr; // We don't care for this value, it's just to read past our custom syntax to get to the value we want.
            string scrollSpeedStr;
            getline(sword, syntaxStr, '='); // Skip past the syntax
            getline(sword, scrollSpeedStr, '/');
            try{
                scrollSpeed = stoi(scrollSpeedStr);
            } catch (const exception& e){ // Set the text speed value to its default value if the parameter is invalid. 
                scrollSpeed = defaultScrollSpeed;
            }
            continue;
        }
        else{
            istringstream sh(word); // Turn the current word into another stream. Read the letters individually
            while(sh.get(ch)){
                cout << ch << flush; // Flushing ensures that letters are loaded at the required interval
                sleep_for(milliseconds(scrollSpeed));
            }
            cout << " ";
        }

    }
    return;
}

void textSyntaxCheck(string str_check, int context_parameter_1, int context_parameter_2 = 0){
    istringstream ss(str_check);
    string syntaxStr; // String for the syntax 
    string parameterStr; // 
    if(str_check.find("sp")){
        cout << "sp found" << endl;
        getline(ss, syntaxStr, '=');


    } else if (str_check.find("goto")){

    } else {
        return;
    }
}