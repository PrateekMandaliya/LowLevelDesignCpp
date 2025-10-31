## Strategy Design Pattern

- Encapsulate what varies and keep it separate from what remains the same.
- The solution to inheritance is not more inheritance.
- Favor composition over inheritance.
- Code to interfaces, not to implementations.
- Do not repeat yourself (DRY Principle).

## Other Applications

- Sorting client can have MergeSort, QuickSort interfaces
- MergeSort and QuickSort through inheritance can have classes like normalQuickSort, randomizedQuickSort etc.
- For a Payment System Client, we have a payNow(), which can be linked to UPI/CreditCard/NetBanking classes through a "has a" relationship
- These UPI/CreditCard systems can have their own concrete implementations
