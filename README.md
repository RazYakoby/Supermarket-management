# Supermarket Management System

A modular C console application for managing a supermarket's inventory, registered customers, shopping carts, and checkout/cancellation workflows, with a focus on explicit memory ownership and defensive input validation.

## Overview

The system models a supermarket around decoupled C modules:
- **Market & Inventory (`Supermarket`)**: Manages the store name, dynamic product catalog, customer registry, shopping sessions, cart checkout/cancellation, and one-way teardown.
- **Products (`Product`)**: Handles product creation, barcode generation (`SH`, `FZ`, `FR`, `FV` + 5-digit code), pricing, stock counts, and expiration date generation.
- **Customers (`Customer`)**: Stores normalized customer names, validated IDs, and an optional shopping cart pointer.
- **Shopping Cart & Items (`ShoppingCart`, `ShoppingItem`)**: Tracks cart items, aggregates duplicate barcodes, computes totals, and supports payment or stock restoration on cancel.
- **Dates & Utilities (`Date`, `General`)**: Provides date validation (including leap years), `myGets` line/buffer handling, safe string duplication, and validated numeric prompts.

## Project Structure

```text
Supermarket-management/
├── Supermarket.h / Supermarket.c
├── Product.h / Product.c
├── Customer.h / Customer.c
├── ShoppingCart.h / ShoppingCart.c
├── ShoppingItem.h / ShoppingItem.c
├── Date.h / Date.c
├── General.h / General.c
└── main.c
