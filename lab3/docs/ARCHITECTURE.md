# Architecture — Restaurant Management System

## 1. Overview

The system uses a layered object-oriented design. Domain entities do not
depend on the console interface. Services coordinate business operations.
Storage components persist and restore application data.

## 2. Layers

### Entities
Represent restaurant concepts and enforce local invariants:
restaurant, branch, table, reservation, menu, dish, ingredient, customer,
order, kitchen, stock, supplier, employee, shift, payment and invoice.

### Services
Coordinate multi-entity use cases:
reservation management, menu management, order processing, kitchen workflow,
inventory control, purchasing, staffing, payment processing and reporting.

### Storage
Provides serialization, parsing, repository interfaces and file-backed
persistence. Loading data must validate identifiers and relationships.

### Utilities
Provide identifier generation, date/time handling, monetary calculations
and reusable validation.

### Exceptions
Provide specific error types for invalid input, missing entities,
unavailable resources and invalid state transitions.

### CLI
Provides the numbered menu and user interaction. It calls services rather
than implementing business rules itself.

## 3. Dependency direction

CLI -> Services -> Entities

Services -> Repository interfaces -> Storage implementations

Utilities may be used by entities, services and storage. Entities must not
depend on the CLI or concrete file-storage implementation.

## 4. Persistence

The first version uses a structured local text file. Serialization and
parsing are separate from business logic. Saving should use a temporary
file before replacing the previous data file to reduce corruption risk.

## 5. Testing

Test entity invariants, service workflows, exception cases, serialization,
parsing, repository behavior and application-level use cases. Keep tests
independent of interactive terminal input.
