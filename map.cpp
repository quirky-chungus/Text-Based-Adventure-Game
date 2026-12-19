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

class Element{
    private:
    //Speech object here
    bool collision;
    bool one_time_use;

    string examine_text;



};


class Tiles{
    private:
    Element element;
    map<int, Element> element_list; // list of elements active on this space

    void get_element_list(){

    }

    Element& call_object_from_list(int num){
        return element_list.at(num);
    }

    void create_elements(){
        // Create elements on current tile and tiles up, down, left and right
    }



};

class Map{
    private:
    Tiles tile;
    vector<vector<Tiles>> map;
    int map_width;
    int map_height; 

    public:





};