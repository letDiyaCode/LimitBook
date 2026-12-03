
#include <gtest/gtest.h>
#include "matchingEngine.h"

#include <stdexcept>

TEST(MatchingEngineTest, FullyMatchesOrders) {
    MatchingEngine engine;

    Order sell_order(1, "AAPL", OrderSide::SELL, 105, 5, 1);
    Order buy_order(2, "AAPL", OrderSide::BUY, 110, 5, 2);

    engine.submit_order(sell_order);
    Order result = engine.submit_order(buy_order);

    EXPECT_EQ(result.get_status(), OrderStatus::FILLED);
    EXPECT_EQ(result.get_filled_quantity(), 5);
    EXPECT_EQ(result.get_remaining_quantity(), 0);

    EXPECT_TRUE(engine.get_order_book().empty());
}

TEST(MatchingEngineTest, PartiallyMatchesOrders) {
    MatchingEngine engine;

    Order sell_order(1, "AAPL", OrderSide::SELL, 105, 5, 1);
    Order buy_order(2, "AAPL", OrderSide::BUY, 110, 8, 2);

    engine.submit_order(sell_order);
    Order result = engine.submit_order(buy_order);

    EXPECT_EQ(result.get_filled_quantity(), 5);
    EXPECT_EQ(result.get_remaining_quantity(), 3);
    EXPECT_EQ(result.get_status(), OrderStatus::PARTIALLY_FILLED);

    Order* remaining_order =
        engine.get_order_book().find_order(2);

    ASSERT_NE(remaining_order, nullptr);
    EXPECT_EQ(remaining_order->get_remaining_quantity(), 3);
}

TEST(MatchingEngineTest, DoesNotMatchWhenPricesDoNotCross) {
    MatchingEngine engine;

    Order sell_order(1, "AAPL", OrderSide::SELL, 105, 5, 1);
    Order buy_order(2, "AAPL", OrderSide::BUY, 100, 5, 2);

    engine.submit_order(sell_order);
    Order result = engine.submit_order(buy_order);

    EXPECT_EQ(result.get_filled_quantity(), 0);
    EXPECT_EQ(result.get_remaining_quantity(), 5);
    EXPECT_EQ(result.get_status(), OrderStatus::OPEN);

    EXPECT_EQ(engine.get_order_book().size(), 2);
}

TEST(MatchingEngineTest, MatchesMultipleRestingOrders) {
    MatchingEngine engine;

    Order sell1(1, "AAPL", OrderSide::SELL, 105, 5, 1);
    Order sell2(2, "AAPL", OrderSide::SELL, 108, 10, 2);
    Order buy(3, "AAPL", OrderSide::BUY, 110, 8, 3);

    engine.submit_order(sell1);
    engine.submit_order(sell2);

    Order result = engine.submit_order(buy);

    EXPECT_EQ(result.get_status(), OrderStatus::FILLED);
    EXPECT_EQ(result.get_filled_quantity(), 8);

    Order* remaining_sell =
        engine.get_order_book().find_order(2);

    ASSERT_NE(remaining_sell, nullptr);
    EXPECT_EQ(remaining_sell->get_remaining_quantity(), 7);

    EXPECT_EQ(engine.get_order_book().size(), 1);
}

TEST(MatchingEngineTest, MaintainsFIFOAtSamePrice) {
    MatchingEngine engine;

    Order sell1(1, "AAPL", OrderSide::SELL, 105, 3, 1);
    Order sell2(2, "AAPL", OrderSide::SELL, 105, 4, 2);
    Order buy(3, "AAPL", OrderSide::BUY, 105, 4, 3);

    engine.submit_order(sell1);
    engine.submit_order(sell2);

    Order result = engine.submit_order(buy);

    EXPECT_EQ(result.get_status(), OrderStatus::FILLED);

    EXPECT_EQ(engine.get_order_book().find_order(1), nullptr);

    Order* remaining_sell =
        engine.get_order_book().find_order(2);

    ASSERT_NE(remaining_sell, nullptr);
    EXPECT_EQ(remaining_sell->get_remaining_quantity(), 3);
}

TEST(MatchingEngineTest, MatchesIncomingSellAgainstBuyOrders) {
    MatchingEngine engine;

    Order buy_order(1, "AAPL", OrderSide::BUY, 110, 5, 1);
    Order sell_order(2, "AAPL", OrderSide::SELL, 105, 5, 2);

    engine.submit_order(buy_order);
    Order result = engine.submit_order(sell_order);

    EXPECT_EQ(result.get_status(), OrderStatus::FILLED);
    EXPECT_EQ(result.get_filled_quantity(), 5);

    EXPECT_TRUE(engine.get_order_book().empty());
}

TEST(MatchingEngineTest, RejectsDifferentSymbols) {
    MatchingEngine engine;

    Order sell_order(1, "AAPL", OrderSide::SELL, 105, 5, 1);
    Order buy_order(2, "MSFT", OrderSide::BUY, 110, 5, 2);

    engine.submit_order(sell_order);

    EXPECT_THROW(
        engine.submit_order(buy_order),
        std::invalid_argument
    );
}
