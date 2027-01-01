#pragma once 

#include <algorithm>
#include <cstdint>
#include <deque>
#include <functional>
#include <map>
#include <optional>
#include <vector> 

#include "tickforge/order.hpp"

namespace tickforge {

    struct Trade{
        std::uint64_t buy_id;
        std::uint64_t sell_id;
        std::int64_t price;
        std::int64_t quantity;

    };

    class OrderBook{

        public:
            void add_order(const Order& order){
                if(order.side == Side::Buy){
                    bids_[order.price].push_back(order);

                }else{
                    asks_[order.price].push_back(order); }

                }

                std::vector<Trade> submit(Order order) {
    std::vector<Trade> trades;

    if (order.side == Side::Buy) {
        while (order.quantity > 0 && !asks_.empty() && asks_.begin()->first <= order.price) {
            auto& queue = asks_.begin()->second;
            Order& seller = queue.front();

            std::int64_t qty = std::min(order.quantity, seller.quantity);
            trades.push_back(Trade{order.id, seller.id, seller.price, qty});

            order.quantity -= qty;
            seller.quantity -= qty;

            if (seller.quantity == 0) {
                queue.pop_front();
            }
            if (queue.empty()) {
                asks_.erase(asks_.begin());
            }
        }                                   // ← DÖNGÜ BURADA BİTER

        if (order.quantity > 0) {           // ← 7. adım: döngüden SONRA
            add_order(order);
        }
        
    } else {

        while (order.quantity > 0 && !bids_.empty() && bids_.begin()->first >= order.price) {
            auto& queue = bids_.begin()->second; // ->second	O satırın kuyruğu. Hatırla: ->first = fiyat (23050), ->second = kuyruk ([ #40: 200 ])
            Order& buyer = queue.front();

            std::int64_t qty = std::min(order.quantity, buyer.quantity);
            trades.push_back(Trade{buyer.id, order.id, buyer.price, qty});

            order.quantity-= qty;
            buyer.quantity-= qty;
        
            if (buyer.quantity == 0 ) {
                queue.pop_front();

            }
            if (queue.empty()){ //Bu fiyattaki kuyruk boş mu? Hiç alıcı kalmadı mı?
                bids_.erase(bids_.begin());
            }


        }


        if (order.quantity > 0){
            add_order(order);
        }
    }

    return trades;                          // ← EN SONDA, her şeyin dışında
}
             std::optional<std::int64_t> best_bid() const{

                if(bids_.empty()){
                    return std::nullopt;
                    
                }
                return bids_.begin()->first;

             }

             std::optional<std::int64_t> best_ask() const{
                if (asks_.empty()){
                    return std::nullopt;

                }
                return asks_.begin()->first;

             };
                
        

        private:

        std::map<std::int64_t, std::deque<Order>, std::greater<>> bids_;
        std::map<std::int64_t, std::deque<Order>> asks_;



    };
}