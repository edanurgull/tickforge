#include <cassert>

#include "tickforge/order_book.hpp"

int main (){

    using tickforge::Order;
    using tickforge::OrderBook;
    using tickforge::Side;

    OrderBook book;

    assert(!book.best_bid().has_value()); //assert sipariş vermez, sadece kontrol eder: "Bu doğru mu? Değilse programı durdur."
    assert(!book.best_ask().has_value());

    book.add_order(Order{1, Side::Buy, 23040, 100});
    assert(book.best_bid() == 23040);

    book.add_order(Order{2, Side::Buy, 23050, 120});
    assert(book.best_bid() == 23050);

    book.add_order(Order{3, Side::Buy, 23045, 150});    
    assert(book.best_bid() == 23050);
    assert(!book.best_ask().has_value());

    book.add_order(Order{4, Side::Sell, 23070, 90});
    assert(book.best_ask() == 23070);

    book.add_order(Order{5, Side::Sell, 23060, 90});
    assert(book.best_ask() == 23060);
    assert(book.best_bid() == 23050);



    return 0;
    

}
