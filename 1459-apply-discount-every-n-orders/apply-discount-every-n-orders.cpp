class Cashier {
private:
    std::unordered_map<int, int> stock;
    int n, discount, curCustomer = 0;

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n; this->discount = discount;
        for (size_t i = 0; i < products.size(); ++i) stock[products[i]] = prices[i];
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        ++curCustomer;
        double rate = 0, output = 0;
        if (curCustomer == n) {
            curCustomer = 0;
            rate = discount;
        }
        for (size_t i = 0; i < product.size(); ++i) {
            output += stock[product[i]] * amount[i] * ((100 - rate) / 100);
        }
        return output;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */