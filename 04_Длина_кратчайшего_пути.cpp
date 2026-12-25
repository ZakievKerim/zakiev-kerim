#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<vector<int> > a(n, vector<int>(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> a[i][j];

    int start, finish;
    cin >> start >> finish;
    start--;
    finish--;
    vector<int> dist(n, -1);
    queue<int> q;

    dist[start] = 0;
    q.push(start);
    while (!q.empty()) {
        int v = q.front();
        q.pop();

        for (int to = 0; to < n; to++) {
            if (a[v][to] == 1 && dist[to] == -1) {
                dist[to] = dist[v] + 1;
                q.push(to);
            }
        }
    }

    cout << dist[finish] << '\n';
    return 0;
}
