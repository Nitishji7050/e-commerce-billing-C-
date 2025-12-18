# E-Commerce Purchase Console App

This is a simple C++ console-based e-commerce simulation. It allows users to register, log in, view available items, add items to a cart, make purchases, and receive a receipt. All data is stored in plain text files.

## Features
- User registration and login
- View and purchase items
- Shopping cart functionality
- Inventory management
- Purchase history saved to file
- Receipt generation for each purchase

## File Structure
- `ecomerce.cpp` — Main application source code
- `users.txt` — Stores registered users
- `items.txt` — Stores available items and their quantities
- `purchases.txt` — Stores purchase history
- `<username>_receipt.txt` — Generated receipt for each purchase

## How to Run
1. Make sure you have a C++ compiler (like g++) installed.
2. Place `ecomerce.cpp` in your working directory.
3. Prepare `items.txt` with items in the format: `name price quantity` (one per line).
4. Compile the program:
   ```sh
   g++ ecomerce.cpp -o ecomerce
   ```
5. Run the program:
   ```sh
   ./ecomerce
   ```

## Example `items.txt`
```
Pen 10.5 100
Notebook 50 50
Eraser 5 200
```

## Usage
- Register a new user or log in with an existing account.
- Browse available items and add them to your cart.
- Finalize your purchase to update inventory and generate a receipt.

## License
This project is for educational purposes only.
