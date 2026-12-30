# TickForge

A limit order book and matching engine in C++20, the first step toward a
backtesting engine for trading strategies on historical market data.

## Why I built this

A fashion trend in one country and an election in another can end up
in the same place: a price. I wanted to understand how that happens,
so I started with the part where prices are made, the order book.

I am also curious about the algorithms behind it. The same problem can
be fast or slow depending on how you represent it, and I use this
project to test that instead of just reading about it.

## Status

- [x] Limit order book with price-time priority
- [x] Buy-side matching with partial fills
- [x] Unit tests (CTest)
- [x] PostgreSQL + TimescaleDB setup with Docker Compose
- [ ] Sell-side matching and order cancellation
- [ ] Benchmark: std::map vs. array price levels
- [ ] Backtesting on historical data
- [ ] Later: how news and social media relate to price moves

## Build and test

```
cmake -S engine -B build
cmake --build build
ctest --test-dir build --output-on-failure
```