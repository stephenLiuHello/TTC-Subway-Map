// #include <Lucky>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <ctime>

void read_schedule(int route_id, std::vector<std::vector<Location>>& all_stations, std::tm* localTime){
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
        std::istringstream temp_stream{temp};
        temp_stream >> route_id2;
        
        if(route_id2 == route_id){
            std::getline(file, temp, ',');
            std::istringstream temp_stream3{temp};
            int service_id;
            temp_stream3 >> service_id;
            
            int day = localTime -> tm_wday;
            int current_seconds = 60 * 60 * localTime -> tm_hour + 60 * localTime -> tm_min + localTime -> tm_sec;
            if(current_seconds < 17759){
                if(day == 0){
                    day = 6;
                } else{
                    day--;
                }
            }

            if((day >= 1 && day <= 5 && service_id == 1) ||
                (day == 0 && service_id == 3) ||
                (day == 6 && service_id == 2)){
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
        } else{
            std::getline(file, temp);
        }
        
    }
    
    //stop_times.txt
    std::ifstream file2("stop_times_ttc_lines_1_2_4_5_6.txt");
    std::string temp2 = "";
    std::getline(file2, temp2);
    temp2 = "";
    std::optional<int> prev_valid_trip = std::nullopt;
    while(std::getline(file2, temp2, ',')){
        int trip2;
        std::istringstream temp_stream2{temp2};
        temp_stream2 >> trip2;

        auto p = trips.find(trip2);

        if(p == trips.end()){
            std::getline(file2, temp2);
        } else{
            if(!prev_valid_trip.has_value()){
                for(int i = 0; i < all_stations[all_stations_index].size(); i++){
                    all_stations[all_stations_index][i].add_time();
                }
            } else{
                if(prev_valid_trip.value_or(0) != trip2){
                    for(int i = 0; i < all_stations[all_stations_index].size(); i++){
                        all_stations[all_stations_index][i].add_time();
                    }
                }
            }

            std::getline(file2, temp2, ',');
            std::string arrival_time = temp2;

            std::getline(file2, temp2, ',');

            std::getline(file2, temp2, ',');
            int stop_id2;
            std::istringstream temp_stream3{temp2};
            temp_stream3 >> stop_id2;
            int success = 0;
            for(int i = 0; i < all_stations[all_stations_index].size(); i++){
                for(int j = 0; j < all_stations[all_stations_index][i].get_stop_ids().size(); j++){
                    if(all_stations[all_stations_index][i].get_stop_ids()[j] == stop_id2){
                        all_stations[all_stations_index][i].set_time(arrival_time);
                        success = 1;
                        break;
                    }
                }
                if(success == 1){
                    break;
                }
            }
            std::getline(file2, temp2);
            prev_valid_trip = trip2;
        }

    }
}

void turn_time(std::vector<std::vector<Location>>& all_stations){
    for(int i = 0; i < all_stations.size(); i++){
        for(int j = 0; j < all_stations[i].size(); j++){
            std::vector<std::string> times2 = all_stations[i][j].get_times();
            for(int k = 0; k < times2.size(); k++){
                if(times2[k] == ""){
                    all_stations[i][j].set_time_seconds(-1);
                    continue;
                }
                std::istringstream stream1(times2[k]);
                int hour, minute, second;
                char colon1, colon2;
                stream1 >> hour >> colon1 >> minute >> colon2 >> second;
                int seconds = 60 * 60 * hour + 60 * minute + second;
                all_stations[i][j].set_time_seconds(seconds);
            }
        }
    }
}