#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <ctime>
#include <iomanip>
#include <limits>
using namespace std;
 
 
vector<string> split(const string &line, char delimiter) {
    vector<string> tokens;
    string token;
    stringstream ss(line);
    while (getline(ss, token, delimiter)) tokens.push_back(token);
    return tokens;
}
 
string nowTimestamp() {
    time_t t = time(nullptr);
    tm *lt = localtime(&t);
    stringstream ss;
    ss << put_time(lt, "%Y-%m-%d %H:%M:%S");
    return ss.str();
}
 
string generateID(const string &prefix) {
    static unsigned long counter = 0;
    counter++;
    return prefix + to_string(time(nullptr)) + "_" + to_string(counter);
}
 

 
void ensureFileWithHeader(const string &path, const string &headerLine) {
    ifstream fin(path);
    if (!fin.good()) {
        ofstream fout(path);
        fout << headerLine << "\n";
        fout.close();
        cout << "[Init] Created " << path << "\n";
    }
}
 
void initializeCoreFiles() {
    ensureFileWithHeader("users.csv",     "user_id,name,email,phone");
    ensureFileWithHeader("routes.csv",    "route_id,source,destination");
    ensureFileWithHeader("buses.csv",     "bus_id,bus_name,capacity,route_id");
    ensureFileWithHeader("schedules.csv", "schedule_id,bus_id,depart_time,price");
    ensureFileWithHeader("bookings.csv",  "booking_id,user_id,schedule_id,seat_no,passenger_name,created_at");
    ensureFileWithHeader("payments.csv",  "payment_id,booking_id,amount,status,created_at");
 
    {
        ifstream fin("routes.csv"); string tmp; int lines=0;
        while (getline(fin,tmp)) lines++; fin.close();
        if (lines <= 1) {
            ofstream fout("routes.csv", ios::app);
            fout << "R1,Chennai,Bangalore\n";
            fout << "R2,Bangalore,Hyderabad\n";
            fout << "R3,Delhi,Mumbai\n";
            fout.close();
        }
    }
    {
        ifstream fin("buses.csv"); string tmp; int lines=0;
        while (getline(fin,tmp)) lines++; fin.close();
        if (lines <= 1) {
            ofstream fout("buses.csv", ios::app);
            fout << "B1,KSRTC,40,R1\n";
            fout << "B2,Orange Travels,45,R2\n";
            fout << "B3,Express Lines,40,R3\n";
            fout.close();
        }
    }
    {
        ifstream fin("schedules.csv"); string tmp; int lines=0;
        while (getline(fin,tmp)) lines++; fin.close();
        if (lines <= 1) {
            ofstream fout("schedules.csv", ios::app);
            fout << "S1,B1,2025-08-24 10:00,500\n";
            fout << "S2,B2,2025-08-24 14:00,650\n";
            fout << "S3,B3,2025-08-24 18:30,900\n";
            fout.close();
        }
    }
}
 

 
void userRegistration() {
    string id = generateID("U");
    string name, email, phone;
    cout << "Enter Name: "; getline(cin, name);
    cout << "Enter Email: "; getline(cin, email);
    cout << "Enter Phone: "; getline(cin, phone);
 
    ofstream fout("users.csv", ios::app);
    fout << id << "," << name << "," << email << "," << phone << "\n";
    fout.close();
    cout << "User Registered Successfully. User ID: " << id << "\n";
}
 
void addRoute() {
    string rid = generateID("R");
    string src, dst;
    cout << "Source: "; getline(cin, src);
    cout << "Destination: "; getline(cin, dst);
    ofstream fout("routes.csv", ios::app);
    fout << rid << "," << src << "," << dst << "\n";
    fout.close();
    cout << "Route added: " << rid << " (" << src << " -> " << dst << ")\n";
}
 
