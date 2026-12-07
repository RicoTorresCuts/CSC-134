 // CSC 134
 // SwaVe Hair Couture Lounge
 // Final Project - Stage 2: Customer Structure
 // CorreaTJ


// CSC 134
// SwaVe Hair Couture Lounge
// Final Project - Stage 8: Input Validation and Refinement
// Student: T.J. Correa

#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

// CUSTOMER STRUCTURE
struct Customer {
    string name;
    int customerID;
    int loyaltyPoints;
};

// SERVICE STRUCTURE
struct Service {
    string serviceName;
    double price;
    int duration;
};

// STYLIST STRUCTURE
struct Stylist {
    string stylistName;
    string specialty;
};

// NESTED APPOINTMENT STRUCTURE
struct Appointment {
    Customer client;
    Service selectedService;
    Stylist assignedStylist;
};

// DIRECTION ENUM
enum Direction {
    NORTH, EAST, SOUTH, WEST, NUM_DIRECTIONS
};

// ROOM ENUM
enum Room {
    RECEPTION_AREA,
    BARBER_AREA,
    COSMETOLOGY_AREA,
    HAIR_WASHING_STATIONS,
    HAIR_DRYER_SECTION,
    RESTROOMS,
    FIRE_EXIT,
    NUM_ROOMS
};

// ROOM INFORMATION STRUCTURE
struct RoomInfo {
    string roomName;
    string description;
    int connections[NUM_DIRECTIONS];
};

// FUNCTION PROTOTYPES
int getIntegerChoice(int minimum, int maximum);
char getYesNo(string prompt);

void registerCustomer(Customer &client, int customerID);
void displayServices(Service services[], int numberOfServices);
void selectService(Service services[], int numberOfServices,
                   Service &selectedService);
void displayStylists(Stylist stylists[], int numberOfStylists);
void selectStylist(Stylist stylists[], int numberOfStylists,
                   Stylist &assignedStylist);
void displayAppointment(const Appointment &appointment);
void processCheckout(Appointment &appointment);

void exploreSalon();
void displayRoom(RoomInfo rooms[], int currentRoom);
void displayExits(RoomInfo rooms[], int currentRoom);
void employeeDialogue();
void readClue();
void collectKey(bool &hasKey);
void displayInventory(bool hasKey);
int getDirection(string command);

// MAIN FUNCTION
int main() {
    const int MAX_APPOINTMENTS = 5;
    const int NUMBER_OF_SERVICES = 4;
    const int NUMBER_OF_STYLISTS = 4;

    Appointment appointments[MAX_APPOINTMENTS];

    Service services[NUMBER_OF_SERVICES] = {
        {"Haircut", 35.00, 45},
        {"Hair Coloring", 85.00, 120},
        {"Hair Styling", 50.00, 60},
        {"Deep Conditioning Treatment", 40.00, 30}
    };

    Stylist stylists[NUMBER_OF_STYLISTS] = {
        {"Rico Torres", "Creative Cuts and Fashion Styling"},
        {"Jasmine Rivera", "Color Specialist"},
        {"Marcus Bennett", "Barbering and Men's Grooming"},
        {"Sofia Martinez", "Hair Treatments and Natural Hair Care"}
    };

    int appointmentCount = 0;
    char anotherCustomer = 'Y';

    cout << fixed << setprecision(2);

    cout << "========================================" << endl;
    cout << "       SWAVE HAIR COUTURE LOUNGE" << endl;
    cout << "       SALON MANAGEMENT SYSTEM" << endl;
    cout << "========================================" << endl;

    cout << "\nWelcome to SwaVe Hair Couture Lounge!" << endl;

    // CUSTOMER APPOINTMENT SYSTEM
    do {
        cout << "\n========================================" << endl;
        cout << "       NEW CUSTOMER REGISTRATION" << endl;
        cout << "========================================" << endl;

        registerCustomer(
            appointments[appointmentCount].client,
            1001 + appointmentCount
        );

        displayServices(services, NUMBER_OF_SERVICES);

        selectService(
            services,
            NUMBER_OF_SERVICES,
            appointments[appointmentCount].selectedService
        );

        displayStylists(stylists, NUMBER_OF_STYLISTS);

        selectStylist(
            stylists,
            NUMBER_OF_STYLISTS,
            appointments[appointmentCount].assignedStylist
        );

        displayAppointment(appointments[appointmentCount]);

        processCheckout(appointments[appointmentCount]);

        appointmentCount++;

        if (appointmentCount < MAX_APPOINTMENTS) {
            anotherCustomer = getYesNo(
                "\nWould you like to register another customer? (Y/N): "
            );
        }

    } while (anotherCustomer == 'Y' &&
             appointmentCount < MAX_APPOINTMENTS);

    // DAILY APPOINTMENT SUMMARY
    cout << "\n========================================" << endl;
    cout << "          DAILY SALON SUMMARY" << endl;
    cout << "========================================" << endl;

    cout << "Total Appointments: " << appointmentCount << endl;

    for (int i = 0; i < appointmentCount; i++) {
        cout << "\nAppointment #" << i + 1 << endl;
        cout << "Customer: "
             << appointments[i].client.name << endl;
        cout << "Service: "
             << appointments[i].selectedService.serviceName << endl;
        cout << "Stylist: "
             << appointments[i].assignedStylist.stylistName << endl;
        cout << "Total: $"
             << appointments[i].selectedService.price << endl;
        cout << "Loyalty Points: "
             << appointments[i].client.loyaltyPoints << endl;
    }

    // OFFER SALON EXPLORATION
    char exploreChoice = getYesNo(
        "\nWould you like to explore the salon? (Y/N): "
    );

    if (exploreChoice == 'Y') {
        exploreSalon();
    }

    cout << "\nThank you for choosing SwaVe Hair Couture Lounge!" << endl;

    return 0;
}

// VALIDATE INTEGER MENU INPUT
int getIntegerChoice(int minimum, int maximum) {
    int choice;

    while (true) {
        cout << "Enter your choice (" << minimum
             << "-" << maximum << "): ";

        if (cin >> choice && choice >= minimum && choice <= maximum) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return choice;
        }

        cout << "Invalid entry. Please enter a number between "
             << minimum << " and " << maximum << "." << endl;

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// VALIDATE YES OR NO INPUT
char getYesNo(string prompt) {
    char answer;

    while (true) {
        cout << prompt;
        cin >> answer;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (answer == 'Y' || answer == 'y') {
            return 'Y';
        }

        if (answer == 'N' || answer == 'n') {
            return 'N';
        }

        cout << "Invalid response. Please enter Y or N." << endl;
    }
}

// REGISTER CUSTOMER
void registerCustomer(Customer &client, int customerID) {
    client.customerID = customerID;
    client.loyaltyPoints = 0;

    do {
        cout << "\nEnter customer name: ";
        getline(cin, client.name);

        if (client.name.empty()) {
            cout << "Customer name cannot be blank." << endl;
        }

    } while (client.name.empty());

    cout << "\nCustomer registered successfully!" << endl;
    cout << "Customer ID: " << client.customerID << endl;
}

// DISPLAY SERVICES
void displayServices(Service services[], int numberOfServices) {
    cout << "\n============= SERVICE MENU =============" << endl;

    for (int i = 0; i < numberOfServices; i++) {
        cout << i + 1 << ". " << services[i].serviceName
             << " - $" << services[i].price
             << " (" << services[i].duration << " minutes)"
             << endl;
    }
}

// SELECT SERVICE
void selectService(Service services[], int numberOfServices,
                   Service &selectedService) {
    int choice = getIntegerChoice(1, numberOfServices);

    selectedService = services[choice - 1];

    cout << "\nYou selected: "
         << selectedService.serviceName << endl;
}

// DISPLAY STYLISTS
void displayStylists(Stylist stylists[], int numberOfStylists) {
    cout << "\n============= MEET OUR STYLISTS =============" << endl;

    for (int i = 0; i < numberOfStylists; i++) {
        cout << i + 1 << ". " << stylists[i].stylistName
             << " - " << stylists[i].specialty << endl;
    }
}

// SELECT STYLIST
void selectStylist(Stylist stylists[], int numberOfStylists,
                   Stylist &assignedStylist) {
    int choice = getIntegerChoice(1, numberOfStylists);

    assignedStylist = stylists[choice - 1];

    cout << "\nYou selected "
         << assignedStylist.stylistName << "!" << endl;
}

// DISPLAY APPOINTMENT
void displayAppointment(const Appointment &appointment) {
    cout << "\n========================================" << endl;
    cout << "       APPOINTMENT CONFIRMATION" << endl;
    cout << "========================================" << endl;

    cout << "Customer: " << appointment.client.name << endl;
    cout << "Customer ID: " << appointment.client.customerID << endl;

    cout << "\nService: "
         << appointment.selectedService.serviceName << endl;
    cout << "Price: $"
         << appointment.selectedService.price << endl;
    cout << "Duration: "
         << appointment.selectedService.duration << " minutes" << endl;

    cout << "\nStylist: "
         << appointment.assignedStylist.stylistName << endl;
    cout << "Specialty: "
         << appointment.assignedStylist.specialty << endl;
}

// PROCESS CHECKOUT
void processCheckout(Appointment &appointment) {
    double total = appointment.selectedService.price;
    int pointsEarned = static_cast<int>(total);

    appointment.client.loyaltyPoints += pointsEarned;

    cout << "\n========================================" << endl;
    cout << "          SWAVE CUSTOMER RECEIPT" << endl;
    cout << "========================================" << endl;

    cout << "Customer: " << appointment.client.name << endl;
    cout << "Customer ID: " << appointment.client.customerID << endl;
    cout << "Service: "
         << appointment.selectedService.serviceName << endl;
    cout << "Stylist: "
         << appointment.assignedStylist.stylistName << endl;

    cout << "\nService Total: $" << total << endl;
    cout << "Amount Due: $" << total << endl;

    cout << "\nLOYALTY REWARDS" << endl;
    cout << "Points Earned: " << pointsEarned << endl;
    cout << "Total Loyalty Points: "
         << appointment.client.loyaltyPoints << endl;

    cout << "\nThank you for visiting SwaVe!" << endl;
    cout << "========================================" << endl;
}

// SALON EXPLORATION
void exploreSalon() {
    RoomInfo rooms[NUM_ROOMS] = {
        {
            "Reception Area",
            "The front desk of SwaVe Hair Couture Lounge. "
            "Customers check in and speak with the receptionist.",
            {BARBER_AREA, COSMETOLOGY_AREA,
             HAIR_WASHING_STATIONS, RESTROOMS}
        },
        {
            "Barber Area",
            "A professional barbering space with grooming stations.",
            {FIRE_EXIT, -1, RECEPTION_AREA, -1}
        },
        {
            "Cosmetology Area",
            "A creative space for coloring, styling, and hair design.",
            {-1, -1, HAIR_DRYER_SECTION, RECEPTION_AREA}
        },
        {
            "Hair Washing Stations",
            "A relaxing area with shampoo bowls and treatment stations.",
            {RECEPTION_AREA, HAIR_DRYER_SECTION, -1, -1}
        },
        {
            "Hair Dryer Section",
            "A row of professional salon dryers and styling chairs. "
            "Something appears to be hidden here.",
            {COSMETOLOGY_AREA, -1, -1, HAIR_WASHING_STATIONS}
        },
        {
            "Restrooms",
            "The salon restrooms are clean and well maintained.",
            {-1, RECEPTION_AREA, -1, -1}
        },
        {
            "Fire Exit",
            "The emergency exit is secured by a locked door.",
            {-1, -1, BARBER_AREA, -1}
        }
    };

    int currentRoom = RECEPTION_AREA;
    bool hasKey = false;
    bool gameRunning = true;
    string command;

    cout << "\n========================================" << endl;
    cout << "       SWAVE AFTER-HOURS MYSTERY" << endl;
    cout << "========================================" << endl;

    cout << "\nYou are exploring the salon after closing." << endl;

    employeeDialogue();

    cout << "\nCOMMANDS:" << endl;
    cout << "north, east, south, west" << endl;
    cout << "talk, read, take, inventory, quit" << endl;

    while (gameRunning) {
        displayRoom(rooms, currentRoom);
        displayExits(rooms, currentRoom);

        cout << "\nWhat would you like to do? ";
        cin >> command;

        // Convert command to lowercase
        for (int i = 0; i < static_cast<int>(command.length()); i++) {
            if (command[i] >= 'A' && command[i] <= 'Z') {
                command[i] = command[i] + ('a' - 'A');
            }
        }

        if (command == "quit" || command == "q") {
            cout << "\nYou leave the salon." << endl;
            gameRunning = false;
        }

        else if (command == "inventory" || command == "i") {
            displayInventory(hasKey);
        }

        else if (command == "talk") {
            if (currentRoom == RECEPTION_AREA) {
                employeeDialogue();
            } else {
                cout << "\nThere is no employee here to speak with." << endl;
            }
        }

        else if (command == "read") {
            if (currentRoom == COSMETOLOGY_AREA) {
                readClue();
            } else {
                cout << "\nThere is nothing important to read here." << endl;
            }
        }

        else if (command == "take") {
            if (currentRoom == HAIR_DRYER_SECTION) {
                collectKey(hasKey);
            } else {
                cout << "\nThere is nothing here to collect." << endl;
            }
        }

        else {
            int direction = getDirection(command);

            if (direction == -1) {
                cout << "\nUnknown command. Try a direction, "
                     << "talk, read, take, inventory, or quit." << endl;
            } else {
                int nextRoom = rooms[currentRoom].connections[direction];

                if (nextRoom == -1) {
                    cout << "\nYou cannot go that way." << endl;
                }

                else if (nextRoom == FIRE_EXIT && !hasKey) {
                    cout << "\nThe Fire Exit is locked!" << endl;
                    cout << "You need to find the emergency exit key." << endl;
                }

                else {
                    currentRoom = nextRoom;

                    cout << "\nYou move to the "
                         << rooms[currentRoom].roomName << "." << endl;

                    if (currentRoom == FIRE_EXIT && hasKey) {
                        cout << "\n========================================" << endl;
                        cout << "             EXIT UNLOCKED!" << endl;
                        cout << "========================================" << endl;
                        cout << "\nYou found the key and unlocked the Fire Exit!" << endl;
                        cout << "You successfully completed the SwaVe mystery!" << endl;
                        cout << "\n             GAME COMPLETE" << endl;
                        cout << "========================================" << endl;

                        gameRunning = false;
                    }
                }
            }
        }
    }
}

// DISPLAY CURRENT ROOM
void displayRoom(RoomInfo rooms[], int currentRoom) {
    cout << "\n========================================" << endl;
    cout << "CURRENT LOCATION: "
         << rooms[currentRoom].roomName << endl;
    cout << "========================================" << endl;

    cout << rooms[currentRoom].description << endl;
}

// DISPLAY AVAILABLE EXITS
void displayExits(RoomInfo rooms[], int currentRoom) {
    string directionNames[NUM_DIRECTIONS] = {
        "North", "East", "South", "West"
    };

    cout << "\nAvailable Exits:" << endl;

    bool hasExit = false;

    for (int i = 0; i < NUM_DIRECTIONS; i++) {
        if (rooms[currentRoom].connections[i] != -1) {
            cout << "- " << directionNames[i] << endl;
            hasExit = true;
        }
    }

    if (!hasExit) {
        cout << "No available exits." << endl;
    }
}

// EMPLOYEE DIALOGUE
void employeeDialogue() {
    cout << "\n--- EMPLOYEE DIALOGUE ---" << endl;

    cout << "\"Hey! Before you leave, I need your help.\"" << endl;
    cout << "\"The emergency exit key has gone missing.\"" << endl;
    cout << "\"I remember seeing something unusual near "
         << "the cosmetology area.\"" << endl;
    cout << "\"Maybe you can find a clue before leaving.\"" << endl;
}

// READ THE CLUE
void readClue() {
    cout << "\n--- MYSTERY NOTE ---" << endl;

    cout << "The note reads:" << endl;
    cout << "\"The key is not far away. Look where the "
         << "hair dryers stand.\"" << endl;

    cout << "\nIt looks like the Hair Dryer Section "
         << "might hold the answer." << endl;
}

// COLLECT THE KEY
void collectKey(bool &hasKey) {
    if (!hasKey) {
        hasKey = true;

        cout << "\nYou found the emergency exit key!" << endl;
        cout << "The key has been added to your inventory." << endl;
    } else {
        cout << "\nYou already collected the key." << endl;
    }
}

// DISPLAY INVENTORY
void displayInventory(bool hasKey) {
    cout << "\n--- INVENTORY ---" << endl;

    if (hasKey) {
        cout << "Emergency Exit Key" << endl;
    } else {
        cout << "Your inventory is empty." << endl;
    }
}

// CONVERT COMMAND TO DIRECTION
int getDirection(string command) {
    if (command == "north" || command == "n") {
        return NORTH;
    }

    if (command == "east" || command == "e") {
        return EAST;
    }

    if (command == "south" || command == "s") {
        return SOUTH;
    }

    if (command == "west" || command == "w") {
        return WEST;
    }

    return -1;
}
