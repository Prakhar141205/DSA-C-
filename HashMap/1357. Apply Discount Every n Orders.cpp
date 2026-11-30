class Cashier {
public:
    int cnt = 0;
    int n, discount;
    unordered_map<int, int> priceMap;

    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;

        for (int i = 0; i < products.size(); i++) {
            priceMap[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product, vector<int> amount) {
        cnt++;

        double bill = 0;

        for (int i = 0; i < product.size(); i++) {
            bill += amount[i] * priceMap[product[i]];
        }

        if (cnt == n) {
            bill *= (100 - discount) / 100.0;
            cnt = 0;
        }

        return bill;
    }
};

class Cashier {
public:
    int cnt = 0;
    int n;
    int discount;
    vector<int> products, prices;

    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;
        this->products = products;
        this->prices = prices;
    }

    double getBill(vector<int> product, vector<int> amount) {
        this->cnt++;

        double bill = 0.0;

        for (int i = 0; i < product.size(); i++) {
            for (int j = 0; j < products.size(); j++) {
                if (products[j] == product[i]) {
                    bill += amount[i] * prices[j];
                    break;
                }
            }
        }

        if (this->cnt == n) {
            bill = bill * (100 - discount) / 100.0;
            this->cnt = 0;
        }

        return bill;
    }
};


class Cashier {
public:
    int cnt = 0;
    int n;
    int discount;
    vector<int> products, prices;

    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;
        this->products = products;
        this->prices = prices;
    }

    double getBill(vector<int> product, vector<int> amount) {
        this->cnt++;

        double bill = 0.0;

        for (int i = 0; i < product.size(); i++) {
            for (int j = 0; j < products.size(); j++) {
                if (products[j] == product[i]) {
                    bill += amount[i] * prices[j];
                    break;
                }
            }
        }

        if (this->cnt == n) {
            bill = bill * (100 - discount) / 100.0;
            this->cnt = 0;
        }

        return bill;
    }
};