void searchBus() {
    string source, destination;
    cout << "Enter Source: "; getline(cin, source);
    cout << "Enter Destination: "; getline(cin, destination);
 
    vector<string> matchRouteIds;
    {
        ifstream fin("routes.csv");
        string line;
        getline(fin, line); 
        while (getline(fin, line)) {
            auto row = split(line, ',');
            if (row.size() >= 3 && row[1] == source && row[2] == destination) {
                matchRouteIds.push_back(row[0]);
            }
        }
    }
 
    if (matchRouteIds.empty()) {
        cout << "No routes found for " << source << " -> " << destination << ".\n";
        return;
    }
 
    cout << "\nMatching Routes:\n";
    for (auto &rid : matchRouteIds) cout << "  " << rid << "\n";
 
    vector<string> matchBusIds;
    {
        ifstream fin("buses.csv");
        string line; getline(fin,line); 
        cout << "\nBuses on these routes:\n";
        while (getline(fin, line)) {
            auto row = split(line, ',');
            if (row.size() >= 4) {
                for (auto &rid : matchRouteIds) {
                    if (row[3] == rid) {
                        cout << "  Bus " << row[0] << " | " << row[1]
                             << " | capacity " << row[2] << " | route " << row[3] << "\n";
                        matchBusIds.push_back(row[0]);
                    }
                }
            }
        }
    }
 
    if (matchBusIds.empty()) {
        cout << "No buses found for matching routes.\n";
        return;
    }
 
    ifstream fin("schedules.csv");
    string line; getline(fin,line); 
    cout << "\nSchedules available:\n";
    bool any=false;
    while (getline(fin, line)) {
        auto row = split(line, ',');
        if (row.size() >= 4) {
            for (auto &bid : matchBusIds) {
                if (row[1] == bid) {
                    cout << "  Schedule " << row[0] << " | Bus " << row[1]
                         << " | Departs " << row[2] << " | Price " << row[3] << "\n";
                    any=true;
                }
            }
        }
    }
    fin.close();
    if (!any) cout << "No schedules found.\n";
}
 
string selectBus() {
    ifstream fin("buses.csv");
    string line;
    getline(fin, line); 
 
    cout << "\nAvailable Buses:\n";
    vector<vector<string>> buses;
    while (getline(fin, line)) {
        auto row = split(line, ','); 
        if (row.size() >= 4) {
            buses.push_back(row);
            cout << "Bus ID: " << row[0] << " | Name: " << row[1]
                 << " | Capacity: " << row[2]
                 << " | Route: " << row[3] << "\n";
        }
    }
    fin.close();
 
    if (buses.empty()) {
        cout << "No buses available.\n";
        return "";
    }
 
    string choice;
    cout << "\nEnter Bus ID to select: ";
    getline(cin, choice);
 
    for (auto &row : buses) {
        if (row[0] == choice) {
            cout << "\nYou selected Bus " << row[0]
                 << " (" << row[1] << "), capacity " << row[2]
                 << ", on route " << row[3] << "\n";
 
            ifstream fs("schedules.csv");
            string schedLine;
            getline(fs, schedLine); 
            cout << "\nSchedules for this bus:\n";
            while (getline(fs, schedLine)) {
                auto srow = split(schedLine, ',');
                if (srow.size() >= 4 && srow[1] == row[0]) {
                    cout << "Schedule " << srow[0] << " | Departs "
                         << srow[2] << " | Price " << srow[3] << "\n";
                }
            }
            fs.close();
 
            return choice;
        }
    }
 
    cout << "Invalid Bus ID.\n";
    return "";
}
 
void bookSeat() {
    string bookingID = generateID("B");
    string userID, scheduleID, seatNo, passengerName;
 
    cout << "Enter User ID: "; getline(cin, userID);
    cout << "Enter Schedule ID: "; getline(cin, scheduleID);
    cout << "Enter Seat No: "; getline(cin, seatNo);
    cout << "Enter Passenger Name: "; getline(cin, passengerName);
 
    bool taken=false;
    {
        ifstream fin("bookings.csv");
        string line; getline(fin, line);
        while (getline(fin, line)) {
            auto row = split(line, ',');
            if (row.size() >= 6 && row[2]==scheduleID && row[3]==seatNo) {
                taken=true; break;
            }
        }
    }
    if (taken) {
        cout << "Seat " << seatNo << " already booked.\n";
        return;
    }
 
    ofstream fout("bookings.csv", ios::app);
    fout << bookingID << "," << userID << "," << scheduleID << "," << seatNo
         << "," << passengerName << "," << nowTimestamp() << "\n";
    fout.close();
 
    cout << "Seat booked! Booking ID: " << bookingID << "\n";
}
 
