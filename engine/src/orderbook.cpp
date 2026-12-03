
#include "orderbook.h"

#include <iterator>
#include <stdexcept>

void OrderBook::add_order(const Order& order) {

    // Check for duplicate order ID
    if (order_lookup.find(order.get_order_id()) != order_lookup.end()) {
        throw std::invalid_argument("Order ID already exists");
    }

    if (order.get_side() == OrderSide::BUY) {

        auto& orders_at_price = buy_orders[order.get_price()];

        orders_at_price.push_back(order);

        auto order_iterator = std::prev(orders_at_price.end());

        order_lookup.emplace(
            order.get_order_id(),
            OrderLocation{
                OrderSide::BUY,
                order.get_price(),
                order_iterator
            }
        );
    }

    else {

        auto& orders_at_price = sell_orders[order.get_price()];

        orders_at_price.push_back(order);

        auto order_iterator = std::prev(orders_at_price.end());

        order_lookup.emplace(
            order.get_order_id(),
            OrderLocation{
                OrderSide::SELL,
                order.get_price(),
                order_iterator
            }
        );
    }
}


bool OrderBook::cancel_order(uint64_t order_id) {

    auto lookup_it = order_lookup.find(order_id);

    // Order doesn't exist
    if (lookup_it == order_lookup.end()) {
        return false;
    }

    OrderLocation location = lookup_it->second;

    if (location.side == OrderSide::BUY) {

        auto price_it = buy_orders.find(location.price);

        if (price_it == buy_orders.end()) {
            return false;
        }

        // Update order status
        location.order_iterator->cancel();

        // Remove order from the price-level list
        price_it->second.erase(location.order_iterator);

        // Remove empty price level
        if (price_it->second.empty()) {
            buy_orders.erase(price_it);
        }
    }

    else {

        auto price_it = sell_orders.find(location.price);

        if (price_it == sell_orders.end()) {
            return false;
        }

        location.order_iterator->cancel();

        price_it->second.erase(location.order_iterator);

        if (price_it->second.empty()) {
            sell_orders.erase(price_it);
        }
    }

    // Remove from order lookup
    order_lookup.erase(lookup_it);

    return true;
}


bool OrderBook::remove_filled_order(uint64_t order_id) {
    auto lookup_it = order_lookup.find(order_id);

    if (lookup_it == order_lookup.end()) {
        return false;
    }

    OrderLocation location = lookup_it->second;

    if (location.order_iterator->get_status() != OrderStatus::FILLED) {
        return false;
    }

    if (location.side == OrderSide::BUY) {
        auto price_it = buy_orders.find(location.price);

        if (price_it == buy_orders.end()) {
            return false;
        }

        price_it->second.erase(location.order_iterator);

        if (price_it->second.empty()) {
            buy_orders.erase(price_it);
        }
    } else {
        auto price_it = sell_orders.find(location.price);

        if (price_it == sell_orders.end()) {
            return false;
        }

        price_it->second.erase(location.order_iterator);

        if (price_it->second.empty()) {
            sell_orders.erase(price_it);
        }
    }

    order_lookup.erase(lookup_it);
    return true;
}



Order* OrderBook::find_order(uint64_t order_id) {

    auto lookup_it = order_lookup.find(order_id);

    if (lookup_it == order_lookup.end()) {
        return nullptr;
    }

    return &(*lookup_it->second.order_iterator);
}


Order* OrderBook::get_best_buy_order() {

    if (buy_orders.empty()) {
        return nullptr;
    }

    auto& best_orders = buy_orders.begin()->second;

    return &best_orders.front();
}


Order* OrderBook::get_best_sell_order() {

    if (sell_orders.empty()) {
        return nullptr;
    }

    auto& best_orders = sell_orders.begin()->second;

    return &best_orders.front();
}


bool OrderBook::empty() const {
    return buy_orders.empty() && sell_orders.empty();
}


size_t OrderBook::size() const {
    return order_lookup.size();
}
