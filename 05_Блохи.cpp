#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int main() {
    int n, m, startRow, startCol, k;
    cin >> n >> m >> startRow >> startCol >> k;
    startRow--;
    startCol--;
    vector<vector<int> > dist(n, vector<int>(m, -1));

    int dr[8] = {-2, -2, -1, -1, 1, 1, 2, 2};
    int dc[8] = {-1, 1, -2, 2, -2, 2, -1, 1};

    queue<pair<int, int> > q;
    dist[startRow][startCol] = 0;
    q.push(make_pair(startRow, startCol));
    while (!q.empty()) {
        int r = q.front().first;
        int c = q.front().second;
        q.pop();

        for (int i = 0; i < 8; i++) {
            int nr = r + dr[i];
            int nc = c + dc[i];

            if (nr >= 0 && nr < n && nc >= 0 && nc < m &&
                dist[nr][nc] == -1) {
                dist[nr][nc] = dist[r][c] + 1;
                q.push(make_pair(nr, nc));
            }
        }
    }

    long long answer = 0;
    bool possible = true;

    for (int i = 0; i < k; i++) {
        int r, c;
        cin >> r >> c;
        r--;
        c--;

        if (dist[r][c] == -1)
            possible = false;
        else
            answer += dist[r][c];
    }

    if (possible) cout << answer << '\n';
    else cout << -1 << '\n';

    return 0;
}
