#include <cmath>
#include <iostream>
#include <vector>
#include <algorithm>
#include <optional>
#include <string>
#include <initializer_list>
#include <numbers>
#include <ctime>

// Matheson Boulevard East & Tomken Road (0, 0) (Near 401 and 403/410)
const double REFERENCE_LATITUDE = 43.633461;
const double REFERENCE_LONGITUDE = -79.641531;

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
        std::vector<int> times_seconds;
        int print_direction;
        std::optional<int> labelx, labely, dir;
    public:
        Location(double lat, double lon, std::string station, int transit, std::initializer_list<int> ids, int dir, std::optional<int> labelx = std::nullopt, std::optional<int> labely = std::nullopt, std::optional<int> dir2 = std::nullopt);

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

        void set_time_seconds(int seconds);

        std::vector<int> get_times_seconds();

        void clear_times();

        int get_print_direction();

        std::optional<int> get_labelx();

        std::optional<int> get_labely();

        std::optional<int> get_dir();
};

class Location2{
    private:
        double latitude, longitude;
        std::optional<int> mapx, mapy;
        std::string name;
        int print_direction;
        std::optional<int> labelx, labely, dir;
    public:
        Location2(double latitude, double longitude, std::string name, int print_direction, std::optional<int> labelx = std::nullopt, std::optional<int> labely = std::nullopt, std::optional<int> dir = std::nullopt);
        
        double get_latitude();

        double get_longitude();

        std::optional<int> get_mapx();

        std::optional<int> get_mapy();

        void set_mapx(int x);

        void set_mapy(int y);

        int get_print_direction();

        std::optional<int> get_labelx();

        std::optional<int> get_labely();

        std::optional<int> get_dir();

        std::string get_name();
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
    double distance = (num2 - num1) * 111320 * std::cos((extra1 + extra2) / 2.0  * std::numbers::pi / 180.0);
    return distance;
}

Location::Location(double lat, double lon, std::string station, int transit, std::initializer_list<int> ids, int dir, std::optional<int> labelx, std::optional<int> labely, std::optional<int> dir2): latitude{lat}, longitude{lon}, mapx{std::nullopt}, mapy{std::nullopt}, stop{station}, line{transit}, stop_ids{ids}, print_direction{dir}, labelx{labelx}, labely{labely}, dir{dir2}{}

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

void Location::set_time_seconds(int seconds){
    times_seconds.emplace_back(seconds);
}

std::vector<int> Location::get_times_seconds(){
    return times_seconds;
}

void Location::clear_times(){
    times.clear();
    times_seconds.clear();
}

int Location::get_print_direction(){
    return print_direction;
}

std::optional<int> Location::get_labelx(){
    return labelx;
}

std::optional<int> Location::get_labely(){
    return labely;
}

std::optional<int> Location::get_dir(){
    return dir;
}

Location2::Location2(double latitude, double longitude, std::string name,  int print_direction, std::optional<int> labelx, std::optional<int> labely, std::optional<int> dir): latitude{latitude}, longitude{longitude}, mapx{std::nullopt}, mapy{std::nullopt}, name{name}, print_direction{print_direction}, labelx{labelx}, labely{labely}, dir{dir}{}

double Location2::get_latitude(){
    return latitude;
}

double Location2::get_longitude(){
    return longitude;
}

std::optional<int> Location2::get_mapx(){
    return mapx;
}

std::optional<int> Location2::get_mapy(){
    return mapy;
}

void Location2::set_mapx(int x){
    mapx = x;
}

void Location2::set_mapy(int y){
    mapy = y;
}

int Location2::get_print_direction(){
    return print_direction;
}

std::optional<int> Location2::get_labelx(){
    return labelx;
}

std::optional<int> Location2::get_labely(){
    return labely;
}

std::optional<int> Location2::get_dir(){
    return dir;
}

std::string Location2::get_name(){
    return name;
}

