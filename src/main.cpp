#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <cmath>
#include <fstream>
#include <iomanip> 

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

 // T06: Compare matches
bool comesBefore(const Match& a, const Match& b)
{
    if (a.finalScore != b.finalScore)
    {
        return a.finalScore > b.finalScore;
    }

    if (a.sim != b.sim)
    {
        return a.sim > b.sim;
    }

    if (a.product.ratingTenths != b.product.ratingTenths)
    {
        return a.product.ratingTenths > b.product.ratingTenths;
    }

    return a.productId < b.productId;
}

// T06: Sort matches
void sortMatches(vector<Match>& matches)
{
    int n = static_cast<int>(matches.size());

    for (int pass = 0; pass < n - 1; ++pass)
    {
        for (int i = 0; i < n - 1 - pass; ++i)
        {
            if (comesBefore(matches[i + 1], matches[i]))
            {
                Match temp = matches[i];
                matches[i] = matches[i + 1];
                matches[i + 1] = temp;
            }
        }
    }
}

// T09: Rank matches
vector<Match> rankMatches(
    const Product& query,
    const vector<Product>& products,
    const vector<StockItem>& inventory,
    const string& store,
    bool hasMaxPrice,
    long long maxPrice,
    const string& brand,
    int& excluded
)
{
    vector<Match> matches;
    excluded = 0;

    for (size_t i = 0; i < products.size(); ++i)
    {
        const Product& p = products[i];

        if (p.id == query.id)
            continue;

        if (hasMaxPrice && p.price > maxPrice)
        {
            ++excluded;
            continue;
        }

        if (!brand.empty() && p.brand != brand)
            continue;

        Match m;
        m.product = p;
        m.productId = p.id;
        m.name = p.name;
        m.sim = similarity(query, p, m.reasons);

        int stockIndex = stockOf(inventory, store, p.id);

        m.stock = (stockIndex == -1)
            ? 0
            : inventory[stockIndex].quantity;
        m.adj = availabilityAdjustment(
            static_cast<int>(m.stock)
        );
        m.finalScore = m.sim + m.adj;
        matches.push_back(m);
    }

    sortMatches(matches);
    return matches;
}

// T10: Format price with thousands separators
string formatPrice(long long price)
{
    string s = to_string(price);

    for (int i = static_cast<int>(s.size()) - 3; i > 0; i -= 3)
    {
        s.insert(i, ",");
    }

    return s;
}

// T10: Print search report
void printReport(
    const Product& query,
    const vector<Match>& matches,
    const string& store,
    bool hasMaxPrice,
    int excluded
)
{
    // Print query information in one line
    cout << "QUERY: " << query.id << " "
         << query.name << " ("
         << query.category << ", "
         << query.brand << ", "
         << formatPrice(query.price) << ", "
         << fixed << setprecision(1)
         << query.ratingTenths / 10.0
         << ") @" << store << endl;
    cout << defaultfloat;

    // Print table header
    cout << "------------------------------------------------------------\n";
    cout << left << setw(40) << "PRODUCT"
         << right << setw(7) << "Sim"
         << setw(8) << "Stock"
         << setw(7) << "Adj"
         << setw(8) << "Final" << endl;

    cout << "------------------------------------------------------------\n";

    // Print actual matching results
    if (matches.empty())
    {
        cout << "No matches found.\n";
    }

    for (const Match& m : matches)
    {
        string productInfo = m.productId + " " + m.name;

        cout << left << setw(40) << productInfo
             << right << setw(7) << m.sim
             << setw(8) << m.stock
             << setw(7) << showpos << m.adj << noshowpos
             << setw(8) << m.finalScore;

        if (m.stock <= 0)
        {
            cout << "  << OUT OF STOCK";
        }
        cout << endl;
    }
    cout << "------------------------------------------------------------\n";
    if (hasMaxPrice)
    {
        cout << "Excluded: " << excluded << endl;
    }
}

// Hàm tự động tìm đường dẫn đúng (dù chạy ở thư mục gốc hay trong bin/)
string resolveDataPath(const string &relativePath)
{
    ifstream f1(relativePath);
    if (f1.is_open())
        return relativePath;

    ifstream f2("../" + relativePath);
    if (f2.is_open())
        return "../" + relativePath;

    return relativePath;
}

int main(int argc, char *argv[])
{
    // Tự động dò tìm file dữ liệu trong data/full/ hoặc data/
    string productsPath = resolveDataPath("data/full/products.csv");
    string inventoryPath = resolveDataPath("data/full/inventory.txt");

    // Nếu không có thư mục full/, thử tìm trực tiếp trong data/
    if (!ifstream(productsPath).is_open())
        productsPath = resolveDataPath("data/products.csv");
    if (!ifstream(inventoryPath).is_open())
        inventoryPath = resolveDataPath("data/inventory.txt");

    // Tham số mặc định để chạy test nhanh
    string queryId = "P001";
    string store = "HCM";
    bool hasMaxPrice = false;
    long long maxPrice = 0;
    string brand = "";

    // Data insert
    if (argc >= 2)
        queryId = argv[1];
    if (argc >= 3)
        store = argv[2];
    if (argc >= 4)
    {
        maxPrice = stoll(argv[3]);
        hasMaxPrice = true;
    }
    if (argc >= 5)
        brand = argv[4];

    // Product and inventory
    vector<Product> products;
    vector<StockItem> inventory;

    if (!loadProducts(productsPath, products))
        return 1;
    if (!loadInventory(inventoryPath, inventory))
        return 1;

    // Find Productid
    sortProductsById(products);

    int queryIdx = findProduct(products, queryId, 0, static_cast<int>(products.size()) - 1);
    if (queryIdx == -1)
    {
        cerr << "Query product not found." << endl;
        return 1;
    }

    // Print product
    int excluded = 0;
    vector<Match> matches = rankMatches(
        products[queryIdx],
        products,
        inventory,
        store,
        hasMaxPrice,
        maxPrice,
        brand,
        excluded
    );

    printReport(products[queryIdx], matches, store, hasMaxPrice, excluded);

    return 0;
}

