#pragma once
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

class Request {
private:
    static int counter;  
public:
    int id;
    string destination;
    string passenger;
    string date;

    Request(string dest, string pass, string d)
        : destination(dest), passenger(pass), date(d) {
        id = ++counter;
    }
};
int Request::counter = 0;
static bool compareRequests(const Request& a, const Request& b) {
    if (a.destination != b.destination)
        return a.destination < b.destination;
    if (a.date != b.date)
        return a.date < b.date;
    return a.id < b.id;
}
static void printRequest(const Request& r) {
    cout << "ID: " << r.id
        << " | Пункт: " << r.destination
        << " | Пасажир: " << r.passenger
        << " | Дата: " << r.date << endl;
}

