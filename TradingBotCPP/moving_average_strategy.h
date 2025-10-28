#pragma once
#include "strategy.h"
#include <deque>
#include <vector>

class moving_average_strategy : public strategy {
public:
    // Streaming constructor: for BTC, live prices
    moving_average_strategy(int window = 35);

    // Batch constructor: for Stock history (vector)
    moving_average_strategy(const std::vector<double>& price_series, int window = 35);

    // ADD LIVE PRICE ONE BY ONE (e.g. for BTC)
    TradeSignal execute(double price) override;

    // COMPUTE ALL SIGNALS FOR STOCKS (hist vector input)
    std::vector<TradeSignal> analyze_batch();

    // Helper: get all computed averages
    const std::vector<double>& get_moving_averages() const;

private:
    // Mode selection (deque for streaming, vector for batch)
    std::deque<double> price_history;              // online mode
    std::vector<double> price_series;              // batch/historical mode
    std::vector<double> moving_avgs;               // stores all moving averages
    int window_size;
    double moving_avg = 0.0;
    bool waiting_message_shown = false;
};
