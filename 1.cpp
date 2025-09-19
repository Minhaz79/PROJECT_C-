#include <bits/stdc++.h>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>

using namespace std;

// -----------------------------//
// Utility Functions            //
// -----------------------------//

void drawLine() 
{
    cout << "\033[33m+-------------------------------------------+" << endl;
}

void clearScreen() 
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen() 
{
    cout << "Press Enter to continue...";
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    cin.get();
}

void welcomeHeader(const string& title) 
{
    clearScreen();
    drawLine();
    cout << "| " << setw(28) << left << title << "|" << endl;
    drawLine();
}

// -----------------------------//
// Classes                      //
// -----------------------------//

class User 
{
protected:
    string username;
    string password;

public:
    User() {}
    User(const string& u, const string& p) : username(u), password(p) {}

    virtual bool login() = 0;

    string getUsername() { return username; }
};

class Admin : public User 
{
    const string adminPass = "mohian"; // Admin password //

public:
    Admin() {}

    bool login() override 
    {
        string pass;
        welcomeHeader("                Admin Login               ");
        cout << "Enter admin password: ";
        cin >> pass;

        if (pass == adminPass) 
        {
            username = "Admin";
            return true;
        }
        return false;
    }
};

class Tourist : public User 
{
public:
    Tourist() {}

    bool registerUser() 
    {
        welcomeHeader("            User Registration             ");
        cout << "Choose a username: ";
        cin >> username;
        cout << endl;

//------------------------------//
// Check if username exists     //
//------------------------------//
        
        ifstream checkFile(username + ".txt");
        if (checkFile.good()) 
        {
            cout << "\033[31mUsername already exists. Try another.\033[0m" << endl;
            pauseScreen();
            return false;
        }
        checkFile.close();

        cout << "Choose a password: ";
        cin >> password;
        cout << endl;

//------------------------------//
// Save to file                 //
//------------------------------//

        ofstream file(username + ".txt");
        file << username << "\n" << password;
        file.close();

        cout << "Registration successful! Welcome, " << username << "!" << endl;
        pauseScreen();
        return true;
    }

    bool login() override 
    {
        string un, pw;
        welcomeHeader("               User Login                 ");

        cout << "Enter username: ";
        cin >> un;
        cout << endl;
        cout << "Enter password: ";
        cin >> pw;
        cout << endl;

        ifstream file(un + ".txt");
        if (!file) {
            cout << "\033[31mUser not found.\033[0m" << endl;
            pauseScreen();
            return false;
        }
        getline(file, username);
        getline(file, password);
        file.close();

        if (un == username && pw == password) 
        {
            return true;
        }

        cout << "\033[31mIncorrect username or password.\033[0m" << endl;
        pauseScreen();
        return false;
    }
};

// -----------------------------//
// Destination Class            //
// -----------------------------//

class Destination 
{
    string name;
    string District;
    string Location; // comma separated Location //
    string description;

public:
    Destination() {}
    Destination(const string& n, const string& r, const string& a, const string& d)
        : name(n), District(r), Location(a), description(d) {}

    string getName() const { return name; }
    string getDistrict() const { return District; }
    string getLocation() const { return Location; }

    void showDetails() const 
    {
        cout << "Name: " << name << endl;
        cout << "District: " << District << endl;
        cout << "Location: " << Location << endl;
        cout << "Description: " << description << endl;
    }

//-----------------------------------//
// Save destination to file (append) //
//-----------------------------------//

    void save() {
        ofstream file("destinations.txt", ios::app);
        file << name << '\n' << District << '\n' << Location << '\n' << description << '\n' << "---\n";
        file.close();
    }

//-----------------------------------------//
// Static: load all destinations from file //
//-----------------------------------------//

    static vector<Destination> loadAll() 
    {
        vector<Destination> destinations;
        ifstream file("destinations.txt");
        if (!file) return destinations;

        string n, r, a, d, separator;
        while (getline(file, n)) {
            getline(file, r);
            getline(file, a);
            getline(file, d);
            getline(file, separator);
            if (separator != "---") break; // corrupted file //
            destinations.push_back(Destination(n, r, a, d));
        }
        file.close();
        return destinations;
    }
};

