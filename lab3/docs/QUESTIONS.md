# Viva Questions and Answers — Restaurant Management System

## 1. General Project Questions

**1. What is the purpose of the project?**

The project is a C++17 restaurant management system. It models restaurant operations, including branches, reservations, dining, menus, customers, orders, staff, inventory, and finances.

**2. Why was C++ chosen?**

C++ supports object-oriented programming, encapsulation, inheritance, strong typing, and efficient resource management.

**3. What programming standard is used?**

The project uses C++17, configured through CMake.

**4. Does the application support actual restaurant operations through its CLI?**

The current CLI exposes branch and reservation workflows. Other domain areas are represented in the codebase and tested separately where applicable.

## 2. Object-Oriented Programming

**5. Where is encapsulation used?**

Entity classes keep their data members private and expose public methods to access or modify their state.

**6. Where is inheritance used?**

The custom exception hierarchy uses inheritance. Specialised exceptions derive from `RestaurantException`, which derives from `std::runtime_error`.

**7. What is composition?**

Composition means an object contains or manages other objects as part of its structure. Examples include a shift schedule managing shifts and an order containing order items.

**8. Why use enumerations?**

Enumerations represent a fixed set of valid states, such as reservation status, payment status, and shift status. They make state handling clearer and safer than arbitrary strings.

## 3. Architecture

**9. What is the responsibility of `RestaurantApplication`?**

It coordinates the application workflow, manages the restaurant company and reservations, and handles saving and reloading application data.

**10. What is the responsibility of `StorageService`?**

It handles reading and writing structured records to the local data file.

**11. What is a `StoredRecord`?**

It represents a stored entity using its entity type, identifier, and named fields.

**12. Why separate storage from domain entities?**

It keeps file-handling details separate from business objects and makes persistence easier to maintain and test.

**13. What is the purpose of reporting classes?**

They calculate summaries from supplied domain data, such as revenue, reservation statistics, inventory movements, and workforce activity.

## 4. Validation and Error Handling

**14. What is the purpose of `ValidationService`?**

It provides reusable checks for required values, positive numbers, email addresses, and phone numbers.

**15. What is `ValidationResult`?**

It stores validation issues and provides methods to check validity and obtain a summary.

**16. Why use custom exceptions?**

Custom exceptions make errors more specific and help distinguish problems such as missing branches, invalid reservations, insufficient stock, and storage failures.

**17. What is the purpose of `DateTimeUtility`?**

It provides date and time validation and a method for obtaining the current date.

## 5. Persistence and Testing

**18. How is application data stored?**

The application uses `StorageService` to persist structured records in the local `restaurant_data.rdb` file.

**19. What is CMake used for?**

CMake configures the project, defines build targets, and manages compilation and test integration.

**20. What is Catch2 used for?**

Catch2 is the testing framework used to write and run automated C++ tests.

**21. How are tests executed?**

The project is built with CMake and tests are executed through CTest:

```bash
cmake --build lab3/build
ctest --test-dir lab3/build --output-on-failure
```

**22. What does a passing CTest result mean?**

It means all tests discovered and executed by CTest completed successfully. It does not prove that every possible user workflow is defect-free.

## 6. Design Limitations and Future Work

**23. What are the current CLI limitations?**

The CLI currently focuses on branch management and reservations. It does not expose every domain entity through interactive menus.

**24. What could be improved in future versions?**

Possible improvements include additional CLI workflows, stronger persistence recovery, broader integration tests, and a graphical interface.

**25. Why is testing important for this project?**

Testing helps verify entity rules, application behaviour, validation, reporting calculations, exception handling, and file persistence.