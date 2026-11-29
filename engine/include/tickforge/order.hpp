#pragma once //Bu header bir dosyaya iki kez eklense bile sadece bir kez okunsun
#include <cstdint> //boyutu sabit tam sayı tiplerini getirir

namespace tickforge{
   
    enum class Side {Buy,Sell}; //Sadece iki değer alabilen bir tip. Taraf ya Buy ya Sell olabilir, başka bir şey olamaz

    struct Order { //Bir emrin 4 bilgisini tek bir pakette toplar
        std::uint64_t id; //smaller id = came first
        Side side;
        std::int64_t price; // in cents: 230.45 -> 23045
        std::int64_t quantity;//unit değil çıkarmada sorun yaşayabilirim 

    };
    

    
}
