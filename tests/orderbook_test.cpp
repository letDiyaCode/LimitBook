
#include <gtest/gtest.h>
#include "orderbook.h"

TEST(OrderBookTest, AddBuyOrder) {
    OrderBook book;

    Order order(1, "AAPL", OrderSide::BUY, 100, 10, 1);

    book.add_order(order);

    EXPECT_FALSE(book.empty());
    EXPECT_EQ(book.size(), 1);
}

TEST(OrderBookTest, AddSellOrder) {
    OrderBook book;

    Order order(1, "AAPL", OrderSide::SELL, 110, 10, 1);

    book.add_order(order);

    EXPECT_FALSE(book.empty());
    EXPECT_EQ(book.size(), 1);
}

TEST(OrderBookTest, FindOrderById) {
    OrderBook book;

    Order order(1, "AAPL", OrderSide::BUY, 100, 10, 1);

    book.add_order(order);

    Order* found = book.find_order(1);

    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->get_order_id(), 1);
}

TEST(OrderBookTest, FindNonexistentOrder) {
    OrderBook book;

    EXPECT_EQ(book.find_order(999), nullptr);
}

TEST(OrderBookTest, BestBuyOrderHasHighestPrice) {
    OrderBook book;

    Order order1(1, "AAPL", OrderSide::BUY, 100, 10, 1);
    Order order2(2, "AAPL", OrderSide::BUY, 105, 10, 2);
    Order order3(3, "AAPL", OrderSide::BUY, 102, 10, 3);

    book.add_order(order1);
    book.add_order(order2);
    book.add_order(order3);

    Order* best = book.get_best_buy_order();

    ASSERT_NE(best, nullptr);
    EXPECT_EQ(best->get_price(), 105);
}

TEST(OrderBookTest, BestSellOrderHasLowestPrice) {
    OrderBook book;

    Order order1(1, "AAPL", OrderSide::SELL, 110, 10, 1);
    Order order2(2, "AAPL", OrderSide::SELL, 105, 10, 2);
    Order order3(3, "AAPL", OrderSide::SELL, 108, 10, 3);

    book.add_order(order1);
    book.add_order(order2);
    book.add_order(order3);

    Order* best = book.get_best_sell_order();

    ASSERT_NE(best, nullptr);
    EXPECT_EQ(best->get_price(), 105);
}

TEST(OrderBookTest, FIFOAtSamePriceLevel) {
    OrderBook book;

    Order order1(1, "AAPL", OrderSide::BUY, 100, 10, 1);
    Order order2(2, "AAPL", OrderSide::BUY, 100, 10, 2);

    book.add_order(order1);
    book.add_order(order2);

    Order* best = book.get_best_buy_order();

    ASSERT_NE(best, nullptr);
    EXPECT_EQ(best->get_order_id(), 1);
}

TEST(OrderBookTest, CancelOrder) {
    OrderBook book;

    Order order(1, "AAPL", OrderSide::BUY, 100, 10, 1);

    book.add_order(order);

    EXPECT_TRUE(book.cancel_order(1));
    EXPECT_TRUE(book.empty());
    EXPECT_EQ(book.size(), 0);
}

TEST(OrderBookTest, CancelNonexistentOrder) {
    OrderBook book;

    EXPECT_FALSE(book.cancel_order(999));
}

TEST(OrderBookTest, RejectDuplicateOrderId) {
    OrderBook book;

    Order order1(1, "AAPL", OrderSide::BUY, 100, 10, 1);
    Order order2(1, "AAPL", OrderSide::SELL, 110, 5, 2);

    book.add_order(order1);

    EXPECT_THROW(book.add_order(order2), std::invalid_argument);
}


TEST(OrderBookTest, RemoveFilledOrder) {
    OrderBook book;

    Order order(1, "AAPL", OrderSide::BUY, 100, 10, 1);

    book.add_order(order);

    Order* stored_order = book.find_order(1);
    ASSERT_NE(stored_order, nullptr);

    stored_order->fill(10);

    EXPECT_TRUE(book.remove_filled_order(1));
    EXPECT_TRUE(book.empty());
    EXPECT_EQ(book.size(), 0);
    EXPECT_EQ(book.find_order(1), nullptr);
}