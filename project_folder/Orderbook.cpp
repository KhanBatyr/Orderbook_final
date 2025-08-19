#include "Orderbook.h"
#include <iostream>
#include <algorithm>

bool Orderbook::CanMatch(const Order& order) const // check if the order can be matched, we add it (unless it is a market order)
{
    if (order.GetType() == OrderType::MARKET)
    {
        // Fill or Kill orders can only match if there are existing orders at the right price
        if (order.GetSide() == Side::Buy)
        {
            return !sell_orders_.empty();
        }
        else
        {
            return !buy_orders_.empty();
        }
    }
    else
    {
        if (order.GetSide() == Side::Buy)
        {
            // Buy order can match if there are sell orders at or below its price
            return !sell_orders_.empty() && 
                   order.GetPrice() >=  sell_orders_.begin()->second->GetPrice();
        }
        else
        {
            // Sell order can match if there are buy orders at or above its price
            return !buy_orders_.empty() && 
                   order.GetPrice() <= buy_orders_.begin()->second->GetPrice();
        }
    }
}

bool Orderbook::CanMatch() const // Check if there are orders that can be matched
{   
    if (buy_orders_.empty() || sell_orders_.empty())
    {
        return false;
    }
    
    // Get best buy order (highest price) and best sell order (lowest price)
    OrderPtr best_buy_order = buy_orders_.begin()->second;
    OrderPtr best_sell_order = sell_orders_.begin()->second;
    
    // Orders can match if buy price >= sell price
    return best_buy_order->GetPrice() >= best_sell_order->GetPrice();
}

OrderPtr Orderbook::GetBestOrder(Side const& side) const
{
    if (side == Side::Buy)
    {
        if (!buy_orders_.empty())
        {
            return buy_orders_.begin()->second;
        }
    }
    else if (side == Side::Sell)
    {
        if (!sell_orders_.empty())
        {
            return sell_orders_.begin()->second;
        }
    }
    return nullptr;
}

bool Orderbook::CanBeFilled(const Order& order) const
{
    Quantity available_quantity = 0;

    if (order.GetSide() == Side::Buy)
    {
        for (auto sell_it = sell_orders_.begin(); sell_it != sell_orders_.end(); sell_it++)
        {
            Price cur_price = sell_it->first;
            if (cur_price > order.GetPrice())
            {
                break; // Stop if sell price is too high for limit buy order
            }
            available_quantity += sell_it->second->GetQuantity();
            if (available_quantity >= order.GetQuantity())
            {
                return true;
            }
        }
    }
    else if (order.GetSide() == Side::Sell)
    {
        for (auto buy_it = buy_orders_.begin(); buy_it != buy_orders_.end(); buy_it++)
        {
            Price cur_price = buy_it->first;
            if (cur_price < order.GetPrice())
            {
                break; // Stop if buy price is too low for limit sell order
            }
            available_quantity += buy_it->second->GetQuantity();
            if (available_quantity >= order.GetQuantity())
            {
                return true;
            }
        }
    }
    return false;
}

bool Orderbook::CanBeAdded(const Order& order) const
{
    if (order.GetQuantity() == 0)
    {
        std::cout << "ERROR: Cannot add order with zero quantity - " << PrintOrderInfo(order) << std::endl;
        return false; // Cannot add an order with zero quantity
    }
    if (order.GetId() < 0)
    {
        std::cout << "ERROR: Cannot add order with invalid ID - " << PrintOrderInfo(order) << std::endl;
        return false; // Cannot add an order with invalid ID
    }
    else if (order_map_.find(order.GetId()) != order_map_.end())
    {
        std::cout << "ERROR: Cannot add order with duplicate ID - " << PrintOrderInfo(order) << std::endl;
        return false; // Cannot add an order with duplicate ID
    }

    if (order.GetType() == OrderType::MARKET || order.GetType() == OrderType::FILL_AND_KILL)
    {
        return CanMatch(order);
    }
    else if (order.GetType() == OrderType::FILL_OR_KILL)
    {
        return CanMatch(order) && CanBeFilled(order);
    }
    else // Limit order can always be added
    {
        return true;
    }
}

