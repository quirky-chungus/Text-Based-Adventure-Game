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

class NPC;
void parse_npc_text(string word, int &talkSpeed);
void parse_param_file(int &def_talk_speed, int &def_id, int &end_id, string npc_id);
void create_dialogue_tree(NPC& npc, string npc_id);
int first_digit(int n);
class NPC;
void parse_npc_text(string word, int &talkSpeed);
void parse_param_file(int &def_talk_speed, int &def_id, int &end_id, string npc_id);
void create_dialogue_tree(NPC& npc, string npc_id);
int first_digit(int n);
int validate_choice(int cmax);
void parse_keywords(string word_to_parse, string &syntax_str, int &syntax_val, string &leftover_text);

class Parameter{
    private:

    int default_value; // value to insert if there is a problem
    int disallowed_value;

    public:

    Parameter(){
    }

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

class DialogueParameter : public Parameter{
    private:

    vector<int> used_ids;

    public:

    DialogueParameter(int def_v) : Parameter(def_v){}

    vector<int> get_table(){
        return used_ids;
    }

    void add_id(int id_to_add){
        used_ids.push_back(id_to_add);
    }

    int validate(string str_to_validate){
        int value_to_validate;
        try {value_to_validate = stoi(str_to_validate);} 
        catch (const exception& e){
            return 00;
        }

        return value_to_validate;
    }

    int get_lowest_value(){
        int value_to_return;
        for (int i = 0; i < get_table().size(); i++){
        }

    }

};

class Syntax_List{
    private:
    vector<string> valid_key_words = {"sp", "goto", "ev"};
    vector<int> values_to_modify;

    public:

    vector<string> get_valid_table(){
        return valid_key_words;
    }

    bool valid_key_word(string value){
        vector<string> table = get_valid_table();
        auto check = find(table.begin(), table.end(), value);
        if(check!=table.end()){
            return true;
        }
        return false;
    }
};

class Syntax{
    private:
    Parameter param;
    Syntax_List list;
    string syntax_keyword;
    int syntax_value;

    public:

    Syntax(){
        syntax_keyword = "";
        syntax_value = 0;
    }

    Syntax(string keyword, int value, int def_v) : param(def_v), syntax_keyword(keyword), syntax_value(value) {}

    string keyword(){
        return syntax_keyword;
    }

    map<string, int> create_look_up_table(vector<int> values_to_modify_table){ // Creates a lookup table, mapping keywords to the values they modify.  Unused, since this project only has two keywords and would be unnecessary.
        vector<string> table = list.get_valid_table();
        map<string, int> lookup_table;
        for(int i = 0; i < table.size(); i++){
            lookup_table[table[i]] = values_to_modify_table[i];
        }
        return lookup_table;
    }

    void resolve_syntax_call(string syntax_keyword, int &value_to_modify){
        if(list.valid_key_word(syntax_keyword)){
            value_to_modify = syntax_value;
        } else {
            return;
        }
    }

    void find_syntax(string word_to_parse, int talk_speed, string &leftover_text){
        string syntax_str;

        int j, count = 0;
        while(j < word_to_parse.size()){ // Count how many instances of syntax occurs
            if(word_to_parse[count] == '<'){
                count++;
            }
            j++;
        }

        for(int i = 0; i < word_to_parse.size(); i++){
            if(word_to_parse[i] == '<'){ // When text is found before the syntax, print then parse
                if (i > 0){ 
                    string leftovers = word_to_parse.substr(0,i);
                    parse_npc_text(leftovers, talk_speed);
                    word_to_parse = word_to_parse.substr(i, word_to_parse.size() - i); // Cut out the text before the syntax call since it has now been read
                }
                set_keyword_value_pair(word_to_parse);
            } else{ i++; }
        }
        if(!word_to_parse.empty()){
            leftover_text = word_to_parse;
        }
    }

    void set_keyword_value_pair(string &word_to_parse){
        string syntax_val_str;
        istringstream parse_stream(word_to_parse);

        getline(parse_stream, word_to_parse, '<'); // Discard unwanted value
        getline(parse_stream, syntax_keyword, '='); // Store keyword into str variable
        if(!list.valid_key_word(syntax_keyword)){
            syntax_keyword = "INVALID";
            return;
        }
        getline(parse_stream, syntax_val_str, '>');
        try { syntax_value = stoi(syntax_val_str); } // Temporary whilst we work on Parameter class
        catch(const exception& e){
            syntax_value = 80;
        }
}

};


class Speech{
    private:

    string dialogue_speech;
    map<int, string> choices; // {int = dialogue choice, string = choice text}
    map<int, int> jump_table; // {int1 = dialogue choice, int2 = object id}
    Syntax syntax;
    int choice_num;
    int default_behaviour;
    // Syntax object here eventually
    
