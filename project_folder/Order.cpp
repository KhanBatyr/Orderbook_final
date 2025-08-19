#include "Order.h"

std::string OrderTypeToString(OrderType type) {
    switch (type) {
        case OrderType::LIMIT: return "LIMIT";
        case OrderType::MARKET: return "MARKET";
        case OrderType::FILL_OR_KILL: return "FILL_OR_KILL";
        case OrderType::FILL_AND_KILL: return "FILL_AND_KILL";
        default: return "UNKNOWN";
    }
}

std::string SideToString(Side side) {
    switch (side) {
        case Side::Buy: return "BUY";
        case Side::Sell: return "SELL";
        default: return "UNKNOWN";
    }
}

Order::Order(OrderId id, Side side, Price price, Quantity quantity, OrderType type)
    : id_(id), side_(side), price_(price), quantity_(quantity), type_(type) {}

void Order::FillOrder(Quantity filled_quantity)
{
    if (filled_quantity > quantity_)
    {
        std::cout << "ERROR: Filled quantity (" << filled_quantity 
                 << ") cannot be greater than order quantity (" << quantity_ << ") for order " 
                 << "ID: " << id_ << " | Side: " << SideToString(side_)
                 << " | Type: " << OrderTypeToString(type_) << " | Price: " << price_ << " | Qty: " << quantity_ << std::endl;
        return;
    }
    quantity_ -= filled_quantity;
}

std::string PrintOrderInfo(const Order& order) {
    return "ID: " + std::to_string(order.GetId()) + " | Side: " + SideToString(order.GetSide()) + 
           " | Type: " + OrderTypeToString(order.GetType()) + " | Price: " + std::to_string(order.GetPrice()) + 
           " | Qty: " + std::to_string(order.GetQuantity());
}
