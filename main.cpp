#include <iostream>
#include <vector>
#include <stack>
#include <cstdlib>
#include <ctime>

using namespace std;

struct Cell {
    bool visited = false;
    bool top = true, bottom = true, left = true, right = true;
};

class Maze {
public:
    Maze(int w, int h) : width(w), height(h) {
        grid.resize(height, vector<Cell>(width));
        srand(time(nullptr));
    }

    void generate() {
        dfsGenerate(0, 0);
    }

    void solve() {
        vector<vector<bool>> visited(height, vector<bool>(width, false));
        stack<pair<int,int>> path;
        path.push({0,0});
        visited[0][0] = true;

        while (!path.empty()) {
            auto [x, y] = path.top();
            if (x == width-1 && y == height-1) break; // 到达出口

            bool moved = false;
            // 上
            if (!grid[y][x].top && y > 0 && !visited[y-1][x]) {
                path.push({x, y-1});
                visited[y-1][x] = true;
                moved = true;
            }
            // 下
            else if (!grid[y][x].bottom && y < height-1 && !visited[y+1][x]) {
                path.push({x, y+1});
                visited[y+1][x] = true;
                moved = true;
            }
            // 左
            else if (!grid[y][x].left && x > 0 && !visited[y][x-1]) {
                path.push({x-1, y});
                visited[y][x-1] = true;
                moved = true;
            }
            // 右
            else if (!grid[y][x].right && x < width-1 && !visited[y][x+1]) {
                path.push({x+1, y});
                visited[y][x+1] = true;
                moved = true;
            }

            if (!moved) path.pop();
        }

        // 输出路径
        cout << "Maze solution path:" << endl;
        while (!path.empty()) {
            auto [x, y] = path.top(); path.pop();
            cout << "(" << x << "," << y << ") ";
        }
        cout << endl;
    }

    void print() {
        for (int y = 0; y < height; y++) {
            // 打印顶部墙
            for (int x = 0; x < width; x++) {
                cout << (grid[y][x].top ? "+---" : "+   ");
            }
            cout << "+" << endl;
            // 打印左墙和空格
            for (int x = 0; x < width; x++) {
                cout << (grid[y][x].left ? "|   " : "    ");
            }
            cout << "|" << endl;
        }
        // 底部
        for (int x = 0; x < width; x++) cout << "+---";
        cout << "+" << endl;
    }

private:
    int width, height;
    vector<vector<Cell>> grid;

    void dfsGenerate(int x, int y) {
        grid[y][x].visited = true;
        vector<pair<int,int>> dirs = {{0,-1},{0,1},{-1,0},{1,0}};
        // 打乱方向顺序
        for (int i = 0; i < 4; i++) swap(dirs[i], dirs[rand()%4]);

        for (auto [dx, dy] : dirs) {
            int nx = x+dx, ny = y+dy;
            if (nx>=0 && nx<width && ny>=0 && ny<height && !grid[ny][nx].visited) {
                // 消除墙
                if (dx == 1) { grid[y][x].right = false; grid[ny][nx].left = false; }
                if (dx == -1) { grid[y][x].left = false; grid[ny][nx].right = false; }
                if (dy == 1) { grid[y][x].bottom = false; grid[ny][nx].top = false; }
                if (dy == -1) { grid[y][x].top = false; grid[ny][nx].bottom = false; }
                dfsGenerate(nx, ny);
            }
        }
    }
};

int main() {
    Maze maze(5,5); // 创建5x5迷宫
    maze.generate();
    maze.print();
    maze.solve();
    return 0;
}