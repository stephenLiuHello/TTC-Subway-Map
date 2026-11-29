#include <cmath>
#include <iostream>
#include <vector>
#include <algorithm>
#include <optional>
#include <string>
#include <initializer_list>

// Queen Elizabeth Way & Mississauga Road (0, 0)
const double REFERENCE_LATITUDE = 43.552384;
const double REFERENCE_LONGITUDE = -79.613790;

class Location{
    private:
        // Latitude and ns distance/vdist increases to the north (up) because northern hemisphere
        // Longitude and ew distance/hdist increases to the east (right) because not crossing international date lin    
        double latitude, longitude;
        std::optional<int> mapx, mapy;
        // stop_id - Unusable as the same station has different platforms (Prevents matching stop_ids for transfer stations)
        std::string stop;
        int line;
        std::vector<std::string> times;
        std::vector<int> stop_ids;
    public:
        Location(double lat, double lon, std::string station, int transit, std::initializer_list<int> ids);

        double get_latitude();

        double get_longitude();

        std::optional<int> get_mapx();

        std::optional<int> get_mapy();

        void set_mapx(std::optional<int> x);

        void set_mapy(std::optional<int> y);

        std::string get_stop();
        
        int get_line();

        void add_time();

        void set_time(std::string t);

        std::vector<std::string> get_times();

        std::vector<int> get_stop_ids();
};

// latitude
double ns_distance(double num1, double num2); 

// longitude
double ew_distance(double num1, double num2, double extra1, double extra2);

// In meters
double ns_distance(double num1, double num2){
    double distance = (num2 - num1) * 111320;
    return distance;
}

// In meters
double ew_distance(double num1, double num2, double extra1, double extra2){
    double distance = (num2 - num1) * 111320 * std::cos((extra1 + extra2) / 2.0  * M_PI / 180.0);
    return distance;
}

Location::Location(double lat, double lon, std::string station, int transit, std::initializer_list<int> ids): latitude{lat}, longitude{lon}, mapx{std::nullopt}, mapy{std::nullopt}, stop{station}, line{transit}, stop_ids{ids}{}

double Location::get_latitude(){
    return latitude;
}

double Location::get_longitude(){
    return longitude;
}

int error(int a, int b, int dx, int dy){
    return std::abs(a) * dy - std::abs(b) * dx;
}

std::optional<int> Location::get_mapx(){
    return mapx;
}

std::optional<int> Location::get_mapy(){
    return mapy;
}

void Location::set_mapx(std::optional<int> x){
    mapx = x;
}

void Location::set_mapy(std::optional<int> y){
    mapy = y;
}

std::string Location::get_stop(){
    return stop;
}

int Location::get_line(){
    return line;
}

void Location::add_time(){
    times.emplace_back("");
}

void Location::set_time(std::string t){
    times[times.size() - 1] = t;
}

std::vector<std::string> Location::get_times(){
    return times;
}

std::vector<int> Location::get_stop_ids(){
    return stop_ids;
}

void total_path(std::vector<std::vector<Location>>& all_stations){
    int x_max = 0;
    int y_max = 0;

    for(size_t i = 0; i < all_stations.size(); i++){
        for(size_t j = 0; j < all_stations[i].size(); j++){
            int x = (int)std::lround(ew_distance(REFERENCE_LONGITUDE, all_stations[i][j].get_longitude(), REFERENCE_LATITUDE, all_stations[i][j].get_latitude())/100.0);
            x_max = std::max(x_max, x);
            all_stations[i][j].set_mapx(x);
            int y = (int)std::lround(ns_distance(REFERENCE_LATITUDE, all_stations[i][j].get_latitude())/200.0);
            y_max = std::max(y_max, y);
            all_stations[i][j].set_mapy(y);
        }
    }

    std::vector<std::vector<char>> map(y_max + 1, std::vector<char>(x_max + 1, ' '));
    for(int i = 0; i < all_stations.size(); i++){
        for(int j = 0; j + 1 < all_stations[i].size(); j++){
            
            // Starting and ending coordinates
            int x0 = all_stations[i][j].get_mapx().value_or(0);
            int y0 = y_max - all_stations[i][j].get_mapy().value_or(0);
            int xstart = x0;
            int ystart = y0;

            int x1 = all_stations[i][j + 1].get_mapx().value_or(0);
            int y1 = y_max - all_stations[i][j + 1].get_mapy().value_or(0);

            int dx = std::abs(x1 - x0);
            int dy = std::abs(y1 - y0);

            int sx = (x0 < x1) ? 1 : -1; // If true, travels right, so column index increments by 1
            int sy = (y0 < y1) ? 1 : -1; // If true, travels down, so row index increments by 1
            int first_station = 1;
            while (true) {
                map[y0][x0] = '%';

                // Stop after marking ending coordinate
                if (x0 == x1 && y0 == y1){
                    break; 
                }
                
                // Move horizontally
                int error1 = error(x0 + sx - xstart, y0 - ystart, dx, dy);

                // Move vertically
                int error2 = error(x0 - xstart, y0 + sy - ystart, dx, dy);

                // Move diagonally
                int error3 = error(x0 + sx - xstart, y0 + sy - ystart, dx, dy);

                int min_error = std::min(std::abs(error1), std::abs(error2));
                min_error = std::min(std::abs(min_error), std::abs(error3));

                if(min_error == std::abs(error1)){
                    if(x0 != x1){
                        x0 += sx;
                        continue;
                    } else{
                        if(y0 != y1){
                            y0 += sy;
                            continue;
                        }
                    }
                }
                if(min_error == std::abs(error2)){
                    if(y0 != y1){
                        y0 += sy;
                        continue;
                    } else{
                        if(x0 != x1){
                            x0 += sx;
                            continue;
                        }
                    }
                }
                if(min_error == std::abs(error3)){
                    if(x0 != x1 && y0 != y1){
                        x0 += sx;
                        y0 += sy;
                    } else if(x0 != x1){
                        x0 += sx;
                    } else{
                        y0 += sy;
                    }
                }
                
            }
        }
    }

    for(size_t i = 0; i < all_stations.size(); i++){
        for(size_t j = 0; j < all_stations[i].size(); j++){
            if(map[y_max - all_stations[i][j].get_mapy().value_or(0)][all_stations[i][j].get_mapx().value_or(0)] != '%'){
                map[y_max - all_stations[i][j].get_mapy().value_or(0)][all_stations[i][j].get_mapx().value_or(0)] = '*';
            } else{
                map[y_max - all_stations[i][j].get_mapy().value_or(0)][all_stations[i][j].get_mapx().value_or(0)] = std::to_string(all_stations[i][j].get_line())[0];
            }
        }
    }

    // Print grid
    for (int i = 0; i < map.size(); i++) {
        for (int j = 0; j < map[i].size(); j++) {
            if(map[i][j] != '%'){
                std::cout << "\033[32m" << map[i][j];
            } else{
                std::cout << "\033[34m" << map[i][j];
            }
        }
        std::cout << '\n';
    }
}