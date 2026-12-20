class Cashier {
private:
    array<int, 1001> v;
    double discount;
    int gap, cur = 0;
public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) : discount((100 - discount) / 100.0), gap(n) {
        ranges::for_each(views::zip(products, prices), [&](auto p) {
            auto [id, price] = p;
            v[id] = price;
        });
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        double ret = inner_product(
            product.begin(), product.end(), amount.begin(), 0,
            plus<>(),
            [&](int id, int cnt) { return v[id] * cnt; }
        );
        if (++cur % gap == 0)   ret *= discount;
        return ret;
    }
};
