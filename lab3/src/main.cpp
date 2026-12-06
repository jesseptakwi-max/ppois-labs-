#include "application/RestaurantApplication.h"

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

const char* reservationStatusName(ReservationStatus status) {
    switch (status) {
        case ReservationStatus::Pending:
            return "Pending";
        case ReservationStatus::Confirmed:
            return "Confirmed";
        case ReservationStatus::Seated:
            return "Seated";
        case ReservationStatus::Completed:
            return "Completed";
        case ReservationStatus::Cancelled:
            return "Cancelled";
        case ReservationStatus::NoShow:
            return "No show";
    }
    return "Unknown";
}

bool readLine(const std::string& prompt, std::string& value) {
    std::cout << prompt;
    return static_cast<bool>(std::getline(std::cin, value));
}

bool readRequired(const std::string& prompt, std::string& value) {
    while (readLine(prompt, value)) {
        if (!value.empty()) {
            return true;
        }
        std::cout << "This field cannot be empty. Please try again.\n";
    }
    return false;
}

bool readInteger(const std::string& prompt, int& value) {
    std::string input;

    while (readLine(prompt, input)) {
        std::istringstream stream(input);
        int parsed = 0;
        char extra = '\0';

        if ((stream >> parsed) && !(stream >> extra)) {
            value = parsed;
            return true;
        }

        std::cout << "Please enter a valid whole number.\n";
    }

    return false;
}

void printBranch(const RestaurantBranch& branch) {
    std::cout << "\nBranch ID: " << branch.getId()
              << "\nName: " << branch.getName()
              << "\nAddress: " << branch.getAddress().format()
              << "\nPhone: " << branch.getContact().getPhone()
              << "\nEmail: " << branch.getContact().getEmail()
              << "\nCapacity: " << branch.getCapacity()
              << "\nOperational: "
              << (branch.isOperational() ? "Yes" : "No")
              << "\n";
}

void printReservation(
    const Reservation& reservation,
    const std::string& branchId
) {
    const ReservationParty& party = reservation.getParty();

    std::cout << "\nReservation ID: " << reservation.getId()
              << "\nBranch ID: " << branchId
              << "\nGuest: " << party.getGuestName()
              << "\nPhone: " << party.getContactPhone()
              << "\nParty size: " << party.getPartySize()
              << "\nDate: " << reservation.getDate()
              << "\nTime: " << reservation.getTime()
              << "\nDuration: " << reservation.getDurationMinutes()
              << " minutes"
              << "\nStatus: "
              << reservationStatusName(reservation.getStatus())
              << "\nSpecial requests: "
              << (party.hasSpecialRequests()
                      ? party.getSpecialRequests()
                      : "None")
              << "\nNotes: "
              << (reservation.getNotes().empty()
                      ? "None"
                      : reservation.getNotes())
              << "\n";
}

bool addBranch(RestaurantApplication& app) {
    std::string name;
    std::string street;
    std::string city;
    std::string region;
    std::string postalCode;
    std::string country;
    std::string phone;
    std::string email;
    std::string website;
    int capacity = 0;

    if (!readRequired("Branch name: ", name) ||
        !readRequired("Street: ", street) ||
        !readRequired("City: ", city) ||
        !readRequired("Region/state: ", region) ||
        !readRequired("Postal code: ", postalCode) ||
        !readRequired("Country: ", country) ||
        !readRequired("Phone: ", phone) ||
        !readRequired("Email: ", email) ||
        !readLine("Website (optional): ", website) ||
        !readInteger("Maximum guest capacity: ", capacity)) {
        return false;
    }

    Address address(street, city, region, postalCode, country);
    ContactInformation contact(phone, email, website);
    RestaurantBranch branch(name, address, contact, capacity);

    const std::string& branchId = branch.getId();
    app.addBranch(branch);

    std::cout << "\nBranch registered successfully.\n"
              << "Generated branch ID: " << branchId << "\n";
    return true;
}

void listBranches(const RestaurantApplication& app) {
    const auto& branches = app.getCompany().getBranches();

    if (branches.empty()) {
        std::cout << "\nNo branches have been registered yet.\n";
        return;
    }

    std::cout << "\n========== RESTAURANT BRANCHES ==========\n";
    for (const auto& branch : branches) {
        printBranch(branch);
    }
}

