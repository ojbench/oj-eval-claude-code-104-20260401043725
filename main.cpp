#include <iostream>
#include <queue>
#include <cstring>
#include <vector>
#include <climits>
using namespace std;

const int MAXN = 1005;
int n, m;
int grid[MAXN][MAXN];
int dist_from_start[MAXN][MAXN];
int dist_from_home[MAXN][MAXN];
int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

struct Point {
    int x, y;
};

void bfs(Point start, int dist[][MAXN]) {
    queue<Point> q;
    memset(dist, -1, sizeof(int) * MAXN * MAXN);

    q.push(start);
    dist[start.x][start.y] = 0;

    while (!q.empty()) {
        Point cur = q.front();
        q.pop();

        for (int i = 0; i < 4; i++) {
            int nx = cur.x + dx[i];
            int ny = cur.y + dy[i];

            if (nx >= 0 && nx < m && ny >= 0 && ny < n &&
                dist[nx][ny] == -1 && grid[nx][ny] != 1) {
                dist[nx][ny] = dist[cur.x][cur.y] + 1;
                q.push({nx, ny});
            }
        }
    }
}

int main() {
    cin >> n >> m;

    Point start, home;
    vector<Point> shops;

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> grid[i][j];
            if (grid[i][j] == 2) {
                start.x = i;
                start.y = j;
            } else if (grid[i][j] == 3) {
                home.x = i;
                home.y = j;
            } else if (grid[i][j] == 4) {
                shops.push_back({i, j});
            }
        }
    }

    bfs(start, dist_from_start);
    bfs(home, dist_from_home);

    int min_dist = INT_MAX;
    for (const Point& shop : shops) {
        if (dist_from_start[shop.x][shop.y] != -1 &&
            dist_from_home[shop.x][shop.y] != -1) {
            int total = dist_from_start[shop.x][shop.y] + dist_from_home[shop.x][shop.y];
            min_dist = min(min_dist, total);
        }
    }

    if (min_dist == INT_MAX) {
        cout << -1 << endl;
    } else {
        cout << min_dist << endl;
    }

    return 0;
}
