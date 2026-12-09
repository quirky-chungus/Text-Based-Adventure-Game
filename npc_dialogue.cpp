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
int stringIntCheck(string stream_value);

class Dialogue{

    private:

    map<int, string> dialogue_options; // {player option (1-n): dialogue option}
    map<int, int> jump_table; // {player option (1-n): object id to jump to}

    public: 

    string textToPrint;

    Dialogue(string tts, map<int, string> dialogue, map<int, int> jump) : textToPrint(tts), dialogue_options(dialogue), jump_table(jump){} // Constructor to instantiate

    void printOptions(){
        //cout << "Choices at: " << endl;
        for (const auto& pair : dialogue_options){
            cout << pair.first << ". ";
            cout << pair.second << "\n";
        }
    }

    void npc_parseText(string textToPrint);

    ~Dialogue() {}
};

int main(){
    string npc_id = "00";
    string filepath = "npc/" + npc_id + ".csv";
    ifstream inputFile(filepath);
    map<int, Dialogue> dialogue_objects; // Store all of the dialogue options as objects in a map, accessing them by IDs which we will parse from the file
    if(inputFile.is_open()){
        cout << "We opened!" << endl;
        string line; // store current read line here
        string text_to_speak, text_id_str;
        // map example for my bullshit dialogue_objects.emplace(1, Dialogue("Hello", {"1", "Bye"}));
        getline(inputFile, line); // Discard header row
        while(getline(inputFile, line)){ // Read the entire line
            map<int, string> dialogue_options; // create options table 
            map<int, int> jump_table;
            string choice_str, jump_str;
            istringstream currentLine(line);
            getline(currentLine, text_id_str, ';');
            getline(currentLine, text_to_speak, ';');
            cout << "text_id_str:" << text_id_str << "\n";
            cout << "tts:" << text_to_speak << "\n";
            int choice = 1;
            string choiceLine;
            while(getline(currentLine, choiceLine, '|')){ // Read the dialogue options as its own seperate stream
                istringstream choiceStream(choiceLine); // Create a stream for the dialogue options to parse
                //if(choiceLine.empty()){
                    //cout << "choiceLine is empty!" << endl;
                    //break;
                //}
                getline(choiceStream, choice_str, ';');
                getline(choiceStream, jump_str, '|');
                cout << "choice_str: " << choice_str << "\n";
                cout << "jump_str: " << jump_str << "\n";
                if(choice_str.empty() || jump_str.empty()){
                    cout << "string is empty!" << endl;
                    break;
                }
                dialogue_options[choice] = choice_str;
                jump_table[choice] = stoi(jump_str);
                choice++;
            }
            dialogue_objects.emplace(stoi(text_id_str), Dialogue (text_to_speak, dialogue_options, jump_table));
        }
    } else{
        cout << "Error loading file." << endl;
    }

    int current_object_id = 00; 

    inputFile.close();
    npc_parseText(dialogue_objects.at(current_object_id).textToPrint);
    dialogue_objects.at(current_object_id).printOptions();
    return 0;


}

int stringIntCheck(string stream_value, int default_value){
    int return_value;
    try{
        return_value = stoi(stream_value);
        return return_value;
    } catch (const exception& e){
        return_value = default_value;
        return return_value;
    }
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
    cout << endl;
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