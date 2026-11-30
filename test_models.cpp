#include <iostream>
#include "src/models.h"
using namespace std;
int main() {
    int value = 0;

    string rating = "4.7";

    if (toTenths(rating, value)) {
        cout << "Rating: " << rating << std::endl;
        cout << "Stored value: " << value << std::endl;
    } else {
        cout << "Invalid rating!" << std::endl;
    }

    return 0;
}
