#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <iomanip>
#include <cmath>
#include "json.hpp"

using namespace std;

struct Point {
    long long x;
    long long y;
};

long long convertFromBase(string num, int base) {
    long long result = 0;
    long long power = 1;
    
    for (int i = num.length() - 1; i >= 0; --i) {
        char c = num[i];
        int digit = 0;
        
        if (c >= '0' && c <= '9') {
            digit = c - '0';
        } else if (c >= 'a' && c <= 'z') {
            digit = c - 'a' + 10;
        } else if (c >= 'A' && c <= 'Z') {
            digit = c - 'A' + 10;
        } else {
            cout << "Error: bad character " << c << endl;
            return -1;
        }
        
        if (digit >= base) {
            cout << "Error: digit too large for base" << endl;
            return -1;
        }
        
        result = result + digit * power;
        power = power * base;
    }
    return result;
}

double findSecretValue(vector<Point> points) {
    double secret = 0;
    int k = points.size();
    
    for (int j = 0; j < k; j++) {
        double yj = (double)points[j].y;
        double term = yj;
        
        for (int i = 0; i < k; i++) {
            if (i != j) {
                long long xi = points[i].x;
                long long xj = points[j].x;
                
                term = term * (double)(-xi) / (double)(xj - xi);
            }
        }
        secret = secret + term;
    }
    
    return secret;
}

vector<Point> parseData(nlohmann::json jsonData) {
    int n = jsonData["keys"]["n"];
    int k = jsonData["keys"]["k"];
    
    vector<Point> pointList;
    
    for (int i = 1; i <= n; i++) {
        string key = to_string(i);
        if (jsonData.find(key) != jsonData.end()) {
            long long x = stoll(key);
            string baseString = jsonData[key]["base"];
            string valueString = jsonData[key]["value"];
            
            int base = stoi(baseString);
            long long y = convertFromBase(valueString, base);
            
            if (y != -1) {
                Point p;
                p.x = x;
                p.y = y;
                pointList.push_back(p);
            }
            
            if (pointList.size() >= k) break;
        }
    }
    
    return pointList;
}

int main() {
    string jsonString = R"({
      "keys": { "n": 10, "k": 7 },
      "1": { "base": "6", "value": "13444211440455345511" },
      "2": { "base": "15", "value": "aed7015a346d63" },
      "3": { "base": "15", "value": "6aeeb69631c227c" },
      "4": { "base": "16", "value": "e1b5e05623d881f" },
      "5": { "base": "8", "value": "316034514573652620673" },
      "6": { "base": "3", "value": "2122212201122002221120200210011020220200" },
      "7": { "base": "3", "value": "20120221122211000100210021102001201112121" },
      "8": { "base": "6", "value": "20220554335330240002224253" },
      "9": { "base": "12", "value": "45153788322a1255483" },
      "10": { "base": "7", "value": "1101613130313526312514143" }
    })";
    
    nlohmann::json data = nlohmann::json::parse(jsonString);
    vector<Point> points = parseData(data);
    
    cout << "Decoded points:" << endl;
    for (int i = 0; i < points.size(); i++) {
        cout << "Point " << points[i].x << ": (x=" << points[i].x << ", y=" << points[i].y << ")";
        if (i < points.size() - 1) cout << "   - ";
    }
    cout << endl;
    
    double secretDouble = findSecretValue(points);
    long long c = (long long)round(secretDouble);
    
    cout << "c = " << c << endl;
    
    return 0;
}