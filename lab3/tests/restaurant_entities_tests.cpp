#include <catch2/catch_test_macros.hpp>

#include "entities/Address.h"
#include "entities/CompanySettings.h"
#include "entities/ContactInformation.h"
#include "entities/RestaurantBranch.h"
#include "entities/RestaurantCompany.h"
#include "entities/Reservation.h"
#include "entities/ReservationParty.h"
#include "exceptions/BranchNotFoundException.h"
#include "exceptions/InvalidRestaurantDataException.h"

TEST_CASE("Address stores and formats complete address information") {
    const Address address(
        "10 High Street", "London", "Greater London", "SW1A 1AA", "UK"
    );

    REQUIRE(address.isComplete());
    REQUIRE(address.getCity() == "London");
    REQUIRE(address.format().find("10 High Street") != std::string::npos);
    REQUIRE(address.format().find("UK") != std::string::npos);
}

TEST_CASE("Address rejects missing required fields") {
    REQUIRE_THROWS_AS(
        Address("", "London", "", "SW1A 1AA", "UK"),
        InvalidRestaurantDataException
    );
}

TEST_CASE("Address can be updated") {
    Address address("1 Old Road", "London", "", "N1 1AA", "UK");
    address.update("2 New Road", "Bristol", "", "BS1 1AA", "UK");

    REQUIRE(address.getStreet() == "2 New Road");
    REQUIRE(address.getCity() == "Bristol");
}

TEST_CASE("Contact information validates phone and email") {
    const ContactInformation contact("+44 20 1234 5678", "info@example.com");

    REQUIRE(contact.isValid());
    REQUIRE(contact.getEmail() == "info@example.com");
}

TEST_CASE("Contact information rejects invalid email") {
    REQUIRE_THROWS_AS(
        ContactInformation("+44 20 1234 5678", "invalid-email"),
        InvalidRestaurantDataException
    );
}

TEST_CASE("Contact information can update its website") {
    ContactInformation contact("+44 20 1234 5678", "info@example.com");
    contact.updateWebsite("restaurant.example.com");

    REQUIRE(contact.getWebsite() == "restaurant.example.com");
    REQUIRE_THROWS_AS(
        contact.updateWebsite("invalid"),
        InvalidRestaurantDataException
    );
}

TEST_CASE("Company settings provide usable defaults") {
    const CompanySettings settings;

    REQUIRE(settings.getCurrency() == "GBP");
    REQUIRE(settings.getMaximumPartySize() == 12);
    REQUIRE(settings.allowsPartySize(4));
    REQUIRE_FALSE(settings.allowsPartySize(13));
    REQUIRE(settings.requiresCancellationNotice(1));
    REQUIRE_FALSE(settings.requiresCancellationNotice(3));
}

TEST_CASE("Company settings reject invalid values") {
    CompanySettings settings;

    REQUIRE_THROWS_AS(
        settings.setMaximumPartySize(0),
        InvalidRestaurantDataException
    );
    REQUIRE_THROWS_AS(
        settings.setDefaultReservationMinutes(-1),
        InvalidRestaurantDataException
    );
    REQUIRE_THROWS_AS(
        settings.setCurrency("POUNDS"),
        InvalidRestaurantDataException
    );
    REQUIRE_THROWS_AS(
        settings.setCancellationNoticeHours(-1),
        InvalidRestaurantDataException
    );
}

TEST_CASE("Company settings accept valid updates") {
    CompanySettings settings;
    settings.setCurrency("EUR");
    settings.setTimeZone("Europe/Paris");
    settings.setMaximumPartySize(20);
    settings.setDefaultReservationMinutes(120);
    settings.setCancellationNoticeHours(4);

    REQUIRE(settings.getCurrency() == "EUR");
    REQUIRE(settings.getTimeZone() == "Europe/Paris");
    REQUIRE(settings.allowsPartySize(20));
    REQUIRE(settings.getDefaultReservationMinutes() == 120);
    REQUIRE(settings.requiresCancellationNotice(2));
}

