
#pragma once

#include "order.h"
#include "orderbook.h"

class MatchingEngine {
private:
    OrderBook order_book;

public:
    Order submit_order(const Order& order);

    OrderBook& get_order_book();
};
