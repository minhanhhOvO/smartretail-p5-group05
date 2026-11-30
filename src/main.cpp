
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <cmath>
using namespace std;
// T01: Product structure
struct Product {
    int id;
    string name;
    string category;
    string brand;
    double price;
    int ratingTenths;
};

// T01: StockItem structure
struct StockItem {
    int productId;
    int quantity;
    string store;
};

// T01: Match structure
struct Match {
    int productId;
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

    if (!isfinite(rating) ||
        rating < 0.0 || rating > 5.0) {
        return false;
    }

    int converted = static_cast<int>(round(rating * 10));

    if (abs(rating * 10 - converted) > 1e-9) {
        return false;
    }

    value = converted;
    return true;
}

// Test T01 implementation
int main() {
    int ratingValue = 0;

    if (toTenths("4.7", ratingValue)) {
        cout << "Rating: 4.7" << endl;
        cout << "Stored value: " << ratingValue << endl;
    } else {
        cout << "Invalid rating!" << endl;
    }

    return 0;
}
