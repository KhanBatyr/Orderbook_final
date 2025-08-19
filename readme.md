# Orderbook Project

## Overview
This project implements a simple order book system in C++. It provides the core functionality for managing buy and sell orders, matching trades, and maintaining the state of an order book.

## Features
- Add, modify, and cancel orders
- Match buy and sell orders
- Track trades and order book state
- One assumption however was that market orders can be converted to limit orders at the best price at the time. This implementation is not completely correct, but might be useful if traders don't want to buy at a much worse price later. A potential improvement can be making the market orders more dynamic, to update their price after each new order was added (i.e. the market changes).

## File Structure
- `main.cpp`: Entry point of the application. Handles user interaction and runs the order book logic and tests.
- `Order.h` / `Order.cpp`: Defines the `Order` class, representing individual buy/sell orders.
- `Orderbook.h` / `Orderbook.cpp`: Implements the `Orderbook` class, which manages the collection of orders and matching logic.
- `Trade.h` / `Trade.cpp`: Defines the `Trade` class, representing completed trades.
- `Makefile`: Build instructions for compiling the project.
- `orderbook`: The compiled executable.