void makePayment() {
    string paymentID = generateID("P");
    string bookingID, amount;
    cout << "Enter Booking ID: "; getline(cin, bookingID);
    cout << "Enter Amount: "; getline(cin, amount);
 
    ofstream fout("payments.csv", ios::app);
    fout << paymentID << "," << bookingID << "," << amount
         << ",SUCCESS," << nowTimestamp() << "\n";
    fout.close();
 
    cout << "Payment Successful! Payment ID: " << paymentID << "\n";
}
 
void generateTicket() {
    string bookingID;
    cout << "Enter Booking ID: ";
    getline(cin, bookingID);
 
    string userID, scheduleID, seatNo, passengerName, createdAt;
    bool found=false;
    {
        ifstream fin("bookings.csv");
        string line; getline(fin,line);
        while (getline(fin, line)) {
            auto row=split(line, ',');
            if (row.size()>=6 && row[0]==bookingID) {
                userID=row[1]; scheduleID=row[2]; seatNo=row[3];
                passengerName=row[4]; createdAt=row[5]; found=true;
                break;
            }
        }
    }
    if (!found) { cout<<"Booking not found.\n"; return; }
 
    string busID, departTime, price;
    {
        ifstream fin("schedules.csv"); string line; getline(fin,line);
        while (getline(fin,line)) {
            auto row=split(line, ',');
            if (row.size()>=4 && row[0]==scheduleID) {
                busID=row[1]; departTime=row[2]; price=row[3]; break;
            }
        }
    }
    string busName, routeID;
    {
        ifstream fin("buses.csv"); string line; getline(fin,line);
        while (getline(fin,line)) {
            auto row=split(line, ',');
            if (row.size()>=4 && row[0]==busID) {
                busName=row[1]; routeID=row[3]; break;
            }
        }
    }
    string src,dst;
    {
        ifstream fin("routes.csv"); string line; getline(fin,line);
        while (getline(fin,line)) {
            auto row=split(line, ',');
            if (row.size()>=3 && row[0]==routeID) {
                src=row[1]; dst=row[2]; break;
            }
        }
    }
 
    cout << "\n TICKET \n";
    cout << "Booking ID : " << bookingID << "\n";
    cout << "Passenger  : " << passengerName << "\n";
    cout << "Seat       : " << seatNo << "\n";
    cout << "Bus        : " << busID << " ("<<busName<<")\n";
    cout << "Route      : " << src << " -> " << dst << "\n";
    cout << "Departure  : " << departTime << "\n";
    cout << "Price      : " << price << "\n";
    cout << "Booked At  : " << createdAt << "\n";
    cout << "====================\n";
}
 

 
int main() {
    int choice;
    do {
        cout << "\n RED BUS SYSTEM \n";
        cout << "1. User Registration\n";
        cout << "2. Search Bus (by Route)\n";
        cout << "3. Select Bus\n";
        cout << "4. Book Seat\n";
        cout << "5. Make Payment\n";
        cout << "6. Generate Ticket\n";
        cout << "7. Add Route (Admin)\n";
        cout << "8. Exit\n";
        cout << "Choice: ";
        cin >> choice;
        cin.ignore();  
        switch (choice) {
            case 1: userRegistration(); break;
            case 2: searchBus(); break;
            case 3: selectBus(); break;
            case 4: bookSeat(); break;
            case 5: makePayment(); break;
            case 6: generateTicket(); break;
            case 7: addRoute(); break;
            case 8: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice!\n"; break;
        }
    } while (choice != 8);
 
    return 0;
}