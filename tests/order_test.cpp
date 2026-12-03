
#include <gtest/gtest.h>
#include "order.h"

TEST(OrderTest, ConstructorInitializesCorrectly) {
    Order order(1, "AAPL", OrderSide::BUY, 100, 10, 1);

    EXPECT_EQ(order.get_order_id(), 1);
    EXPECT_EQ(order.get_symbol(), "AAPL");
    EXPECT_EQ(order.get_side(), OrderSide::BUY);
    EXPECT_EQ(order.get_price(), 100);
    EXPECT_EQ(order.get_quantity(), 10);
    EXPECT_EQ(order.get_filled_quantity(), 0);
    EXPECT_EQ(order.get_remaining_quantity(), 10);
    EXPECT_EQ(order.get_status(), OrderStatus::OPEN);
}

TEST(OrderTest, PartialFill) {
    Order order(1, "AAPL", OrderSide::BUY, 100, 10, 1);

    order.fill(4);

    EXPECT_EQ(order.get_filled_quantity(), 4);
    EXPECT_EQ(order.get_remaining_quantity(), 6);
    EXPECT_EQ(order.get_status(), OrderStatus::PARTIALLY_FILLED);
}

TEST(OrderTest, FullFill) {
    Order order(1, "AAPL", OrderSide::BUY, 100, 10, 1);

    order.fill(10);

    EXPECT_EQ(order.get_filled_quantity(), 10);
    EXPECT_EQ(order.get_remaining_quantity(), 0);
    EXPECT_EQ(order.get_status(), OrderStatus::FILLED);
}

TEST(OrderTest, CannotFillMoreThanRemainingQuantity) {
    Order order(1, "AAPL", OrderSide::BUY, 100, 10, 1);

    EXPECT_THROW(order.fill(11), std::invalid_argument);
}

TEST(OrderTest, CancelOpenOrder) {
    Order order(1, "AAPL", OrderSide::BUY, 100, 10, 1);

    order.cancel();

    EXPECT_EQ(order.get_status(), OrderStatus::CANCELLED);
}

TEST(OrderTest, CannotFillCancelledOrder) {
    Order order(1, "AAPL", OrderSide::BUY, 100, 10, 1);

    order.cancel();

    EXPECT_THROW(order.fill(5), std::logic_error);
}

TEST(OrderTest, CannotCancelFilledOrder) {
    Order order(1, "AAPL", OrderSide::BUY, 100, 10, 1);

    order.fill(10);

    EXPECT_THROW(order.cancel(), std::logic_error);
}
