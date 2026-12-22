#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using pii = pair<int, int>;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    

        int k, n, w ;
        cin >> k >> n >> w ;

        ll tc = 1LL*k * (ceil((w/2.0) * (w+1)) );
        ll ans = tc - n;
        cout << ((ans <= 0 ) ? 0*1LL  : ans) << "\n"; 


    return 0;
}
