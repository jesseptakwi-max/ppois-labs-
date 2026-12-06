#pragma once

#include <string>
#include <vector>

#include "entities/CustomerOrderEntities.h"

enum class PaymentMethod {
    Cash, Card, BankTransfer, DigitalWallet
};

enum class PaymentStatus {
    Pending, Authorized, Completed, PartiallyRefunded, Refunded, Failed
};

enum class PaymentTransactionType {
    Authorization, Payment, Refund, Failure
};

enum class InvoiceStatus {
    Issued, PartiallyPaid, Paid, Cancelled
};

enum class RefundStatus {
    Pending, Processed, Rejected
};

enum class ExpenseStatus {
    Pending, Approved, Rejected, Paid
};

class PaymentTransaction {
public:
    PaymentTransaction(PaymentTransactionType type, double amount,
                       const std::string& description);
    const std::string& getId() const;
    PaymentTransactionType getType() const;
    double getAmount() const;
    const std::string& getDescription() const;

private:
    std::string id;
    PaymentTransactionType type;
    double amount;
    std::string description;
};

class Payment {
public:
    Payment(const std::string& orderId, const std::string& branchId,
            double amount, PaymentMethod method);
    void authorize();
    void complete();
    void fail(const std::string& reason);
    void recordRefund(double amount, const std::string& reason);
    double getRemainingRefundableAmount() const;
    bool isSuccessful() const;
    const std::string& getId() const;
    const std::string& getOrderId() const;
    const std::string& getBranchId() const;
    double getAmount() const;
    double getRefundedAmount() const;
    PaymentMethod getMethod() const;
    PaymentStatus getStatus() const;
    const std::vector<PaymentTransaction>& getTransactions() const;

private:
    std::string id;
    std::string orderId;
    std::string branchId;
    double amount;
    double refundedAmount;
    PaymentMethod method;
    PaymentStatus status;
    std::vector<PaymentTransaction> transactions;
};

class InvoiceItem {
public:
    InvoiceItem(const std::string& description, int quantity, double unitPrice);
    double calculateSubtotal() const;
    const std::string& getDescription() const;
    int getQuantity() const;
    double getUnitPrice() const;

private:
    std::string description;
    int quantity;
    double unitPrice;
};

class Invoice {
public:
    explicit Invoice(const Order& order, double taxRate = 0.0);
    void recordPayment(double amount);
    void cancel();
    double calculateSubtotal() const;
    double calculateTax() const;
    double calculateTotal() const;
    double getOutstandingBalance() const;
    bool isPaid() const;
    const std::string& getId() const;
    const std::string& getOrderId() const;
    const std::string& getCustomerId() const;
    const std::string& getBranchId() const;
    const std::string& getIssueDate() const;
    double getTaxRate() const;
    double getAmountPaid() const;
    InvoiceStatus getStatus() const;
    const std::vector<InvoiceItem>& getItems() const;

private:
    std::string id;
    std::string orderId;
    std::string customerId;
    std::string branchId;
    std::string issueDate;
    double taxRate;
    double amountPaid;
    InvoiceStatus status;
    std::vector<InvoiceItem> items;
};

class Refund {
public:
    Refund(Payment& payment, double amount, const std::string& reason);
    void process();
    void reject(const std::string& reason);
    const std::string& getId() const;
    const std::string& getPaymentId() const;
    double getAmount() const;
    const std::string& getReason() const;
    const std::string& getRejectionReason() const;
    RefundStatus getStatus() const;

private:
    Payment* payment;
    std::string id;
    std::string paymentId;
    double amount;
    std::string reason;
    std::string rejectionReason;
    RefundStatus status;
};

class Expense {
public:
    Expense(const std::string& branchId, const std::string& category,
            const std::string& description, double amount,
            const std::string& date);
    void approve();
    void reject(const std::string& reason);
    void markPaid();
    const std::string& getId() const;
    const std::string& getBranchId() const;
    const std::string& getCategory() const;
    const std::string& getDescription() const;
    const std::string& getDate() const;
    const std::string& getRejectionReason() const;
    double getAmount() const;
    ExpenseStatus getStatus() const;

private:
    std::string id;
    std::string branchId;
    std::string category;
    std::string description;
    std::string date;
    std::string rejectionReason;
    double amount;
    ExpenseStatus status;
};
