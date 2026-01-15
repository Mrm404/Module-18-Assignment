//Part 2:Optimal Binary Search Tree (Advanced DP)
#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> keys;
vector<int> freq;

vector<vector<int>> dp;
vector<vector<int>> root;
vector<int> prefixSum;

int sumFreq(int i, int j) {
    if (i > j) return 0;
    return prefixSum[j] - (i > 0 ? prefixSum[i - 1] : 0);
}

void optimalBST() {
    for (int i = 0; i < n; i++) {
        dp[i][i] = freq[i];
        root[i][i] = i;
    }

    for (int len = 2; len <= n; len++) {
        for (int i = 0; i + len - 1 < n; i++) {
            int j = i + len - 1;
            dp[i][j] = INT_MAX;

            for (int r = i; r <= j; r++) {
                int cost =
                    (r > i ? dp[i][r - 1] : 0) +
                    (r < j ? dp[r + 1][j] : 0) +
                    sumFreq(i, j);

                cout << "Cost for keys [" << keys[i] << " to "
                     << keys[j] << "] with root "
                     << keys[r] << " = " << cost << endl;

                if (cost < dp[i][j]) {
                    dp[i][j] = cost;
                    root[i][j] = r;
                }
            }
            cout << "Minimum cost for keys [" << keys[i]
                 << " to " << keys[j]
                 << "] = " << dp[i][j] << "\n\n";
        }
    }
}

void printBST(int i, int j, int level) {
    if (i > j) return;

    int r = root[i][j];
    for (int k = 0; k < level; k++) cout << "  ";
    cout << keys[r] << endl;

    printBST(i, r - 1, level + 1);
    printBST(r + 1, j, level + 1);
}

int main() {
    keys = {10, 20, 30, 40};
    freq = {4, 2, 6, 3};
    n = keys.size();

    dp.assign(n, vector<int>(n, 0));
    root.assign(n, vector<int>(n, 0));

    prefixSum.resize(n);
    prefixSum[0] = freq[0];
    for (int i = 1; i < n; i++)
        prefixSum[i] = prefixSum[i - 1] + freq[i];

    optimalBST();

    cout << "Optimal BST Total Cost: " << dp[0][n - 1] << endl;

    cout << "\nOptimal BST Structure:\n";
    printBST(0, n - 1, 0);

    return 0;
}