    public:

    Speech(){
        default_behaviour = 1;
    }

    Speech(string speech, map<int, string> choices, map<int, int> jump_ref, int choice, int behaviour) : dialogue_speech(speech), choices(choices), jump_table(jump_ref), choice_num(choice), default_behaviour(behaviour){} 

    string get_speech(){
        return dialogue_speech;
    }

    int get_choice_total(){
        return choice_num;
    }

    int get_next_id(int choice){
        return jump_table[choice];
    }

    void add_dialogue_choice(int dialogue_num, string choice_str, int object_id){
        choices[dialogue_num] = choice_str;
        jump_table[dialogue_num] = object_id;
    }

    void remove_dialogue_choice(int dialogue_num){
        choices.erase(dialogue_num);
        jump_table.erase(dialogue_num);

    }

    void talk(string dialogue, int talk_speed, int &object_id){
        using namespace chrono;
        using namespace this_thread;

        string word;
        stringstream ss(dialogue); // Turn the entire text to be read into a stream

        while(ss >> word){ // Going word by word, store the current word in the stream to the var word
        if(word.find("<") != string::npos){ // Check for custom syntax
            string leftover_text;
            syntax.find_syntax(word, talk_speed, leftover_text);
            if(syntax.keyword().find("INVALID") == string::npos){
                if(syntax.keyword().find("sp") != string::npos){
                    syntax.resolve_syntax_call(syntax.keyword(), talk_speed);
                } else if(syntax.keyword().find("goto") != string::npos){
                    syntax.resolve_syntax_call(syntax.keyword(), object_id);
                    break;
                } else if(syntax.keyword().find("ev") != string::npos){
                    // Insert logic here
                    break;
                }
            } else {ss >> word;} // When the keyword is invalid, we ignore it.
            continue;
        }
        else{
            parse_npc_text(word, talk_speed);
        }

    }
    cout << endl;

    }

    void present_options(){
        using namespace chrono;
        using namespace this_thread;

        for (const auto& pair : choices){
            sleep_for(milliseconds(400));
            cout << pair.first << ". ";
            cout << pair.second << "\n";
        }
    }

};

class NPC{
    private:
    map<int, Speech> dialogue_options; // {int = jump ID, Speech = Speech object}
    Speech speech;
    int default_talk_speed;
    int def_id;
    int end_id;

    public:

    NPC(int def_talk, int def, int end_id) : default_talk_speed(def_talk), def_id(def), end_id(end_id){}
    int talk_speed;

    void update_speech_object(int object_id){
        speech = get_object(object_id);
    }

    int get_initial_id(){
        return def_id;
};

class NPC{
    private:
    map<int, Speech> dialogue_options; // {int = jump ID, Speech = Speech object}
    Speech speech;
    int default_talk_speed;

    int def_id;
    int end_id;

    public:

    NPC(int def_talk, int def, int end_id) : default_talk_speed(def_talk), def_id(def), end_id(end_id){}
    int talk_speed;

    void update_speech_object(int object_id){
        speech = get_object(object_id);
    }

    int get_initial_id(){
        return def_id;
    }

    int get_end_id(){
        return end_id;
    }

    int default_talk(){
        return default_talk_speed;
    }

    Speech& get_object(int object_id){
        return dialogue_options.at(object_id);
    }
    
    void add_speech(int object_id, Speech speech_object){
        dialogue_options.emplace(object_id, speech_object);
        // Need to add function to update the dialogue options/jump tables of objects
    }

    void remove_speech(int choice, int object_id){
        speech.remove_dialogue_choice(choice);
        // Need to add function to update the dialogue options/jump tables of objects
    }

    void talk(int &object_id){
        update_speech_object(object_id);
        talk_speed = default_talk_speed; // Reset the talk speed before each dialogue for dialogue which modifies speed.
        int object_id_before = object_id;
        int choice;
        speech.talk(speech.get_speech(), talk_speed, object_id);
        if(object_id_before == object_id && object_id != end_id){
            speech.present_options();
            choice = validate_choice(speech.get_choice_total());
            object_id = speech.get_next_id(choice);
        }
        if(dialogue_options.find(object_id) == dialogue_options.end()){ // Dialogue object is not in the map
            cout << "It seems they don't want to talk about that right now." << endl;
            // Update remove_speech. It currently does not remove the dialogue option from the right place.
            object_id = def_id;
        }
        return;
    }