bool addReservation(RestaurantApplication& app) {
    const auto& branches = app.getCompany().getBranches();

    if (branches.empty()) {
        std::cout << "\nRegister a branch before adding reservations.\n";
        return true;
    }

    listBranches(app);

    std::string branchId;
    std::string guestName;
    std::string phone;
    std::string date;
    std::string time;
    std::string requests;
    std::string notes;
    int partySize = 0;
    int duration = 0;

    if (!readRequired("\nBranch ID: ", branchId) ||
        !readRequired("Guest name: ", guestName) ||
        !readRequired("Guest contact phone: ", phone) ||
        !readInteger("Number of guests: ", partySize) ||
        !readRequired("Reservation date (YYYY-MM-DD): ", date) ||
        !readRequired("Reservation time (HH:MM): ", time) ||
        !readInteger("Duration in minutes: ", duration) ||
        !readLine("Special requests (optional): ", requests) ||
        !readLine("Additional notes (optional): ", notes)) {
        return false;
    }

    ReservationParty party(guestName, phone, partySize, requests);
    const std::string reservationId = app.addReservation(
        branchId, party, date, time, duration, notes
    );

    std::cout << "\nReservation created successfully.\n"
              << "Reservation ID: " << reservationId << "\n";
    return true;
}

void listReservations(const RestaurantApplication& app) {
    const auto& reservations = app.getReservations();

    if (reservations.empty()) {
        std::cout << "\nNo reservations have been registered yet.\n";
        return;
    }

    std::cout << "\n========== ALL RESERVATIONS ==========\n";
    for (const auto& entry : reservations) {
        printReservation(entry.reservation, entry.branchId);
    }
}

bool searchReservationsByDate(const RestaurantApplication& app) {
    std::string date;

    if (!readRequired("Date to search (YYYY-MM-DD): ", date)) {
        return false;
    }

    const auto matches = app.findReservationsForDate(date);

    if (matches.empty()) {
        std::cout << "\nNo reservations found for " << date << ".\n";
        return true;
    }

    std::cout << "\nFound " << matches.size()
              << " reservation(s) for " << date << ".\n";

    for (const auto& entry : matches) {
        printReservation(entry.reservation, entry.branchId);
    }

    return true;
}

bool updateReservationStatus(RestaurantApplication& app) {
    std::string reservationId;
    int action = 0;

    if (!readRequired("Reservation ID: ", reservationId)) {
        return false;
    }

    Reservation& reservation = app.findReservation(reservationId);

    std::cout << "\nCurrent status: "
              << reservationStatusName(reservation.getStatus())
              << "\n1. Confirm reservation"
              << "\n2. Mark guest as seated"
              << "\n3. Complete reservation"
              << "\n4. Cancel reservation"
              << "\n5. Mark as no-show"
              << "\n0. Return without changes\n";

    if (!readInteger("Choose an action: ", action)) {
        return false;
    }

    switch (action) {
        case 1:
            reservation.confirm();
            break;
        case 2:
            reservation.markSeated();
            break;
        case 3:
            reservation.complete();
            break;
        case 4:
            reservation.cancel();
            break;
        case 5:
            reservation.markNoShow();
            break;
        case 0:
            return true;
        default:
            std::cout << "Invalid action.\n";
            return true;
    }

    std::cout << "Reservation status updated to "
              << reservationStatusName(reservation.getStatus())
              << ".\n";
    return true;
}

void printMenu() {
    std::cout << "\n========== RESTAURANT MANAGEMENT SYSTEM ==========\n"
              << "1. Add restaurant branch\n"
              << "2. List restaurant branches\n"
              << "3. Create reservation\n"
              << "4. List all reservations\n"
              << "5. Search reservations by date\n"
              << "6. Update reservation status\n"
              << "7. Save data\n"
              << "0. Save and exit\n"
              << "==================================================\n";
}

}  // namespace

int main() {
    try {
        RestaurantApplication app(
            "restaurant_data.rdb",
            "Restaurant Group",
            "Restaurant Group Ltd",
            "TAX-DEFAULT"
        );

        std::cout << "\nRestaurant Management System\n";
        std::cout << "Data file: restaurant_data.rdb\n";
        std::cout << "Registered branches: "
                  << app.getCompany().getBranchCount() << "\n";
        std::cout << "Existing reservations: "
                  << app.getReservations().size() << "\n";

        bool running = true;

        while (running) {
            printMenu();

            int choice = 0;
            if (!readInteger("Select an option: ", choice)) {
                std::cout << "\nInput ended. Saving data before exit...\n";
                app.save();
                break;
            }

            try {
                switch (choice) {
                    case 1:
                        running = addBranch(app);
                        break;
                    case 2:
                        listBranches(app);
                        break;
                    case 3:
                        running = addReservation(app);
                        break;
                    case 4:
                        listReservations(app);
                        break;
                    case 5:
                        running = searchReservationsByDate(app);
                        break;
                    case 6:
                        running = updateReservationStatus(app);
                        break;
                    case 7:
                        app.save();
                        std::cout << "Data saved successfully.\n";
                        break;
                    case 0:
                        app.save();
                        std::cout << "Data saved. Goodbye!\n";
                        running = false;
                        break;
                    default:
                        std::cout << "Invalid menu option. Please try again.\n";
                        break;
                }
            } catch (const std::exception& error) {
                std::cout << "\nOperation failed: " << error.what() << "\n";
            }
        }

        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Application could not start: "
                  << error.what() << "\n";
        return 1;
    }
}
