#pragma once
#include <string>
#include <vector>
#include <nlohmann/json.hpp>

// Unified API client: supports crypto APIs (with API key), and NSE historical (no key needed)
class api_client {
public:
    // Ctor for no-API-key scenarios (NSE history, etc.)
    api_client() = default;

    // Ctor for services requiring API key (for possible future use)
    api_client(const std::string& api_key)
        : api_key_(api_key) {
    }

    // ----- Crypto/Stock (Live) Endpoints -----
    // True if succeeded
    bool fetch_market_data(const std::string& symbol);
    // Returns latest price (live)
    double fetch_market_price(const std::string& symbol);

    // ----- NSE Historical API (No Key required) -----
    // Gets the entire historical JSON for stocks/indices for the chosen URL
    nlohmann::json fetch_nse_history(const std::string& url);

    // Extract vector of closing prices from NSE JSON response data
    std::vector<double> extract_closing_prices(const nlohmann::json& data);

private:
    std::string api_key_;
};
