#include "order.h"

#include <stdexcept>


Order::Order(
    uint64_t order_id,
    const std::string& symbol,
    OrderSide side,
    int64_t price,
    uint64_t quantity,
    uint64_t sequence_number
) {
    if(order_id == 0) {
        throw invalid_argument("Order ID must be positive.");
    }
    if(symbol.empty()) {
        throw invalid_argument("Symbol can't be empty.");
    }
    if(price <= 0) {
        throw invalid_argument("Price must be positive.");
    }
    if(quantity <= 0) {
        throw invalid_argument("Quantity must be positive.");
    }

    this->order_id = order_id;
    this->symbol = symbol;
    this->side = side;
    this->price = price;
    this->quantity = quantity;
    this->filled_quantity = 0;
    this->sequence_number = sequence_number;
    this->status = OrderStatus::OPEN;
}

uint64_t Order::get_order_id() const {
    return order_id;
}

const std::string& Order::get_symbol() const {
    return symbol;
}

OrderSide Order::get_side() const {
    return side;
}

int64_t Order::get_price() const {
    return price;
}

uint64_t Order::get_quantity() const {
    return quantity;
}

uint64_t Order::get_filled_quantity() const {
    return filled_quantity;
}

uint64_t Order::get_remaining_quantity() const {
    return quantity - filled_quantity;
}

uint64_t Order::get_sequence_number() const {
    return sequence_number;
}

OrderStatus Order::get_status() const {
    return status;
}

void Order::fill(uint64_t executed_quantity) {

    if (status == OrderStatus::CANCELLED) {
        throw std::logic_error("Cannot fill a cancelled order");
    }

    if (status == OrderStatus::FILLED) {
        throw std::logic_error("Order is already fully filled");
    }

    if (executed_quantity == 0) {
        throw std::invalid_argument("Executed quantity must be positive");
    }

    if (executed_quantity > get_remaining_quantity()) {
        throw std::invalid_argument("Executed quantity exceeds remaining quantity");
    }

    filled_quantity += executed_quantity;

    if (filled_quantity == quantity) {
        status = OrderStatus::FILLED;
    } else {
        status = OrderStatus::PARTIALLY_FILLED;
    }
}


void Order::cancel() {
    if (status == OrderStatus::FILLED) {
        throw std::logic_error("Cannot cancel a fully filled order");
    }

    if (status == OrderStatus::CANCELLED) {
        throw std::logic_error("Order is already cancelled");
    }

    status = OrderStatus::CANCELLED;
}