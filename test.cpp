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

//void parse_syntax(string word_to_parse, string &syntax_str, string &param_str);
void parse_param_file(int &def_talk_speed, int &def_id, int &end_id, string npc_id);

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

    int default_talk_speed, def_id, end_id;
    string npc_id = "00";
    parse_param_file(default_talk_speed, def_id, end_id, npc_id);
    cout << "Default talk speed: " << default_talk_speed << endl;
    cout << "Default ID: " << def_id << endl;
    cout << "End ID: " << end_id << endl;

    return 0;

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


//int main(){
    //string test = "/sp400/";
    //string syntax_str = "null";
    //string param_str = "bingus";
    //cout << param_str << endl;
    //parse_syntax(test, syntax_str, param_str);
    //cout << param_str << endl;

    //return 0;
//}

//void parse_syntax(string word_to_parse, string &syntax_str, string &param_str){
        //string syntaxStr;
        //istringstream parse_stream(word_to_parse);
        //getline(parse_stream, word_to_parse, '/'); // discard the first /
        //cout << "current stream value: " << word_to_parse << endl;
        //getline(parse_stream, word_to_parse, '='); // discard first part of custom syntax
        //cout << "current stream value: " << word_to_parse << endl;
        //getline(parse_stream, param_str, '/');
        //cout << "current stream value: " << word_to_parse << endl;
    //}