// -----------------------------//
// Hotel Class                  //
// -----------------------------//

class Hotel 
{
    string name;
    string destination;
    int pricePerNight;
    int roomsAvailable;

public:
    Hotel() {}
    Hotel(const string& n, const string& dest, int price, int rooms)
        : name(n), destination(dest), pricePerNight(price), roomsAvailable(rooms) {}

    string getName() const { return name; }
    string getDestination() const { return destination; }

    void showDetails() const 
    {
        cout << "Hotel Name: " << name << endl;
        cout << "Destination: " << destination << endl;
        cout << "Price Per Night: " << pricePerNight << " BDT" << endl;
        cout << "Rooms Available: " << roomsAvailable << endl;
    }

    void save() 
    {
        ofstream file("hotels.txt", ios::app);
        file << name << '\n' << destination << '\n' << pricePerNight << '\n' << roomsAvailable << '\n' << "---\n";
        file.close();
    }

    static vector<Hotel> loadAll() 
    {
        vector<Hotel> hotels;
        ifstream file("hotels.txt");
        if (!file) return hotels;

        string n, dest, line, separator;
        int price, rooms;
        while (getline(file, n)) 
        {
            getline(file, dest);
            getline(file, line);
            price = stoi(line);
            getline(file, line);
            rooms = stoi(line);
            getline(file, separator);
            if (separator != "---") break;
            hotels.push_back(Hotel(n, dest, price, rooms));
        }
        file.close();
        return hotels;
    }
};

// -----------------------------//
// Transport Class              //
// -----------------------------//

class Transport 
{
    string type;        // bus, train, boat //
    string destination;
    string schedule;
    int cost;

public:
    Transport() {}
    Transport(const string& t, const string& dest, const string& sched, int c)
        : type(t), destination(dest), schedule(sched), cost(c) {}

    string getType() const { return type; }
    string getDestination() const { return destination; }

    void showDetails() const 
    {
        cout << "Transport Type: " << type << endl;
        cout << "Destination: " << destination << endl;
        cout << "Schedule: " << schedule << endl;
        cout << "Cost: " << cost << " BDT" << endl;
    }

    void save() 
    {
        ofstream file("transport.txt", ios::app);
        file << type << '\n' << destination << '\n' << schedule << '\n' << cost << '\n' << "---\n";
        file.close();
    }

    static vector<Transport> loadAll() 
    {
        vector<Transport> transports;
        ifstream file("transport.txt");
        if (!file) return transports;

        string t, dest, sched, separator, line;
        int cost;
        while (getline(file, t)) 
        {
            getline(file, dest);
            getline(file, sched);
            getline(file, line);
            cost = stoi(line);
            getline(file, separator);
            if (separator != "---") break;
            transports.push_back(Transport(t, dest, sched, cost));
        }
        file.close();
        return transports;
    }
};

// -----------------------------//
// Booking Class                //
// -----------------------------//

class Booking 
{
    string touristUsername;
    string destinationName;
    string hotelName;
    string transportType;

public:
    Booking() {}
    Booking(const string& user, const string& dest, const string& hotel, const string& transport)
        : touristUsername(user), destinationName(dest), hotelName(hotel), transportType(transport) {}

    string getTouristUsername() const { return touristUsername; }

    void showDetails() const 
    {
        cout << "Tourist: " << touristUsername << endl;
        cout << "Destination: " << destinationName << endl;
        cout << "Hotel: " << hotelName << endl;
        cout << "Transport: " << transportType << endl;
    }

    void save() 
    {
        ofstream file("bookings.txt", ios::app);
        file << touristUsername << '\n' << destinationName << '\n' << hotelName << '\n' << transportType << '\n' << "---\n";
        file.close();
    }

    static vector<Booking> loadAll() 
    {
        vector<Booking> bookings;
        ifstream file("bookings.txt");
        if (!file) return bookings;

        string user, dest, hotel, transport, separator;
        while (getline(file, user)) 
        {
            getline(file, dest);
            getline(file, hotel);
            getline(file, transport);
            getline(file, separator);
            if (separator != "---") break;
            bookings.push_back(Booking(user, dest, hotel, transport));
        }
        file.close();
        return bookings;
    }

