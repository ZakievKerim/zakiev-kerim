#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<int> > a(n, vector<int>(m));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> a[i][j];
    vector<vector<int> > dp(n, vector<int>(m, 0));
    vector<vector<char> > from(n, vector<char>(m));

    dp[0][0] = a[0][0];

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (i == 0 && j == 0) continue;

            if (i == 0) {
                dp[i][j] = dp[i][j - 1] + a[i][j];
                from[i][j] = 'R';
            } else if (j == 0) {
                dp[i][j] = dp[i - 1][j] + a[i][j];
                from[i][j] = 'D';
            } else if (dp[i - 1][j] > dp[i][j - 1]) {
                dp[i][j] = dp[i - 1][j] + a[i][j];
                from[i][j] = 'D';
            } else {
                dp[i][j] = dp[i][j - 1] + a[i][j];
                from[i][j] = 'R';
            }
        }
    }

    string path = "";
    int i = n - 1, j = m - 1;

    while (i != 0 || j != 0) {
        char step = from[i][j];
        path += step;
        if (step == 'D') i--;
        else j--;
    }

    reverse(path.begin(), path.end());

    cout << dp[n - 1][m - 1] << '\n';
    for (int k = 0; k < (int)path.size(); k++) {
        if (k > 0) cout << ' ';
        cout << path[k];
    }
    cout << '\n';

    return 0;
}
