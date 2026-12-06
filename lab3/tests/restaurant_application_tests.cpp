#include <catch2/catch_test_macros.hpp>

#include "application/RestaurantApplication.h"
#include "entities/Address.h"
#include "entities/ContactInformation.h"
#include "exceptions/InvalidRestaurantDataException.h"
#include "utilities/IDGenerator.h"

#include <filesystem>
#include <string>

namespace {
std::filesystem::path testStoragePath() {
    return std::filesystem::temp_directory_path() /
        ("restaurant-application-" + IDGenerator::generate("TEST") + ".db");
}

RestaurantBranch makeBranch(const std::string& name, int capacity = 80) {
    const Address address(
        "10 High Street", "London", "Greater London", "SW1A 1AA", "UK"
    );
    const ContactInformation contact(
        "+44 20 1234 5678", "branch@example.com"
    );
    return RestaurantBranch(name, address, contact, capacity);
}

ReservationParty makeParty(int size = 4) {
    return ReservationParty(
        "Alex Morgan", "+44 7700 900123", size, "Window seat if possible"
    );
}

RestaurantApplication makeApplication(
    const std::filesystem::path& path
) {
    return RestaurantApplication(
        path, "Food Group", "Food Group Ltd", "TAX-001"
    );
}
}

TEST_CASE("Application registers restaurant branches") {
    const auto path = testStoragePath();
    auto application = makeApplication(path);
    const auto branch = makeBranch("Central");

    application.addBranch(branch);

    REQUIRE(application.getCompany().getBranchCount() == 1);
    REQUIRE(application.getCompany().hasBranch(branch.getId()));
}

TEST_CASE("Application creates reservations for valid branches") {
    const auto path = testStoragePath();
    auto application = makeApplication(path);
    const auto branch = makeBranch("Central");
    application.addBranch(branch);

    const std::string id = application.addReservation(
        branch.getId(), makeParty(), "2026-12-20", "18:30", 90,
        "Birthday dinner"
    );

    REQUIRE_FALSE(id.empty());
    REQUIRE(application.getReservations().size() == 1);
    REQUIRE(application.findReservation(id).getParty().getGuestName()
            == "Alex Morgan");
    REQUIRE(application.getReservations().front().branchId == branch.getId());
}

TEST_CASE("Application rejects reservations for unknown branches") {
    const auto path = testStoragePath();
    auto application = makeApplication(path);

    REQUIRE_THROWS(application.addReservation(
        "UNKNOWN", makeParty(), "2026-12-20", "18:30", 90
    ));
}

TEST_CASE("Application rejects parties larger than branch capacity") {
    const auto path = testStoragePath();
    auto application = makeApplication(path);
    const auto branch = makeBranch("Small Branch", 4);
    application.addBranch(branch);

    REQUIRE_THROWS_AS(
        application.addReservation(
            branch.getId(), makeParty(5), "2026-12-20", "18:30", 90
        ),
        InvalidRestaurantDataException
    );
}

TEST_CASE("Application rejects reservations at closed branches") {
    const auto path = testStoragePath();
    auto application = makeApplication(path);
    auto branch = makeBranch("Closed Branch");
    branch.changeStatus(BranchStatus::TemporarilyClosed);
    application.addBranch(branch);

    REQUIRE_THROWS_AS(
        application.addReservation(
            branch.getId(), makeParty(), "2026-12-20", "18:30", 90
        ),
        InvalidRestaurantDataException
    );
}

TEST_CASE("Application searches reservations by date") {
    const auto path = testStoragePath();
    auto application = makeApplication(path);
    const auto branch = makeBranch("Central");
    application.addBranch(branch);

    application.addReservation(
        branch.getId(), makeParty(), "2026-12-20", "18:30", 90
    );
    application.addReservation(
        branch.getId(), makeParty(2), "2026-12-21", "19:00", 60
    );

    const auto results = application.findReservationsForDate("2026-12-20");

    REQUIRE(results.size() == 1);
    REQUIRE(results.front().reservation.getDate() == "2026-12-20");
}

TEST_CASE("Application persists company branches and reservations") {
    const auto path = testStoragePath();
    std::string companyId;
    std::string branchId;
    std::string reservationId;

    {
        auto application = makeApplication(path);
        const auto branch = makeBranch("Central");
        branchId = branch.getId();
        application.addBranch(branch);

        reservationId = application.addReservation(
            branchId,
            makeParty(),
            "2026-12-20",
            "18:30",
            90,
            "Birthday dinner"
        );

        application.findReservation(reservationId).confirm();
        companyId = application.getCompany().getId();
        application.save();
    }

    {
        auto restored = makeApplication(path);

        REQUIRE(restored.getCompany().getId() == companyId);
        REQUIRE(restored.getCompany().getBranchCount() == 1);
        REQUIRE(restored.getCompany().hasBranch(branchId));
        REQUIRE(restored.getReservations().size() == 1);

        const auto& reservation = restored.findReservation(reservationId);
        REQUIRE(reservation.getId() == reservationId);
        REQUIRE(reservation.getStatus() == ReservationStatus::Confirmed);
        REQUIRE(reservation.getNotes() == "Birthday dinner");
        REQUIRE(restored.getReservations().front().branchId == branchId);
    }

    std::filesystem::remove(path);
}

TEST_CASE("Application reload restores updated reservation status") {
    const auto path = testStoragePath();
    auto application = makeApplication(path);
    const auto branch = makeBranch("Central");
    application.addBranch(branch);

    const auto id = application.addReservation(
        branch.getId(), makeParty(), "2026-12-20", "18:30", 90
    );
    application.findReservation(id).confirm();
    application.save();

    application.findReservation(id).cancel();
    application.reload();

    REQUIRE(
        application.findReservation(id).getStatus()
        == ReservationStatus::Confirmed
    );

    std::filesystem::remove(path);
}

TEST_CASE("Application reports missing reservations") {
    const auto path = testStoragePath();
    const auto application = makeApplication(path);

    REQUIRE_THROWS(application.findReservation("UNKNOWN"));
}
