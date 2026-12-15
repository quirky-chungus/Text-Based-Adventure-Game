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

void textSyntaxCheck(string str_check);
int stringIntCheck(string stream_value);
int validate_choice(int cmax);
void printJumpTable(map<int, int> table);
void parse_npc_text(string word, int talkSpeed);
void parse_param_file(int &def_talk_speed, int &def_id, int &end_id, string npc_id);


class Dialogue{

    private:

    
    map<int, string> dialogue_options; // {player option (1-n): dialogue option}
    map<int, int> jump_table; // {player option (1-n): object id to jump to}
    int choice_total;
    int default_talk_speed;
    int talk_speed;

    public: 

    string textToPrint;

    Dialogue(string tts, map<int, string> dialogue, map<int, int> jump, int cmax, int def_talk) : textToPrint(tts), dialogue_options(dialogue), jump_table(jump), choice_total(cmax), default_talk_speed(def_talk){} // Constructor to instantiate

    void printOptions(){
        for (const auto& pair : dialogue_options){
            cout << pair.first << ". ";
            cout << pair.second << "\n";
        }
    }

    int getJumpId(int id){
        return jump_table[id];
    }

    int get_choice_total(){
        return choice_total;
    }

    void text_to_speech(string textToPrint);

    ~Dialogue() {}
};

class Syntax{
    private:

    vector<string> syntaxList = {"sp", "goto"}; // This will be parsed from another file at some point
    map<string, const int&> ref_list; // Contains a key-value pairing, matching the keyword to the value to modify.

    public:

    void parse_syntax(string word_to_parse, string &param_str){
        string syntaxStr;
        istringstream parse_stream(word_to_parse);
        getline(parse_stream, word_to_parse, '/'); // discard first part of custom syntax
        cout << word_to_parse;

    }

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
};

class Parameter{
    private:

    int default_value;
    int disallowed_value;

    public:

    Parameter(int def_v) : default_value(def_v){}

    int validate(string str_to_validate, int disallowed_value){
        int value_to_validate;
        if(str_to_validate.empty()){
            return default_value;
        }
        try {value_to_validate = stoi(str_to_validate);} 
        catch (const exception& e){
            return default_value;
        }
        if (value_to_validate == disallowed_value){
            return default_value;
        }
        return value_to_validate;
    }

    ~Parameter(){}
};

int main(){
    string npc_id = "00";
    string filepath = "npc/" +  npc_id + "/dialogue.csv";
    ifstream inputFile(filepath);
    map<int, Dialogue> dialogue_objects; // Store all of the dialogue options as objects in a map, accessing them by IDs which we will parse and assign from the file
    int def_id, end_id, default_talk_speed;
    parse_param_file(default_talk_speed, def_id, end_id, npc_id);
    if(inputFile.is_open()){
        string line; // store current read line here
        string text_to_speak, text_id_str; //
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
            dialogue_objects.emplace(stoi(text_id_str), Dialogue(text_to_speak, dialogue_options, jump_table, iterator, default_talk_speed));
        }
    } else{
        cout << "Error loading file." << endl;
        // Revisit later to check if the NPC is mandatory for progression.
    }
    inputFile.close();
    int current_object_id = def_id;
    while(true){
        //cout << dialogue_objects.at(current_object_id).get_choice_total() << endl;
        if (dialogue_objects.find(current_object_id) == dialogue_objects.end()){ // Check if the object's ID exists in dialogue_objects
            cout << "Couldn't find object. Exiting program" << endl;
            break;
        }
        Dialogue& current_dialogue = dialogue_objects.at(current_object_id);
        current_dialogue.text_to_speech(current_dialogue.textToPrint);
        current_dialogue.printOptions();
        int choice = validate_choice(current_dialogue.get_choice_total());
        //cout << "Choice selected: " << choice << endl;
        current_object_id = current_dialogue.getJumpId(choice);
        cout << "object id" << current_object_id << endl;
    }

    return 0;


}

int validate_choice(int cmax){
    int c;
    while(true){
        cout << "Select option: ";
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

void Dialogue::text_to_speech(string npc_text){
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
            scrollSpeed = stringIntCheck(scrollSpeedStr, defaultScrollSpeed); // Perform stoi() and spit out an accurate value.
            continue;
        }
        else{
            parse_npc_text(word, scrollSpeed);
        }

    }
    cout << endl;
    
}

void parse_npc_text(string word, int talkSpeed){
    using namespace this_thread;
    using namespace chrono;
    char ch;
    istringstream sh(word); // Turn the current word into another stream. Read the letters individually
            while(sh.get(ch)){
                cout << ch << flush; // Flushing ensures that letters are loaded at the required interval
                sleep_for(milliseconds(talkSpeed));
            }
            cout << " ";
}

void parse_param_file(int &def_talk_speed, int &def_id, int &end_id, string npc_id){
    // Opens the file, parses the values in the following order: default talk speed, default dialogue object ID, end dialogue ID
    // Default dialogue object - greeting, end dialogue object - farewell and exits from the NPC dialogue.
    
    string filepath = "npc/" +  npc_id + "/param.csv";
    ifstream inputFile(filepath);
    if(inputFile.is_open()){
        cout << "Opened successfully!" << endl;
        string discard_text, def_talk_str, def_id_str, end_id_str;
        string* strings_to_parse[3] = {&def_talk_str, &def_id_str, &end_id_str};
        int* values_to_parse[3] = {&def_talk_speed, &def_id, &end_id};
        int zero = 0;
        map<int, int> def_value_list = {{0, 80}, {1, 00}, {2, 99}};
        int* disallowed_values[3] = {&zero, &def_value_list.at(2), &def_id};
        getline(inputFile, discard_text); // Discard header
        for(int i = 0; i < 3; i++){
            if(!inputFile.eof()){
                Parameter *p = new Parameter(def_value_list.at(i));
                getline(inputFile, *strings_to_parse[i], ';');
                *values_to_parse[i] = p -> validate(*strings_to_parse[i], *disallowed_values[i]);
                delete p;
                continue;
            }
        }
        return;
    } else {
        cout << "Couldn't find file." << endl;
    }
    inputFile.close();
}