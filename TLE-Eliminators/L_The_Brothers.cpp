#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using pii = pair<int, int>;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string t, ln1, k, ln2;

    cin >> t >> ln1 >> k >> ln2;

    if(ln1 == ln2  ) {
        cout << "ARE Brothers\n";
    }else {
        cout << "NOT\n";
    }

    return 0;
}