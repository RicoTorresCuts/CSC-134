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

// Nested Appointment structure
struct Appointment {
    Customer client;
    Service selectedService;
    Stylist assignedStylist;
};

// Function prototypes
void registerCustomer(Customer &client);
void displayServices(Service services[], int numberOfServices);
void selectService(Service services[], int numberOfServices,
                   Service &selectedService);
void displayStylists(Stylist stylists[], int numberOfStylists);
void selectStylist(Stylist stylists[], int numberOfStylists,
                   Stylist &assignedStylist);
void displayAppointment(Appointment appointment);
void processCheckout(Appointment &appointment);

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

    Appointment appointment;

    cout << fixed << setprecision(2);

    cout << "========================================" << endl;
    cout << "       SWAVE HAIR COUTURE LOUNGE" << endl;
    cout << "          APPOINTMENT BOOKING" << endl;
    cout << "========================================" << endl;

    cout << "\nWelcome to SwaVe Hair Couture Lounge!" << endl;

    // Stage 1: Register customer
    registerCustomer(client);

    // Stage 2: Select service
    displayServices(services, NUMBER_OF_SERVICES);
    selectService(services, NUMBER_OF_SERVICES,
                  appointment.selectedService);

    // Stage 3: Select stylist
    displayStylists(stylists, NUMBER_OF_STYLISTS);
    selectStylist(stylists, NUMBER_OF_STYLISTS,
                  appointment.assignedStylist);

    // Store customer information in the appointment
    appointment.client = client;

    // Stage 4: Display appointment confirmation
    displayAppointment(appointment);

    // Stage 5: Process checkout and print receipt
    processCheckout(appointment);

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

// Display appointment confirmation
void displayAppointment(Appointment appointment) {
    cout << "\n========================================" << endl;
    cout << "          APPOINTMENT CONFIRMATION" << endl;
    cout << "========================================" << endl;

    cout << "\nCUSTOMER INFORMATION" << endl;
    cout << "Customer Name: "
         << appointment.client.name << endl;
    cout << "Customer ID: "
         << appointment.client.customerID << endl;
    cout << "Loyalty Points: "
         << appointment.client.loyaltyPoints << endl;

    cout << "\nSERVICE INFORMATION" << endl;
    cout << "Service: "
         << appointment.selectedService.serviceName << endl;
    cout << "Price: $"
         << appointment.selectedService.price << endl;
    cout << "Duration: "
         << appointment.selectedService.duration
         << " minutes" << endl;

    cout << "\nSTYLIST INFORMATION" << endl;
    cout << "Stylist: "
         << appointment.assignedStylist.stylistName << endl;
    cout << "Specialty: "
         << appointment.assignedStylist.specialty << endl;

    cout << "\n========================================" << endl;
    cout << "Your appointment has been created!" << endl;
    cout << "========================================" << endl;
}

// Process checkout and print customer receipt
void processCheckout(Appointment &appointment) {
    double total = appointment.selectedService.price;

    // Earn 1 loyalty point for every dollar spent
    int pointsEarned = static_cast<int>(total);

    // Update customer loyalty points
    appointment.client.loyaltyPoints += pointsEarned;

    cout << "\n\n========================================" << endl;
    cout << "          SWAVE CUSTOMER RECEIPT" << endl;
    cout << "========================================" << endl;

    cout << "\nCustomer: "
         << appointment.client.name << endl;

    cout << "Customer ID: "
         << appointment.client.customerID << endl;

    cout << "\nService: "
         << appointment.selectedService.serviceName << endl;

    cout << "Stylist: "
         << appointment.assignedStylist.stylistName << endl;

    cout << "\n----------------------------------------" << endl;

    cout << "Service Total: $"
         << total << endl;

    cout << "Amount Due: $" << total << endl;

    cout << "----------------------------------------" << endl;

    cout << "\nLOYALTY REWARDS" << endl;
    cout << "Points Earned: "
         << pointsEarned << endl;

    cout << "Total Loyalty Points: "
         << appointment.client.loyaltyPoints << endl;

    cout << "\n========================================" << endl;
    cout << "       THANK YOU FOR VISITING SWAVE!" << endl;
    cout << "       We appreciate your business." << endl;
    cout << "========================================" << endl;
}