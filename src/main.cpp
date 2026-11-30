
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <cmath>
#include <fstream>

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

//T03: loadInventory
void splitInventoryLine(const string& line, vector<string>& fields) {
    fields.clear();
    string current = "";
    for (size_t i = 0; i < line.size(); ++i) {
        if (line[i] == ',') {
            fields.push_back(current);
            current = "";
        } else {
            current += line[i];
        }
    }
    fields.push_back(current);
}

bool parseQuantity(const string& text, int& value) {
    if (text.empty()) return false;
    size_t pos = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        pos = 1;
    }
    if (pos >= text.size()) return false;
    if (text.size() - pos > 9) return false;
    long long result = 0;
    for (size_t i = pos; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') return false;
        result = result * 10 + (text[i] - '0');
    }
    value = negative ? static_cast<int>(-result) : static_cast<int>(result);
    return true;
}

bool hasInventoryEntry(const vector<StockItem>& inventory,
                       const string& store, const string& productId) {
    for (size_t i = 0; i < inventory.size(); ++i) {
        if (inventory[i].store == store && inventory[i].productId == productId) {
            return true;
        }
    }
    return false;
}

bool checkInventoryLine(const vector<string>& fields,
                        const vector<StockItem>& inventory,
                        StockItem& item, string& reason) {
    if (fields.size() != 3) {
        reason = "expected 3 columns";
        return false;
    }
    item.store = fields[0];
    item.productId = fields[1];
    item.quantity = 0;
    if (item.store.empty() || item.productId.empty()) {
        reason = "empty store_id or product_id";
        return false;
    }
    if (!parseQuantity(fields[2], item.quantity)) {
        reason = "stock is not an integer";
        return false;
    }
    if (item.quantity < 0) {
        reason = "negative stock";
        return false;
    }
    if (hasInventoryEntry(inventory, item.store, item.productId)) {
        reason = "duplicate (store_id, product_id)";
        return false;
    }
    return true;
}

bool loadInventory(const string& path, vector<StockItem>& inventory) {
    inventory.clear();
    ifstream file(path);
    if (!file.is_open()) {
        cerr << "Error: cannot open inventory file: " << path << endl;
        return false;
    }
    string line;
    int lineNumber = 0;
    if (getline(file, line)) lineNumber = 1;      

    while (getline(file, line)) {
        ++lineNumber;
        if (!line.empty() && line[line.size() - 1] == '\r') line.erase(line.size() - 1);
        if (line.empty()) continue;

        vector<string> fields;
        splitInventoryLine(line, fields);

        StockItem item;
        string reason;
        if (!checkInventoryLine(fields, inventory, item, reason)) {
            cerr << "inventory.csv: Line " << lineNumber << ": " << reason << " -> skipped" << endl;
        } else {
            inventory.push_back(item);
        }
    }
    file.close();
    return true;
}
