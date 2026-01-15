//Part A: The Classic 0/1 Knapsack with Real-World Twist
#include <bits/stdc++.h>
using namespace std;

struct Investment {
    int profit;
    int capital;
    int risk;
    int sector;
};

int N;
int W;
int MAX_RISK;
int SECTORS;
double MAX_SECTOR_PERCENT;

vector<Investment> inv;
unordered_map<string, int> memo;

string encodeKey(int i, int cap, int risk, vector<int>& sectorCap) {
    string key = to_string(i) + "|" + to_string(cap) + "|" + to_string(risk);
    for (int x : sectorCap) key += "|" + to_string(x);
    return key;
}

int topDown(int i, int cap, int risk, vector<int>& sectorCap) {
    if (i == N) return 0;

    string key = encodeKey(i, cap, risk, sectorCap);
    if (memo.count(key)) return memo[key];

    int best = topDown(i + 1, cap, risk, sectorCap);

    int s = inv[i].sector;
    int newSectorCap = sectorCap[s] + inv[i].capital;

    if (cap + inv[i].capital <= W &&
        risk + inv[i].risk <= MAX_RISK &&
        newSectorCap <= MAX_SECTOR_PERCENT * W) {

        sectorCap[s] += inv[i].capital;
        best = max(best,
                   inv[i].profit +
                   topDown(i + 1,
                           cap + inv[i].capital,
                           risk + inv[i].risk,
                           sectorCap));
        sectorCap[s] -= inv[i].capital;
    }

    return memo[key] = best;
}

int bottomUp() {
    map<vector<int>, int> dp[51][101][51];
    vector<int> zero(SECTORS, 0);

    dp[0][0][0][zero] = 0;

    for (int i = 0; i < N; i++) {
        for (int cap = 0; cap <= W; cap++) {
            for (int risk = 0; risk <= MAX_RISK; risk++) {
                for (auto& state : dp[i][cap][risk]) {
                    vector<int> sectorCap = state.first;
                    int val = state.second;

                    dp[i + 1][cap][risk][sectorCap] =
                        max(dp[i + 1][cap][risk][sectorCap], val);

                    int s = inv[i].sector;
                    if (cap + inv[i].capital <= W &&
                        risk + inv[i].risk <= MAX_RISK &&
                        sectorCap[s] + inv[i].capital <= MAX_SECTOR_PERCENT * W) {

                        vector<int> newSectorCap = sectorCap;
                        newSectorCap[s] += inv[i].capital;

                        dp[i + 1][cap + inv[i].capital]
                          [risk + inv[i].risk]
                          [newSectorCap] =
                            max(dp[i + 1][cap + inv[i].capital]
                                    [risk + inv[i].risk]
                                    [newSectorCap],
                                val + inv[i].profit);
                    }
                }
            }
        }
    }

    int ans = 0;
    for (int cap = 0; cap <= W; cap++)
        for (int risk = 0; risk <= MAX_RISK; risk++)
            for (auto& x : dp[N][cap][risk])
                ans = max(ans, x.second);

    return ans;
}

int main() {
    N = 4;
    W = 10;
    MAX_RISK = 5;
    SECTORS = 3;
    MAX_SECTOR_PERCENT = 0.5;

    inv = {
        {10, 4, 1, 0},
        {8,  3, 2, 1},
        {15, 6, 3, 0},
        {7,  2, 1, 2}
    };

    vector<int> sectorCap(SECTORS, 0);

    int topDownResult = topDown(0, 0, 0, sectorCap);
    int bottomUpResult = bottomUp();

    cout << "Top-Down Result  : " << topDownResult << endl;
    cout << "Bottom-Up Result : " << bottomUpResult << endl;
    cout << "Top-Down States  : " << memo.size() << endl;

    return 0;
}