void Orderbook::AddOrder(const Order& order)
{
    if (CanBeAdded(order))
    {
        // If market order, convert it to limit order with the best price
        OrderPtr orderptr;
        if (order.GetType() == OrderType::MARKET)
        {
            if (order.GetSide() == Side::Buy)
            {
                if (!sell_orders_.empty())
                {
                    orderptr = std::make_shared<Order>(order.GetId(), order.GetSide(), sell_orders_.begin()->second->GetPrice(), order.GetQuantity(), OrderType::LIMIT);
                }
            }
            else if (order.GetSide() == Side::Sell)
            {
                if (!buy_orders_.empty())
                {
                    orderptr = std::make_shared<Order>(order.GetId(), order.GetSide(), buy_orders_.begin()->second->GetPrice(), order.GetQuantity(), OrderType::LIMIT);
                }
            }
        }
        else // for other order types, just create a new order pointer
        {
            orderptr = std::make_shared<Order>(order);
        }

        order_map_[orderptr->GetId()] = orderptr;
    
        if (order.GetSide() == Side::Buy)
        {
            buy_orders_.emplace(orderptr->GetPrice(), orderptr);
            std::cout << "Added buy " << OrderTypeToString(orderptr->GetType()) << " order: " << orderptr->GetId() << " at price: " << orderptr->GetPrice() << std::endl;
        }
        else if (order.GetSide() == Side::Sell)
        {
            sell_orders_.emplace(orderptr->GetPrice(), orderptr);
            std::cout << "Added sell " << OrderTypeToString(orderptr->GetType()) << " order: " << orderptr->GetId() << " at price: " << orderptr->GetPrice() << std::endl;
        }
        else
        {
            std::cout << "ERROR: Invalid order side for order " << PrintOrderInfo(*orderptr) << std::endl;
            return;
        }
    }
    else
    {
        std::cout << "ERROR: order cannot be added - " << PrintOrderInfo(order) << std::endl;
    }

    MatchOrders();  // Attempt to match after adding the order
    PrintOrderbook();
    return;  // Print the state of the orderbook after adding the order
}

Trades Orderbook::MatchOrders()
{
    Trades curr_trades;
    
    while (CanMatch())
    {
        auto buy_it = buy_orders_.begin();
        auto sell_it = sell_orders_.begin();

        OrderPtr buy_order = buy_it->second;
        OrderPtr sell_order = sell_it->second;
        
        // Determine trade price
        Price trade_price = sell_order->GetPrice();
        
        // Determine trade quantity (minimum of both orders)
        Quantity trade_quantity = std::min(buy_order->GetQuantity(), sell_order->GetQuantity());
        
        // Execute the trade
        buy_order->FillOrder(trade_quantity);
        sell_order->FillOrder(trade_quantity);
        
        Trade trade(buy_order->GetId(), sell_order->GetId(), trade_price, trade_quantity);
        trades_.push_back(trade);
        curr_trades.push_back(trade);
        
        std::cout << "Trade executed: Buy Order " << buy_order->GetId() 
             << " <-> Sell Order " << sell_order->GetId()
             << " | Price: " << trade_price 
             << " | Quantity: " << trade_quantity << std::endl;

        
                // Track which orders need to be removed
        bool remove_buy_order = false;
        bool remove_sell_order = false;


        // Remove completely filled orders
        if (buy_order->GetQuantity() == 0)
        {
            std::cout << "Buy order " << buy_order->GetId() << " (" << OrderTypeToString(buy_order->GetType()) << ") is fully filled." << std::endl;
            remove_buy_order = true;
        }

        if (sell_order->GetQuantity() == 0)
        {
            std::cout << "Sell order " << sell_order->GetId() << " (" << OrderTypeToString(sell_order->GetType()) << ") is fully filled." << std::endl;
            remove_sell_order = true;
        }
        
        // Handle FILL_AND_KILL orders - remove after any fill if not completely filled
        if (buy_order->GetType() == OrderType::FILL_AND_KILL && buy_order->GetQuantity() > 0)
        {
            std::cout << "Buy order " << buy_order->GetId() << " (FILL_AND_KILL) partially filled and removed." << std::endl;
            remove_buy_order = true;
        }
        
        if (sell_order->GetType() == OrderType::FILL_AND_KILL && sell_order->GetQuantity() > 0)
        {
            std::cout << "Sell order " << sell_order->GetId() << " (FILL_AND_KILL) partially filled and removed." << std::endl;
            remove_sell_order = true;
        }

        // Finally, remove orders from data structures
        if (remove_buy_order)
        {
            buy_orders_.erase(buy_it);
            order_map_.erase(buy_order->GetId());
        }
        
        if (remove_sell_order)
        {
            sell_orders_.erase(sell_it);
            order_map_.erase(sell_order->GetId());
        }
    }

    return curr_trades;
}

