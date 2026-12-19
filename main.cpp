// #include <Lucky>
#include "subway.cpp"
#include "schedule.cpp"
#include <chrono>
#include <thread>

int main() {
    std::vector<std::vector<Location>> all_stations;

    // Line 1
    std::vector<Location> stations1 = {
        Location(43.79424122559953, -79.52748738681, "Vaughan Metropolitan Centre", 1, {15662, 15663}, 2),
        Location(43.78321668093001, -79.52374827356, "Highway 407", 1, {15660, 15661}, 2),
        Location(43.77716121324173, -79.51033315318, "Pioneer Village", 1, {15656, 15657}, 4, 108, 82, 0),
        Location(43.77390945798634, -79.49984846040, "York University", 1, {15666, 15667}, 0),
        Location(43.76513475722699, -79.49113162250, "Finch West", 1, {15658, 15659}, 0),
        Location(43.75350412025636, -79.47897180447, "Downsview Park", 1, {15664, 15665}, 3),
        Location(43.74969250255933, -79.46193499942, "Sheppard West", 1, {14110, 14945}, 0),
        Location(43.73448744374514, -79.45008812788, "Wilson", 1, {13839, 13840}, 2),
        Location(43.72465095735227, -79.44753121613, "Yorkdale", 1, {13837, 13838}, 4, 158, 53, 1),
        Location(43.71578856484479, -79.44410504189, "Lawrence West", 1, {13835, 13836}, 4, 152, 39, 2),
        Location(43.70878147343693, -79.44074018282, "Glencairn", 1, {13833, 13834}, 0),
        Location(43.69936728421993, -79.43622854571, "Cedarvale", 1, {13831, 13832}, 3),
        Location(43.68419352083539, -79.41559877770, "St. Clair West", 1, {13829, 13830}, 0),
        Location(43.67487364930633, -79.40710020909, "Dupont", 1, {13827, 13828}, 0),
        Location(43.66728076970129, -79.40394082573, "Spadina", 1, {13853, 13854}, 4, 184, 12, 2),
        Location(43.66828181214485, -79.39986100278, "St. George", 1, {13857, 13858}, 4, 186, 10, 2),
        Location(43.66700725290354, -79.39344104611, "Museum", 1, {13825, 13826}, 4, 189, 8, 2),
        Location(43.65988845025252, -79.39049191505, "Queen's Park", 1, {13823, 13824}, 2),
        Location(43.65483485062028, -79.38836313238, "St. Patrick", 1, {13821, 13822}, 2),
        Location(43.65062050396634, -79.38684362648, "Osgoode", 1, {13819, 13820}, 2),
        Location(43.64765755334718, -79.38480739970, "St. Andrew", 1, {13817, 13818}, 2),
        Location(43.64552604238850, -79.37975907070, "Union", 1, {13815, 13816}, 0),
        Location(43.64964915271987, -79.37811692439, "King", 1, {13813, 13814}, 0),
        Location(43.65240187776511, -79.37922616172, "Queen", 1, {13811, 13812}, 0),
        Location(43.65628591627094, -79.38046539546, "TMU", 1, {13809, 13810}, 0),
        Location(43.66132874068505, -79.38307968843, "College", 1, {13807, 13808}, 0),
        Location(43.66523783239363, -79.38372289933, "Wellesley", 1, {13805, 13806}, 0),
        Location(43.67104685011348, -79.38592584059, "Bloor-Yonge", 1, {13863, 13864}, 4, 208, 23, 1),
        Location(43.67697899003964, -79.38889659689, "Rosedale", 1, {13803, 13804}, 2),
        Location(43.68229762476073, -79.39078129416, "Summerhill", 1, {13801, 13802}, 2),
        Location(43.68826303790769, -79.39328515096, "St. Clair", 1, {13799, 13800}, 2),
        Location(43.69823168151647, -79.39697842988, "Davisville", 1, {13797, 13798}, 0),
        Location(43.70530429380164, -79.39899781852, "Eglinton", 1, {13795, 13796}, 0),
        Location(43.72535816816378, -79.40208331063, "Lawrence", 1, {13793, 13794}, 4, 195, 53, 1),
        Location(43.74486504316685, -79.40651588435, "York Mills", 1, {13791, 13792}, 2),
        Location(43.76204153184182, -79.41193140653, "Sheppard-Yonge", 1, {13859, 13860}, 2),
        Location(43.76876949763652, -79.41302194022, "North York Centre", 1, {13789, 13790}, 2),
        Location(43.78026178432709, -79.41546604638, "Finch", 1, {14111, 14944}, 2)
    };

    // Line 2
    std::vector<Location> stations2 = {
        Location(43.63763098463843, -79.53544349603, "Kipling", 2, {13785, 14948}, 1),
        Location(43.64528894996858, -79.52395636438, "Islington", 2, {13783, 13784}, 1),
        Location(43.64822521031664, -79.51135772391, "Royal York", 2, {13781, 13782}, 1),
        Location(43.65004931273401, -79.49491512296, "Old Mill", 2, {13779, 13780}, 1),
        Location(43.64984367493716, -79.48445275820, "Jane", 2, {13777, 13778}, 1),
        Location(43.65173196503159, -79.47591147695, "Runnymede", 2, {13775, 13776}, 1),
        Location(43.65398935809372, -79.46780593793, "High Park", 2, {13773, 13774}, 1),
        Location(43.65556871112407, -79.45967084701, "Keele", 2, {13771, 13772}, 1),
        Location(43.65692886473758, -79.45311837454, "Dundas West", 2, {13769, 13770}, 1),
        Location(43.65908808660723, -79.44279615862, "Lansdowne", 2, {13767, 13768}, 1),
        Location(43.66015313207856, -79.43567998754, "Dufferin", 2, {13765, 13766}, 1),
        Location(43.66238489418129, -79.42633900322, "Ossington", 2, {13763, 13764}, 1),
        Location(43.66411483553544, -79.41836751968, "Christie", 2, {13761, 13762}, 1),
        Location(43.66600258859892, -79.41123634995, "Bathurst", 2, {13759, 13760}, 4, 182, 15, 2),
        Location(43.66728076970129, -79.40394082573, "Spadina", 2, {13851, 13852}, 4, 184, 12, 2),
        Location(43.66828181214485, -79.39986100278, "St. George", 2, {13855, 13856}, 4, 186, 10, 2),
        Location(43.67032956695490, -79.38999504597, "Bay", 2, {13757, 13758}, 4, 204, 20, 3),
        Location(43.67104685011348, -79.38592584059, "Bloor-Yonge", 2, {13755, 13756}, 4, 208, 23, 1),
        Location(43.67218308078544, -79.37643276312, "Sherbourne", 2, {13753, 13754}, 1),
        Location(43.67379179226101, -79.36866335455, "Castle Frank", 2, {13751, 13752}, 1),
        Location(43.67691356193067, -79.35833156525, "Broadview", 2, {13749, 13750}, 3),
        Location(43.67828544975286, -79.35226648852, "Chester", 2, {13747, 13748}, 3),
        Location(43.67993484102003, -79.34491926102, "Pape", 2, {13745, 13746}, 3),
        Location(43.68097216487067, -79.33782812639, "Donlands", 2, {13743, 13744}, 3),
        Location(43.68256582840366, -79.33028057258, "Greenwood", 2, {13741, 13742}, 3),
        Location(43.68417018474199, -79.32305444092, "Coxwell", 2, {13739, 13740}, 3),
        Location(43.68652237546267, -79.31315767610, "Woodbine", 2, {13737, 13738}, 3),
        Location(43.68906199090454, -79.30165582646, "Main Street", 2, {13735, 13736}, 3),
        Location(43.69466091469148, -79.28914288094, "Victoria Park", 2, {13733, 13734}, 3),
        Location(43.71140843902819, -79.27901880023, "Warden", 2, {13731, 13732}, 3),
        Location(43.73252623391877, -79.26368835586, "Kennedy", 2, {13865, 14947}, 3)
    };

    // Line 4
    std::vector<Location> stations4 = {
        Location(43.76204153184182, -79.41193140653, "Sheppard-Yonge", 4, {13861, 13862}, 2),
        Location(43.76717234093561, -79.38782145251, "Bayview", 4, {13843, 13844}, 3),
        Location(43.76909269094825, -79.37591026714, "Bessarion", 4, {13845, 13846}, 3),
        Location(43.77084833382618, -79.36780495562, "Leslie", 4, {13847, 13848}, 3),
        Location(43.77554817094602, -79.34659324166, "Don Mills", 4, {14109, 14949}, 3)
    };

    // Line 5
    std::vector<Location> stations5 = {
        Location(43.68816874358116, -79.48721904399, "Mount Dennis", 5, {16067, 16068}, 2),
        Location(43.69078110399891, -79.47475647560, "Keelesdale", 5, {16202, 16203}, 4, 129, 27, 2),
        Location(43.69230619096876, -79.46577737725, "Caledonia", 5, {16083, 16084}, 3),
        Location(43.69574442621819, -79.44925762358, "Fairbank", 5, {16204, 16205}, 3),
        Location(43.69726636207046, -79.44254748650, "Oakwood", 5, {16206, 16207}, 3),
        Location(43.69936728421993, -79.43622854571, "Cedarvale", 5, {16069, 16070}, 3),
        Location(43.70077578858432, -79.42577587272, "Forest Hill", 5, {16208, 16209}, 4, 173, 36, 0),
        Location(43.70292656580081, -79.41747455700, "Chaplin", 5, {16210, 16211}, 1),
        Location(43.70474376244221, -79.40874830342, "Avenue", 5, {16071, 16072}, 1),
        Location(43.70530429380164, -79.39899781852, "Eglinton", 5, {16073, 16074}, 0),
        Location(43.70850477644906, -79.39032784912, "Mount Pleasant", 5, {16212, 16213}, 1),
        Location(43.71094011354428, -79.37673341419, "Leaside", 5, {16214, 16215}, 1),
        Location(43.71341238374085, -79.36489179073, "Laird", 5, {16075, 16076}, 1),
        Location(43.71733329827398, -79.34907531285, "Sunnybrook Park", 5, {16216, 16217}, 3),
        Location(43.72164479612079, -79.33793856443, "Don Valley", 5, {16077, 16078}, 3),
        Location(43.72255329326965, -79.33239770669, "Aga Khan Park & Museum", 5, {16218, 16219}, 1),
        Location(43.72407122323135, -79.32664542108, "Wynford", 5, {16220, 16221}, 3),
        Location(43.72592515009467, -79.31265415471, "Sloane", 5, {16079, 16080}, 3),
        Location(43.72480695470674, -79.30208692373, "O'Connor", 5, {16222, 16223}, 3),
        Location(43.72581851673551, -79.29695138105, "Pharmacy", 5, {16224, 16225}, 3),
        Location(43.72722712523765, -79.29029955586, "Hakimi Lebovic", 5, {16226, 16227}, 1),
        Location(43.72810000852905, -79.28635633373, "Golden Mile", 5, {16085, 16086}, 1),
        Location(43.73016708802768, -79.27719152315, "Birchmount", 5, {16228, 16229}, 4, 289, 50, 2),
        Location(43.73136297760214, -79.27170101279, "Ionview", 5, {16230, 16231}, 1),
        Location(43.73252623391877, -79.26368835586, "Kennedy", 5, {16081, 16082}, 3)
    };

    // Line 6
    std::vector<Location> stations6 = {
        Location(43.72962997585673, -79.60141101798, "Humber College", 6, {16289, 16290}, 3),
        Location(43.73477885500823, -79.60062441228, "Westmore", 6, {16291, 16292}, 1),
        Location(43.73687404404557, -79.59087480480, "Martin Grove", 6, {16293, 16294}, 3),
        Location(43.74129479380653, -79.58934012739, "Albion", 6, {16295, 16296}, 1),
        Location(43.74326422782675, -79.58703634107, "Stevenson", 6, {16297, 16298}, 1),
        Location(43.74342103821698, -79.58202451305, "Mount Olive", 6, {16299, 16300}, 1),
        Location(43.74601714272182, -79.56956535356, "Rowntree Mills", 6, {16301, 16302}, 1),
        Location(43.74786740959551, -79.56241656568, "Pearldale", 6, {16303, 16304}, 1),
        Location(43.74890990189825, -79.55764991873, "Duncanwoods", 6, {16305, 16306}, 3),
        Location(43.75002684885399, -79.55234540160, "Milvan Rumike", 6, {16307, 16308}, 3),
        Location(43.75218205825411, -79.54224435727, "Emery", 6, {16309, 16310}, 3),
        Location(43.75333862391317, -79.53622507171, "Signet Arrow", 6, {16311, 16312}, 3),
        Location(43.75597760305258, -79.52421727417, "Norfinch Oakdale", 6, {16313, 16314}, 3),
        Location(43.75727910694949, -79.51770235278, "Jane and Finch", 6, {16315, 16316}, 3),
        Location(43.75808412395549, -79.51339104709, "Driftwood", 6, {16317, 16318}, 3),
        Location(43.75934178382232, -79.50803496969, "Tobermory", 6, {16319, 16320}, 3),
        Location(43.76102833125795, -79.50003032276, "Sentinel", 6, {16321, 16322}, 3),
        Location(43.76513475722699, -79.49113162250, "Finch West", 6, {16323, 16324}, 0)
    };

    std::vector<Location> stations52A = {
        Location(43.680200, -79.625995, "Toronto Pearson Airport", 52, {}, 1),
        Location(43.686757, -79.595527, "Carlingview", 52, {}, 1),
        Location(43.687963, -79.586738, "Skyway", 52, {}, 1),
        Location(43.691589, -79.570872, "Martin Grove", 52, {}, 1),
        Location(43.694321, -79.558626, "Kipling", 52, {}, 1),
        Location(43.697090, -79.546696, "Islington", 52, {}, 1),
        Location(43.699844, -79.534218, "St Phillips", 52, {}, 1),
        Location(43.698169, -79.523244, "Scarlett", 52, {}, 1),
        Location(43.700170, -79.516213, "Weston", 52, {}, 1),
        Location(43.701124, -79.512105, "Ralph", 52, {}, 1),
        Location(43.702921, -79.503790, "Jane", 52, {}, 1),
        Location(43.706369, -79.487659, "Culford", 52, {}, 1),
        Location(43.708694, -79.478036, "Keele", 52, {}, 1),
        Location(43.710337, -79.471844, "Benton", 52, {}, 1),
        Location(43.711490, -79.466568, "Caledonia", 52, {}, 1),
        Location(43.714085, -79.454719, "Dufferin", 52, {}, 1),
        Location(43.71578856484479, -79.44410504189, "Lawrence West", 52, {13835, 13836}, 4, 152, 39, 2),
        Location(43.717526, -79.437632, "Varna", 52, {}, 1),
        Location(43.719276, -79.429755, "Bathrust", 52, {}, 1),
        Location(43.720827, -79.422468, "Ledbury", 52, {}, 1),
        Location(43.722247, -79.415600, "Avenue", 52, {}, 1),
        Location(43.72535816816378, -79.40208331063, "Lawrence", 52, {13793, 13794}, 4, 195, 53, 1)
    };

    std::vector<Location> stations131 = {
        Location(43.776290, -79.257931, "Scarborough Town Center", 131, {}, 3),
        Location(43.773612, -79.261361, "Brimley", 131, {}, 1),
        Location(43.767955, -79.271139, "Midland", 131, {}, 1),
        Location(43.766863, -79.276221, "Ellesmere", 131, {}, 2),
        Location(43.750517, -79.270095, "Lawrence", 131, {}, 2),
        Location(43.742031, -79.266889, "Tara", 131, {}, 4, 304, 62, 1),
        Location(43.73252623391877, -79.26368835586, "Kennedy", 131, {16081, 16082}, 3)
    };

    std::vector<Location> stations509 = {
        Location(43.636274, -79.415640, "Exhibition", 509, {}, 2),
        Location(43.636461, -79.400301, "Bathrust (Lake Shore Boulevard)", 509, {}, 4, 192, 4, 2),
        Location(43.636001, -79.397921, "Bathurst (Billy Bishop Airport)", 509, {}, 4, 196, 1, 0),
        Location(43.637749, -79.391893, "Spadina", 509, {}, 4, 199, 4, 0),
        Location(43.641689, -79.377046, "Queens Quay", 509, {}, 0),
        Location(43.64552604238850, -79.37975907070, "Union", 509, {13815, 13816}, 0)
    };

    all_stations.emplace_back(stations1);
    all_stations.emplace_back(stations2);
    all_stations.emplace_back(stations4);
    all_stations.emplace_back(stations5);
    all_stations.emplace_back(stations6);
    all_stations.emplace_back(stations52A);
    all_stations.emplace_back(stations131);
    all_stations.emplace_back(stations509);

    std::vector<Location2> interesting_locations = {
        Location2(43.680200, -79.625995, "Toronto Pearson Airport", 1),
        Location2(43.776290, -79.257931, "Scarborough Town Center", 3),
        Location2(43.636274, -79.415640, "Exhibition", 2),
    };

    std::vector<std::vector<char>> map2 = total_path(all_stations, interesting_locations);

    auto nextTime = std::chrono::steady_clock::now();
    int prev_day = -1;
    while(true){
        std::cout << "\033[H";
        std::time_t now = std::time(nullptr);
        std::tm* localTime = std::localtime(&now);
        int current_seconds = 60 * 60 * localTime -> tm_hour + 60 * localTime -> tm_min + localTime -> tm_sec;
        int day = localTime -> tm_wday;
        if(current_seconds < 17759){
            if(day == 0){
                day = 6;
            } else{
                day--;
            }
        }
        if(day != prev_day){
            for(int j = 0; j < all_stations.size(); j++){
                for(int k = 0; k < all_stations[j].size(); k++){
                    all_stations[j][k].clear_times();
                }
            }
            read_schedule(1, all_stations, localTime);
            read_schedule(2, all_stations, localTime);
            read_schedule(4, all_stations, localTime);
            read_schedule(5, all_stations, localTime);
            read_schedule(6, all_stations, localTime);

            turn_time(all_stations);
            prev_day = day;
        }

        std::vector<std::vector<char>> map3 = draw_schedule_map(all_stations, map2, localTime);
        for (int i = 0; i < map3.size(); i++) {
            for (int j = 0; j < map3[i].size(); j++) {
                if(map3[i][j] == '%'){
                    std::cout << "\033[36m" << map3[i][j];
                }
                else if(map3[i][j] == '+' || map3[i][j] == '~'){
                    std::cout << "\033[33m" << map3[i][j];
                } 
                else if(map3[i][j] == '?'){
                    std::cout << "\033[92m" << map3[i][j];
                }
                else{
                    std::cout << "\033[37m" << map3[i][j];
                }
            }
            std::cout << '\n';
        }

        nextTime += std::chrono::seconds(1);

        std::this_thread::sleep_until(nextTime);
    }

    

    return 0;
}
