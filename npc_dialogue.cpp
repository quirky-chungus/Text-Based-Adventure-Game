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
#include <limits>
using namespace std;

void speak_at_player(string npc_text);
void syntax_call(string syntaxStr, int syntaxValue);
int stringIntCheck(string stream_value);
int validate_choice(int ctot);
void parse_npc_text(string word, int talkSpeed);

class Dialogue{

    private:

    map<int, string> dialogue_options; // {player option (1-n): dialogue option to read}
    map<int, int> jump_table; // {player option (1-n): object id to jump to}
    int choice_total;

    public: 

    string textToPrint;

    Dialogue(string tts, map<int, string> dialogue, map<int, int> jump, int ctot) : textToPrint(tts), dialogue_options(dialogue), jump_table(jump), choice_total(ctot){} // Constructor to instantiate

    void printOptions(){
        using namespace this_thread;
        using namespace chrono;
        for (const auto& pair : dialogue_options){
            sleep_for(milliseconds(300));
            cout << pair.first << ". ";
            cout << pair.second << "\n";
        }
    }
    void printJumpTable(){ // debug method
        cout << " Jump table contents" << endl;
        if(jump_table.empty()){
            cout << "The table is empty." << endl;
        } else {
            for (const auto& pair : jump_table){
            cout << pair.first << ". ";
            cout << pair.second << "\n";
            }
        }
        if (dialogue_options.empty()){
            cout << "No dialogue options available." << endl;
        } else {
            printOptions();
        }
        
    }

    bool emptyJumpTable (){
        if (jump_table.empty()){
            return true;
        }
        return false;
    }

    int getJumpId(int id){
        return jump_table[id];
    }

    int getChoiceTotal(){
        return choice_total;
    }

    void speak_at_player();
    ~Dialogue() {}
};


int main(){
    string npc_id = "00";
    string filepath = "npc/" + npc_id + ".csv";
    ifstream inputFile(filepath);
    map<int, Dialogue> dialogue_objects; // Store all of the dialogue options as objects in a map, accessing them by IDs which we will parse from the file
    if(inputFile.is_open()){
        string line; // store current read line here
        string text_to_speak, text_id_str; // 
        getline(inputFile, line); // Discard header row
        // Parse the currently loaded NPC csv file, creating a look up table for dialogue branches based on the option selected by the player and store each dialogue branch into their own objects
        while(getline(inputFile, line)){ // Read the entire line
            map<int, string> dialogue_options; // create options table 
            map<int, int> jump_table;
            string choice_str, jump_str;
            istringstream currentLine(line);
            getline(currentLine, text_id_str, ';');
            getline(currentLine, text_to_speak, ';');
            //cout << "text_id_str:" << text_id_str << "\n";
            //cout << "tts:" << text_to_speak << "\n";
            int iterator = 1;
            string choiceLine;
            while(getline(currentLine, choiceLine, '|')){ // Read the dialogue options as its own seperate stream
                istringstream choiceStream(choiceLine); // Create a stream for the dialogue options to parse
                if(!choiceLine.empty()){
                    getline(choiceStream, choice_str, ';');
                    getline(choiceStream, jump_str, '|');
                    //cout << "choice_str: " << choice_str << "\n";
                    //cout << "jump_str: " << jump_str << "\n";
                    dialogue_options[iterator] = choice_str;
                    jump_table[iterator] = stoi(jump_str);
                }
                iterator++;
            }
            dialogue_objects.emplace(stoi(text_id_str), Dialogue(text_to_speak, dialogue_options, jump_table, iterator)); // Dialogue objects are stored in a key-value pairing, based off of their text ID.
        }
    } else{
        cout << "Error loading file." << endl;
        return 1;
        // Revisit later to check if the NPC is mandatory for progression.
    }
    inputFile.close();
    int current_dialogue_text_id = 00;
    while(true){
        //cout << dialogue_objects.at(current_dialogue_text_id).getChoiceTotal() << endl;
        if (dialogue_objects.find(current_dialogue_text_id) == dialogue_objects.end()){ // Check if the object's ID exists in the dialogue_objects map
            cout << "I don't feel like talking anymore, good bye." << endl;
            current_dialogue_text_id = 99;
            continue;
        }
        Dialogue& current_dialogue_object = dialogue_objects.at(current_dialogue_text_id); // make a reference to the current dialogue object being accessed for readability
        current_dialogue_object.speak_at_player();
        if (current_dialogue_object.emptyJumpTable() == true ){
            //cout << "FUCK" << endl;
            break;
        } else {
            current_dialogue_object.printOptions();
            //current_dialogue_object.printJumpTable();
            int choice = validate_choice(current_dialogue_object.getChoiceTotal()); // Pass through the maximum amount of choices
            //cout << "Choice selected: " << choice << endl;
            current_dialogue_text_id = current_dialogue_object.getJumpId(choice);
            //cout << "object id" << current_dialogue_text_id << endl;
        }
        
        
    }

    return 0;


}

int validate_choice(int ctot){
    int c;
    while(true){
        cout << "Select option: ";
        cin >> c;
        if (c >= 1 && c <= ctot ){
            return c;
        }
        cout << "I don't think I should say that." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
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

void Dialogue::speak_at_player(){
    using namespace this_thread;
    using namespace chrono;
    int defaultTalkSpeed = 80; // time in ms
    int talkSpeed = defaultTalkSpeed;
    string word;
    stringstream ss(textToPrint); // Turn the entire text to be read into a stream

    while(ss >> word){ // Going word by word, store the current word in the stream to the var word
        if(word.find("<") != string::npos){ // Check for custom syntax
            istringstream sword(word);
            string syntaxStr; // We don't care for this value, it's just to read past our custom syntax to get to the value we want.
            string syntaxValueStr; 
            getline(sword, syntaxStr, '='); // Skip past the syntax
            getline(sword, syntaxValueStr, '>');
            talkSpeed = stringIntCheck(syntaxValueStr, defaultTalkSpeed); // Perform stoi() and spit out an accurate value.
            continue;
        }
        else{
            parse_npc_text(word, talkSpeed); // Call function; prints the word taken from stream one letter at a time
        }

    }
    cout << endl;
    return;
}

void parse_npc_text(string word, int talkSpeed){
    using namespace this_thread;
    using namespace chrono;
    char ch;

    istringstream wordStream(word);
    while(wordStream.get(ch)){
        cout << ch << flush; // Flushing to ensure the letters are loaded at the required interval. Otherwise, it just prints all the text at once.
        sleep_for(milliseconds(talkSpeed));
    }
    cout << " ";
}

void syntax_call(string syntxStr, int syntaxValue){
    
}