    static void saveAll(const vector<Booking>& bookings) 
    {
        ofstream file("bookings.txt");
        for (const auto& b : bookings) {
            file << b.touristUsername << '\n' << b.destinationName << '\n' << b.hotelName << '\n' << b.transportType << '\n' << "---\n";
        }
        file.close();
    }
};

// -----------------------------//
// Review Class                 //
// -----------------------------//

class Review 
{
    string touristUsername;
    string targetType;  // "destination", "hotel", "transport" //
    string targetName;
    int rating;  // 1 to 5 //
    string comment;

public:
    Review() {}
    Review(const string& user, const string& type, const string& name, int rate, const string& comm)
        : touristUsername(user), targetType(type), targetName(name), rating(rate), comment(comm) {}

    void showDetails() const 
    {
        cout << "User: " << touristUsername << " rated " << targetType << " '" << targetName << "' with " << rating << "/5" << endl;
        cout << "Comment: " << comment << endl;
    }

    void save() 
    {
        ofstream file("reviews.txt", ios::app);
        file << touristUsername << '\n' << targetType << '\n' << targetName << '\n' << rating << '\n' << comment << '\n' << "---\n";
        file.close();
    }

    static vector<Review> loadAll() 
    {
        vector<Review> reviews;
        ifstream file("reviews.txt");
        if (!file) return reviews;

        string user, type, name, comment, separator, line;
        int rating;
        while (getline(file, user)) 
        {
            getline(file, type);
            getline(file, name);
            getline(file, line);
            rating = stoi(line);
            getline(file, comment);
            getline(file, separator);
            if (separator != "---") break;
            reviews.push_back(Review(user, type, name, rating, comment));
        }
        file.close();
        return reviews;
    }
};

// -----------------------------//
// Menus and Handlers           //
// -----------------------------//

void adminMenu();
void touristMenu(const string& username);

void addDestination() 
{
    clearScreen();
    welcomeHeader("             Add Destination              ");

    string name, District, Location, description;
    cout << "Enter destination name: ";
    cin.ignore();
    getline(cin, name);
    cout << endl;

    cout << "Enter District: ";
    getline(cin, District);
    cout << endl;

    cout << "Enter Location (comma separated): ";
    getline(cin, Location);
    cout << endl;

    cout << "Enter description: ";
    getline(cin, description);
    cout << endl;

    Destination d(name, District, Location, description);
    d.save();

    cout << "Destination added successfully!" << endl;
    pauseScreen();
}

void viewDestinations() 
{
    clearScreen();
    welcomeHeader("              All Destinations            ");

    vector<Destination> dests = Destination::loadAll();
    if (dests.empty()) 
    {
        cout << "\033[31mNo destinations available yet.\033[0m" << endl;
    } 
    else 
    {
        for (size_t i = 0; i < dests.size(); i++) 
        {
            cout << "\nDestination #" << (i + 1) << endl;
            dests[i].showDetails();
            cout << "-----------------------------" << endl;
        }
    }
    pauseScreen();
}

void searchDestination() 
{
    clearScreen();
    welcomeHeader("Search Destinations");

    string searchTerm;
    cout << "Enter District or activity to search: ";
    cin.ignore();
    getline(cin, searchTerm);

    vector<Destination> dests = Destination::loadAll();
    bool found = false;

    for (const auto& d : dests) 
    {

//-----------------------------------//
// case insensitive search (basic)  //
//----------------------------------//

        string DistrictLower = d.getDistrict();
        string LocationLower = d.getLocation();
        for (auto& c : DistrictLower) c = tolower(c);
        for (auto& c : LocationLower) c = tolower(c);
        string searchLower = searchTerm;
        for (auto& c : searchLower) c = tolower(c);

        if (DistrictLower.find(searchLower) != string::npos || LocationLower.find(searchLower) != string::npos) 
        {
            d.showDetails();
            cout << "-----------------------------" << endl;
            found = true;
        }
    }

    if (!found) cout << "\033[31mNo destinations found matching '\033[0m" << searchTerm << "'." << endl;
    pauseScreen();
}

