 // CSC 134
 // SwaVe Hair Couture Lounge
 // Final Project - Stage 2: Customer Structure
 // CorreaTJ

#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// Customer structure
struct Customer {
    string name;
    int customerID;
    int loyaltyPoints;
};

// Service structure
struct Service {
    string serviceName;
    double price;
    int duration;
};

// Stylist structure
struct Stylist {
    string stylistName;
    string specialty;
};

// Function prototypes
void registerCustomer(Customer &client);
void displayServices(Service services[], int numberOfServices);
void selectService(Service services[], int numberOfServices,
                   Service &selectedService);
void displayStylists(Stylist stylists[], int numberOfStylists);
void selectStylist(Stylist stylists[], int numberOfStylists,
                   Stylist &assignedStylist);

int main() {
    Customer client;

    client.customerID = 1001;
    client.loyaltyPoints = 0;

    const int NUMBER_OF_SERVICES = 4;

    Service services[NUMBER_OF_SERVICES] = {
        {"Haircut", 35.00, 45},
        {"Hair Coloring", 85.00, 120},
        {"Hair Styling", 50.00, 60},
        {"Deep Conditioning Treatment", 40.00, 30}
    };

    const int NUMBER_OF_STYLISTS = 4;

    Stylist stylists[NUMBER_OF_STYLISTS] = {
        {"Rico Torres", "Creative Cuts and Fashion Styling"},
        {"Jasmine Rivera", "Color Specialist"},
        {"Marcus Bennett", "Barbering and Men's Grooming"},
        {"Sofia Martinez", "Hair Treatments and Natural Hair Care"}
    };

    Service selectedService;
    Stylist assignedStylist;

    cout << fixed << setprecision(2);

    cout << "========================================" << endl;
    cout << "       SWAVE HAIR COUTURE LOUNGE" << endl;
    cout << "          CUSTOMER REGISTRATION" << endl;
    cout << "========================================" << endl;

    cout << "\nWelcome to SwaVe Hair Couture Lounge!" << endl;

    // Stage 1: Customer registration
    registerCustomer(client);

    // Stage 2: Service selection
    displayServices(services, NUMBER_OF_SERVICES);
    selectService(services, NUMBER_OF_SERVICES, selectedService);

    // Stage 3: Stylist selection
    displayStylists(stylists, NUMBER_OF_STYLISTS);
    selectStylist(stylists, NUMBER_OF_STYLISTS, assignedStylist);

    // Display appointment summary
    cout << "\n========================================" << endl;
    cout << "          APPOINTMENT SUMMARY" << endl;
    cout << "========================================" << endl;

    cout << "Customer: " << client.name << endl;
    cout << "Customer ID: " << client.customerID << endl;
    cout << "Selected Service: " << selectedService.serviceName << endl;
    cout << "Service Price: $" << selectedService.price << endl;
    cout << "Estimated Duration: "
         << selectedService.duration << " minutes" << endl;

    cout << "Assigned Stylist: "
         << assignedStylist.stylistName << endl;
    cout << "Stylist Specialty: "
         << assignedStylist.specialty << endl;

    cout << "\nThank you for choosing SwaVe!" << endl;
    cout << "We look forward to serving you." << endl;
    cout << "========================================" << endl;

    return 0;
}

// Register customer information
void registerCustomer(Customer &client) {
    cout << "\n--- CUSTOMER REGISTRATION ---" << endl;
    cout << "Enter customer name: ";
    getline(cin, client.name);

    cout << "\nCustomer registered successfully!" << endl;
}

// Display available salon services
void displayServices(Service services[], int numberOfServices) {
    cout << "\n========================================" << endl;
    cout << "             SERVICE MENU" << endl;
    cout << "========================================" << endl;

    for (int i = 0; i < numberOfServices; i++) {
        cout << i + 1 << ". " << services[i].serviceName
             << " - $" << services[i].price
             << " (" << services[i].duration << " minutes)"
             << endl;
    }
}

// Allow customer to select a service
void selectService(Service services[], int numberOfServices,
                   Service &selectedService) {
    int choice;

    cout << "\nSelect a service (1-" << numberOfServices << "): ";
    cin >> choice;

    while (choice < 1 || choice > numberOfServices) {
        cout << "Invalid selection. Please choose 1-"
             << numberOfServices << ": ";
        cin >> choice;
    }

    selectedService = services[choice - 1];

    cout << "\nYou selected: "
         << selectedService.serviceName << endl;
}

// Display available stylists
void displayStylists(Stylist stylists[], int numberOfStylists) {
    cout << "\n========================================" << endl;
    cout << "             MEET OUR STYLISTS" << endl;
    cout << "========================================" << endl;

    for (int i = 0; i < numberOfStylists; i++) {
        cout << i + 1 << ". " << stylists[i].stylistName
             << " - " << stylists[i].specialty << endl;
    }
}

// Allow customer to select a stylist
void selectStylist(Stylist stylists[], int numberOfStylists,
                   Stylist &assignedStylist) {
    int choice;

    cout << "\nSelect your stylist (1-" << numberOfStylists << "): ";
    cin >> choice;

    while (choice < 1 || choice > numberOfStylists) {
        cout << "Invalid selection. Please choose 1-"
             << numberOfStylists << ": ";
        cin >> choice;
    }

    assignedStylist = stylists[choice - 1];

    cout << "\nYou selected "
         << assignedStylist.stylistName << "!" << endl;
}