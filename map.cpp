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
#include <cctype>
using namespace std;

class Event{
    private:
    string event_text;


    public:

    //T can be a player or enemy object

    template <typename T>
    T damage(T& target, int amount){
        // Calculate damage and deduct from T
    }

    template <typename T>
    T heal(T& target, int amount){
        // Heal and add to T
    }

    void give(Player& player){
        
    }

    void call_action(int action_number){
        switch(action_number){
            case 1: //damage();
            case 2: //heal();
            case 3: //give(); - 
            case 4: //talk(); - 
            default: // What if the event is invalid?
        }
    }




};

class Element{
    private:
    //Speech object here
    Event event;
    // 0 = none, 1 = solid, 2 = trigger
    int collision_type;
    bool one_time_use;
    bool used = false;
    string examine_text;
    int event_id;
    int id;

    public:

    void assign(int collision, bool once, string examine="", int event=0, int val=0){
        collision_type = collision;
        one_time_use = once;
        examine_text = examine;
        event_id = event;
        id = val;
    }

    void call_event(){

    }


};


class Tiles{
    private:
    Element element;
    vector<Element> tile_element_list; // list of elements active on this space

    public:

    void get_element_list(){

    }

    Element& call_object_from_list(int num){
        return tile_element_list.at(num);
    }

    Element create_element(char piece_to_add, bool repeatable=false, string description="", int event_id, int id){
        Element piece;
        char eval = (char)toupper(piece_to_add);

        switch(eval){
            case 'X': // wall
                piece.assign(1, false, "I see a sturdy piece of wall.");
                break;
            case 'O': // walkable space
                piece.assign(0, false);
                break;
            case 'C': // chest
                piece.assign(0, true, "I see a small container. Maybe I should open it.", event_id, id);
                break;
            case 'T': // trigger
                piece.assign(2, repeatable, description, event_id, id);
                break;
            


        }



        return piece;
        
    }


    



};

class Map{
    private:
    Tiles tile;
    vector<vector<Tiles>> map;
    vector<string> element_string_list;
    int map_width; // max x coord
    int map_height;  // max y coord

    public:

    void create_tiles(){
        // Create tiles on current tile and tiles up, down, left and right
    }

    void create_element_list(string input){
        element_string_list.push_back(input);
    }

};

class Item{
    private:
    string name;
    string description;
    Event action;
    //0 = overworld only, 1 = combat only, 2 = both
    int use_cases;
    int event_call;
    int context_value;
    int quantity;

    public:

    string get_name(){
        return name;
    }

    string get_description(){
        return description;
    }

    int get_quantity(){
        return quantity;
    }

    void create_item(string id){
        string filepath = "item/" + id + ".csv";
        string line;
        ifstream inputFile(filepath);
        if(inputFile.is_open()){
            string call_id_str, context_val_str;
            istringstream parse_stream(line);
            getline(parse_stream, line); // Discard header
            getline(parse_stream, name);
            getline(parse_stream, description);
            getline(parse_stream, call_id_str);
            event_call = stoi(call_id_str);
            getline(parse_stream, context_val_str);
            context_value = stoi(context_val_str);
        }

    }




};


class Inventory{
    private:
};

class Command{
    private:
    


    public:

    void talk(){}
    void examine(){}




};


class Player{
    private:
    int current_health, max_health, strength, defense, agility, luck;
    int pos_x, pos_y;
    Inventory backpack;

    public:

    void move(int x, int y){
        pos_x+= x;
        pos_y+= y;
    }

    void add(Inventory& backpack, string item_id){


    }








};

int main(){

    // Parse map file
    // Initialise player position
    // Load immediate map tiles
    // Take player input

    while(true){
        string command;
        cout << "What would you like to do?" << endl;
        cin >> command;

    }

    return 0;
}

Map create_map(const string& filepath){
    Map current_map;
    ifstream inputFile(filepath);
    if(inputFile.is_open()){
        string line, cell;
        vector<string> row;
        stringstream ss(line);


    }


}