TEST_CASE("Restaurant branch stores valid details and capacity") {
    const Address address("10 High Street", "London", "", "SW1A 1AA", "UK");
    const ContactInformation contact("+44 20 1234 5678", "branch@example.com");
    const RestaurantBranch branch("Central Branch", address, contact, 80);

    REQUIRE_FALSE(branch.getId().empty());
    REQUIRE(branch.getName() == "Central Branch");
    REQUIRE(branch.getCapacity() == 80);
    REQUIRE(branch.isOperational());
    REQUIRE(branch.canAccommodate(50));
    REQUIRE_FALSE(branch.canAccommodate(100));
}

TEST_CASE("Restaurant branch rejects invalid capacity") {
    const Address address("10 High Street", "London", "", "SW1A 1AA", "UK");
    const ContactInformation contact("+44 20 1234 5678", "branch@example.com");

    REQUIRE_THROWS_AS(
        RestaurantBranch("Central", address, contact, 0),
        InvalidRestaurantDataException
    );
}

TEST_CASE("Restaurant branch status controls availability") {
    const Address address("10 High Street", "London", "", "SW1A 1AA", "UK");
    const ContactInformation contact("+44 20 1234 5678", "branch@example.com");
    RestaurantBranch branch("Central", address, contact, 80);

    branch.changeStatus(BranchStatus::TemporarilyClosed);

    REQUIRE_FALSE(branch.isOperational());
    REQUIRE_FALSE(branch.canAccommodate(10));

    branch.changeStatus(BranchStatus::Active);
    REQUIRE(branch.canAccommodate(10));
}

TEST_CASE("Restaurant branch can update its details") {
    const Address address("10 High Street", "London", "", "SW1A 1AA", "UK");
    const ContactInformation contact("+44 20 1234 5678", "branch@example.com");
    RestaurantBranch branch("Central", address, contact, 80);

    branch.rename("Central London");
    branch.setCapacity(100);

    REQUIRE(branch.getName() == "Central London");
    REQUIRE(branch.getCapacity() == 100);
}

TEST_CASE("Restaurant company registers and finds branches") {
    const Address address("10 High Street", "London", "", "SW1A 1AA", "UK");
    const ContactInformation contact("+44 20 1234 5678", "branch@example.com");
    const RestaurantBranch branch("Central", address, contact, 80);

    RestaurantCompany company("Food Group", "Food Group Ltd", "TAX-001");
    company.addBranch(branch);

    REQUIRE(company.getBranchCount() == 1);
    REQUIRE(company.hasBranch(branch.getId()));
    REQUIRE(company.findBranch(branch.getId()).getName() == "Central");
}

TEST_CASE("Restaurant company counts only active branches") {
    const Address address("10 High Street", "London", "", "SW1A 1AA", "UK");
    const ContactInformation contact("+44 20 1234 5678", "branch@example.com");
    RestaurantBranch first("Central", address, contact, 80);
    RestaurantBranch second("North", address, contact, 60);
    second.changeStatus(BranchStatus::TemporarilyClosed);

    RestaurantCompany company("Food Group", "Food Group Ltd", "TAX-001");
    company.addBranch(first);
    company.addBranch(second);

    REQUIRE(company.getBranchCount() == 2);
    REQUIRE(company.getActiveBranchCount() == 1);
}

TEST_CASE("Restaurant company removes branches") {
    const Address address("10 High Street", "London", "", "SW1A 1AA", "UK");
    const ContactInformation contact("+44 20 1234 5678", "branch@example.com");
    const RestaurantBranch branch("Central", address, contact, 80);

    RestaurantCompany company("Food Group", "Food Group Ltd", "TAX-001");
    company.addBranch(branch);

    REQUIRE(company.removeBranch(branch.getId()));
    REQUIRE(company.getBranchCount() == 0);
    REQUIRE_FALSE(company.removeBranch(branch.getId()));
}

TEST_CASE("Restaurant company rejects duplicate branch registration") {
    const Address address("10 High Street", "London", "", "SW1A 1AA", "UK");
    const ContactInformation contact("+44 20 1234 5678", "branch@example.com");
    const RestaurantBranch branch("Central", address, contact, 80);

    RestaurantCompany company("Food Group", "Food Group Ltd", "TAX-001");
    company.addBranch(branch);

    REQUIRE_THROWS_AS(
        company.addBranch(branch),
        InvalidRestaurantDataException
    );
}