void extend_label(int x0, int y0, int x1, int y1, std::vector<std::vector<char>>& map){
    int xstart = x0;
    int ystart = y0;

    int dx = std::abs(x1 - x0);
    int dy = std::abs(y1 - y0);

    int sx = (x0 < x1) ? 1 : -1; // If true, travels right, so column index increments by 1
    int sy = (y0 < y1) ? 1 : -1; // If true, travels down, so row index increments by 1
    char symbol;
    if((sx == 1 && sy == -1) || (sx == -1 && sy == 1)){
        symbol = '/';
    } else{
        symbol = '\\';
    }
    while (true) {
        if(!(x0 == xstart && y0 == ystart)){
             map[y0][x0] = symbol;
        }
        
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

std::vector<std::vector<char>> total_path(std::vector<std::vector<Location>>& all_stations, std::vector<Location2>& interesting_locations){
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

    for(size_t i = 0; i < interesting_locations.size(); i++){
        int x = (int)std::lround(ew_distance(REFERENCE_LONGITUDE, interesting_locations[i].get_longitude(), REFERENCE_LATITUDE, interesting_locations[i].get_latitude())/100.0);
        x_max = std::max(x_max, x);
        interesting_locations[i].set_mapx(x);
        int y = (int)std::lround(ns_distance(REFERENCE_LATITUDE, interesting_locations[i].get_latitude())/200.0);
        y_max = std::max(y_max, y);
        interesting_locations[i].set_mapy(y);
    }

    std::vector<std::vector<char>> map(y_max + 1, std::vector<char>(x_max + 1, ' '));
    for(int i = 0; i < all_stations.size(); i++){
        char symbol2;
        if(all_stations[i][0].get_line() == 52 || all_stations[i][0].get_line() == 131 || all_stations[i][0].get_line() == 509){
            symbol2 = '?';
        } else{
            symbol2 = '%';
        }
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
            while (true) {
                map[y0][x0] = symbol2;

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

    extend_label(28, y_max - 28, 36, y_max - 20, map);
    map[y_max - 20][36] = '5';
    map[y_max - 20][37] = '2';
    map[y_max - 20][38] = 'A';
    extend_label(297, y_max - 68, 300, y_max - 71, map);
    map[y_max - 71][300] = '1';
    map[y_max - 71][301] = '3';
    map[y_max - 71][302] = '1';
    extend_label(189, y_max - 2, 188, y_max - 1, map);
    map[y_max - 0][186] = '5';
    map[y_max - 0][187] = '0';
    map[y_max - 0][188] = '9';

    for(size_t i = 0; i < all_stations.size(); i++){
        for(size_t j = 0; j < all_stations[i].size(); j++){
            if(map[y_max - all_stations[i][j].get_mapy().value_or(0)][all_stations[i][j].get_mapx().value_or(0)] != '%' && map[y_max - all_stations[i][j].get_mapy().value_or(0)][all_stations[i][j].get_mapx().value_or(0)] != '?'){
                map[y_max - all_stations[i][j].get_mapy().value_or(0)][all_stations[i][j].get_mapx().value_or(0)] = '*';
            } else{
                map[y_max - all_stations[i][j].get_mapy().value_or(0)][all_stations[i][j].get_mapx().value_or(0)] = std::to_string(all_stations[i][j].get_line())[0];
                if(all_stations[i][j].get_line() == 52 || all_stations[i][j].get_line() == 131 || all_stations[i][j].get_line() == 509){
                    map[y_max - all_stations[i][j].get_mapy().value_or(0)][all_stations[i][j].get_mapx().value_or(0)] = 'C';
                }

                if(all_stations[i][j].get_print_direction() == 0){ // Right
                    for(size_t k = 0; k < all_stations[i][j].get_stop().length(); k++){
                        char letter = all_stations[i][j].get_stop()[k];
                        if(all_stations[i][j].get_mapx().value_or(0) + k + 2 > x_max){
                            break;
                        }
                        map[y_max - all_stations[i][j].get_mapy().value_or(0)][all_stations[i][j].get_mapx().value_or(0) + k + 2] = letter;
                    }
                } else if(all_stations[i][j].get_print_direction() == 1){ // Up
                    int start = y_max - all_stations[i][j].get_mapy().value_or(0) - all_stations[i][j].get_stop().length() - 1;
                    if(start < 0){
                        start = 0;
                    }
                    int index = 0;
                    for(size_t k = start; k < y_max - all_stations[i][j].get_mapy().value_or(0) - 1; k++){
                        char letter = all_stations[i][j].get_stop()[index];
                        map[k][all_stations[i][j].get_mapx().value_or(0)] = letter;
                        index++;
                    }
                } else if(all_stations[i][j].get_print_direction() == 2){ // Left
                    int start = all_stations[i][j].get_mapx().value_or(0) - all_stations[i][j].get_stop().length() - 1;
                    if(start < 0){
                        start = 0;
                    }
                    int index = 0;
                    for(size_t k = start; k < all_stations[i][j].get_mapx().value_or(0) - 1; k++){
                        char letter = all_stations[i][j].get_stop()[index];
                        map[y_max - all_stations[i][j].get_mapy().value_or(0)][k] = letter;
                        index++;
                    }
                } else if(all_stations[i][j].get_print_direction() == 3){ // Down
                    for(size_t k = 0; k < all_stations[i][j].get_stop().length(); k++){
                        char letter = all_stations[i][j].get_stop()[k];
                        if(y_max - all_stations[i][j].get_mapy().value_or(0) + k + 2 > y_max){
                            break;
                        }
                        map[y_max - all_stations[i][j].get_mapy().value_or(0) + k + 2][all_stations[i][j].get_mapx().value_or(0)] = letter;
                    }
                } else{
                    // Extended label
                    extend_label(all_stations[i][j].get_mapx().value_or(0), y_max - all_stations[i][j].get_mapy().value_or(0), all_stations[i][j].get_labelx().value_or(0), y_max - all_stations[i][j].get_labely().value_or(0), map);
                    if(all_stations[i][j].get_dir() == 0){ // Right
                        for(size_t k = 0; k < all_stations[i][j].get_stop().length(); k++){
                            char letter = all_stations[i][j].get_stop()[k];
                            int adjust;
                            if(all_stations[i][j].get_labely() <= all_stations[i][j].get_mapy()){
                                adjust = 1;
                            } else{
                                adjust = -1;
                            }
                            if(all_stations[i][j].get_labelx().value_or(0) + k > x_max){
                                break;
                            }
                            map[y_max - all_stations[i][j].get_labely().value_or(0) + adjust][all_stations[i][j].get_labelx().value_or(0) + k] = letter;
                        }
                    } else if(all_stations[i][j].get_dir() == 1){ // Up
                        int start = y_max - all_stations[i][j].get_labely().value_or(0) - all_stations[i][j].get_stop().length();
                        if(start < 0){
                            start = 0;
                        }
                        int index = 0;
                        for(size_t k = start; k <= y_max - all_stations[i][j].get_labely().value_or(0) - 1; k++){
                            char letter = all_stations[i][j].get_stop()[index];
                            map[k][all_stations[i][j].get_labelx().value_or(0)] = letter;
                            index++;
                        }
                    } else if(all_stations[i][j].get_dir() == 2){ // Left
                        int start = all_stations[i][j].get_labelx().value_or(0) - all_stations[i][j].get_stop().length() + 1;
                        if(start < 0){
                            start = 0;
                        }
                        int index = 0;
                        int adjust;
                        if(all_stations[i][j].get_labely() <= all_stations[i][j].get_mapy()){
                            adjust = 1;
                        } else{
                            adjust = -1;
                        }
                        for(size_t k = start; k <= all_stations[i][j].get_labelx().value_or(0); k++){
                            char letter = all_stations[i][j].get_stop()[index];
                            map[y_max - all_stations[i][j].get_labely().value_or(0) + adjust][k] = letter;
                            index++;
                        }
                    } else if(all_stations[i][j].get_dir() == 3){ // Down
                        for(size_t k = 0; k < all_stations[i][j].get_stop().length(); k++){
                            char letter = all_stations[i][j].get_stop()[k];
                            if(y_max - all_stations[i][j].get_labely().value_or(0) + k + 1 > y_max){
                                break;
                            }
                            map[y_max - all_stations[i][j].get_labely().value_or(0) + k + 1][all_stations[i][j].get_labelx().value_or(0)] = letter;
                        }
                    }
                }
                
            }
        }
    }

    for(int i = 0; i < interesting_locations.size(); i++){
        map[y_max - interesting_locations[i].get_mapy().value_or(0)][interesting_locations[i].get_mapx().value_or(0)] = '^';
        if(interesting_locations[i].get_print_direction() == 0){ // Right
            for(size_t k = 0; k < interesting_locations[i].get_name().length(); k++){
                char letter = interesting_locations[i].get_name()[k];
                if(interesting_locations[i].get_mapx().value_or(0) + k + 2 > x_max){
                    break;
                }
                map[y_max - interesting_locations[i].get_mapy().value_or(0)][interesting_locations[i].get_mapx().value_or(0) + k + 2] = letter;
            }
        } else if(interesting_locations[i].get_print_direction() == 1){ // Up
            int start = y_max - interesting_locations[i].get_mapy().value_or(0) - interesting_locations[i].get_name().length() - 1;
            if(start < 0){
                start = 0;
            }
            int index = 0;
            for(size_t k = start; k < y_max - interesting_locations[i].get_mapy().value_or(0) - 1; k++){
                char letter = interesting_locations[i].get_name()[index];
                map[k][interesting_locations[i].get_mapx().value_or(0)] = letter;
                index++;
            }
        } else if(interesting_locations[i].get_print_direction() == 2){ // Left
            int start = interesting_locations[i].get_mapx().value_or(0) - interesting_locations[i].get_name().length() - 1;
            if(start < 0){
                start = 0;
            }
            int index = 0;
            for(size_t k = start; k < interesting_locations[i].get_mapx().value_or(0) - 1; k++){
                char letter = interesting_locations[i].get_name()[index];
                map[y_max - interesting_locations[i].get_mapy().value_or(0)][k] = letter;
                index++;
            }
        } else if(interesting_locations[i].get_print_direction() == 3){ // Down
            for(size_t k = 0; k < interesting_locations[i].get_name().length(); k++){
                char letter = interesting_locations[i].get_name()[k];
                if(y_max - interesting_locations[i].get_mapy().value_or(0) + k + 2 > y_max){
                    break;
                }
                map[y_max - interesting_locations[i].get_mapy().value_or(0) + k + 2][interesting_locations[i].get_mapx().value_or(0)] = letter;
            }
        } else{
            extend_label(interesting_locations[i].get_mapx().value_or(0), y_max - interesting_locations[i].get_mapy().value_or(0), interesting_locations[i].get_labelx().value_or(0), y_max - interesting_locations[i].get_labely().value_or(0), map);
            if(interesting_locations[i].get_dir() == 0){ // Right
                for(size_t k = 0; k < interesting_locations[i].get_name().length(); k++){
                    char letter = interesting_locations[i].get_name()[k];
                    int adjust;
                    if(interesting_locations[i].get_labely() < interesting_locations[i].get_mapy()){
                        adjust = 1;
                    } else{
                        adjust = -1;
                    }
                    if(interesting_locations[i].get_labelx().value_or(0) + k > x_max){
                        break;
                    }
                    map[y_max - interesting_locations[i].get_labely().value_or(0) + adjust][interesting_locations[i].get_labelx().value_or(0) + k] = letter;
                }
            } else if(interesting_locations[i].get_dir() == 1){ // Up
                int start = y_max - interesting_locations[i].get_labely().value_or(0) - interesting_locations[i].get_name().length();
                if(start < 0){
                    start = 0;
                }
                int index = 0;
                for(size_t k = start; k <= y_max - interesting_locations[i].get_labely().value_or(0) - 1; k++){
                    char letter = interesting_locations[i].get_name()[index];
                    map[k][interesting_locations[i].get_labelx().value_or(0)] = letter;
                    index++;
                }
            } else if(interesting_locations[i].get_dir() == 2){ // Left
                int start = interesting_locations[i].get_labelx().value_or(0) - interesting_locations[i].get_name().length() + 1;
                if(start < 0){
                    start = 0;
                }
                int index = 0;
                int adjust;
                if(interesting_locations[i].get_labely() < interesting_locations[i].get_mapy()){
                    adjust = 1;
                } else{
                    adjust = -1;
                }
                for(size_t k = start; k <= interesting_locations[i].get_labelx().value_or(0); k++){
                    char letter = interesting_locations[i].get_name()[index];
                    map[y_max - interesting_locations[i].get_labely().value_or(0) + adjust][k] = letter;
                    index++;
                }
            } else if(interesting_locations[i].get_dir() == 3){ // Down
                for(size_t k = 0; k < interesting_locations[i].get_name().length(); k++){
                    char letter = interesting_locations[i].get_name()[k];
                    if(y_max - interesting_locations[i].get_labely().value_or(0) + k + 1 > y_max){
                        break;
                    }
                    map[y_max - interesting_locations[i].get_labely().value_or(0) + k + 1][interesting_locations[i].get_labelx().value_or(0)] = letter;
                }
            }
        }
    }

    return map;
}

std::vector<std::vector<char>> draw_schedule_map(std::vector<std::vector<Location>>& all_stations, std::vector<std::vector<char>> map, std::tm* localTime){
    int current_seconds = 60 * 60 * localTime -> tm_hour + 60 * localTime -> tm_min + localTime -> tm_sec;
    if(current_seconds < 17759){
        current_seconds += 86400;
    }
    int routes = all_stations.size();
    for(int i = 0; i < routes; i++){
        int route_trips = all_stations[i][0].get_times_seconds().size();
        int stops = all_stations[i].size();
        for(int j = 0; j < route_trips; j++){
            for(int k = 0; k < stops - 1; k++){
                int ktime = all_stations[i][k].get_times_seconds()[j];
                int k1time = all_stations[i][k + 1].get_times_seconds()[j];
                int direction;
                if(ktime != -1 && k1time != -1
                   && ((ktime <= current_seconds && current_seconds <= k1time)||(k1time <= current_seconds && current_seconds <= ktime))){
                    double fraction;
                    if(ktime <= k1time){
                        fraction = (current_seconds - ktime) * 1.0 / (k1time - ktime);
                        direction = 1;
                    } else{
                        fraction = 1 - ((current_seconds - k1time) * 1.0 / (ktime - k1time));
                        direction = -1;
                    }
                    // Starting and ending coordinates
                    int x0 = all_stations[i][k].get_mapx().value_or(0);
                    int y0 = map.size() - 1 - all_stations[i][k].get_mapy().value_or(0);
                    int xstart = x0;
                    int ystart = y0;

                    int x1 = all_stations[i][k + 1].get_mapx().value_or(0);
                    int y1 = map.size() - 1 - all_stations[i][k + 1].get_mapy().value_or(0);

                    int dx = std::abs(x1 - x0);
                    int dy = std::abs(y1 - y0);

                    int sx = (x0 < x1) ? 1 : -1; // If true, travels right, so column index increments by 1
                    int sy = (y0 < y1) ? 1 : -1; // If true, travels down, so row index increments by 1
                    int count = 0;
                    while (true) {
                        count++;
                        // Stop after marking ending coordinate
                        if (x0 == x1 && y0 == y1){
                            count--;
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

                    int count2 = 0;
                    x0 = xstart;
                    y0 = ystart;
                    while (true) {
                        if(direction == 1 && fraction == 0){
                            map[y0][x0] = '+';
                            break;
                        }
                        double fraction3 = (count2 + 1) * 1.0 / count;
                        if(direction == -1 && fraction < fraction3){
                            map[y0][x0] = '~';
                            break;
                        }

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
                        while(true){
                            if(min_error == std::abs(error1)){
                                if(x0 != x1){
                                    x0 += sx;
                                    break;
                                } else{
                                    if(y0 != y1){
                                        y0 += sy;
                                        break;
                                    }
                                }
                            }
                            if(min_error == std::abs(error2)){
                                if(y0 != y1){
                                    y0 += sy;
                                    break;
                                } else{
                                    if(x0 != x1){
                                        x0 += sx;
                                        break;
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
                            break;
                        }

                        count2++;
                        double fraction2 = count2 * 1.0 / count;
                        if(direction == 1 && fraction <= fraction2){
                            map[y0][x0] = '+';
                            break;
                        }
                    }
                }
            }
        }
    }
    return map;
}
