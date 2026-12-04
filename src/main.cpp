#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <cmath>
#include <fstream>

using namespace std;

// T01: Product structure
struct Product
{
    string id;
    string name;
    string category;
    string brand;
    long long price;
    int ratingTenths;
};

// T01: StockItem structure
struct StockItem
{
    string productId;
    int quantity;
    string store;
};

// T01: Match structure
struct Match
{
    Product product;
    string productId;
    string name;
    double sim;
    double stock;
    double adj;
    double finalScore;
    string reasons;
};

// Convert rating text into an integer representing tenths
bool toTenths(const string &text, int &value)
{
    double rating;
    istringstream input(text);

    if (!(input >> rating))
    {
        return false;
    }

    input >> ws;

    if (!input.eof())
    {
        return false;
    }

    // Reject ratings ending with a decimal point
    size_t lastChar = text.find_last_not_of(" \t\n\r");

    if (lastChar != string::npos && text[lastChar] == '.')
    {
        return false;
    }

    // Check rating range
    if (!isfinite(rating) || rating < 0.0 || rating > 5.0)
    {
        return false;
    }

    // Convert rating into tenths
    int converted = static_cast<int>(round(rating * 10));

    // Reject more than one decimal place
    if (abs(rating * 10 - converted) > 1e-9)
    {
        return false;
    }

    value = converted;
    return true;
}

// T02: loadProducts
bool loadProducts(const string &path, vector<Product> &products)
{
    ifstream file(path);
    if (!file.is_open())
    {
        cerr << "Error: Can't open products.csv" << '\n';
        return false;
    }
    string line;
    getline(file, line);
    int lineNumber = 1;
    while (getline(file, line))
    {
        ++lineNumber;
        vector<string> f;
        string field = "";
        for (size_t i = 0; i < line.size(); ++i)
        {
            if (line[i] == ',')
            {
                f.push_back(field);
                field = "";
            }
            else
                field += line[i];
        }
        f.push_back(field);
        if (!(f.size() == 6))
        {
            cerr << "products.csv: Line " << lineNumber << ": is missing columns" << '\n';
            continue;
        }
        Product p;
        p.id = f[0];
        p.name = f[1];
        p.category = f[2];
        p.brand = f[3];
        p.price = 0;
        p.ratingTenths = 0;
        if (p.id.empty() || p.name.empty() || p.category.empty() || p.brand.empty())
        {
            cerr << "products.csv: Line " << lineNumber << ": contains empty fields" << '\n';
            continue;
        }
        istringstream priceInput(f[4]);
        if (!(priceInput >> p.price) || !priceInput.eof() || p.price <= 0)
        {
            cerr << "products.csv: Line " << lineNumber << ": contains invalid price" << '\n';
            continue;
        }
        if (!toTenths(f[5], p.ratingTenths) || p.ratingTenths < 0 || p.ratingTenths > 50)
        {
            cerr << "products.csv: Line " << lineNumber << ": contains invalid rating" << '\n';
            continue;
        }
        bool exists = false;
        for (size_t i = 0; i < products.size(); ++i)
        {
            if (products[i].id == p.id)
            {
                exists = true;
                break;
            }
        }
        if (exists)
        {
            cerr << "products.csv: Line " << lineNumber << ": Product already existed" << '\n';
            continue;
        }
        products.push_back(p);
    }
    file.close();
    return true;
}

// T03: loadInventory
void splitInventoryLine(const string &line, vector<string> &fields)
{
    fields.clear();
    string current = "";
    for (size_t i = 0; i < line.size(); ++i)
    {
        if (line[i] == ',')
        {
            fields.push_back(current);
            current = "";
        }
        else
        {
            current += line[i];
        }
    }
    fields.push_back(current);
}

bool parseQuantity(const string &text, int &value)
{
    if (text.empty() || text.size() > 9)
        return false;
    value = 0;
    for (size_t i = 0; i < text.size(); ++i)
    {
        if (text[i] < '0' || text[i] > '9')
            return false;
        value = value * 10 + (text[i] - '0');
    }
    return true;
}

bool hasInventoryEntry(const vector<StockItem> &inventory,
                       const string &store, const string &productId)
{
    for (size_t i = 0; i < inventory.size(); ++i)
    {
        if (inventory[i].store == store && inventory[i].productId == productId)
        {
            return true;
        }
    }
    return false;
}

bool checkInventoryLine(const vector<string> &fields,
                        const vector<StockItem> &inventory,
                        StockItem &item, string &reason)
{
    if (fields.size() != 3)
    {
        reason = "expected 3 columns";
        return false;
    }
    item.store = fields[0];
    item.productId = fields[1];
    if (item.store.empty() || item.productId.empty())
    {
        reason = "empty store_id or product_id";
        return false;
    }
    if (!parseQuantity(fields[2], item.quantity))
    {
        reason = "stock must be a non-negative integer";
        return false;
    }
    if (hasInventoryEntry(inventory, item.store, item.productId))
    {
        reason = "duplicate (store_id, product_id)";
        return false;
    }
    return true;
}

