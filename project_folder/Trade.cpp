#include "Trade.h"

Trade::Trade(OrderId buy_order_id, OrderId sell_order_id, Price price, Quantity quantity)
    : buy_order_id_(buy_order_id), sell_order_id_(sell_order_id), price_(price), quantity_(quantity) {}
