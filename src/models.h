#ifndef MODELS_H
#define MODELS_H
#include <string>
#include <vector>

struct Product {
    int id;
    std::string name;
    std::string category;
    std::string brand;
    double price;
    int ratingTenths;
};

struct StockItem {
    int productId;
    int quantity;
    std::string store;
};

struct Match {
    int productId;
    double sim;
    double stock;
    double adj;
    double finalScore;
    std::vector<std::string> reasons;
};

bool toTenths(const std::string& text, int& value);


