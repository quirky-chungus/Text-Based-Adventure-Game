#include <iostream> 
#include <sstream>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>
#include <chrono>
#include <thread>
#include <vector>
#include <map>
using namespace std;

void npc_parseText(string npc_text);
void textSyntaxCheck(string str_check);

class Dialogue{

    private:

    string textToPrint;
    map<int, string> dialogue_options; // Key: the option the player must select (1 to n), value: dialogue option to print
    map<int, int> jump_table; // Key: the option the player must select, value: object id to jump to upon choosing

    public:

    Dialogue(string ttp, map<int, string> dialogue, map<int, int> jump) : textToPrint(ttp), dialogue_options(dialogue), jump_table(jump){} // Constructor to instantiate

    void printOptions(){
        for (const auto& pair : dialogue_options){
            cout << pair.first << ". ";
            cout << pair.second << "\n";
        }
    }
};

int main(){
    string npc_id = "00";
    string filepath = "npc/" + npc_id + ".csv";
    ifstream inputFile(filepath);
    if(inputFile.is_open()){
        cout << "We opened!" << endl;
        // Come back to this vector<Dialogue> dialogue_options;
        map<int, Dialogue> dialogue_options; // Store all of the dialogue options as objects in a map, accessing them by IDs which we will parse from the file
        string line; // store current read line here
        string text_to_speak, text_id_str, choice_str, jump_str;
        map<int, string> options_table;
        map<int, int> jump_table;
        // map example for my bullshit dialogue_options.emplace(1, Dialogue("Hello", {"1", "Bye"}));
        getline(inputFile, line);
        while(getline(inputFile, line)){ // Read the entire line
            istringstream currentLine(line);
            getline(currentLine, text_id_str, ';');
            getline(currentLine, text_to_speak, ';');
            cout << "text_id_str:" << text_id_str << "\n";
            cout << "tts:" << text_to_speak << "\n";
            int choice = 1;
            string choiceLine;
            while(getline(currentLine, choiceLine, '|' )){ // Read the dialogue options as its own seperate stream
                istringstream choiceStream(choiceLine); // Create a stream for the dialogue options to parse
                getline(choiceStream, choice_str, ';');
                getline(choiceStream, jump_str, '|');
                cout << choice_str << "\n";
                cout << jump_str << "\n";
                options_table[choice] = choice_str;
                jump_table[choice] = stoi(jump_str);
                choice++;
                break;
            }
            dialogue_options.emplace();
        }

        //getline(inputFile, text_to_speak, ';');
        //npc_parseText(text_to_speak);

    } else{
        cout << "Error loading file." << endl;
    }

    inputFile.close();
    return 0;


}

void createDialogueObjects(){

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
        if(word.find("/sp") != string::npos){ // Check for custom syntax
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