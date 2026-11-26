#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    if (n == 0) {
        cout << 0 << "\n";
        return 0;
    }

    // Add virtual boundaries with value 1 at both ends
    vector<int> b(n + 2, 1);
    for (int i = 1; i <= n; i++) {
        cin >> b[i];
    }

    // dp[i][j] = max value from removing all cards strictly between positions i and j
    // The last card removed between i and j is k, giving b[i]*b[k]*b[j]
    vector<vector<long long>> dp(n + 2, vector<long long>(n + 2, 0));

    // len = gap between i and j (number of cards between them)
    for (int len = 2; len <= n + 1; len++) {
        for (int i = 0; i + len <= n + 1; i++) {
            int j = i + len;
            for (int k = i + 1; k < j; k++) {
                dp[i][j] = max(dp[i][j], dp[i][k] + dp[k][j] + (long long)b[i] * b[k] * b[j]);
            }
        }
    }

    cout << dp[0][n + 1] << "\n";
    return 0;
}