void addHotel() 
{
    clearScreen();
    welcomeHeader("Add Hotel");

    string name, destination;
    int price, rooms;

    cout << "Hotel name: ";
    cin.ignore();
    getline(cin, name);

    cout << "Destination: ";
    getline(cin, destination);

    cout << "Price per night (BDT): ";
    cin >> price;

    cout << "Rooms available: ";
    cin >> rooms;

    Hotel h(name, destination, price, rooms);
    h.save();

    cout << "Hotel added successfully!" << endl;
    pauseScreen();
}

void viewHotels() 
{
    clearScreen();
    welcomeHeader("All Hotels");

    vector<Hotel> hotels = Hotel::loadAll();
    if (hotels.empty()) {
        cout << "\033[31mNo hotels available yet.\033[0m" << endl;
    } 
    else 
    {
        for (size_t i = 0; i < hotels.size(); i++) 
        {
            cout << "\nHotel #" << (i + 1) << endl;
            hotels[i].showDetails();
            cout << "-----------------------------" << endl;
        }
    }
    pauseScreen();
}

void addTransport() 
{
    clearScreen();
    welcomeHeader("Add Transport");

    string type, destination, schedule;
    int cost;

    cout << "Transport type (Bus/Train/Boat): ";
    cin.ignore();
    getline(cin, type);

    cout << "Destination: ";
    getline(cin, destination);

    cout << "Schedule (e.g. 10:00 AM): ";
    getline(cin, schedule);

    cout << "Cost (BDT): ";
    cin >> cost;

    Transport t(type, destination, schedule, cost);
    t.save();

    cout << "Transport added successfully!" << endl;
    pauseScreen();
}

void viewTransport() 
{
    clearScreen();
    welcomeHeader("All Transport Options");

    vector<Transport> transports = Transport::loadAll();
    if (transports.empty()) {
        cout << "\033[31mNo transport options available yet.\033[0m" << endl;
    } 
    else 
    {
        for (size_t i = 0; i < transports.size(); i++) 
        {
            cout << "\nTransport #" << (i + 1) << endl;
            transports[i].showDetails();
            cout << "-----------------------------" << endl;
        }
    }
    pauseScreen();
}

void addBooking(const string& touristUsername) 
{
    clearScreen();
    welcomeHeader("Add Booking");

    vector<Destination> dests = Destination::loadAll();
    if (dests.empty()) 
    {
        cout << "\033[31mNo destinations available. Ask admin to add some.\033[0m" << endl;
        pauseScreen();
        return;
    }
    cout << "Available Destinations:\n";
    for (size_t i = 0; i < dests.size(); i++) 
    {
        cout << i + 1 << ". " << dests[i].getName() << endl;
    }
    cout << "Choose destination (number): ";
    int dChoice; cin >> dChoice;
    if (dChoice < 1 || dChoice > (int)dests.size()) 
    {
        cout << "Invalid choice!" << endl;
        pauseScreen();
        return;
    }
    string destName = dests[dChoice - 1].getName();

//------------------------------//
// Hotels for destination       //
//------------------------------//

    vector<Hotel> hotels = Hotel::loadAll();
    vector<Hotel> filteredHotels;
    for (const auto& h : hotels) 
    {
        if (h.getDestination() == destName) filteredHotels.push_back(h);
    }
    if (filteredHotels.empty()) 
    {
        cout << "\033[31mNo hotels available at this destination.\033[0m" << endl;
        pauseScreen();
        return;
    }
    cout << "Available Hotels:\n";
    for (size_t i = 0; i < filteredHotels.size(); i++) 
    {
        cout << i + 1 << ". " << filteredHotels[i].getName() << endl;
    }
    cout << "Choose hotel (number): ";
    int hChoice; cin >> hChoice;
    if (hChoice < 1 || hChoice > (int)filteredHotels.size()) 
    {
        cout << "Invalid choice!" << endl;
        pauseScreen();
        return;
    }
    string hotelName = filteredHotels[hChoice - 1].getName();

//------------------------------//    
// Transport for destination    //
//------------------------------//

    vector<Transport> transports = Transport::loadAll();
    vector<Transport> filteredTransports;
    for (const auto& t : transports) 
    {
        if (t.getDestination() == destName) filteredTransports.push_back(t);
    }
    if (filteredTransports.empty()) 
    {
        cout << "\033[31mNo transport available at this destination.\033[0m" << endl;
        pauseScreen();
        return;
    }
    cout << "Available Transport Options:\n";
    for (size_t i = 0; i < filteredTransports.size(); i++) 
    {
        cout << i + 1 << ". " << filteredTransports[i].getType() << endl;
    }
    cout << "Choose transport (number): ";
    int tChoice; cin >> tChoice;
    if (tChoice < 1 || tChoice > (int)filteredTransports.size()) 
    {
        cout << "Invalid choice!" << endl;
        pauseScreen();
        return;
    }
    string transportType = filteredTransports[tChoice - 1].getType();

    Booking booking(touristUsername, destName, hotelName, transportType);
    booking.save();

    cout << "Booking successful!" << endl;
    pauseScreen();
}

