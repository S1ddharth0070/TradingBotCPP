# TradingBotcpp

## Description
A C++ command-line tool for testing moving-average trading strategies on:
- **Bitcoin (live data from Binance)**
- **NSE Indian Indices (historical data from NSE API)**

No paid API key required. Choose asset, moving average window size, and backtest or live trade signals.

## Features
- Supports moving average backtesting and live signal simulation
- Works on BTCUSDT and major NSE indices (like NIFTY 50)
- Console interaction, user menu, and clear output
- Modular design (easy to extend for other assets)

## Dependencies
- [cpr](https://github.com/libcpr/cpr) C++ HTTP client library
- [nlohmann/json](https://github.com/nlohmann/json) C++ JSON parser
- C++17 or newer
- (Optional) CMake, vcpkg, etc for builds

## Build Instructions

Make sure you have dependencies installed, e.g. via vcpkg
mkdir build && cd build
cmake ..
make

text

## Usage

./TradingBotcpp

text
Sample session:
Select asset type:

Bitcoin (live price)

Indian Stock/Index (NSE historical)
Enter choice (1 or 2): 2
Enter moving average window size (e.g., 5, default is 5): 5
...
Backtest complete. Review BUY/SELL/HOLD signals above.

text

## License
MIT

## Author
Tandlay Sai Siddharth, siddharthsai69@gmail.com
