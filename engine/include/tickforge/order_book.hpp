#pragma once 

#include <cstdint>
#include <deque>
#include <functional>
#include <map>
#include <optional>

#include "tickforge/order.hpp"

namespace tickforge {

    class OrderBook{

        public:
            void add_order(const Order& order){
                if(order.side == Side::Buy){
                    bids_[order.price].push_back(order);

                }else{
                    asks_[order.price].push_back(order); }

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