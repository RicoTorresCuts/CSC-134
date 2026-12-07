 // CSC 134
 // SwaVe Hair Couture Lounge
 // Final Project - Stage 2: Customer Structure
 // CorreaTJ

#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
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
void registerCustomer(Customer &client, int customerID);
void displayServices(Service services[], int numberOfServices);
void selectService(Service services[], int numberOfServices,
                   Service &selectedService);
void displayStylists(Stylist stylists[], int numberOfStylists);
void selectStylist(Stylist stylists[], int numberOfStylists,
                   Stylist &assignedStylist);
void displayAppointment(const Appointment &appointment);
void processCheckout(Appointment &appointment);

int main() {
    const int MAX_APPOINTMENTS = 5;
    const int NUMBER_OF_SERVICES = 4;
    const int NUMBER_OF_STYLISTS = 4;

    // Array of Appointment structures
    Appointment appointments[MAX_APPOINTMENTS];

    // Available salon services
    Service services[NUMBER_OF_SERVICES] = {
        {"Haircut", 35.00, 45},
        {"Hair Coloring", 85.00, 120},
        {"Hair Styling", 50.00, 60},
        {"Deep Conditioning Treatment", 40.00, 30}
    };

    // Available salon stylists
    Stylist stylists[NUMBER_OF_STYLISTS] = {
        {"Rico Torres", "Creative Cuts and Fashion Styling"},
        {"Jasmine Rivera", "Color Specialist"},
        {"Marcus Bennett", "Barbering and Men's Grooming"},
        {"Sofia Martinez", "Hair Treatments and Natural Hair Care"}
    };

    int appointmentCount = 0;
    char anotherCustomer;

    cout << fixed << setprecision(2);

    cout << "========================================" << endl;
    cout << "       SWAVE HAIR COUTURE LOUNGE" << endl;
    cout << "       SALON MANAGEMENT SYSTEM" << endl;
    cout << "========================================" << endl;

    cout << "\nWelcome to SwaVe Hair Couture Lounge!" << endl;

    // Continue accepting customers until the limit is reached
    // or the user chooses to stop.
    do {
        cout << "\n========================================" << endl;
        cout << "       NEW CUSTOMER REGISTRATION" << endl;
        cout << "========================================" << endl;

        // Register customer
        registerCustomer(
            appointments[appointmentCount].client,
            1001 + appointmentCount
        );

        // Select service
        displayServices(services, NUMBER_OF_SERVICES);

        selectService(
            services,
            NUMBER_OF_SERVICES,
            appointments[appointmentCount].selectedService
        );

        // Select stylist
        displayStylists(stylists, NUMBER_OF_STYLISTS);

        selectStylist(
            stylists,
            NUMBER_OF_STYLISTS,
            appointments[appointmentCount].assignedStylist
        );

        // Display appointment confirmation
        displayAppointment(appointments[appointmentCount]);

        // Process checkout
        processCheckout(appointments[appointmentCount]);

        appointmentCount++;

        // Ask whether another customer needs an appointment
        if (appointmentCount < MAX_APPOINTMENTS) {
            cout << "\nWould you like to register another customer? (Y/N): ";
            cin >> anotherCustomer;

            while (anotherCustomer != 'Y' && anotherCustomer != 'y' &&
                   anotherCustomer != 'N' && anotherCustomer != 'n') {
                cout << "Please enter Y or N: ";
                cin >> anotherCustomer;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

    } while ((anotherCustomer == 'Y' || anotherCustomer == 'y') &&
             appointmentCount < MAX_APPOINTMENTS);

    // Display salon appointment summary
    cout << "\n========================================" << endl;
    cout << "          DAILY SALON SUMMARY" << endl;
    cout << "========================================" << endl;

    cout << "Total Appointments: " << appointmentCount << endl;

    cout << "\nCUSTOMER APPOINTMENTS" << endl;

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

    cout << "\n========================================" << endl;
    cout << "Thank you for choosing SwaVe!" << endl;
    cout << "========================================" << endl;

    return 0;
}

// Register customer information
void registerCustomer(Customer &client, int customerID) {
    client.customerID = customerID;
    client.loyaltyPoints = 0;

    cout << "\nEnter customer name: ";
    getline(cin, client.name);

    cout << "\nCustomer registered successfully!" << endl;
    cout << "Customer ID: " << client.customerID << endl;
}

// Display available salon services
void displayServices(Service services[], int numberOfServices) {
    cout << "\n============= SERVICE MENU =============" << endl;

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
    cout << "\n============= MEET OUR STYLISTS =============" << endl;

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

// Process checkout and print customer receipt
void processCheckout(Appointment &appointment) {
    double total = appointment.selectedService.price;

    int pointsEarned = static_cast<int>(total);

    appointment.client.loyaltyPoints += pointsEarned;

    cout << "\n========================================" << endl;
    cout << "          SWAVE CUSTOMER RECEIPT" << endl;
    cout << "========================================" << endl;

    cout << "Customer: "
         << appointment.client.name << endl;
    cout << "Customer ID: "
         << appointment.client.customerID << endl;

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
