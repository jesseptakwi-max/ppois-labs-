#include "entities/FinancialEntities.h"

#include <cmath>

#include "exceptions/RestaurantExceptions.h"
#include "utilities/DateTimeUtility.h"
#include "utilities/IDGenerator.h"

namespace {
constexpr double MONEY_EPSILON = 0.001;

void validateMoney(double amount) {
    if (!std::isfinite(amount) || amount <= 0.0) {
        throw InvalidRestaurantDataException(
            "Amount must be a positive finite value.");
    }
}

void validateText(const std::string& value, const std::string& field) {
    if (value.empty()) {
        throw InvalidRestaurantDataException(field + " cannot be empty.");
    }
}

double roundMoney(double value) {
    return std::round(value * 100.0) / 100.0;
}
}

PaymentTransaction::PaymentTransaction(
    PaymentTransactionType transactionType, double transactionAmount,
    const std::string& transactionDescription)
    : id(IDGenerator::generate("PTX")),
      type(transactionType),
      amount(roundMoney(transactionAmount)),
      description(transactionDescription) {
    validateMoney(transactionAmount);
    validateText(transactionDescription, "Transaction description");
}

const std::string& PaymentTransaction::getId() const { return id; }
PaymentTransactionType PaymentTransaction::getType() const { return type; }
double PaymentTransaction::getAmount() const { return amount; }
const std::string& PaymentTransaction::getDescription() const {
    return description;
}

Payment::Payment(const std::string& paymentOrderId,
                 const std::string& paymentBranchId, double paymentAmount,
                 PaymentMethod paymentMethod)
    : id(IDGenerator::generate("PAY")),
      orderId(paymentOrderId),
      branchId(paymentBranchId),
      amount(roundMoney(paymentAmount)),
      refundedAmount(0.0),
      method(paymentMethod),
      status(PaymentStatus::Pending) {
    validateText(orderId, "Order ID");
    validateText(branchId, "Branch ID");
    validateMoney(paymentAmount);
}

void Payment::authorize() {
    if (status != PaymentStatus::Pending) {
        throw PaymentFailedException("Only pending payments can be authorized.");
    }
    status = PaymentStatus::Authorized;
    transactions.emplace_back(
        PaymentTransactionType::Authorization, amount, "Payment authorized");
}

void Payment::complete() {
    if (status != PaymentStatus::Authorized) {
        throw PaymentFailedException("Payment must be authorized first.");
    }
    status = PaymentStatus::Completed;
    transactions.emplace_back(
        PaymentTransactionType::Payment, amount, "Payment completed");
}

void Payment::fail(const std::string& reason) {
    if (status != PaymentStatus::Pending &&
        status != PaymentStatus::Authorized) {
        throw PaymentFailedException("This payment cannot be failed.");
    }
    validateText(reason, "Failure reason");
    status = PaymentStatus::Failed;
    transactions.emplace_back(PaymentTransactionType::Failure, amount, reason);
}

void Payment::recordRefund(double refundAmount, const std::string& reason) {
    validateMoney(refundAmount);
    validateText(reason, "Refund reason");

    if (status != PaymentStatus::Completed &&
        status != PaymentStatus::PartiallyRefunded) {
        throw PaymentFailedException("Only completed payments can be refunded.");
    }
    if (refundAmount > getRemainingRefundableAmount() + MONEY_EPSILON) {
        throw RefundExceedsPaymentException(
            "Refund exceeds the remaining refundable payment amount.");
    }

    refundedAmount = roundMoney(refundedAmount + refundAmount);
    status = refundedAmount >= amount - MONEY_EPSILON
                 ? PaymentStatus::Refunded
                 : PaymentStatus::PartiallyRefunded;
    transactions.emplace_back(PaymentTransactionType::Refund,
                              refundAmount, reason);
}

