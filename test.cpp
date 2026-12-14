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

void parse_syntax(string word_to_parse, string &param_str);

int main(){
    string test = "/sp=400/";
    string param_str = "bingus";
    cout << param_str << endl;
    parse_syntax(test, param_str);
    cout << param_str << endl;

    return 0;
}

void parse_syntax(string word_to_parse, string &param_str){
        string syntaxStr;
        istringstream parse_stream(word_to_parse);
        getline(parse_stream, word_to_parse, '/');
        getline(parse_stream, word_to_parse, '='); // discard first part of custom syntax
        getline(parse_stream, param_str, '/');
        //cout << word_to_parse;



    }