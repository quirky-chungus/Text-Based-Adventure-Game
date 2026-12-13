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

<<<<<<< HEAD
int speak_at_player();
bool jump_call(string syntaxStr);
=======
void npc_parseText(string npc_text);
void textSyntaxCheck(string str_check);
>>>>>>> parent of 2103fd2 (Some code reshuffling, don't mind me)
int stringIntCheck(string stream_value);
int validate_choice(int cmax);
void printJumpTable(map<int, int> table);


class EndDialogue{
    private:

    string choiceToDisplay;
    string special_case_text;

    public:

    EndDialogue(){
        choiceToDisplay = "Good bye.";
    }

    EndDialogue(string special) : special_case_text(special){}

    void add(int choice_total, map<int, string> &dialogue_options, map<int, int> &jump_table, int exit_id){
        dialogue_options[choice_total] = choiceToDisplay;
        jump_table[choice_total] = exit_id;
    }
};

class Syntax{
    private:

    vector<string> syntaxList = {"sp", "goto", "def", "end"}; 

    public:

    void resolve_syntax_call(string syntaxStr, int syntax_value, int &value_to_modify){
        string lowerStr;
        for(char c : syntaxStr){
            lowerStr += tolower(c);
        }
        auto it = find(syntaxList.begin(), syntaxList.end(), syntaxStr);
        if (it!=syntaxList.end()){
            value_to_modify = syntax_value;
        }
    }

    void resolve_syntax_call(string syntaxStr, int syntax_value, int &value_to_modify, bool &resolveDialogue){
        string lowerStr;
        for(char c : syntaxStr){
            lowerStr += tolower(c);
        }
        auto it = find(syntaxList.begin(), syntaxList.end(), syntaxStr);
        if (it!=syntaxList.end()){
            value_to_modify = syntax_value;
            resolveDialogue = true;
        }
    }

    void parse_syntax_list();
};

class Dialogue{

    private:

    map<int, string> dialogue_options; // {player option (1-n): dialogue option}
    map<int, int> jump_table; // {player option (1-n): object id to jump to}
<<<<<<< HEAD
    int choice_total;
    EndDialogue farewell;
    int defaultTalkSpeed = 80; // time in ms
    int talkSpeed = defaultTalkSpeed;
    int goto_id;
=======
    int choice_max;
>>>>>>> parent of 2103fd2 (Some code reshuffling, don't mind me)

    public: 

    string textToPrint;

    Dialogue(string tts, map<int, string> dialogue, map<int, int> jump, int cmax) : textToPrint(tts), dialogue_options(dialogue), jump_table(jump), choice_max(cmax){} // Constructor to instantiate

    void printOptions(){
        for (const auto& pair : dialogue_options){
<<<<<<< HEAD
            if(!dialogue_options.empty()){
                sleep_for(milliseconds(300));
                cout << pair.first << ". ";
                cout << pair.second << "\n";
            }
            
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
=======
            cout << pair.first << ". ";
            cout << pair.second << "\n";
        }
    }
>>>>>>> parent of 2103fd2 (Some code reshuffling, don't mind me)

    int getJumpId(int id){
        return jump_table[id];
    }

    int getMaxChoices(){
        return choice_max;
    }

<<<<<<< HEAD
    int speak_at_player();

    void add_farewell_dialogue(int exit_id){
        farewell.add(choice_total, dialogue_options, jump_table, exit_id);
    }
=======
    void npc_parseText(string textToPrint);
>>>>>>> parent of 2103fd2 (Some code reshuffling, don't mind me)

    ~Dialogue() {}
};

int main(){
    string npc_id = "00";
    string filepath = "npc/" + npc_id + ".csv";
    ifstream inputFile(filepath);
    map<int, Dialogue> dialogue_objects; // Store all of the dialogue options as objects in a map, accessing them by IDs which we will parse from the file
    int exit_id, def_id;
    if(inputFile.is_open()){
        string line; // store current read line here
        string text_to_speak, text_id_str, exit_id_str, def_id_str; //
        getline(inputFile, line); // Discard header row
        getline(inputFile, exit_id_str, ';');
        getline(inputFile, def_id_str, ';');
        exit_id = stoi(exit_id_str);
        //def_id = stoi(def_id_str);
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
            int iterator = 1;
            string choiceLine;
            while(getline(currentLine, choiceLine, '|')){ // Read the dialogue options as its own seperate stream
                istringstream choiceStream(choiceLine); // Create a stream for the dialogue options to parse
                if(!choiceLine.empty()){
                    getline(choiceStream, choice_str, ';');
                    getline(choiceStream, jump_str, '|');
                    cout << "choice_str: " << choice_str << "\n";
                    cout << "jump_str: " << jump_str << "\n";
                    dialogue_options[iterator] = choice_str;
                    jump_table[iterator] = stoi(jump_str);
                }
                iterator++;
            }
<<<<<<< HEAD
            dialogue_objects.emplace(stoi(text_id_str), Dialogue(text_to_speak, dialogue_options, jump_table, iterator)); // Dialogue objects are stored in a key-value pairing, based off of their text ID.

=======
            dialogue_objects.emplace(stoi(text_id_str), Dialogue(text_to_speak, dialogue_options, jump_table, iterator));
>>>>>>> parent of 2103fd2 (Some code reshuffling, don't mind me)
        }
    } else{
        cout << "Error loading file." << endl;
        // Revisit later to check if the NPC is mandatory for progression.
    }
    inputFile.close();
<<<<<<< HEAD
    int current_dialogue_text_id = 00;
    int choice;
=======
    int current_object_id = 00;


>>>>>>> parent of 2103fd2 (Some code reshuffling, don't mind me)
    while(true){
        //cout << dialogue_objects.at(current_object_id).getMaxChoices() << endl;
        if (dialogue_objects.find(current_object_id) == dialogue_objects.end()){ // Check if the object's ID exists in dialogue_objects
            cout << "I don't feel like talking anymore, good bye." << endl;
<<<<<<< HEAD
            break;
        }
        Dialogue& current_dialogue_object = dialogue_objects.at(current_dialogue_text_id); // make a reference to the current dialogue object being accessed for readability  
        current_dialogue_object.add_farewell_dialogue(exit_id);
        choice = current_dialogue_object.speak_at_player();
        if (current_dialogue_object.emptyJumpTable() == true){
            cout << "FUCK" << endl;
            break;
        } else {
            current_dialogue_text_id = current_dialogue_object.getJumpId(choice); // Get rid of this eventually
            cout << "object id to load: " << current_dialogue_text_id << endl;
        }
=======
            current_object_id = 99;
            continue;
        }
        npc_parseText(dialogue_objects.at(current_object_id).textToPrint);
        dialogue_objects.at(current_object_id).printOptions();
        cout << "Select option: ";
        int choice = validate_choice(dialogue_objects.at(current_object_id).getMaxChoices());
        //cout << "Choice selected: " << choice << endl;
        current_object_id = dialogue_objects.at(current_object_id).getJumpId(choice);
        cout << "object id" << current_object_id << endl;
>>>>>>> parent of 2103fd2 (Some code reshuffling, don't mind me)
    }

    return 0;


}

int validate_choice(int cmax){
    int c;
    while(true){
        cin >> c;
        if (c >= 1 && c <= cmax ){
            return c;
        }
        cout << "I don't know what " << c << " is" << endl;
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

<<<<<<< HEAD
int Dialogue::speak_at_player(){
    using namespace this_thread;
    using namespace chrono;
    bool jump_called = false;
    int id_to_return = -1;
    string word;
    stringstream ss(textToPrint); // Turn the entire text to be read into a stream
    Syntax syntax;
=======
void npc_parseText(string npc_text){
    using namespace this_thread;
    using namespace chrono;
    int defaultScrollSpeed = 80; // time in ms
    int scrollSpeed = defaultScrollSpeed;
    char ch;
    string word;
    stringstream ss(npc_text); // Turn the entire text to be read into a stream
>>>>>>> parent of 2103fd2 (Some code reshuffling, don't mind me)

    while(ss >> word){ // Going word by word, store the current word in the stream to the var word
        if(word.find("/sp") != string::npos){ // Check for custom syntax
            istringstream sword(word);
            string syntaxStr; // We don't care for this value, it's just to read past our custom syntax to get to the value we want.
<<<<<<< HEAD
            string syntaxValueStr; 
            getline(sword, syntaxStr, '=');
            getline(sword, syntaxValueStr, '>');
            if(word.find("sp") != string::npos){ syntax.resolve_syntax_call(syntaxStr, stoi(syntaxValueStr), talkSpeed); }
            else {
                syntax.resolve_syntax_call(syntaxStr, stoi(syntaxValueStr), id_to_return, jump_called);}
            if(jump_called == true){return id_to_return;}
=======
            string scrollSpeedStr;
            getline(sword, syntaxStr, '='); // Skip past the syntax
            getline(sword, scrollSpeedStr, '/');
            scrollSpeed = stringIntCheck(scrollSpeedStr, defaultScrollSpeed); // Perform stoi() and spit out an accurate value.
>>>>>>> parent of 2103fd2 (Some code reshuffling, don't mind me)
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
    if(!emptyJumpTable()){
        printOptions();
        id_to_return = validate_choice(choice_total);
        cout << id_to_return << endl;
        return id_to_return;
    }
    
}

void printJumpTable(map<int, int> table){
    for (const auto& pair : table){
        cout << pair.first << ". ";
        cout << pair.second << "\n";
    }

}

<<<<<<< HEAD
bool jump_call(string syntaxStr){
    
=======
void textSyntaxCheck(string str_check, int context_parameter_1, int context_parameter_2 = 0){
    istringstream ss(str_check);
    string syntaxStr; // String for the syntax 
    string parameterStr; // 
    if(str_check.find("sp")){
        cout << "sp found" << endl;
        getline(ss, syntaxStr, '=');
        getline(ss, parameterStr);


    } else if (str_check.find("goto")){

    } else {
        return;
    }
>>>>>>> parent of 2103fd2 (Some code reshuffling, don't mind me)
}