#include "moving_average_strategy.h"
#include <numeric>
#include <iostream>

// Streaming/deque/online constructor (BTC/live)
moving_average_strategy::moving_average_strategy(int window)
    : window_size(window), moving_avg(0.0), waiting_message_shown(false) {
}

// Batch constructor (for stocks: full vector)
moving_average_strategy::moving_average_strategy(const std::vector<double>& series, int window)
    : price_series(series), window_size(window), moving_avg(0.0), waiting_message_shown(false) {
}

// LIVE/STREAMING price entry, rolling (BTC)
TradeSignal moving_average_strategy::execute(double price) {
    price_history.push_back(price);
    if (price_history.size() < window_size) {
        if (!waiting_message_shown) {
            std::cout << "Fetching data... (need at least " << window_size << " points)\n";
            waiting_message_shown = true;
        }
        return WAITING;
    }
    if (price_history.size() > window_size)
        price_history.pop_front();

    // Compute moving avg of last window_size elements
    moving_avg = std::accumulate(price_history.begin(), price_history.end(), 0.0) / window_size;
    std::cout << "Price: " << price << ", MA(" << window_size << "): " << moving_avg << "\n";

    if (price > moving_avg) return BUY;
    else if (price < moving_avg) return SELL;
    else return HOLD;
}

// Batch stock/indices: analyze all prices, prefix sum for efficiency
std::vector<TradeSignal> moving_average_strategy::analyze_batch() {
    std::vector<TradeSignal> signals;
    size_t n = price_series.size();
    if (n < (size_t)window_size) return signals;

    // Compute prefix sums
    std::vector<double> prefix(n + 1, 0.0);
    for (size_t i = 0; i < n; ++i)
        prefix[i + 1] = prefix[i] + price_series[i];

    moving_avgs.clear();
    signals.reserve(n);

    for (size_t i = 0; i < n; ++i) {
        if (i + 1 < (size_t)window_size) {
            moving_avgs.push_back(0.0);
            signals.push_back(WAITING);
            continue;
        }
        double sum = prefix[i + 1] - prefix[i + 1 - window_size];
        double avg = sum / window_size;
        moving_avgs.push_back(avg);

        if (price_series[i] > avg)
            signals.push_back(BUY);
        else if (price_series[i] < avg)
            signals.push_back(SELL);
        else
            signals.push_back(HOLD);
    }
    return signals;
}

const std::vector<double>& moving_average_strategy::get_moving_averages() const {
    return moving_avgs;
}
