#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using pii = pair<int, int>;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int a; cin >> a;
    char z ; cin >> z;
    int b ; cin >> b;

    if(z == '>') {
        cout << ((a > b) ? "Right" : "Wrong");
    }else if(z == '<') {
        cout << ((a < b) ? "Right" : "Wrong");
    }else {
        cout << ((a == b) ? "Right": "Wrong");
    }

    return 0;
}