double Payment::getRemainingRefundableAmount() const {
    return roundMoney(amount - refundedAmount);
}
bool Payment::isSuccessful() const {
    return status == PaymentStatus::Completed ||
           status == PaymentStatus::PartiallyRefunded ||
           status == PaymentStatus::Refunded;
}
const std::string& Payment::getId() const { return id; }
const std::string& Payment::getOrderId() const { return orderId; }
const std::string& Payment::getBranchId() const { return branchId; }
double Payment::getAmount() const { return amount; }
double Payment::getRefundedAmount() const { return refundedAmount; }
PaymentMethod Payment::getMethod() const { return method; }
PaymentStatus Payment::getStatus() const { return status; }
const std::vector<PaymentTransaction>& Payment::getTransactions() const {
    return transactions;
}

InvoiceItem::InvoiceItem(const std::string& itemDescription, int itemQuantity,
                         double itemUnitPrice)
    : description(itemDescription),
      quantity(itemQuantity),
      unitPrice(roundMoney(itemUnitPrice)) {
    validateText(description, "Invoice item description");
    if (quantity <= 0) {
        throw InvalidRestaurantDataException(
            "Invoice item quantity must be positive.");
    }
    validateMoney(itemUnitPrice);
}

double InvoiceItem::calculateSubtotal() const {
    return roundMoney(quantity * unitPrice);
}
const std::string& InvoiceItem::getDescription() const { return description; }
int InvoiceItem::getQuantity() const { return quantity; }
double InvoiceItem::getUnitPrice() const { return unitPrice; }

Invoice::Invoice(const Order& order, double invoiceTaxRate)
    : id(IDGenerator::generate("INV")),
      orderId(order.getId()),
      customerId(order.getCustomerId()),
      branchId(order.getBranchId()),
      issueDate(DateTimeUtility::currentDate()),
      taxRate(invoiceTaxRate),
      amountPaid(0.0),
      status(InvoiceStatus::Issued) {
    if (order.getStatus() == OrderStatus::Cancelled ||
        order.getItems().empty()) {
        throw InvalidRestaurantDataException(
            "An invoice requires a non-cancelled order with items.");
    }
    if (!std::isfinite(taxRate) || taxRate < 0.0 || taxRate > 1.0) {
        throw InvalidRestaurantDataException(
            "Tax rate must be between zero and one.");
    }
    for (const auto& item : order.getItems()) {
        items.emplace_back(item.getDishName(), item.getQuantity(),
                           item.getUnitPrice());
    }
}

void Invoice::recordPayment(double paymentAmount) {
    validateMoney(paymentAmount);
    if (status == InvoiceStatus::Cancelled || isPaid()) {
        throw PaymentFailedException(
            "This invoice cannot accept another payment.");
    }
    if (paymentAmount > getOutstandingBalance() + MONEY_EPSILON) {
        throw PaymentFailedException(
            "Payment exceeds the outstanding invoice balance.");
    }
    amountPaid = roundMoney(amountPaid + paymentAmount);
    status = isPaid() ? InvoiceStatus::Paid : InvoiceStatus::PartiallyPaid;
}

void Invoice::cancel() {
    if (amountPaid > MONEY_EPSILON) {
        throw InvalidRestaurantDataException(
            "An invoice with recorded payments cannot be cancelled.");
    }
    if (status == InvoiceStatus::Cancelled) {
        throw InvalidRestaurantDataException("Invoice is already cancelled.");
    }
    status = InvoiceStatus::Cancelled;
}

double Invoice::calculateSubtotal() const {
    double subtotal = 0.0;
    for (const auto& item : items) {
        subtotal += item.calculateSubtotal();
    }
    return roundMoney(subtotal);
}
double Invoice::calculateTax() const {
    return roundMoney(calculateSubtotal() * taxRate);
}
double Invoice::calculateTotal() const {
    return roundMoney(calculateSubtotal() + calculateTax());
}
double Invoice::getOutstandingBalance() const {
    return roundMoney(calculateTotal() - amountPaid);
}
bool Invoice::isPaid() const {
    return getOutstandingBalance() <= MONEY_EPSILON;
}
const std::string& Invoice::getId() const { return id; }
const std::string& Invoice::getOrderId() const { return orderId; }
const std::string& Invoice::getCustomerId() const { return customerId; }
const std::string& Invoice::getBranchId() const { return branchId; }
const std::string& Invoice::getIssueDate() const { return issueDate; }
double Invoice::getTaxRate() const { return taxRate; }
double Invoice::getAmountPaid() const { return amountPaid; }
InvoiceStatus Invoice::getStatus() const { return status; }
const std::vector<InvoiceItem>& Invoice::getItems() const { return items; }