void Orderbook::CancelOrder(const OrderId& order_id)
{
    auto it = order_map_.find(order_id);
    if (it == order_map_.end())
    {
        std::cout << "No order with id " << order_id << " in the orderbook. Cannot cancel non-existent order." << std::endl;
    }
    else 
    {
        OrderPtr order_ptr = it->second;
        
        if (order_ptr->GetSide() == Side::Buy)
        {
            // Find the specific order in the multimap, not just any order at this price
            auto range = buy_orders_.equal_range(order_ptr->GetPrice());
            for (auto i = range.first; i != range.second; ++i) 
            {
                if (i->second == order_ptr)  // Compare the actual order pointer
                {
                    buy_orders_.erase(i);
                    break;
                }
            }
            std::cout << "Cancelled buy order: " << PrintOrderInfo(*order_ptr) << std::endl;
        }
        else if (order_ptr->GetSide() == Side::Sell)
        {
            // Same logic for sell orders
            auto range = sell_orders_.equal_range(order_ptr->GetPrice());
            for (auto i = range.first; i != range.second; ++i) 
            {
                if (i->second == order_ptr)  // Compare the actual order pointer
                {
                    sell_orders_.erase(i);
                    break;
                }
            }
            std::cout << "Cancelled sell order: " << PrintOrderInfo(*order_ptr) << std::endl;
        }          
        order_map_.erase(it);
    }
}

void Orderbook::ModifyOrder(const OrderId& old_order_id, const Order& new_order)
{
    OrderPtr old_order_ptr = order_map_.find(old_order_id) != order_map_.end() ? order_map_[old_order_id] : nullptr;
    if (!old_order_ptr)
    {
        std::cout << "No order with id " << old_order_id << " in the orderbook. Cannot modify non-existent order." << std::endl;
        return;
    }
    else
    {
        if (new_order.GetType() != old_order_ptr->GetType() || new_order.GetSide() != old_order_ptr->GetSide())
        {
            std::cout << "Cannot modify order with id " << old_order_id << " to a different type or side." << std::endl;
            return;
        }
        
        if (CanBeAdded(new_order))
        {
            CancelOrder(old_order_id); // Remove the old order
            std::cout << "Modified order with id " << old_order_id << " to new order " << PrintOrderInfo(new_order) << std::endl;
            AddOrder(new_order); // Add the new order
        }
        else
        {
            std::cout << "Cannot modify order with id " << old_order_id << ", as the new order cannot be added." << std::endl;
        }
    }
}

