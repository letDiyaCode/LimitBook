
#include "matchingEngine.h"

#include <algorithm>
#include <stdexcept>

Order MatchingEngine::submit_order(const Order& order) {
    Order incoming_order = order;

    if (incoming_order.get_status() != OrderStatus::OPEN ||
        incoming_order.get_filled_quantity() != 0) {
        throw std::invalid_argument(
            "Only new, unfilled orders can be submitted"
        );
    }

    while (incoming_order.get_remaining_quantity() > 0) {
        Order* resting_order = nullptr;

        if (incoming_order.get_side() == OrderSide::BUY) {
            resting_order = order_book.get_best_sell_order();

            if (resting_order == nullptr) {
                break;
            }

            if (incoming_order.get_price() < resting_order->get_price()) {
                break;
            }
        } else {
            resting_order = order_book.get_best_buy_order();

            if (resting_order == nullptr) {
                break;
            }

            if (incoming_order.get_price() > resting_order->get_price()) {
                break;
            }
        }

        if (incoming_order.get_symbol() != resting_order->get_symbol()) {
            throw std::invalid_argument(
                "Cannot match orders with different symbols"
            );
        }

        uint64_t executed_quantity = std::min(
            incoming_order.get_remaining_quantity(),
            resting_order->get_remaining_quantity()
        );

        incoming_order.fill(executed_quantity);
        resting_order->fill(executed_quantity);

        if (resting_order->get_status() == OrderStatus::FILLED) {
            uint64_t resting_order_id = resting_order->get_order_id();

            order_book.remove_filled_order(resting_order_id);
        }
    }

    if (incoming_order.get_remaining_quantity() > 0) {
        order_book.add_order(incoming_order);
    }

    return incoming_order;
}

OrderBook& MatchingEngine::get_order_book() {
    return order_book;
}
