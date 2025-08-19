#ifndef ORDER_H
#define ORDER_H

#include <cstdint>
#include <string>
#include <iostream>

enum class Side
{
    Buy, 
    Sell
};

enum class OrderType
{
    LIMIT,
    MARKET, 
    FILL_OR_KILL,
    FILL_AND_KILL,
};

using Price = std::uint32_t;
using Quantity = std::uint32_t;
using OrderId = std::uint32_t;

std::string OrderTypeToString(OrderType type);
std::string SideToString(Side side);

class Order
{
private:
    OrderId id_;
    Side side_;
    Price price_;
    Quantity quantity_;
    OrderType type_;

public:
    Order(OrderId id, Side side, Price price, Quantity quantity, OrderType type);
    
    OrderId GetId() const { return id_; }
    Side GetSide() const { return side_; }
    Price GetPrice() const { return price_; }
    Quantity GetQuantity() const { return quantity_; }
    OrderType GetType() const { return type_; }

    void FillOrder(Quantity filled_quantity);
};

std::string PrintOrderInfo(const Order& order);

#endif