TEST_CASE("Restaurant company throws when a branch is missing") {
    RestaurantCompany company("Food Group", "Food Group Ltd", "TAX-001");

    REQUIRE_THROWS_AS(
        company.findBranch("UNKNOWN"),
        BranchNotFoundException
    );
}

TEST_CASE("Restaurant company validates its identity") {
    REQUIRE_THROWS_AS(
        RestaurantCompany("", "Food Group Ltd", "TAX-001"),
        InvalidRestaurantDataException
    );

    RestaurantCompany company("Food Group", "Food Group Ltd", "TAX-001");
    REQUIRE(company.getName() == "Food Group");
    REQUIRE(company.getLegalName() == "Food Group Ltd");
    REQUIRE(company.getTaxIdentifier() == "TAX-001");
}


TEST_CASE("Restaurant company can be restored with its original ID") {
    RestaurantCompany company(
        "COMPANY-RESTORED", "Food Group", "Food Group Ltd", "TAX-001"
    );

    REQUIRE(company.getId() == "COMPANY-RESTORED");
}

TEST_CASE("Restaurant branch can be restored with its original ID and status") {
    const Address address("10 High Street", "London", "", "SW1A 1AA", "UK");
    const ContactInformation contact("+44 20 1234 5678", "branch@example.com");

    RestaurantBranch branch(
        "BRANCH-RESTORED", "Central", address, contact, 80,
        BranchStatus::TemporarilyClosed
    );

    REQUIRE(branch.getId() == "BRANCH-RESTORED");
    REQUIRE(branch.getStatus() == BranchStatus::TemporarilyClosed);
}

TEST_CASE("Reservation can be restored with its original ID and status") {
    const ReservationParty party("Alex Smith", "+447700900123", 3);

    Reservation reservation(
        "RES-RESTORED", party, "2026-12-20", "19:30", 90,
        ReservationStatus::Confirmed, "Window seat"
    );

    REQUIRE(reservation.getId() == "RES-RESTORED");
    REQUIRE(reservation.getStatus() == ReservationStatus::Confirmed);
    REQUIRE(reservation.getParty().getGuestName() == "Alex Smith");
}

TEST_CASE("Restaurant branch rejects invalid details and restored IDs") {
    const Address validAddress(
        "10 High Street", "London", "", "SW1A 1AA", "UK"
    );
    const ContactInformation validContact(
        "+44 20 1234 5678", "branch@example.com"
    );

    const Address invalidAddress;
    const ContactInformation invalidContact;

    REQUIRE_THROWS_AS(
        RestaurantBranch("Central", invalidAddress, validContact, 80),
        InvalidRestaurantDataException
    );
    REQUIRE_THROWS_AS(
        RestaurantBranch("Central", validAddress, invalidContact, 80),
        InvalidRestaurantDataException
    );
    REQUIRE_THROWS_AS(
        RestaurantBranch("", validAddress, validContact, 80),
        InvalidRestaurantDataException
    );
    REQUIRE_THROWS_AS(
        RestaurantBranch(
            " ", "Central", validAddress, validContact, 80,
            BranchStatus::Active
        ),
        InvalidRestaurantDataException
    );

    RestaurantBranch branch("Central", validAddress, validContact, 80);

    REQUIRE_THROWS_AS(branch.rename(" "), InvalidRestaurantDataException);
    REQUIRE_THROWS_AS(
        branch.updateAddress(invalidAddress),
        InvalidRestaurantDataException
    );
    REQUIRE_THROWS_AS(
        branch.updateContact(invalidContact),
        InvalidRestaurantDataException
    );
    REQUIRE_THROWS_AS(branch.setCapacity(-1), InvalidRestaurantDataException);

    REQUIRE_FALSE(branch.canAccommodate(0));
    REQUIRE_FALSE(branch.canAccommodate(-1));

    REQUIRE(branch.getAddress().getCity() == "London");
    REQUIRE(branch.getContact().getEmail() == "branch@example.com");
    REQUIRE(branch.getStatus() == BranchStatus::Active);
}
