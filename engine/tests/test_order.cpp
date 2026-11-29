#include <cassert> //
#include "tickforge/order.hpp"

int main() {
    tickforge::Order order{1, tickforge::Side::Buy,23045, 50};
        
        assert(order.id == 1); 
        assert(order.side == tickforge::Side::Buy);
        assert(order.price == 23045);
        assert(order.quantity ==50 );

        return 0;

}
