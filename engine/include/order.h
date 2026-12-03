#pragma once

#include <cstdint>
#include <string>

using namespace std;

enum class OrderSide {
    BUY,
    SELL
};

enum class OrderStatus {
    OPEN,
    PARTIALLY_FILLED,
    FILLED,
    CANCELLED
};

class Order {
private:
    uint64_t order_id;
    string symbol;
    OrderSide side;
    uint64_t price;
    uint64_t quantity;
    uint64_t filled_quantity;
    uint64_t sequence_number;
    OrderStatus status;

public:
    Order(
        uint64_t order_id,
        const string& symbol,
        OrderSide side,
        int64_t price,
        uint64_t quantity,
        uint64_t sequence_number
    );

    // Getters
    uint64_t get_order_id() const;
    const string& get_symbol() const;
    OrderSide get_side() const;
    int64_t get_price() const;
    uint64_t get_quantity() const;
    uint64_t get_filled_quantity() const;
    uint64_t get_remaining_quantity() const;
    uint64_t get_sequence_number() const;
    OrderStatus get_status() const;

    void fill(uint64_t executed_quantity);
    void cancel();

};