Refund::Refund(Payment& originalPayment, double refundAmount,
               const std::string& refundReason)
    : payment(&originalPayment),
      id(IDGenerator::generate("REF")),
      paymentId(originalPayment.getId()),
      amount(roundMoney(refundAmount)),
      reason(refundReason),
      status(RefundStatus::Pending) {
    validateMoney(refundAmount);
    validateText(refundReason, "Refund reason");
    if (!originalPayment.isSuccessful()) {
        throw PaymentFailedException(
            "A refund requires a successfully completed payment.");
    }
    if (refundAmount >
        originalPayment.getRemainingRefundableAmount() + MONEY_EPSILON) {
        throw RefundExceedsPaymentException(
            "Refund exceeds the remaining refundable amount.");
    }
}

void Refund::process() {
    if (status != RefundStatus::Pending) {
        throw PaymentFailedException("Only pending refunds can be processed.");
    }
    payment->recordRefund(amount, reason);
    status = RefundStatus::Processed;
}

void Refund::reject(const std::string& rejectionReason) {
    if (status != RefundStatus::Pending) {
        throw PaymentFailedException("Only pending refunds can be rejected.");
    }
    validateText(rejectionReason, "Rejection reason");
    this->rejectionReason = rejectionReason;
    status = RefundStatus::Rejected;
}

const std::string& Refund::getId() const { return id; }
const std::string& Refund::getPaymentId() const { return paymentId; }
double Refund::getAmount() const { return amount; }
const std::string& Refund::getReason() const { return reason; }
const std::string& Refund::getRejectionReason() const {
    return rejectionReason;
}
RefundStatus Refund::getStatus() const { return status; }

Expense::Expense(const std::string& expenseBranchId,
                 const std::string& expenseCategory,
                 const std::string& expenseDescription, double expenseAmount,
                 const std::string& expenseDate)
    : id(IDGenerator::generate("EXP")),
      branchId(expenseBranchId),
      category(expenseCategory),
      description(expenseDescription),
      date(expenseDate),
      amount(roundMoney(expenseAmount)),
      status(ExpenseStatus::Pending) {
    validateText(branchId, "Branch ID");
    validateText(category, "Expense category");
    validateText(description, "Expense description");
    validateMoney(expenseAmount);
    if (!DateTimeUtility::isValidDate(date)) {
        throw InvalidRestaurantDataException("Expense date is invalid.");
    }
}

void Expense::approve() {
    if (status != ExpenseStatus::Pending) {
        throw InvalidRestaurantDataException(
            "Only pending expenses can be approved.");
    }
    status = ExpenseStatus::Approved;
}

void Expense::reject(const std::string& reason) {
    if (status != ExpenseStatus::Pending) {
        throw InvalidRestaurantDataException(
            "Only pending expenses can be rejected.");
    }
    validateText(reason, "Rejection reason");
    rejectionReason = reason;
    status = ExpenseStatus::Rejected;
}

void Expense::markPaid() {
    if (status != ExpenseStatus::Approved) {
        throw InvalidRestaurantDataException(
            "Only approved expenses can be marked as paid.");
    }
    status = ExpenseStatus::Paid;
}

const std::string& Expense::getId() const { return id; }
const std::string& Expense::getBranchId() const { return branchId; }
const std::string& Expense::getCategory() const { return category; }
const std::string& Expense::getDescription() const { return description; }
const std::string& Expense::getDate() const { return date; }
const std::string& Expense::getRejectionReason() const {
    return rejectionReason;
}
double Expense::getAmount() const { return amount; }
ExpenseStatus Expense::getStatus() const { return status; }
