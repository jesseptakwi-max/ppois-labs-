#include <catch2/catch_test_macros.hpp>

#include "entities/DiningArea.h"
#include "entities/DiningTable.h"
#include "entities/Reservation.h"
#include "entities/ReservationParty.h"
#include "entities/SeatingAssignment.h"
#include "exceptions/RestaurantExceptions.h"

TEST_CASE("Dining table validates its construction") {
    REQUIRE_THROWS_AS(DiningTable(0, 4, "Window"), InvalidRestaurantDataException);
    REQUIRE_THROWS_AS(DiningTable(1, 0, "Window"), InvalidRestaurantDataException);
    REQUIRE_THROWS_AS(DiningTable(1, 4, ""), InvalidRestaurantDataException);
}

TEST_CASE("Dining table stores its details") {
    const DiningTable table(5, 4, "Window");
    REQUIRE(table.getTableNumber() == 5);
    REQUIRE(table.getCapacity() == 4);
    REQUIRE(table.getLocation() == "Window");
    REQUIRE(table.getStatus() == TableStatus::Available);
    REQUIRE_FALSE(table.getId().empty());
}

TEST_CASE("Dining table updates capacity and location") {
    DiningTable table(1, 2, "Main");
    table.updateCapacity(6);
    table.updateLocation("Terrace");
    REQUIRE(table.getCapacity() == 6);
    REQUIRE(table.getLocation() == "Terrace");
    REQUIRE_THROWS_AS(table.updateCapacity(0), InvalidRestaurantDataException);
    REQUIRE_THROWS_AS(table.updateLocation(" "), InvalidRestaurantDataException);
}

TEST_CASE("Dining table follows reservation and occupancy transitions") {
    DiningTable table(1, 4, "Main");
    REQUIRE(table.canSeat(4));
    REQUIRE_FALSE(table.canSeat(5));
    REQUIRE_FALSE(table.canSeat(0));

    table.reserve(3);
    REQUIRE(table.getStatus() == TableStatus::Reserved);
    REQUIRE_THROWS_AS(table.reserve(2), TableNotAvailableException);

    table.occupy();
    REQUIRE(table.getStatus() == TableStatus::Occupied);

    table.release();
    REQUIRE(table.isAvailable());
}

TEST_CASE("Dining table rejects invalid status transitions") {
    DiningTable table(1, 4, "Main");
    REQUIRE_THROWS_AS(table.occupy(), TableNotAvailableException);
    REQUIRE_THROWS_AS(table.release(), TableNotAvailableException);

    table.markForMaintenance();
    REQUIRE(table.getStatus() == TableStatus::Maintenance);
    REQUIRE_THROWS_AS(table.reserve(2), TableNotAvailableException);

    table.restoreAvailability();
    REQUIRE(table.isAvailable());
    REQUIRE_THROWS_AS(table.restoreAvailability(), TableNotAvailableException);
}

TEST_CASE("Dining area validates its name") {
    REQUIRE_THROWS_AS(DiningArea("", "Description"), InvalidRestaurantDataException);
    REQUIRE_THROWS_AS(DiningArea(" ", "Description"), InvalidRestaurantDataException);
}

TEST_CASE("Dining area registers and removes tables") {
    DiningArea area("Terrace", "Outdoor seating");
    const DiningTable first(1, 4, "North");
    const DiningTable second(2, 2, "South");

    area.addTable(first);
    area.addTable(second);

    REQUIRE(area.getTables().size() == 2);
    REQUIRE(area.hasTable(first.getId()));
    REQUIRE(area.removeTable(first.getId()));
    REQUIRE_FALSE(area.hasTable(first.getId()));
    REQUIRE_FALSE(area.removeTable("missing"));
}

TEST_CASE("Dining area rejects duplicate table registration") {
    DiningArea area("Main", "Main floor");
    const DiningTable table(1, 4, "Center");
    area.addTable(table);
    REQUIRE_THROWS_AS(area.addTable(table), InvalidRestaurantDataException);
}

TEST_CASE("Dining area finds tables and calculates capacity") {
    DiningArea area("Main", "Main floor");
    const DiningTable first(1, 4, "North");
    const DiningTable second(2, 2, "South");

    area.addTable(first);
    area.addTable(second);

    REQUIRE(area.findTable(first.getId()).getTableNumber() == 1);
    REQUIRE(area.getTotalCapacity() == 6);
    REQUIRE(area.getAvailableTableCount() == 2);
    REQUIRE_THROWS_AS(area.findTable("missing"), TableNotAvailableException);
}

TEST_CASE("Dining area finds available tables for party size") {
    DiningArea area("Main", "Main floor");
    const DiningTable small(1, 2, "North");
    const DiningTable large(2, 6, "South");

    area.addTable(small);
    area.addTable(large);

    const auto results = area.findAvailableTableIds(4);
    REQUIRE(results.size() == 1);
    REQUIRE(results.front() == large.getId());
}

TEST_CASE("Dining area can be renamed and described") {
    DiningArea area("Old name", "Old description");
    area.rename("New name");
    area.updateDescription("Updated description");

    REQUIRE(area.getName() == "New name");
    REQUIRE(area.getDescription() == "Updated description");
    REQUIRE_THROWS_AS(area.rename(""), InvalidRestaurantDataException);
}

TEST_CASE("Reservation party validates guest information") {
    REQUIRE_THROWS_AS(
        ReservationParty("", "123456789", 2),
        InvalidReservationException
    );
    REQUIRE_THROWS_AS(
        ReservationParty("Alex", "123456789", 0),
        InvalidReservationException
    );
}