void Orderbook::PrintOrderbook() const 
{
    std::cout << "\n=== ORDERBOOK STATE ===" << std::endl;
    std::cout << "BUY ORDERS (" << buy_orders_.size() << "):" << std::endl;
    for (const auto& it: buy_orders_) {
        const auto& orderptr = it.second;
        std::cout << "  " << PrintOrderInfo(*orderptr) << std::endl;
    }
    
    std::cout << "SELL ORDERS (" << sell_orders_.size() << "):" << std::endl;
    for (const auto& it: sell_orders_) {
        const auto& orderptr = it.second;
        std::cout << "  " << PrintOrderInfo(*orderptr) << std::endl;
    }
    std::cout << "======================= \n" << std::endl;
}

void Orderbook::CancelAllOrders()
{
    buy_orders_.clear();
    sell_orders_.clear();
    order_map_.clear();
    trades_.clear();
    
    std::cout << "All orders have been cancelled." << std::endl;
}

const std::vector<Trade>& Orderbook::GetTradeHistory() const
{
    return trades_;
}

void Orderbook::PrintTradeHistory() const
{
    std::cout << "\n TRADE HISTORY " << std::endl;
    if (trades_.empty())
    {
        std::cout << "No trades executed yet." << std::endl;
    }
    else
    {
        std::cout << "Total trades executed: " << trades_.size() << std::endl;
        for (size_t i = 0; i < trades_.size(); ++i)
        {
            const auto& trade = trades_[i];
            std::cout << "Trade " << (i + 1) << ": Buy Order " << trade.buy_order_id_
                 << " <-> Sell Order " << trade.sell_order_id_
                 << " | Price: " << trade.price_
                 << " | Quantity: " << trade.quantity_ << std::endl;
        }
    }
}

Quantity Orderbook::GetTotalVolume() const
{
    Quantity total = 0;
    for (const auto& trade : trades_)
    {
        total += trade.quantity_;
    }
    return total;
}

Price Orderbook::GetLastTradePrice() const
{
    return trades_.empty() ? 0 : trades_.back().price_;
}

int Orderbook::GetBidAskSpread() const
{
    if (buy_orders_.empty() || sell_orders_.empty()) return -1;
    
    Price best_bid = buy_orders_.begin()->first;
    Price best_ask = sell_orders_.begin()->first;
    
    return static_cast<int>(best_ask - best_bid);
}

std::pair<Quantity, Quantity> Orderbook::GetLiquidity() const
{
    Quantity buy_liquidity = 0, sell_liquidity = 0;
    
    for (const auto& order : buy_orders_)
    {
        buy_liquidity += order.second->GetQuantity();
    }
    
    for (const auto& order : sell_orders_)
    {
        sell_liquidity += order.second->GetQuantity();
    }
    
    return {buy_liquidity, sell_liquidity};
}

void Orderbook::PrintOrderbookStats() const
{
    std::cout << "\n ORDERBOOK STATS " << std::endl;
    
    std::cout << "Total active orders: " << (buy_orders_.size() + sell_orders_.size()) << std::endl;
    std::cout << "Buy orders: " << buy_orders_.size() << " | Sell orders: " << sell_orders_.size() << std::endl;
    
    auto liquidity = GetLiquidity();
    std::cout << "Buy-side liquidity: " << liquidity.first << " shares" << std::endl;
    std::cout << "Sell-side liquidity: " << liquidity.second << " shares" << std::endl;
    
    int spread = GetBidAskSpread();
    if (spread >= 0)
    {
        std::cout << "Bid-Ask spread: " << spread << std::endl;
        std::cout << "Best bid: " << buy_orders_.begin()->first << std::endl;
        std::cout << "Best ask: " << sell_orders_.begin()->first << std::endl;
    }
    else
    {
        std::cout << "No bid-ask spread (missing buy or sell orders)" << std::endl;
    }
    
    std::cout << "\n TRADE STATS" << std::endl;
    std::cout << "Total trades executed: " << trades_.size() << std::endl;
    std::cout << "Total volume traded: " << GetTotalVolume() << " shares" << std::endl;
    
    if (!trades_.empty())
    {
        std::cout << "Last trade price: " << GetLastTradePrice() << std::endl;
    }
}
