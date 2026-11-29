// #include <Lucky>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>

void read_schedule(int route_id, std::vector<std::vector<Location>>& all_stations){
    int all_stations_index;
    for(int i = 0; i < all_stations.size(); i++){
        if(all_stations[i][0].get_line() == route_id){
            all_stations_index = i;
        }
    }
    
    //trips.txt
    std::ifstream file("trips.txt");
    std::string temp = "";
    std::getline(file, temp);
    temp = "";
    // First int - trip_id, Second int - Direction of travel
    std::map<int, int> trips;
    while(std::getline(file, temp, ',')){
        int route_id2;
        if(std::istringstream temp_stream{temp}; temp_stream >> route_id2){
            if(route_id2 == route_id){
                std::getline(file, temp, ',');
                std::getline(file, temp, ',');
                std::istringstream temp_stream2{temp};
                int trip_id;
                temp_stream2 >> trip_id;
                std::getline(file, temp, ',');
                int direction = 1;
                if(temp == "Line 1 (Yonge-University) towards Vaughan Metropolitan Centre Station" ||
                   temp == "Line 2 (Bloor-Danforth) towards Kipling Station" ||
                   temp == "Line 4 (Sheppard) towards Sheppard-Yonge Station" ||
                   temp == "Line 5 Eglinton towards Mount Dennis Station" ||
                   temp == "Line 6 Finch West towards Humber College"){
                    direction = -1;
                }
                trips[trip_id] = direction;
                std::getline(file, temp);
            } else{
                std::getline(file, temp);
            }
        }
    }
    
    //stop_times.txt
    std::ifstream file2("stop_times_ttc_lines_1_2_4_5_6.txt");
    std::string temp2 = "";
    std::getline(file2, temp2);
    temp2 = "";
    int stations_index = -1;
    int prev_trip = -1;
    while(std::getline(file2, temp2, ',')){
        int trip2;
        std::istringstream temp_stream2{temp2};
        temp_stream2 >> trip2;
        int change;
        auto p = trips.find(trip2);
        if(prev_trip == -1){
            prev_trip = trip2;
        }
        if(p != trips.end() && trip2 == prev_trip){
            if(stations_index == -1){
                if(p -> second == 1){
                    stations_index = 0;
                } else{
                    stations_index = all_stations[all_stations_index].size() - 1;
                }
                for(int b = 0; b < all_stations[all_stations_index].size(); b++){
                    all_stations[all_stations_index][b].add_time();
                }
            }
            change = p -> second;
        } else{
            stations_index = -1;
        }
        
        if(stations_index != -1){
            std::getline(file2, temp2, ',');
            all_stations[all_stations_index][stations_index].set_time(temp2);
            stations_index += change;
            if(stations_index == all_stations[all_stations_index].size()){
                stations_index--;
            }
            std::getline(file2, temp2);
            temp2 = "";
        } else{
            std::getline(file2, temp2);
            temp2 = "";
        }
        prev_trip = trip2;
    }

    for(int i = 0; i < all_stations[all_stations_index].size(); i++){
        if(all_stations[all_stations_index][i].get_times()[0] == ""){
            std::cout << "Not applicable" << std::endl;
        } else{
            std::cout << all_stations[all_stations_index][i].get_stop() << all_stations[all_stations_index][i].get_times()[0] << std::endl;
        }
    }
}