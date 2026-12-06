#pragma once

#include <stdexcept>
#include <string>

class RestaurantException : public std::runtime_error {
public:
    explicit RestaurantException(const std::string& message)
        : std::runtime_error(message) {}
};

class InvalidRestaurantDataException : public RestaurantException {
public:
    explicit InvalidRestaurantDataException(const std::string& message)
        : RestaurantException(message) {}
};

class BranchNotFoundException : public RestaurantException {
public:
    explicit BranchNotFoundException(const std::string& message)
        : RestaurantException(message) {}
};

class TableNotAvailableException : public RestaurantException {
public:
    explicit TableNotAvailableException(const std::string& message)
        : RestaurantException(message) {}
};

class ReservationNotFoundException : public RestaurantException {
public:
    explicit ReservationNotFoundException(const std::string& message)
        : RestaurantException(message) {}
};

class InvalidReservationException : public RestaurantException {
public:
    explicit InvalidReservationException(const std::string& message)
        : RestaurantException(message) {}
};

class MenuDishNotFoundException : public RestaurantException {
public:
    explicit MenuDishNotFoundException(const std::string& message)
        : RestaurantException(message) {}
};

class InvalidMenuDishException : public RestaurantException {
public:
    explicit InvalidMenuDishException(const std::string& message)
        : RestaurantException(message) {}
};

class CustomerNotFoundException : public RestaurantException {
public:
    explicit CustomerNotFoundException(const std::string& message)
        : RestaurantException(message) {}
};

class InvalidOrderStateException : public RestaurantException {
public:
    explicit InvalidOrderStateException(const std::string& message)
        : RestaurantException(message) {}
};

class EmptyOrderException : public RestaurantException {
public:
    explicit EmptyOrderException(const std::string& message)
        : RestaurantException(message) {}
};

class InsufficientStockException : public RestaurantException {
public:
    explicit InsufficientStockException(const std::string& message)
        : RestaurantException(message) {}
};

class SupplierNotFoundException : public RestaurantException {
public:
    explicit SupplierNotFoundException(const std::string& message)
        : RestaurantException(message) {}
};

class EmployeeNotFoundException : public RestaurantException {
public:
    explicit EmployeeNotFoundException(const std::string& message)
        : RestaurantException(message) {}
};

class InvalidShiftException : public RestaurantException {
public:
    explicit InvalidShiftException(const std::string& message)
        : RestaurantException(message) {}
};

class PaymentFailedException : public RestaurantException {
public:
    explicit PaymentFailedException(const std::string& message)
        : RestaurantException(message) {}
};

class RefundExceedsPaymentException : public RestaurantException {
public:
    explicit RefundExceedsPaymentException(const std::string& message)
        : RestaurantException(message) {}
};

class StorageException : public RestaurantException {
public:
    explicit StorageException(const std::string& message)
        : RestaurantException(message) {}
};
