
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <cmath>

using namespace std;

// T01: Product structure
struct Product {
    string id;
    string name;
    string category;
    string brand;
    long long price;
    int ratingTenths;
};

// T01: StockItem structure
struct StockItem {
    string productId;
    int quantity;
    string store;
};

// T01: Match structure
struct Match {
    string productId;
    double sim;
    double stock;
    double adj;
    double finalScore;
    vector<string> reasons;
};

// Convert rating text into an integer representing tenths
bool toTenths(const string& text, int& value) {
    double rating;
    istringstream input(text);

    if (!(input >> rating)) {
        return false;
    }

    input >> ws;

    if (!input.eof()) {
        return false;
    }

    // Reject ratings ending with a decimal point
    size_t lastChar = text.find_last_not_of(" \t\n\r");

    if (lastChar != string::npos && text[lastChar] == '.') {
        return false;
    }

    // Check rating range
    if (!isfinite(rating) || rating < 0.0 || rating > 5.0) {
        return false;
    }

    // Convert rating into tenths
    int converted = static_cast<int>(round(rating * 10));

    // Reject more than one decimal place
    if (abs(rating * 10 - converted) > 1e-9) {
        return false;
    }

    value = converted;
    return true;
}