    int end(){
        talk(end_id);
        return 0;
    }

    
};

int main(){
    string npc_id = "00";
    int def_id, end_id, default_talk_speed;
    parse_param_file(default_talk_speed, def_id, end_id, npc_id);
    NPC npc(default_talk_speed, def_id, end_id);
    create_dialogue_tree(npc, npc_id);
    int object_id = def_id;
    while(object_id != end_id){
        npc.talk(object_id);
    }
    npc.end();
}

void parse_npc_text(string word, int &talkSpeed){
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
    ifstream input_file(filepath);
    if(input_file.is_open()){
        string discard_text, def_talk_str, def_id_str, end_id_str;
        string* strings_to_parse[3] = {&def_talk_str, &def_id_str, &end_id_str};
        int* values_to_parse[3] = {&def_talk_speed, &def_id, &end_id};
        int zero = 0;
        map<int, int> def_value_list = {{0, 80}, {1, 00}, {2, 99}};
        int* disallowed_values[3] = {&zero, &def_value_list.at(2), &def_id}; // Temporary fix
        getline(input_file, discard_text); // Discard header
        for(int i = 0; i < 3; i++){
            if(!input_file.eof()){
                Parameter *p = new Parameter(def_value_list.at(i));
                getline(input_file, *strings_to_parse[i], ';');
                *values_to_parse[i] = p -> validate(*strings_to_parse[i], *disallowed_values[i]);
                delete p;
                continue;
            }
        }
        return;
    } else {
        cout << "Couldn't find file." << endl;
    }
    input_file.close();
}

void create_dialogue_tree(NPC& npc, string npc_id){
    string filepath = "npc/" + npc_id + "/dialogue.csv";
    ifstream input_file(filepath);
    if(input_file.is_open()){
        string line; // store stream contents for the whole row here
        string text_to_speak, text_id_str;
        int text_id;
        getline(input_file, line); // Discard header row
        while(getline(input_file, line)){ // Read the entire file line by line
            map<int, string> dialogue_options; // create options table 
            map<int, int> jump_table;
            int behaviour_id; // 0 = default id, 1 = end id
            string default_texts[] = {"Let's talk about something else.", "Good bye."};
            int default_ids[] = {npc.get_initial_id(), npc.get_end_id()};
            string choice_str, jump_str, behaviour_str;
            istringstream current_param(line);
            getline(current_param, text_id_str, ';');
            text_id = stoi(text_id_str);
            getline(current_param, behaviour_str, ';');
            behaviour_id = stoi(behaviour_str); // easy to validate
            getline(current_param, text_to_speak, ';');
            int i = 1;
            while(getline(current_param, line, '|')){ // Read the dialogue option, id pairing as a seperate stream
                int jump_id;
                istringstream choice_stream(line); // Create a stream for the dialogue options to parse
                if(!line.empty()){
                    getline(choice_stream, choice_str, ';');
                    getline(choice_stream, jump_str, '|');
                    jump_id = stoi(jump_str);
                    dialogue_options[i] = choice_str;
                    jump_table[i] = jump_id;
                    i++;
                }
            }
            if(!dialogue_options.empty() && !jump_table.empty()){ // Populate dialogue optiuons with a farewell option to exit
                dialogue_options[i] = default_texts[behaviour_id];
                jump_table[i] = default_ids[behaviour_id];
            }
            // validation pass method with object
            npc.add_speech(text_id, Speech(text_to_speak, dialogue_options, jump_table, i, behaviour_id));
        }
    } else {
        cout << "Could not open file" << endl;
    }
}

int first_digit(int n){ // Algorithm taken from geeksforgeeks.org
    int digits = floor(log10(n) +1);
    int power = pow(10, digits - 1);
    return n / power;
}

int validate_choice(int cmax){
    int c;
    while(true){
        cout << "Select option: ";
        cout << "Select option: ";
        cin >> c;
        if (c >= 1 && c <= cmax ){
            return c;
        }
        cout << "I'm not sure what you're asking me to say." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void parse_keywords(string word_to_parse, string &syntax_str, int &syntax_val, string &leftover_text){
    Syntax_List list;
    string syntax_val_str;
    istringstream parse_stream(word_to_parse);

    // IMPLEMENT LATER: a for loop to check word and log location of where < starts. Then use sbstr to seperate words from keywords.
    getline(parse_stream, word_to_parse, '<'); // Discard unwanted value
    //cout << "Parsed word: " << word_to_parse << endl;
    getline(parse_stream, syntax_str, '='); // Store keyword into str variable
    //cout << "String extracted: " << syntax_str << endl;
    if(!list.valid_key_word(syntax_str)){
        //Ignore any syntax
        syntax_str = "INVALID";
        return;
    }
    getline(parse_stream, syntax_val_str, '>');
    syntax_val = stoi(syntax_val_str);
 
}

