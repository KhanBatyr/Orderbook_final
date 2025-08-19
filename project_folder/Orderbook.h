#ifndef ORDERBOOK_H
#define ORDERBOOK_H

#include "Order.h"
#include "Trade.h"
#include <memory>
#include <unordered_map>
#include <map>
#include <vector>

using OrderPtr = std::shared_ptr<Order>;
using OrderIds = std::vector<OrderId>;

class Orderbook
{
private:
    std::unordered_map<OrderId, OrderPtr> order_map_;
    std::vector<Trade> trades_;
    std::multimap<Price, OrderPtr, std::greater<Price>> buy_orders_;
    std::multimap<Price, OrderPtr, std::less<Price>> sell_orders_;

public:
    // Order matching functions
    bool CanMatch(const Order& order) const;
    bool CanMatch() const;
    bool CanBeFilled(const Order& order) const;
    bool CanBeAdded(const Order& order) const;

    // Order management
    void AddOrder(const Order& order);
    void CancelOrder(const OrderId& order_id);
    void ModifyOrder(const OrderId& old_order_id, const Order& new_order);
    void CancelAllOrders();

    // Order execution
    Trades MatchOrders();

    // Utility functions
    OrderPtr GetBestOrder(Side const& side) const;
    void PrintOrderbook() const;

    // Statistics and analysis
    const std::vector<Trade>& GetTradeHistory() const;
    void PrintTradeHistory() const;
    Quantity GetTotalVolume() const;
    Price GetLastTradePrice() const;
    int GetBidAskSpread() const;
    std::pair<Quantity, Quantity> GetLiquidity() const;
    void PrintOrderbookStats() const;
};

#endif // ORDERBOOK_H
