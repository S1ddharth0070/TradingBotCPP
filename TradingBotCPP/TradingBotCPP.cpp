#include "api_client.h"
#include <iostream>
#include <vector>
#include <string>
#include <thread>
#include "strategy.h"
#include "moving_average_strategy.h"

// Helper for signal names
std::string signal_to_string(TradeSignal signal) {
    switch (signal) {
    case BUY: return "BUY";
    case SELL: return "SELL";
    case HOLD: return "HOLD";
    case WAITING: return "WAITING";
    default: return "UNKNOWN";
    }
}

int main() {
    std::cout << "Select asset type:\n";
    std::cout << "1. Bitcoin (live price)\n";
    std::cout << "2. Indian Stock/Index (NSE historical)\n";
    std::cout << "Enter choice (1 or 2): ";
    int choice = 0;
    std::cin >> choice;

    int ma_window;
    std::cout << "Enter moving average window size (e.g., 5, default is 5): ";
    std::string ma_window_input;
    std::getline(std::cin >> std::ws, ma_window_input);
    ma_window = ma_window_input.empty() ? 5 : std::stoi(ma_window_input);

    if (choice == 1) {
        // --- Bitcoin Mode ---
        std::string coin;
        std::cout << "Enter coin pair (default: BTCUSDT): ";
        std::getline(std::cin >> std::ws, coin);
        if (coin.empty()) coin = "BTCUSDT";

        std::cout << "How many data points to fetch? (e.g., 10): ";
        int points = 10;
        std::cin >> points;

        moving_average_strategy strategy(ma_window);
        api_client client;
        std::vector<double> prices;
        std::vector<TradeSignal> signals;
        for (int i = 0; i < points; ++i) {
            double price = client.fetch_market_price(coin);
            prices.push_back(price);
            TradeSignal signal = strategy.execute(price);
            signals.push_back(signal);
            std::this_thread::sleep_for(std::chrono::seconds(2));
        }
        // Print summary table
        std::cout << "-----------------------------------\n";
        std::cout << "BTC PRICE / MOVING AVG SIGNALS\n";
        std::cout << "-----------------------------------\n";
        for (int i = 0; i < points; ++i) {
            std::cout << "Point " << (i + 1) << ": Price = " << prices[i]
                << " | Signal = " << signal_to_string(signals[i]) << "\n";
        }
        std::cout << "-----------------------------------\n";
    }
    else if (choice == 2) {
        // --- Indian Stock/Index Mode ---
        std::string index ;
        std::cout << "Enter index name (e.g., NIFTY 50): ";
        std::getline(std::cin >> std::ws, index);

        // Replace all spaces with "%20"
        for (size_t pos = 0; (pos = index.find(' ', pos)) != std::string::npos; pos += 3) {
            index.replace(pos, 1, "%20");
        }

        std::string from_date, to_date;
        std::cout << "Enter from date (DD-MM-YYYY): ";
        std::getline(std::cin >> std::ws, from_date);
        std::cout << "Enter to date (DD-MM-YYYY): ";
        std::getline(std::cin >> std::ws, to_date);

        // Build NSE GET URL
        std::string url = "https://www.nseindia.com/api/historicalOR/indicesHistory?indexType=" +
            index + "&from=" + from_date + "&to=" + to_date;

        // Fetch historical data via CPR + nlohmann/json
        api_client client;
        auto response = client.fetch_nse_history(url);
        std::vector<double> closing_prices = client.extract_closing_prices(response);

        // Print error if no prices
        if (closing_prices.empty()) {
            std::cout << "No closing prices found for index or date range!\n";
            return 0;
        }

        // Run moving average backtest over history
        moving_average_strategy strategy(ma_window);
        std::vector<TradeSignal> signals;
        // Store signals and prices for display
        for (size_t i = 0; i < closing_prices.size(); ++i) {
            double price = closing_prices[i];
            TradeSignal signal = strategy.execute(price);
            signals.push_back(signal);
            // Store signal/advice with date if needed
        }
        // Output historical prediction summary
        std::cout << "-----------------------------------\n";
        std::cout << "NIFTY 50 CLOSING PRICE / MA SIGNALS\n";
        std::cout << "-----------------------------------\n";
        for (size_t i = 0; i < closing_prices.size(); ++i) {
            std::cout << "Day " << (i + 1)
                << ": Price = " << closing_prices[i]
                << " | Signal = " << signal_to_string(signals[i]) << "\n";
        }
        std::cout << "-----------------------------------\n";
        std::cout << "Backtest complete. Review BUY/SELL/HOLD signals above.\n";
    }
    else {
        std::cout << "Invalid choice.\n";
    }
    return 0;
}
