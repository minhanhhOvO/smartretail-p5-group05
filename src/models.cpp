#include "models.h"
#include <sstream>
#include <cmath>

bool toTenths(const std::string& text, int& value) {
    double rating;
    std::istringstream input(text);

    if (!(input >> rating)) {
        return false;
    }

    input >> std::ws;

    if (!input.eof()) {
        return false;
    }

    if (!std::isfinite(rating) ||
        rating < 0.0 || rating > 5.0) {
        return false;
    }

    int converted = static_cast<int>(
        std::round(rating * 10)
    );

    if (std::abs(rating * 10 - converted) > 1e-9) {
        return false;
    }
    value = converted;
    return true;
}
