#include <catch2/catch_test_macros.hpp>

#include "entities/FinancialEntities.h"
#include "exceptions/RestaurantExceptions.h"

TEST_CASE("Payment validates identifying information and amount") {
    REQUIRE_THROWS_AS(Payment("", "BR1", 20.0, PaymentMethod::Cash),
                      InvalidRestaurantDataException);
    REQUIRE_THROWS_AS(Payment("ORD1", "BR1", 0.0, PaymentMethod::Cash),
                      InvalidRestaurantDataException);
}

TEST_CASE("Payment follows authorization and completion lifecycle") {
    Payment payment("ORD1", "BR1", 50.0, PaymentMethod::Card);
    REQUIRE(payment.getStatus() == PaymentStatus::Pending);
    REQUIRE_THROWS_AS(payment.complete(), PaymentFailedException);
    payment.authorize();
    REQUIRE(payment.getStatus() == PaymentStatus::Authorized);
    payment.complete();
    REQUIRE(payment.getStatus() == PaymentStatus::Completed);
    REQUIRE(payment.isSuccessful());
    REQUIRE(payment.getTransactions().size() == 2);
}

TEST_CASE("Payment can fail before completion") {
    Payment payment("ORD1", "BR1", 50.0, PaymentMethod::Cash);
    payment.fail("Terminal unavailable");
    REQUIRE(payment.getStatus() == PaymentStatus::Failed);
    REQUIRE_FALSE(payment.isSuccessful());
    REQUIRE(payment.getTransactions().size() == 1);
}

TEST_CASE("Payment supports partial and full refunds") {
    Payment payment("ORD1", "BR1", 100.0, PaymentMethod::Card);
    payment.authorize();
    payment.complete();
    payment.recordRefund(30.0, "Incorrect item");
    REQUIRE(payment.getStatus() == PaymentStatus::PartiallyRefunded);
    REQUIRE(payment.getRefundedAmount() == 30.0);
    REQUIRE(payment.getRemainingRefundableAmount() == 70.0);
    payment.recordRefund(70.0, "Order cancelled");
    REQUIRE(payment.getStatus() == PaymentStatus::Refunded);
    REQUIRE(payment.getRemainingRefundableAmount() == 0.0);
}

TEST_CASE("Payment rejects refunds above remaining amount") {
    Payment payment("ORD1", "BR1", 50.0, PaymentMethod::Card);
    payment.authorize();
    payment.complete();
    REQUIRE_THROWS_AS(payment.recordRefund(51.0, "Excess"),
                      RefundExceedsPaymentException);
}

TEST_CASE("Invoice item calculates subtotal") {
    InvoiceItem item("Soup", 3, 4.50);
    REQUIRE(item.calculateSubtotal() == 13.50);
    REQUIRE_THROWS_AS(InvoiceItem("Soup", 0, 4.50),
                      InvalidRestaurantDataException);
}

TEST_CASE("Invoice calculates subtotal, tax and total") {
    Recipe financialTestRecipe62("Soup recipe");
    MenuDish dish("Soup", "Vegetable soup", "CAT-000001", 10.0, financialTestRecipe62);
    Order order("CUS1", "BR1");
    order.addItem(dish, 2);
    Invoice invoice(order, 0.10);
    REQUIRE(invoice.calculateSubtotal() == 20.0);
    REQUIRE(invoice.calculateTax() == 2.0);
    REQUIRE(invoice.calculateTotal() == 22.0);
    REQUIRE(invoice.getItems().size() == 1);
    REQUIRE(invoice.getStatus() == InvoiceStatus::Issued);
}

TEST_CASE("Invoice accepts partial payments and becomes paid") {
    Recipe financialTestRecipe74("Soup recipe");
    MenuDish dish("Soup", "Vegetable soup", "CAT-000001", 20.0, financialTestRecipe74);
    Order order("CUS1", "BR1");
    order.addItem(dish, 2);
    Invoice invoice(order);
    invoice.recordPayment(15.0);
    REQUIRE(invoice.getStatus() == InvoiceStatus::PartiallyPaid);
    REQUIRE(invoice.getOutstandingBalance() == 25.0);
    invoice.recordPayment(25.0);
    REQUIRE(invoice.isPaid());
    REQUIRE(invoice.getStatus() == InvoiceStatus::Paid);
    REQUIRE(invoice.getOutstandingBalance() == 0.0);
}