TEST_CASE("Reservation party updates its information") {
    ReservationParty party("Alex", "123456789", 3, "Vegetarian");
    REQUIRE(party.hasSpecialRequests());

    party.updateGuestName("Jordan");
    party.updateContactPhone("987654321");
    party.changePartySize(4);
    party.updateSpecialRequests("");

    REQUIRE(party.getGuestName() == "Jordan");
    REQUIRE(party.getContactPhone() == "987654321");
    REQUIRE(party.getPartySize() == 4);
    REQUIRE_FALSE(party.hasSpecialRequests());
    REQUIRE_THROWS_AS(party.changePartySize(0), InvalidReservationException);
    REQUIRE_THROWS_AS(party.updateGuestName(" "), InvalidReservationException);
}

TEST_CASE("Reservation validates date, time and duration") {
    const ReservationParty party("Alex", "123456789", 2);

    REQUIRE_THROWS_AS(
        Reservation(party, "2026-02-30", "18:00", 90),
        InvalidReservationException
    );
    REQUIRE_THROWS_AS(
        Reservation(party, "2026-12-06", "25:00", 90),
        InvalidReservationException
    );
    REQUIRE_THROWS_AS(
        Reservation(party, "2026-12-06", "18:00", 0),
        InvalidReservationException
    );
}

TEST_CASE("Reservation confirms, seats and completes") {
    const ReservationParty party("Alex", "123456789", 2);
    Reservation reservation(party, "2026-12-06", "18:00", 90);

    REQUIRE(reservation.getStatus() == ReservationStatus::Pending);
    REQUIRE(reservation.isActive());

    reservation.confirm();
    REQUIRE(reservation.getStatus() == ReservationStatus::Confirmed);

    reservation.markSeated();
    REQUIRE(reservation.getStatus() == ReservationStatus::Seated);

    reservation.complete();
    REQUIRE(reservation.getStatus() == ReservationStatus::Completed);
    REQUIRE_FALSE(reservation.isActive());
}

TEST_CASE("Reservation rejects invalid state transitions") {
    const ReservationParty party("Alex", "123456789", 2);
    Reservation reservation(party, "2026-12-06", "18:00", 90);

    REQUIRE_THROWS_AS(reservation.markSeated(), InvalidReservationException);
    REQUIRE_THROWS_AS(reservation.complete(), InvalidReservationException);

    reservation.confirm();
    reservation.cancel();

    REQUIRE(reservation.getStatus() == ReservationStatus::Cancelled);
    REQUIRE_FALSE(reservation.isActive());
    REQUIRE_THROWS_AS(reservation.confirm(), InvalidReservationException);
}

TEST_CASE("Reservation supports no-show and rescheduling") {
    const ReservationParty party("Alex", "123456789", 2);
    Reservation reservation(party, "2026-12-06", "18:00", 90);

    reservation.reschedule("2026-12-07", "19:30");
    REQUIRE(reservation.getDate() == "2026-12-07");
    REQUIRE(reservation.getTime() == "19:30");
    REQUIRE(reservation.isForDate("2026-12-07"));

    reservation.confirm();
    reservation.markNoShow();

    REQUIRE(reservation.getStatus() == ReservationStatus::NoShow);
    REQUIRE_THROWS_AS(
        reservation.reschedule("2026-12-08", "19:30"),
        InvalidReservationException
    );
}

TEST_CASE("Reservation updates party and notes") {
    const ReservationParty first("Alex", "123456789", 2);
    const ReservationParty second("Jordan", "987654321", 4);
    Reservation reservation(first, "2026-12-06", "18:00", 90);

    reservation.updateParty(second);
    reservation.updateNotes("Birthday dinner");

    REQUIRE(reservation.getParty().getGuestName() == "Jordan");
    REQUIRE(reservation.getParty().getPartySize() == 4);
    REQUIRE(reservation.getNotes() == "Birthday dinner");
}

TEST_CASE("Seating assignment validates its information") {
    REQUIRE_THROWS_AS(
        SeatingAssignment("", "TBL001", 2, "18:00"),
        InvalidReservationException
    );
    REQUIRE_THROWS_AS(
        SeatingAssignment("RES001", "", 2, "18:00"),
        InvalidReservationException
    );
    REQUIRE_THROWS_AS(
        SeatingAssignment("RES001", "TBL001", 0, "18:00"),
        InvalidReservationException
    );
    REQUIRE_THROWS_AS(
        SeatingAssignment("RES001", "TBL001", 2, "25:00"),
        InvalidReservationException
    );
}

TEST_CASE("Seating assignment links reservation and table") {
    SeatingAssignment assignment("RES001", "TBL001", 3, "18:00");

    REQUIRE(assignment.isForReservation("RES001"));
    REQUIRE(assignment.isForTable("TBL001"));
    REQUIRE(assignment.getGuestCount() == 3);

    assignment.changeTable("TBL002");
    assignment.updateGuestCount(4);
    assignment.updateAssignmentTime("18:30");

    REQUIRE(assignment.getTableId() == "TBL002");
    REQUIRE(assignment.getGuestCount() == 4);
    REQUIRE(assignment.getAssignedAt() == "18:30");
    REQUIRE_FALSE(assignment.isForTable("TBL001"));
}

TEST_CASE("Seating assignment rejects invalid updates") {
    SeatingAssignment assignment("RES001", "TBL001", 3, "18:00");

    REQUIRE_THROWS_AS(assignment.changeTable(""), InvalidReservationException);
    REQUIRE_THROWS_AS(assignment.updateGuestCount(0), InvalidReservationException);
    REQUIRE_THROWS_AS(
        assignment.updateAssignmentTime("invalid"),
        InvalidReservationException
    );
}
