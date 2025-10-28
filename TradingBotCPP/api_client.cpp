#include "api_client.h"
#include <cpr/cpr.h>
#include <nlohmann/json.hpp>
#include <iostream>
#include <string>

// ====== Binance Methods (for BTC, live, free, NO API KEY) ======

bool api_client::fetch_market_data(const std::string& symbol) {
    std::string url = "https://api.binance.com/api/v3/ticker/price?symbol=" + symbol;
    auto response = cpr::Get(cpr::Url{ url });
    if (response.status_code == 200) {
        std::cout << "Market data: " << response.text << std::endl;
        return true;
    }
    else {
        std::cout << "Failed to fetch data. Status: " << response.status_code << std::endl;
        return false;
    }
}

double api_client::fetch_market_price(const std::string& symbol) {
    std::string url = "https://api.binance.com/api/v3/ticker/price?symbol=" + symbol;
    auto response = cpr::Get(cpr::Url{ url });
    if (response.status_code == 200) {
        auto j = nlohmann::json::parse(response.text);
        try {
            if (j.contains("price")) {
                double price = std::stod(j["price"].get<std::string>());
                return price;
            }
            else {
                std::cout << "API response does not contain price info:\n" << response.text << std::endl;
                return -1.0;
            }
        }
        catch (const std::exception& e) {
            std::cout << "JSON parse error: " << e.what() << "\nAPI response: " << response.text << std::endl;
            return -1.0;
        }
    }
    else {
        std::cout << "Failed to fetch data. Status: " << response.status_code << std::endl;
        return -1.0;
    }
}

// ====== NSE Methods (Historical, FREE, No Key Needed) ======

nlohmann::json api_client::fetch_nse_history(const std::string& url) {
    
    // Step 2: Use cookies from homepage for real API request
    auto response = cpr::Get(
        cpr::Url{ url },
        cpr::Header{ {"User-Agent", "Mozilla/5.0"} }
    );
    if (response.status_code == 200) {
        try {
            return nlohmann::json::parse(response.text);
        }
        catch (const std::exception& e) {
            std::cerr << "Error parsing NSE JSON: " << e.what() << std::endl;
            return {};
        }
    }
    else {
        std::cerr << "Failed to fetch NSE data! Status: " << response.status_code << std::endl;
        std::cerr << "Response: " << response.text << std::endl;
        return {};
    }
}

std::vector<double> api_client::extract_closing_prices(const nlohmann::json& data) {
    std::vector<double> closes;
    if (data.contains("data")) {
        for (const auto& day : data["data"]) {
            if (day.contains("EOD_CLOSE_INDEX_VAL")) {
                closes.push_back(day["EOD_CLOSE_INDEX_VAL"].get<double>());
            }
        }
    }
    else {
        std::cerr << "No 'data' field found in NSE JSON response.\n";
    }
    return closes;
}
