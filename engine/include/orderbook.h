#pragma once

#include "order.h"

#include <cstdint>
#include <functional>
#include <list>
#include <map>
#include <unordered_map>


class OrderBook {
private:
    map<int64_t, list<Order>, greater<int64_t>> buy_orders;
    map<int64_t, list<Order>> sell_orders;

    struct OrderLocation {
        OrderSide side;
        int64_t price;
        list<Order>::iterator order_iterator;
    };

    unordered_map<uint64_t, OrderLocation> order_lookup;


public:
    void add_order(const Order& order);

    bool cancel_order(uint64_t order_id);

    bool remove_filled_order(uint64_t order_id);

    Order* find_order(uint64_t order_id);

    Order* get_best_buy_order();

    Order* get_best_sell_order();

    bool empty() const;

    size_t size() const;

};