void viewBookings(const string& touristUsername) 
{
    clearScreen();
    welcomeHeader("Your Bookings");

    vector<Booking> bookings = Booking::loadAll();
    bool found = false;
    for (const auto& b : bookings) 
    {
        if (b.getTouristUsername() == touristUsername) 
        {
            b.showDetails();
            cout << "-----------------------------" << endl;
            found = true;
        }
    }
    if (!found) 
    {
        cout << "\033[31mNo bookings found.\033[0m" << endl;
    }
    pauseScreen();
}

void deleteBooking(const string& touristUsername) 
{
    clearScreen();
    welcomeHeader("Delete Booking");

    vector<Booking> bookings = Booking::loadAll();
    vector<Booking> filteredBookings;

    cout << "Your bookings:\n";
    int count = 0;
    for (const auto& b : bookings) 
    {
        if (b.getTouristUsername() == touristUsername) 
        {
            cout << ++count << ". " << b.getTouristUsername() << " - " << b.getTouristUsername() << endl;
        }
    }

    if (count == 0) 
    {
        cout << "\033[31mNo bookings to delete.\033[0m" << endl;
        pauseScreen();
        return;
    }

    cout << "Enter booking number to delete: ";
    int delChoice; cin >> delChoice;

    if (delChoice < 1 || delChoice > count) 
    {
        cout << "Invalid choice!" << endl;
        pauseScreen();
        return;
    }

//------------------------------//
// Remove selected booking      //
//------------------------------//

    count = 0;
    for (const auto& b : bookings) 
    {
        if (b.getTouristUsername() == touristUsername) 
        {
            count++;
            if (count != delChoice) filteredBookings.push_back(b);
        } 
        else 
        {
            filteredBookings.push_back(b);
        }
    }

    Booking::saveAll(filteredBookings);

    cout << "Booking deleted successfully." << endl;
    pauseScreen();
}

void addReview(const string& touristUsername) 
{
    clearScreen();
    welcomeHeader("Add Review");

    cout << "What do you want to review? (destination/hotel/transport): ";
    string targetType;
    cin >> targetType;

    cout << "Enter the name of the " << targetType << ": ";
    cin.ignore();
    string targetName;
    getline(cin, targetName);

    cout << "Enter rating (1 to 5): ";
    int rating;
    cin >> rating;

    cout << "Enter comment: ";
    cin.ignore();
    string comment;
    getline(cin, comment);

    Review r(touristUsername, targetType, targetName, rating, comment);
    r.save();

    cout << "Review added. Thanks for your feedback!" << endl;
    pauseScreen();
}