bool loadInventory(const string &path, vector<StockItem> &inventory)
{
    inventory.clear();
    ifstream file(path);
    if (!file.is_open())
    {
        cerr << "Error: cannot open inventory file: " << path << endl;
        return false;
    }
    string line;
    getline(file, line);
    int lineNumber = 1;

    while (getline(file, line))
    {
        ++lineNumber;
        if (!line.empty() && line[line.size() - 1] == '\r')
            line.erase(line.size() - 1);
        if (line.empty())
            continue;

        vector<string> fields;
        splitInventoryLine(line, fields);

        StockItem item;
        string reason;
        if (!checkInventoryLine(fields, inventory, item, reason))
        {
            cerr << "inventory.csv: Line " << lineNumber << ": " << reason << " -> skipped" << endl;
        }
        else
        {
            inventory.push_back(item);
        }
    }
    file.close();
    return true;
}
// ==================== T07: Similarity score and reasons ====================
int similarity(const Product &q, const Product &c, string &reasons)
{
    int sim = 0;
    reasons = "";

    if (c.category == q.category)
    {
        sim += 4;
        if (!reasons.empty())
            reasons += ", ";
        reasons += "category +4";
    }
    if (c.brand == q.brand)
    {
        sim += 3;
        if (!reasons.empty())
            reasons += ", ";
        reasons += "brand +3";
    }
    if (llabs(c.price - q.price) * 100 < 20 * q.price)
    {
        sim += 2;
        if (!reasons.empty())
            reasons += ", ";
        reasons += "close price +2";
    }
    if (abs(c.ratingTenths - q.ratingTenths) < 3)
    {
        sim += 1;
        if (!reasons.empty())
            reasons += ", ";
        reasons += "close rating +1";
    }

    return sim;
}

// T08: Stock adjustment and other stores
int availabilityAdjustment(int stock) {
    if (stock <= 0) return -5;  
    if (stock <= 2) return 0;
    return 1;
}

vector<string> availableElsewhere(const vector<StockItem>& inventory,
                                  const string& store, const string& productId) {
    vector<string> stores;
    for (size_t i = 0; i < inventory.size(); ++i) {
        if (inventory[i].productId == productId &&
            inventory[i].store != store &&
            inventory[i].quantity >= 1) {
            stores.push_back(inventory[i].store);
        }
    }
    return stores;
}
// ==================== T04: Search functions ====================
int findProduct(const vector<Product> &products, const string &id, int left, int right)
{
    if (left > right)
    {
        return -1;
    }

    int middle = left + (right - left) / 2;

    if (products[middle].id == id)
    {
        return middle;
    }

    if (id < products[middle].id)
    {
        return findProduct(products, id, left, middle - 1);
    }

    return findProduct(products, id, middle + 1, right);
}

int stockOf(const vector<StockItem> &inventory, const string &store, const string &productId)
{
    for (size_t i = 0; i < inventory.size(); ++i)
    {
        if (inventory[i].store == store && inventory[i].productId == productId)
        {
            return static_cast<int>(i);
        }
    }

    return -1;
}
//T05: sortProductsById
void sortProductsById(std::vector<Product>& products){
    int n = static_cast<int>(products.size());
    for (int pass = 0; pass < n - 1; ++pass) {
        for (int i = 0; i < n - 1 - pass; ++i) {
            if(products[i].id > products[i+1].id){
                Product temp = products[i];
                products[i] = products[i+1];
                products[i+1] = temp;
            }
        }
    }
}
//T11: print TopK
void printOtherStores(const vector<StockItem> &inventory,
                     const string &store, const string &productId)
{
   vector<string> others = availableElsewhere(inventory, store, productId);
   cout << "   in stock at: ";
   if (others.empty())
   {
       cout << "no other store";
   }
   else
   {
       for (size_t j = 0; j < others.size(); ++j)
       {
           if (j > 0)
               cout << ", ";
           cout << others[j];
       }
   }
   cout << endl;
}

void printDropNote(const vector<Match> &ranked)
{
   int best = 0;
   for (int i = 1; i < static_cast<int>(ranked.size()); ++i)
       if (ranked[i].sim > ranked[best].sim)
           best = i;
   if (ranked[best].stock <= 0 && best > 0)
       cout << "Note: " << ranked[best].productId << " is the most similar ("
            << ranked[best].sim << "/10) but drops to rank " << (best + 1)
            << " because it is out of stock." << endl;
}

void printTopK(const vector<Match> &ranked, int k, const string &store,
              const vector<StockItem> &inventory)
{
   int shown = static_cast<int>(ranked.size()) < k ? static_cast<int>(ranked.size()) : k;
   if (shown == 0)
   {
       cout << "No similar products found." << endl;
       return;
   }
   cout << "TOP " << shown << " SIMILAR PRODUCTS" << endl;
   for (int i = 0; i < shown; ++i)
   {
       const Match &m = ranked[i];
       cout << (i + 1) << ". " << m.productId << " " << m.name << " "
            << m.finalScore << " pts ";
       if (m.stock <= 0)
           cout << "OUT OF STOCK - pre-order";
       else if (m.stock <= 2)
           cout << "only " << m.stock << " left";
       else
           cout << m.stock << " in stock";
       cout << endl;
       cout << "   reasons: " << m.reasons << endl;
       if (m.stock <= 0)
           printOtherStores(inventory, store, m.productId);
   }
   printDropNote(ranked);
}
int main()
{
    vector<StockItem> inventory = {
        {"P001", 8, "S001"},
        {"P002", 2, "S001"},
        {"P003", 0, "S001"},
        {"P003", 5, "S002"}
    };

    vector<Match> ranked = {
        {Product(), "P001", "Nike Pegasus 41", 8.5, 8, 0, 8.5, "same brand"},
        {Product(), "P002", "Adidas Ultraboost 5", 7.5, 2, 0, 7.5, "same category"},
        {Product(), "P003", "Nike Vomero 18", 9.5, 0, 0, 4.5, "same brand"}
    };

    printTopK(ranked, 3, "S001", inventory);

    return 0;
}