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


    {
    OrderBook book;
    book.add_order(Order{10, Side:: Sell, 23060, 200});
    book.add_order(Order{11, Side:: Sell, 23070, 150});
    book.add_order(Order{12, Side:: Sell, 23080, 300});

    auto trades = book.submit(Order{20, Side::Buy, 23070, 250});

    assert(trades.size() == 2 );
    assert(trades[0].sell_id == 10);
    assert(trades[0].price == 23060);
    assert(trades[0].quantity == 200);
    assert(trades[1].sell_id == 11);
    assert(trades[1].price == 23070);
    assert(trades[1].quantity == 50);
    assert(book.best_ask() == 23070);
    assert(!book.best_bid().has_value());

        auto more =  book.submit(Order{21, Side::Buy, 23070, 150});
        assert(more.size() == 1);
        assert(more[0].sell_id == 11);
        assert(more[0].quantity == 100);

    }

    {
        OrderBook book;
        book.add_order(Order{10, Side::Sell, 23060, 200});
        book.add_order(Order{11, Side::Sell, 23070, 150});
        book.add_order(Order{12, Side::Sell, 23080, 300});

        auto trades = book.submit(Order{30, Side::Buy, 23075, 400});

        assert(trades.size() == 2);
        assert(book.best_ask() == 23080);
        assert(book.best_bid() == 23075);

    }
    
        // Case 6: sell order fills fully across two bid levels
    {
        OrderBook book;
        book.add_order(Order{40, Side::Buy, 23050, 200});
        book.add_order(Order{41, Side::Buy, 23040, 150});
        book.add_order(Order{42, Side::Buy, 23030, 300});

        auto trades = book.submit(Order{50, Side::Sell, 23040, 250});

        assert(trades.size() == 2);
        assert(trades[0].buy_id == 40);
        assert(trades[0].sell_id == 50);
        assert(trades[0].price == 23050);
        assert(trades[0].quantity == 200);   
        assert(trades[1].buy_id == 41);
        assert(trades[1].price == 23040);
        assert(trades[1].quantity == 50);  
        assert(book.best_bid() == 23040);     
        assert(!book.best_ask().has_value());
    }

    // Case 7: sell order fills partially; the rest rests on the ask side
    {
        OrderBook book;
        book.add_order(Order{40, Side::Buy, 23050, 200});
        book.add_order(Order{41, Side::Buy, 23040, 150});
        book.add_order(Order{42, Side::Buy, 23030, 300});

        auto trades = book.submit(Order{60, Side::Sell, 23035, 400});

        assert(trades.size() == 2);
        assert(book.best_bid() == 23030);
        assert(book.best_ask() == 23035);
    }
      



        return 0;
    
}



