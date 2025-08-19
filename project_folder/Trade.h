#ifndef TRADE_H
#define TRADE_H

#include "Order.h"
#include <vector>

struct Trade
{
    OrderId buy_order_id_;
    OrderId sell_order_id_;
    Price price_;
    Quantity quantity_;

    Trade(OrderId buy_order_id, OrderId sell_order_id, Price price, Quantity quantity);
};

using Trades = std::vector<Trade>;

#endif // TRADE_H
