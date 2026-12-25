#include <iostream>
#include <vector>
#include <string>
#include <queue>
using namespace std;

struct Cell {
    int z, x, y;
};

int main() {
    int n;
    cin >> n;

    vector<vector<string> > cave(n, vector<string>(n));
    Cell start;
    start.z = start.x = start.y = -1;

    for (int z = 0; z < n; z++) {
        for (int x = 0; x < n; x++) {
            cin >> cave[z][x];
            for (int y = 0; y < n; y++) {
                if (cave[z][x][y] == 'S') {
                    start.z = z;
                    start.x = x;
                    start.y = y;
                }
            }
        }
    }

    int dz[6] = {-1, 1, 0, 0, 0, 0};
    int dx[6] = {0, 0, -1, 1, 0, 0};
    int dy[6] = {0, 0, 0, 0, -1, 1};

    vector<vector<vector<int> > > dist(
        n, vector<vector<int> >(n, vector<int>(n, -1)));

    queue<Cell> q;
    dist[start.z][start.x][start.y] = 0;
    q.push(start);
    while (!q.empty()) {
        Cell cur = q.front();
        q.pop();

        if (cur.z == 0) {
            cout << dist[cur.z][cur.x][cur.y] << '\n';
            return 0;
        }

        for (int i = 0; i < 6; i++) {
            int nz = cur.z + dz[i];
            int nx = cur.x + dx[i];
            int ny = cur.y + dy[i];

            if (nz >= 0 && nz < n && nx >= 0 && nx < n &&
                ny >= 0 && ny < n && cave[nz][nx][ny] != '#' &&
                dist[nz][nx][ny] == -1) {
                dist[nz][nx][ny] = dist[cur.z][cur.x][cur.y] + 1;

                Cell next;
                next.z = nz;
                next.x = nx;
                next.y = ny;
                q.push(next);
            }
        }
    }

    return 0;
}
