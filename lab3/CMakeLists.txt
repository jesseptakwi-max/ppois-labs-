cmake_minimum_required(VERSION 3.16)

project(RestaurantManagementSystem VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(Catch2 3 REQUIRED)

add_library(restaurant_core
   src/application/RestaurantApplication.cpp
    src/utilities/IDGenerator.cpp
    src/utilities/DateTimeUtility.cpp
    src/utilities/ValidationService.cpp
    src/entities/Address.cpp
    src/entities/ContactInformation.cpp
    src/entities/CompanySettings.cpp
    src/entities/RestaurantBranch.cpp
    src/entities/RestaurantCompany.cpp
    src/entities/SeatingAssignment.cpp
    src/entities/Reservation.cpp
    src/entities/ReservationParty.cpp
    src/entities/DiningArea.cpp
    src/entities/DiningTable.cpp
    src/entities/MenuEntities.cpp
    src/entities/CustomerOrderEntities.cpp
    src/entities/OperationsEntities.cpp
    src/entities/StaffEntities.cpp
    src/entities/FinancialEntities.cpp
    src/services/ReportingServices.cpp
    src/services/StorageService.cpp
)

target_include_directories(restaurant_core PUBLIC include)

add_executable(restaurant_management src/main.cpp)
target_link_libraries(restaurant_management PRIVATE restaurant_core)

include(CTest)

if(BUILD_TESTING)
    add_executable(restaurant_tests
       tests/restaurant_application_tests.cpp
        tests/foundation_tests.cpp
        tests/restaurant_entities_tests.cpp
        tests/dining_entities_tests.cpp
        tests/menu_entities_tests.cpp
        tests/customer_order_entities_tests.cpp
        tests/operations_entities_tests.cpp
        tests/staff_entities_tests.cpp
        tests/financial_entities_tests.cpp
        tests/reporting_services_tests.cpp
        tests/storage_service_tests.cpp
    )

    target_link_libraries(restaurant_tests
        PRIVATE restaurant_core Catch2::Catch2WithMain
    )

    include(Catch)
    catch_discover_tests(restaurant_tests)
endif()
