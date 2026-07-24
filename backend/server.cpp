#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <queue>
#include <map>
#include <cmath>
#include <cstring>
#include <cstdlib>
#include "cws.h"

using namespace std;

// Maximum node capacity for map navigation graph
constexpr int MAX_NODES = 100000;

// Bounding box map coordinates and zoom level
double x_min, x_max, y_min, y_max, zoom;
int n, m;

// Map point coordinate structure
struct Point {
    double x;
    double y;
    int id;
} point[MAX_NODES];

// Graph adjacency list arrays
int h[MAX_NODES], ne[MAX_NODES], e[MAX_NODES], idx;
double d[MAX_NODES];

// Location metadata mapping
map<string, string> information;

// Add directed edge to graph adjacency list
void add(int a, int b) {
    e[idx] = b;
    ne[idx] = h[a];
    d[idx] = sqrt((point[a].x - point[b].x) * (point[a].x - point[b].x) + 
                  (point[a].y - point[b].y) * (point[a].y - point[b].y));
    h[a] = idx++;
}

// Load map data and node metadata from file storage
void load() {
    ifstream infile;
    infile.open("map.in");
    memset(h, -1, sizeof(h));
    idx = 0;
    
    infile >> x_min >> x_max >> y_min >> y_max >> zoom;
    infile >> n >> m;
    
    for (int i = 1; i <= n; i++) {
        int id;
        double x, y;
        infile >> id >> x >> y;
        point[id].id = id;
        point[id].x = x;
        point[id].y = y;
    }
    for (int i = 1; i <= m; i++) {
        int a, b;
        infile >> a >> b;
        add(a, b);
    }
    infile.close();

    // Parse location description metadata from CSV
    CWS_file infile2(1, "inf.csv", 1);
    string inf;
    long long pos = 0, pos2 = 0;
    while (true) {
        pos2 = infile2.find(";;;", pos);
        if (pos2 == -1) break;
        inf = infile2.to_std_string(pos, pos2 - pos);
        information[inf.substr(0, inf.find(','))] = inf.substr(inf.find(',') + 1);
        pos = pos2 + 4;
    }
}

// Calculate Euclidean distance heuristic between two node points
double calc(int a, int b) {
    return sqrt((point[a].x - point[b].x) * (point[a].x - point[b].x) + 
                (point[a].y - point[b].y) * (point[a].y - point[b].y));
}

// A* pathfinding algorithm returning GeoJSON route LineString
string astar(int start, int target) {
    if (start < 0 || start >= MAX_NODES) return "none";
    if (target < 0 || target >= MAX_NODES) return "none";

    priority_queue<pair<double, int>, vector<pair<double, int>>, greater<pair<double, int>>> heap;
    static double dis[MAX_NODES];
    static int ls[MAX_NODES];

    while (!heap.empty()) heap.pop();
    for (int i = 0; i < MAX_NODES; i++) dis[i] = 1e9;
    memset(ls, -1, sizeof(ls));

    heap.push({calc(start, target), start});
    dis[start] = 0;

    while (!heap.empty()) {
        pair<double, int> t = heap.top();
        heap.pop();
        int state = t.second;
        if (state == target) break;

        for (int i = h[state]; i != -1; i = ne[i]) {
            int j = e[i];
            if (dis[j] > dis[state] + d[i]) {
                dis[j] = dis[state] + d[i];
                ls[j] = state;
                heap.push({calc(j, target) + dis[j], j});
            }
        }
    }

    // Construct GeoJSON FeatureCollection string response
    string res = "{\"type\": \"FeatureCollection\",\"features\": [{\"type\": \"Feature\",\"properties\": {\"stroke\": \"#ff0000\", \"stroke-width\": 3.5},\"geometry\": {\"type\": \"LineString\",\"coordinates\": [";
    int pos = target;
    while (pos != start) {
        if (pos < 0 || pos >= MAX_NODES) return "none";
        res += "[" + to_string(point[pos].x) + "," + to_string(point[pos].y) + "],";
        pos = ls[pos];
        if (pos == -1) return "none";
    }
    res += "[" + to_string(point[start].x) + "," + to_string(point[start].y) + "]";
    res += "]}}]}";
    return res;
}

// Route Handler: Exit Application
void exit_1(WEB_APP) {
    exit(0);
}

// Route Handler: Navigation Query Endpoint
void query(WEB_APP) {
    map<CWS_string, CWS_string> headerss = cws_empty_map;
    headerss["Access-Control-Allow-Origin"] = "*";
    headerss["Content-Type"] = "application/json";
    return_template_string(astar(atoi(data.datas["starting_point"].c_str()), atoi(data.datas["target_point"].c_str())), headerss);
}

// Route Handlers: GeoJSON Map Floor Files
void map_g(WEB_APP) {
    map<CWS_string, CWS_string> headerss = cws_empty_map;
    headerss["Access-Control-Allow-Origin"] = "*";
    headerss["Content-Type"] = "application/json";
    return_file("G.geojson", headerss);
}
void map_1(WEB_APP) {
    map<CWS_string, CWS_string> headerss = cws_empty_map;
    headerss["Access-Control-Allow-Origin"] = "*";
    headerss["Content-Type"] = "application/json";
    return_file("1.geojson", headerss);
}
void map_2(WEB_APP) {
    map<CWS_string, CWS_string> headerss = cws_empty_map;
    headerss["Access-Control-Allow-Origin"] = "*";
    headerss["Content-Type"] = "application/json";
    return_file("2.geojson", headerss);
}
void map_3(WEB_APP) {
    map<CWS_string, CWS_string> headerss = cws_empty_map;
    headerss["Access-Control-Allow-Origin"] = "*";
    headerss["Content-Type"] = "application/json";
    return_file("3.geojson", headerss);
}
void map_4(WEB_APP) {
    map<CWS_string, CWS_string> headerss = cws_empty_map;
    headerss["Access-Control-Allow-Origin"] = "*";
    headerss["Content-Type"] = "application/json";
    return_file("4.geojson", headerss);
}
void map_5(WEB_APP) {
    map<CWS_string, CWS_string> headerss = cws_empty_map;
    headerss["Access-Control-Allow-Origin"] = "*";
    headerss["Content-Type"] = "application/json";
    return_file("5.geojson", headerss);
}

// Route Handler: Location Description Info Endpoint
void text(WEB_APP) {
    map<CWS_string, CWS_string> headerss = cws_empty_map;
    headerss["Access-Control-Allow-Origin"] = "*";
    headerss["Content-Type"] = "application/json";
    if (information.count(tail.substr(6)) > 0) {
        return_template_string(information[tail.substr(6)], headerss);
    } else {
        return_template_string("# Not Found", headerss);
    }
}

int main() {
    load();
    CwebServ new_app("0.0.0.0", 12345);
    new_app.add_app("/exit", exit_1, 1);
    new_app.add_app("/query", query, 1);
    new_app.add_app("/G.json", map_g, 1);
    new_app.add_app("/1.json", map_1, 1);
    new_app.add_app("/2.json", map_2, 1);
    new_app.add_app("/3.json", map_3, 1);
    new_app.add_app("/4.json", map_4, 1);
    new_app.add_app("/5.json", map_5, 1);
    new_app.add_app("/text", text, 2, 1);
    new_app.start();
    return 0;
}