TEST_CASE("Invoice prevents overpayment and cancellation after payment") {
    Recipe financialTestRecipe88("Soup recipe");
    MenuDish dish("Soup", "Vegetable soup", "CAT-000001", 10.0, financialTestRecipe88);
    Order order("CUS1", "BR1");
    order.addItem(dish, 1);
    Invoice invoice(order);
    REQUIRE_THROWS_AS(invoice.recordPayment(11.0), PaymentFailedException);
    invoice.recordPayment(5.0);
    REQUIRE_THROWS_AS(invoice.cancel(), InvalidRestaurantDataException);
}

TEST_CASE("Invoice rejects invalid tax rates and cancelled orders") {
    Recipe financialTestRecipe98("Soup recipe");
    MenuDish dish("Soup", "Vegetable soup", "CAT-000001", 10.0, financialTestRecipe98);
    Order order("CUS1", "BR1");
    order.addItem(dish, 1);
    REQUIRE_THROWS_AS(Invoice(order, 1.5), InvalidRestaurantDataException);
    Order cancelledOrder("CUS1", "BR1");
    cancelledOrder.addItem(dish, 1);
    cancelledOrder.cancel();
    REQUIRE_THROWS_AS(Invoice(cancelledOrder), InvalidRestaurantDataException);
}

TEST_CASE("Refund processes and updates original payment") {
    Payment payment("ORD1", "BR1", 80.0, PaymentMethod::Card);
    payment.authorize();
    payment.complete();
    Refund refund(payment, 25.0, "Customer request");
    REQUIRE(refund.getStatus() == RefundStatus::Pending);
    REQUIRE(refund.getPaymentId() == payment.getId());
    refund.process();
    REQUIRE(refund.getStatus() == RefundStatus::Processed);
    REQUIRE(payment.getRefundedAmount() == 25.0);
}

TEST_CASE("Refund can be rejected without changing payment") {
    Payment payment("ORD1", "BR1", 80.0, PaymentMethod::Card);
    payment.authorize();
    payment.complete();
    Refund refund(payment, 25.0, "Customer request");
    refund.reject("Outside refund policy");
    REQUIRE(refund.getStatus() == RefundStatus::Rejected);
    REQUIRE(refund.getRejectionReason() == "Outside refund policy");
    REQUIRE(payment.getRefundedAmount() == 0.0);
}

TEST_CASE("Refund rejects amounts above refundable balance") {
    Payment payment("ORD1", "BR1", 20.0, PaymentMethod::Card);
    payment.authorize();
    payment.complete();
    REQUIRE_THROWS_AS(Refund(payment, 21.0, "Excess"),
                      RefundExceedsPaymentException);
}

TEST_CASE("Expense follows approval and payment lifecycle") {
    Expense expense("BR1", "Utilities", "Electricity bill",
                    250.0, "2026-12-01");
    REQUIRE(expense.getStatus() == ExpenseStatus::Pending);
    REQUIRE_THROWS_AS(expense.markPaid(), InvalidRestaurantDataException);
    expense.approve();
    REQUIRE(expense.getStatus() == ExpenseStatus::Approved);
    expense.markPaid();
    REQUIRE(expense.getStatus() == ExpenseStatus::Paid);
}

TEST_CASE("Expense can be rejected") {
    Expense expense("BR1", "Supplies", "Extra supplies",
                    100.0, "2026-12-01");
    expense.reject("Not within budget");
    REQUIRE(expense.getStatus() == ExpenseStatus::Rejected);
    REQUIRE(expense.getRejectionReason() == "Not within budget");
    REQUIRE_THROWS_AS(expense.approve(), InvalidRestaurantDataException);
}

TEST_CASE("Expense rejects invalid values and dates") {
    REQUIRE_THROWS_AS(
        Expense("BR1", "Utilities", "Electricity", -10.0, "2026-12-01"),
        InvalidRestaurantDataException);
    REQUIRE_THROWS_AS(
        Expense("BR1", "Utilities", "Electricity", 10.0, "not-a-date"),
        InvalidRestaurantDataException);
}
