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

// Function prototypes
void registerCustomer(Customer &client);
void displayServices(Service services[], int numberOfServices);
void selectService(Service services[], int numberOfServices,
                   Service &selectedService);

int main() {
    Customer client;

    client.customerID = 1001;
    client.loyaltyPoints = 0;

    // Array of services
    const int NUMBER_OF_SERVICES = 4;

    Service services[NUMBER_OF_SERVICES] = {
        {"Haircut", 35.00, 45},
        {"Hair Coloring", 85.00, 120},
        {"Hair Styling", 50.00, 60},
        {"Deep Conditioning Treatment", 40.00, 30}
    };

    Service selectedService;

    cout << fixed << setprecision(2);

    cout << "========================================" << endl;
    cout << "       SWAVE HAIR COUTURE LOUNGE" << endl;
    cout << "          CUSTOMER REGISTRATION" << endl;
    cout << "========================================" << endl;

    cout << "\nWelcome to SwaVe Hair Couture Lounge!" << endl;

    // Register customer
    registerCustomer(client);

    // Display service menu
    displayServices(services, NUMBER_OF_SERVICES);

    // Let customer select a service
    selectService(services, NUMBER_OF_SERVICES, selectedService);

    // Display appointment selection summary
    cout << "\n========================================" << endl;
    cout << "          SERVICE SUMMARY" << endl;
    cout << "========================================" << endl;

    cout << "Customer: " << client.name << endl;
    cout << "Customer ID: " << client.customerID << endl;
    cout << "Selected Service: " << selectedService.serviceName << endl;
    cout << "Price: $" << selectedService.price << endl;
    cout << "Estimated Duration: "
         << selectedService.duration << " minutes" << endl;

    cout << "\nThank you for choosing SwaVe!" << endl;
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