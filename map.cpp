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

void parse_map_object(string stream_output, string &obj_id, string &event_id_str, string &object_id_str);
class Map;
class Tiles;
void add_to_row(Map &map, Tiles &current_tile, char name_id, int event_id, int obj_id);
Map create_map(const string& filepath);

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

    //void give(Player& player){
        
    //}

    void call_action(int action_number){
        switch(action_number){
            case 1: //damage();
            case 2: //heal();
            case 3: //give(); - 
            case 4: //talk(); - 
            case 5: //new_map();
            default: // What if the event is invalid?
        }
    }




};

class Element{
    private:
    //Speech object here
    Event event;
    // 0 = none, 1 = solid, 2 = trigger
    //int collision_type;
    bool one_time_use;
    bool used = false;
    string examine_text;
    //char identifier;
    int event_id;
    int id;

    public:

    char identifier;
    int collision_type;

    void assign(char identify, int collision, bool once, string examine="", int event=0, int val=0){
        identifier = identify;
        collision_type = collision;
        one_time_use = once;
        examine_text = examine;
        event_id = event;
        id = val;
    }

    void call_event(int action_id){
        event.call_action(action_id);
    }

    int get_collision(){
        return collision_type;
    }
};


class Tiles{
    private:
    Element element;
    vector<Element> tile_element_list; // list of elements active on this space

    public:

    vector<Element> get_element_list(){
        return tile_element_list;
    }

    void add(Element element){
        tile_element_list.push_back(element);
    }

    Element& call_object_from_list(int num){
        return tile_element_list.at(num);
    }

    Element create_element(char piece_to_add, int event_id, int id, bool repeatable=false, string description="" ){
        Element piece;
        char eval = (char)toupper(piece_to_add);
        switch(eval){
            case 'X': // wall
                piece.assign(eval, 1, false, "I see a sturdy piece of wall.");
                break;
            case 'O': // walkable space
                piece.assign(eval, 0, false);
                break;
            case 'C': // chest
                piece.assign(eval, 0, true, "I see a small container. Maybe I should open it.", event_id, id);
                break;
            case 'T': // trigger
                piece.assign(eval, 2, repeatable, description, event_id, id);
                break;
            case 'M': // map trigger
                piece.assign(eval, 2, true, "", 5, id);
                break;
            case 'N': // NPC
                piece.assign(eval, 0, false, description, 4, id);
                break;
            default: cout << "Piece not found." << endl; break;
        }
        return piece;
    }

    void print_id(){
        for (int i = 0; i < tile_element_list.size(); i++){
            cout << "ID: " << tile_element_list[i].identifier << endl;
        }
    }

    void get_collision_state(){

    }

    void get_items(){
        for (int i = 0; i < tile_element_list.size(); i++){
            cout << "Identifier: (function)" << tile_element_list[i].identifier << endl;
            cout << "Collision type: (function) " << tile_element_list[i].collision_type << endl;
        }
    }
};

class Map{
    private:
    Tiles tile;
    vector<vector<Tiles>> map;
    int map_width; // max x coord
    int map_height;  // max y coord

    public:

    Tiles get_tile_object(){
        return tile;
    }

    void set_tile_object(Tiles object){
        tile = object;
    }

    void add_row(vector<Tiles> row){
        map.push_back(row);
    
    }

    Element create_element(char object_identifier, int event_id=0, int id=0){
        Element object = tile.create_element(object_identifier, event_id, id);
        return object;
    }

    void add_to_tile(Element &element){
        tile.add(element);
    }

    void set_map(vector<vector<Tiles>> input){
        map = input;
    }

    void test_function(){
        for (int i = 0; i < map.size(); i++){
            for(int j = 0; j < map[i].size(); j++){
                map[i][j].print_id();
            }
        }
    }

    bool collision(int x, int y){
        Tiles eval = map[x][y];
        for(int i = 0; i < eval.get_element_list().size(); i++){
            cout << "ID: " <<  eval.get_element_list()[i].identifier << endl;
            cout << "Collision type: " << eval.get_element_list()[i].collision_type << endl;
            if(eval.get_element_list()[i].get_collision() == 1){ // Current element is a solid object
                return true;
            }
        }
        return false;
    }

    int get_width(){
        return map_width;
    }

    int get_height(){
        return map_height;
    }

    int width(int value){
        map_width = value;
    }

    int height(int value){
        map_height = value;
    }

    void bingus(int x, int y){
        map[x][y].get_items();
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

    string map_id = "00";
    string filepath = "maps/" + map_id + "/data.csv";
    Map map = create_map(filepath);
    bool collision = map.collision(1,5);
    map.bingus(1,5);
    cout << "Collision? " << collision << endl;
    return 0;
}

Map create_map(const string& filepath){
    Map current_map;
    ifstream inputFile(filepath);
    if(inputFile.is_open()){
        vector<vector<Tiles>> map;
        string line, cell;
        string identifier_str, event_id_str, object_id_str;
        char tile_identifier;
        int event_id, object_id;
        int j = 0;
        while (getline(inputFile,line)){
            vector<Tiles> row;
            istringstream row_stream(line);
            int i = 0;
            while(getline(row_stream, cell, ';')){
                Tiles current_tile;
                if(cell.find("/") != string::npos){
                    istringstream parse_stream(cell);
                    while(getline(parse_stream, cell, '/')){ // Parse multiple params
                        parse_map_object(cell, identifier_str, event_id_str, object_id_str);
                        event_id = stoi(event_id_str);
                        object_id = stoi(object_id_str);
                        tile_identifier = identifier_str[0];
                        //cout << tile_identifier << ", ";
                        add_to_row(current_map, current_tile, tile_identifier, event_id, object_id);
                    }
                    cout << endl;
                } else {
                    identifier_str = cell;
                    tile_identifier = identifier_str[0];
                    //cout << tile_identifier << endl;
                    add_to_row(current_map, current_tile, tile_identifier, event_id, object_id);
                }
                //create row
                current_map.set_tile_object(current_tile);
                row.push_back(current_tile);
                i++;
            }
            map.push_back(row);
            if (i > current_map.get_width()){
                current_map.width(i);
            }
            j++;
        }
        current_map.set_map(map);
        current_map.height(j);
    }
    //cout << "Height: " << current_map.get_height() << endl;
    //cout << "Width: " << current_map.get_width() << endl;
    //current_map.test_function();
    return current_map;
}



void parse_map_object(string stream_output, string &obj_id, string &event_id_str, string &object_id_str){
    istringstream temp(stream_output);
    getline(temp, obj_id, '=');
    getline(temp, event_id_str, ',');
    getline(temp, object_id_str);
    //cout << "Object: " << obj_id << endl;
    //cout << "Event identifier: " << event_id_str << endl;
    //cout << "Object reference: " << object_id_str << endl;

}

void add_to_row(Map &map, Tiles &current_tile, char name_id, int event_id, int obj_id){
    Element temp = map.create_element(name_id, event_id, obj_id);
    current_tile.add(temp);
}