void viewReviews() 
{
    clearScreen();
    welcomeHeader("All Reviews");

    vector<Review> reviews = Review::loadAll();
    if (reviews.empty()) 
    {
        cout << "\033[31mNo reviews available yet.\033[0m" << endl;
    } 
    else 
    {
        for (const auto& r : reviews) 
        {
            r.showDetails();
            cout << "-----------------------------" << endl;
        }
    }
    pauseScreen();
}

// -----------------------------//
// Admin Menu                   //
// -----------------------------//

void adminMenu() 
{
    while (true) 
    {
        welcomeHeader("             Admin Dashboard              ");
        cout << "1. Add Destination\n\n";
        cout << "2. View Destinations\n\n";
        cout << "3. Search Destinations\n\n";
        cout << "4. Add Hotel\n\n";
        cout << "5. View Hotels\n\n";
        cout << "6. Add Transport\n\n";
        cout << "7. View Transport\n\n";
        cout << "8. View Reviews\n\n";
        cout << "9. Logout\n";
        cout << "Choice: ";
        int choice; cin >> choice;

        switch (choice) 
        {
        case 1: addDestination(); break;
        case 2: viewDestinations(); break;
        case 3: searchDestination(); break;
        case 4: addHotel(); break;
        case 5: viewHotels(); break;
        case 6: addTransport(); break;
        case 7: viewTransport(); break;
        case 8: viewReviews(); break;
        case 9: return;
        default:
            cout << "Invalid choice." << endl;
            pauseScreen();
        }
    }
}

// -----------------------------//
// Tourist Menu                 //
// -----------------------------//

void touristMenu(const string& username) 
{
    while (true) 
    {
        welcomeHeader("Tourist Dashboard:" + username);
        cout << "1. View Destinations\n\n";
        cout << "2. Search Destinations\n\n";
        cout << "3. View Hotels\n\n";
        cout << "4. View Transport\n\n";
        cout << "5. Add Booking\n\n";
        cout << "6. View My Bookings\n\n";
        cout << "7. Delete Booking\n\n";
        cout << "8. Add Review\n\n";
        cout << "9. Logout\n";
        cout << "Choice: ";
        int choice; cin >> choice;

        switch (choice) 
        {
        case 1: viewDestinations(); break;
        case 2: searchDestination(); break;
        case 3: viewHotels(); break;
        case 4: viewTransport(); break;
        case 5: addBooking(username); break;
        case 6: viewBookings(username); break;
        case 7: deleteBooking(username); break;
        case 8: addReview(username); break;
        case 9: return;
        default:
            cout << "Invalid choice." << endl;
            pauseScreen();
        }
    }
}

// -----------------------------//
// Main Menu                    //
// -----------------------------//

int main() 
{
    while (true) 
    {
        welcomeHeader("Tourist Management System Over Bangladesh ");
        cout << "1. Admin Login\n\n";
        cout << "2. Tourist Register\n\n";
        cout << "3. Tourist Login\n\n";
        cout << "4. Exit\n";
        cout << "Choice: ";
        int choice; cin >> choice;

        if (choice == 1) 
        {
            Admin admin;
            if (admin.login()) 
            {
                adminMenu();
            } 
            else 
            {
                cout << "\033[31mIncorrect admin password!\033[0m" << endl;
                pauseScreen();
            }
        } 
        else if (choice == 2) 
        {
            Tourist tourist;
            tourist.registerUser();
        } 
        else if (choice == 3) 
        {
            Tourist tourist;
            if (tourist.login()) 
            {
                touristMenu(tourist.getUsername());
            }
        } 
        else if (choice == 4) 
        {
            cout << "\033[36mDeveloped by Team- Ctrl+Alt+Elite\033[0m" << endl;
            cout << "\033[36m1. Thasinur Mohian (C243106)\n2. Sudipta Banik (C243098)\n3. MD. Minhaz Uddin(C243123)\n\033[0m";

//-----------------------------------------------//
//clear terminal system after 5sec               //
//-----------------------------------------------//

        this_thread::sleep_for(chrono::seconds(5));
        clearScreen();
            break;
        } 
        else 
        {
            cout << "\033[31mInvalid choice.\033[0m" << endl;
            pauseScreen();
        }
    }

    return 0;
}