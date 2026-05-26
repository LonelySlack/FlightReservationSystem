#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

// Flight structure
struct Flight {
    string flightNo;
    string origin;
    string destination;
    string boardDate;
    string boardTime;
    double priceEconomy;
    double priceBusiness;
};

// Global array of flights
Flight flights[6] = {
    {"MH001", "Kuala Lumpur", "Kuala Terengganu", "13/2/2014", "11:35", 200.0, 400.0},
    {"MH002", "Kuala Terengganu", "Kuala Lumpur", "16/2/2014", "13:45", 200.0, 400.0},
    {"MH003", "Kuala Lumpur", "Kota Kinabalu", "15/2/2014", "6:00", 600.0, 1200.0},
    {"MH004", "Kota Kinabalu", "Kuala Lumpur", "20/2/2014", "18:00", 600.0, 1200.0},
    {"MH005", "Kuala Lumpur", "Kuching", "20/3/2014", "14:00", 450.0, 900.0},
    {"MH006", "Kuching", "Kuala Lumpur", "3/4/2014", "12:00", 450.0, 900.0}
};

void displayFlights() {
    cout << "FLIGHT RESERVATION MANAGEMENT SYSTEM\n";
    cout << "------------------------------------\n";
    cout << "FLIGHT N0.  ORIGIN - DESTINATION              BOARD. DATE  BOARD. TIME  PRICE(RM)\n";
    cout << "----------  -------------------------------   -----------  -----------  ---------\n";
    for(int i = 0; i < 6; i++) {
        cout << "  " << left << setw(10) << flights[i].flightNo
             << left << setw(34) << (flights[i].origin + " - " + flights[i].destination)
             << right << setw(11) << flights[i].boardDate
             << right << setw(13) << flights[i].boardTime
             << "   [E] " << right << setw(6) << fixed << setprecision(2) << flights[i].priceEconomy 
             << " / [B] " << right << setw(7) << flights[i].priceBusiness << endl;
    }
    cout << endl;
}

int getFlightIndex(string flightNo) {
    for(int i = 0; i < 6; i++) {
        if(flights[i].flightNo == flightNo) {
            return i;
        }
    }
    return -1;
}

int getReturnFlightIndex(int goingIndex) {
    if(goingIndex % 2 == 0) return goingIndex + 1;
    else return goingIndex - 1;
}

double getDiscountRate(char category) {
    switch(toupper(category)) {
        case 'I': return 0.70;
        case 'S': return 0.45;
        case 'D': return 0.60;
        default: return 0.0;
    }
}

string getCategoryName(char category) {
    switch(toupper(category)) {
        case 'I': return "I - Infant";
        case 'S': return "S - Senior";
        case 'D': return "D - Disable";
        case 'A': return "A - Adult";
        default: return "Unknown";
    }
}

int main() {
    displayFlights();
    
    string name;
    string flightNo;
    char type;
    int trip;
    string seat;
    char category;
    
    cout << "Enter passenger's information\n";
    cout << "-->     Name : ";
    getline(cin, name);
    cout << "-->     Flight number : ";
    cin >> flightNo;
    cout << "-->     Type (E-Economy/B-Business) : ";
    cin >> type;
    cout << "-->     [1] One way trip / [2] Return trip : ";
    cin >> trip;
    
    type = toupper(type);
    
    if (type == 'B') {
        cout << "-->     Seat number : ";
        cin >> seat;
    } else {
        seat = "Free seating";
    }
    
    cout << "-->     [I] Infant / [A] Adult / [S] Senior / [D] Disable : ";
    cin >> category;
    
    int goingIndex = getFlightIndex(flightNo);
    if(goingIndex == -1) {
        cout << "Invalid flight number entered.\n";
        return 1;
    }
    
    double price = 0.0;
    if(type == 'E') {
        price += flights[goingIndex].priceEconomy;
    } else {
        price += flights[goingIndex].priceBusiness;
    }
    
    int returnIndex = -1;
    if (trip == 2) {
        returnIndex = getReturnFlightIndex(goingIndex);
        if(type == 'E') {
            price += flights[returnIndex].priceEconomy;
        } else {
            price += flights[returnIndex].priceBusiness;
        }
    }
    
    double discountRate = getDiscountRate(category);
    double discount = price * discountRate;
    double netPrice = price - discount;
    
    cout << "\n\nCustomer's Information\n";
    cout << "-->     Name                   : " << name << endl;
    cout << "-->     Origin-Destination     : " << flights[goingIndex].origin << " <-> " << flights[goingIndex].destination << endl;
    cout << "-->     Flight No              : " << flights[goingIndex].flightNo << endl;
    
    if (trip == 2 && returnIndex != -1) {
        cout << "-->     Origin-Destination     : " << flights[returnIndex].origin << " <-> " << flights[returnIndex].destination << endl;
        cout << "-->     Flight No              : " << flights[returnIndex].flightNo << endl;
    }
    
    cout << "-->     Seat                   : " << seat << endl;
    cout << "-->     Category               : " << getCategoryName(category) << endl;
    cout << "-->     Price                  : RM " << fixed << setprecision(0) << price << endl;
    cout << "-->     Discount               : RM " << fixed << setprecision(0) << discount << endl;
    cout << "-->     Net Price              : RM " << fixed << setprecision(0) << netPrice << endl;
    
    if (toupper(category) == 'D') {
        cout << "\n* Note: Wheel chair should be provided for Disable passenger.\n";
    }
    
    return 0;
}
