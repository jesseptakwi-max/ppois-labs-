# Class Reference — Initial Design Inventory

This is the planned inventory, not a claim that the classes have already
been implemented. Field and method counts will be verified against the
source code during development and corrected before submission.

## Planned domain classes

| Class | Responsibility | Related classes |
|---|---|---|
| RestaurantCompany | Owns the restaurant business | RestaurantBranch, CompanySettings |
| RestaurantBranch | Represents an operating location | RestaurantCompany, Address, DiningArea, Menu, Employee |
| Address | Stores a postal address | RestaurantBranch, Supplier, Customer |
| ContactInformation | Stores phone and email details | Customer, Supplier, Employee |
| CompanySettings | Stores company-wide configuration | RestaurantCompany, TaxConfiguration |
| TaxConfiguration | Defines tax rates and rules | CompanySettings, Invoice |
| DiningArea | Groups tables in a branch | RestaurantBranch, DiningTable |
| DiningTable | Represents a customer table | DiningArea, Reservation, SeatingAssignment |
| TableStatus | Represents table availability state | DiningTable |
| Reservation | Stores a booking | Customer, RestaurantBranch, DiningTable |
| ReservationParty | Stores reservation party details | Reservation |
| SeatingAssignment | Records customer seating | Reservation, DiningTable, Customer |
| Menu | Represents a branch menu | RestaurantBranch, MenuCategory |
| MenuCategory | Groups menu dishes | Menu, MenuDish |
| MenuDish | Represents an item offered for sale | MenuCategory, Recipe, Allergen |
| DishVariant | Represents a dish size or variation | MenuDish |
| Ingredient | Represents a food ingredient | RecipeItem, StockItem, Allergen |
| Recipe | Defines ingredients required by a dish | MenuDish, RecipeItem |
| RecipeItem | Defines an ingredient quantity in a recipe | Recipe, Ingredient |
| Allergen | Represents an allergen | Ingredient, MenuDish |
| Customer | Represents a restaurant customer | Address, ContactInformation, CustomerAccount, RestaurantOrder |
| CustomerAccount | Stores customer account information | Customer, LoyaltyAccount |
| LoyaltyAccount | Tracks loyalty points and status | Customer, LoyaltyTransaction |
| LoyaltyTransaction | Records earned or redeemed points | LoyaltyAccount, RestaurantOrder |
| RestaurantOrder | Represents a customer order | RestaurantBranch, Customer, OrderItem, Discount |
| OrderItem | Represents one ordered dish | RestaurantOrder, MenuDish, DishVariant |
| OrderStatus | Represents an order lifecycle state | RestaurantOrder |
| OrderType | Represents dine-in, takeaway or delivery | RestaurantOrder |
| Discount | Defines a discount rule | RestaurantOrder, DiscountCode |
| DiscountCode | Represents a redeemable promotion code | Discount, RestaurantOrder |
| KitchenStation | Represents a preparation station | KitchenTicket, Employee |
| KitchenTicket | Tracks kitchen work for an order | RestaurantOrder, KitchenTicketItem, KitchenStation |
| KitchenTicketItem | Tracks preparation of an order item | KitchenTicket, OrderItem |
| PreparationStep | Represents a preparation stage | KitchenTicketItem |
| StockItem | Represents inventory held by a branch | Ingredient, StockMovement, RestaurantBranch |
| StockMovement | Records inventory changes | StockItem, Employee |
| StockAlert | Represents a low-stock warning | StockItem, RestaurantBranch |
| Supplier | Represents a supplier | Address, ContactInformation, PurchaseOrder |
| PurchaseOrder | Represents an order placed with a supplier | Supplier, PurchaseOrderItem, Employee |
| PurchaseOrderItem | Represents an ingredient purchase line | PurchaseOrder, Ingredient |
| GoodsReceipt | Records received supplier goods | PurchaseOrder, GoodsReceiptItem, Employee |
| GoodsReceiptItem | Records received quantities | GoodsReceipt, Ingredient |
| Employee | Represents a restaurant worker | EmployeeRole, WorkShift, AttendanceRecord |
| EmployeeRole | Defines employee responsibilities | Employee, RestaurantBranch |
| WorkShift | Defines a scheduled work period | Employee, RestaurantBranch, AttendanceRecord |
| AttendanceRecord | Records employee attendance | Employee, WorkShift |
| LeaveRequest | Records requested employee leave | Employee |
| Payment | Records money received for an order | RestaurantOrder, PaymentMethod, Refund |
| PaymentMethod | Describes a payment method | Payment |
| Refund | Records a payment refund | Payment, RestaurantOrder |
| Invoice | Records an amount owed or paid | RestaurantOrder, TaxConfiguration, InvoiceLine |
| InvoiceLine | Represents an invoice entry | Invoice, OrderItem |
| Expense | Records a business expense | RestaurantBranch, Employee |
| DailySalesReport | Summarizes sales for a date | RestaurantBranch, RestaurantOrder |
| InventoryReport | Summarizes stock information | RestaurantBranch, StockItem |
| EmployeePerformanceReport | Summarizes employee activity | Employee, RestaurantBranch |
| CustomerFeedback | Stores customer feedback | Customer, RestaurantOrder |
| Notification | Represents an application notification | Customer, Employee |
| AuditRecord | Records important application actions | Employee, RestaurantBranch |

## Planned custom exceptions

1. RestaurantException
2. InvalidRestaurantDataException
3. BranchNotFoundException
4. TableNotAvailableException
5. ReservationNotFoundException
6. InvalidReservationException
7. MenuDishNotFoundException
8. InvalidMenuDishException
9. CustomerNotFoundException
10. InvalidOrderStateException
11. EmptyOrderException
12. InsufficientStockException
13. SupplierNotFoundException
14. EmployeeNotFoundException
15. InvalidShiftException
16. PaymentFailedException
17. RefundExceedsPaymentException
18. StorageException

The final exception hierarchy will use meaningful base classes and will
throw these exceptions from real validation and business operations.

## Counting rules

- Count actual declared data members as fields.
- Count implemented domain operations as behaviors.
- Do not count constructors, getters or setters as substantive behaviors.
- Count an association when a class uses another class as a member or
  method parameter/return type.
- Do not count repeated references as separate unique associations.
- Verify all counts from the final source tree before submission.
