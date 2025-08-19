#include "Order.h"
#include "Trade.h"
#include "Orderbook.h"
#include <iostream>

int main()
{
    Orderbook orderbook;
    
    std::cout << "========================================" << std::endl;
    std::cout << "        ORDERBOOK TESTS    " << std::endl;
    std::cout << "========================================" << std::endl;

    // ===== TEST 1: Setting up initial orderbook with many orders =====
    std::cout << "\n===== TEST 1: BUILDING ORDERBOOK WITH MANY ORDERS =====" << std::endl;
    
    // Add 8+ limit orders to create a rich orderbook
    Order order1(1, Side::Buy, 95, 100, OrderType::LIMIT);   // Buy at 95
    Order order2(2, Side::Buy, 90, 75, OrderType::LIMIT);    // Buy at 90
    Order order3(3, Side::Buy, 85, 50, OrderType::LIMIT);    // Buy at 85
    Order order4(4, Side::Sell, 105, 80, OrderType::LIMIT);  // Sell at 105
    Order order5(5, Side::Sell, 110, 60, OrderType::LIMIT);  // Sell at 110
    Order order6(6, Side::Sell, 115, 40, OrderType::LIMIT);  // Sell at 115
    Order order7(7, Side::Buy, 92, 30, OrderType::LIMIT);    // Buy at 92
    Order order8(8, Side::Sell, 108, 25, OrderType::LIMIT);  // Sell at 108
    Order order9(9, Side::Buy, 88, 45, OrderType::LIMIT);    // Buy at 88
    Order order10(10, Side::Sell, 112, 35, OrderType::LIMIT); // Sell at 112

    orderbook.AddOrder(order1);
    orderbook.AddOrder(order2);
    orderbook.AddOrder(order3);
    orderbook.AddOrder(order4);
    orderbook.AddOrder(order5);
    orderbook.AddOrder(order6);
    orderbook.AddOrder(order7);
    orderbook.AddOrder(order8);
    orderbook.AddOrder(order9);
    orderbook.AddOrder(order10);

    std::cout << "\nInitial orderbook state with " << (5 + 5) << " orders:" << std::endl;
    orderbook.PrintOrderbook();

    // ===== TEST 2: FOK Order Tests =====
    std::cout << "\n===== TEST 2: FILL-OR-KILL (FOK) ORDER TESTS =====" << std::endl;

    // Test 2a: Unsuccessful FOK - order too large to be completely filled
    std::cout << "\n--- Test 2a: FOK order that CANNOT be filled (too large) ---" << std::endl;
    Order fok_fail(11, Side::Buy, 110, 200, OrderType::FILL_OR_KILL); // Want 200, but only ~145 available at <=110
    std::cout << "Attempting to add FOK buy order for 200 shares at price 110..." << std::endl;
    orderbook.AddOrder(fok_fail);

    // Test 2b: Successful FOK - order can be completely filled
    std::cout << "\n--- Test 2b: FOK order that CAN be filled successfully ---" << std::endl;
    Order fok_success(12, Side::Buy, 110, 80, OrderType::FILL_OR_KILL); // Want 80, can be filled from sell order at 105
    std::cout << "Attempting to add FOK buy order for 80 shares at price 110..." << std::endl;
    orderbook.AddOrder(fok_success);

    // Test 2c: FOK sell order test
    std::cout << "\n--- Test 2c: FOK sell order test ---" << std::endl;
    Order fok_sell(13, Side::Sell, 90, 50, OrderType::FILL_OR_KILL); // Sell 50 at 90, should match with buy at 95
    std::cout << "Attempting to add FOK sell order for 50 shares at price 90..." << std::endl;
    orderbook.AddOrder(fok_sell);

    // ===== TEST 3: FAK Order Tests =====
    std::cout << "\n===== TEST 3: FILL-AND-KILL (FAK) ORDER TESTS =====" << std::endl;

    // Test 3a: FAK order with partial fill
    std::cout << "\n--- Test 3a: FAK order with partial fill ---" << std::endl;
    Order fak_partial(14, Side::Buy, 110, 150, OrderType::FILL_AND_KILL); // Want 150, but limited availability
    std::cout << "Attempting to add FAK buy order for 150 shares at price 110..." << std::endl;
    orderbook.AddOrder(fak_partial);

    // Test 3b: FAK order that gets completely filled
    std::cout << "\n--- Test 3b: FAK order that gets completely filled ---" << std::endl;
    Order fak_complete(15, Side::Sell, 85, 40, OrderType::FILL_AND_KILL); // Sell 40 at 85
    std::cout << "Attempting to add FAK sell order for 40 shares at price 85..." << std::endl;
    orderbook.AddOrder(fak_complete);

    // ===== TEST 4: Market Order Tests =====
    std::cout << "\n===== TEST 4: MARKET ORDER TESTS =====" << std::endl;

    // Test 4a: Market buy order
    std::cout << "\n--- Test 4a: Market buy order ---" << std::endl;
    Order market_buy(16, Side::Buy, 0, 30, OrderType::MARKET); // Price doesn't matter for market orders
    std::cout << "Attempting to add Market buy order for 30 shares..." << std::endl;
    orderbook.AddOrder(market_buy);

    // Test 4b: Market sell order
    std::cout << "\n--- Test 4b: Market sell order ---" << std::endl;
    Order market_sell(17, Side::Sell, 0, 25, OrderType::MARKET); // Price doesn't matter for market orders
    std::cout << "Attempting to add Market sell order for 25 shares..." << std::endl;
    orderbook.AddOrder(market_sell);

    // Test 4c: Market order when no opposite side exists
    std::cout << "\n--- Test 4c: Market order with no matching orders ---" << std::endl;
    orderbook.CancelAllOrders(); // Clear the orderbook
    Order market_no_match(18, Side::Buy, 0, 50, OrderType::MARKET);
    std::cout << "Attempting to add Market buy order when orderbook is empty..." << std::endl;
    orderbook.AddOrder(market_no_match);

    // ===== TEST 5: Mixed Order Types with Complex Interactions =====
    std::cout << "\n===== TEST 5: COMPLEX MIXED ORDER SCENARIO =====" << std::endl;

    // Rebuild orderbook with some orders
    Order mix1(19, Side::Buy, 100, 50, OrderType::LIMIT);
    Order mix2(20, Side::Buy, 98, 30, OrderType::LIMIT);
    Order mix3(21, Side::Sell, 102, 40, OrderType::LIMIT);
    Order mix4(22, Side::Sell, 105, 35, OrderType::LIMIT);
    
    std::cout << "Building mixed scenario orderbook..." << std::endl;
    orderbook.AddOrder(mix1);
    orderbook.AddOrder(mix2);
    orderbook.AddOrder(mix3);
    orderbook.AddOrder(mix4);

    // Test crossing orders that should match immediately
    std::cout << "\n--- Adding crossing limit order ---" << std::endl;
    Order crossing(23, Side::Buy, 103, 60, OrderType::LIMIT); // Should match with sells at 102
    orderbook.AddOrder(crossing);

    // Test FAK with multiple partial fills
    std::cout << "\n--- FAK order with multiple potential matches ---" << std::endl;
    Order fak_multi(24, Side::Buy, 106, 80, OrderType::FILL_AND_KILL);
    orderbook.AddOrder(fak_multi);

    // ===== TEST 6: Edge Cases =====
    std::cout << "\n===== TEST 6: EDGE CASES =====" << std::endl;

    // Test 6a: Zero quantity order (should be handled by validation)
    std::cout << "\n--- Test 6a: Attempting zero quantity order ---" << std::endl;
    Order zero_qty(25, Side::Buy, 100, 0, OrderType::LIMIT);
    orderbook.AddOrder(zero_qty);

    // Test 6b: FOK that exactly matches available quantity
    std::cout << "\n--- Test 6b: FOK order that exactly matches available quantity ---" << std::endl;
    // First, let's see current state
    std::cout << "Current orderbook state:" << std::endl;
    orderbook.PrintOrderbook();

    
    // Calculate total sell quantity at or below a certain price and create exact FOK
    Order fok_exact(26, Side::Buy, 110, 35, OrderType::FILL_OR_KILL); // Adjust based on current state
    orderbook.AddOrder(fok_exact);

    // ===== FINAL STATE =====
    std::cout << "\n===== FINAL ORDERBOOK STATE =====" << std::endl;
    orderbook.PrintOrderbook();

    // ===== TESTING NEW STATISTICS AND ANALYSIS FUNCTIONS =====
    std::cout << "\n===== TESTING STATISTICS AND ANALYSIS FUNCTIONS =====" << std::endl;
    
    // Test trade history
    orderbook.PrintTradeHistory();
    
    // Test comprehensive statistics
    orderbook.PrintOrderbookStats();
    
    std::cout << "\n========================================" << std::endl;
    std::cout << "          TESTS COMPLETED               " << std::endl;
    std::cout << "========================================" << std::endl;

    return 0;
}
