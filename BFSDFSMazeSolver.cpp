#include <iostream>
#include <vector>
#include <stack>
#include <queue>
#include <random>
#include <algorithm>
#include <chrono>
#include <thread>

class Maze {
private:
    int width, height;
    std::vector<std::vector<char>> grid;
    std::mt19937 rng;

    // Directions: North, East, South, West
    const int dx[4] = { 0, 1, 0, -1 };
    const int dy[4] = { -1, 0, 1, 0 };

public:
    Maze(int w, int h) : width(w), height(h), rng(std::random_device{}()) {
        // Make sure dimensions are odd for proper maze generation
        if (width % 2 == 0) width++;
        if (height % 2 == 0) height++;

        grid.assign(height, std::vector<char>(width, '#'));
    }

    // Copy constructor
    Maze(const Maze& other) : width(other.width), height(other.height), grid(other.grid), rng(std::random_device{}()) {}

    // Assignment operator
    Maze& operator=(const Maze& other) {
        if (this != &other) {
            width = other.width;
            height = other.height;
            grid = other.grid;
            rng.seed(std::random_device{}());
        }
        return *this;
    }

    void generateMaze() {
        // Start from (1,1) - first cell inside the border
        std::stack<std::pair<int, int>> stack;
        std::vector<std::vector<bool>> visited(height, std::vector<bool>(width, false));

        int startX = 1, startY = 1;
        grid[startY][startX] = ' ';
        visited[startY][startX] = true;
        stack.push(std::make_pair(startX, startY));

        while (!stack.empty()) {
            std::pair<int, int> current = stack.top();
            int x = current.first, y = current.second;

            // Get unvisited neighbors (2 cells away)
            std::vector<int> directions;
            for (int i = 0; i < 4; i++) {
                int nx = x + dx[i] * 2;
                int ny = y + dy[i] * 2;

                if (nx > 0 && nx < width - 1 && ny > 0 && ny < height - 1 && !visited[ny][nx]) {
                    directions.push_back(i);
                }
            }

            if (!directions.empty()) {
                // Choose random direction
                int dir = directions[rng() % directions.size()];
                int nx = x + dx[dir] * 2;
                int ny = y + dy[dir] * 2;

                // Carve path to neighbor
                grid[y + dy[dir]][x + dx[dir]] = ' '; // Remove wall between
                grid[ny][nx] = ' '; // Mark neighbor as path
                visited[ny][nx] = true;

                stack.push(std::make_pair(nx, ny));
            }
            else {
                stack.pop();
            }
        }

        // Set start and end points
        grid[1][1] = 'S';
        grid[height - 2][width - 2] = 'E';
    }

    void printMaze() const {
        for (size_t i = 0; i < grid.size(); i++) {
            for (size_t j = 0; j < grid[i].size(); j++) {
                std::cout << grid[i][j];
            }
            std::cout << '\n';
        }
        std::cout << '\n';
    }

    bool solveBFS() {
        std::queue<std::pair<int, int>> queue;
        std::vector<std::vector<bool>> visited(height, std::vector<bool>(width, false));
        std::vector<std::vector<std::pair<int, int>>> parent(height, std::vector<std::pair<int, int>>(width, std::make_pair(-1, -1)));

        // Find start position
        int startX = 1, startY = 1;
        queue.push(std::make_pair(startX, startY));
        visited[startY][startX] = true;

        while (!queue.empty()) {
            std::pair<int, int> current = queue.front();
            int x = current.first, y = current.second;
            queue.pop();

            if (grid[y][x] == 'E') {
                // Reconstruct path
                std::vector<std::pair<int, int>> path;
                int px = x, py = y;

                while (parent[py][px].first != -1) {
                    path.push_back(std::make_pair(px, py));
                    std::pair<int, int> p = parent[py][px];
                    int npx = p.first, npy = p.second;
                    px = npx;
                    py = npy;
                }
                path.push_back(std::make_pair(startX, startY));

                // Mark solution path
                for (size_t i = 0; i < path.size(); i++) {
                    int pathX = path[i].first, pathY = path[i].second;
                    if (grid[pathY][pathX] != 'S' && grid[pathY][pathX] != 'E') {
                        grid[pathY][pathX] = '.';
                    }
                }
                return true;
            }

            // Check all 4 directions
            for (int i = 0; i < 4; i++) {
                int nx = x + dx[i];
                int ny = y + dy[i];

                if (nx >= 0 && nx < width && ny >= 0 && ny < height &&
                    !visited[ny][nx] && grid[ny][nx] != '#') {
                    visited[ny][nx] = true;
                    parent[ny][nx] = std::make_pair(x, y);
                    queue.push(std::make_pair(nx, ny));
                }
            }
        }
        return false;
    }

    bool solveDFS() {
        std::stack<std::pair<int, int>> stack;
        std::vector<std::vector<bool>> visited(height, std::vector<bool>(width, false));
        std::vector<std::pair<int, int>> path;

        int startX = 1, startY = 1;
        stack.push(std::make_pair(startX, startY));

        while (!stack.empty()) {
            std::pair<int, int> current = stack.top();
            int x = current.first, y = current.second;
            stack.pop();

            if (visited[y][x]) continue;
            visited[y][x] = true;
            path.push_back(std::make_pair(x, y));

            if (grid[y][x] == 'E') {
                // Mark solution path
                for (size_t i = 0; i < path.size(); i++) {
                    int pathX = path[i].first, pathY = path[i].second;
                    if (grid[pathY][pathX] != 'S' && grid[pathY][pathX] != 'E') {
                        grid[pathY][pathX] = '*';
                    }
                }
                return true;
            }

            // Add neighbors to stack
            std::vector<std::pair<int, int>> neighbors;
            for (int i = 0; i < 4; i++) {
                int nx = x + dx[i];
                int ny = y + dy[i];

                if (nx >= 0 && nx < width && ny >= 0 && ny < height &&
                    !visited[ny][nx] && grid[ny][nx] != '#') {
                    neighbors.push_back(std::make_pair(nx, ny));
                }
            }

            // Shuffle neighbors for randomness
            std::random_shuffle(neighbors.begin(), neighbors.end());
            for (size_t i = 0; i < neighbors.size(); i++) {
                stack.push(neighbors[i]);
            }

            // If dead end, backtrack
            if (neighbors.empty() && !path.empty()) {
                path.pop_back();
            }
        }
        return false;
    }

    void reset() {
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                if (grid[y][x] == '.' || grid[y][x] == '*') {
                    grid[y][x] = ' ';
                }
            }
        }
        grid[1][1] = 'S';
        grid[height - 2][width - 2] = 'E';
    }

    void animatedSolve() {
        std::queue<std::pair<int, int>> queue;
        std::vector<std::vector<bool>> visited(height, std::vector<bool>(width, false));

        int startX = 1, startY = 1;
        queue.push(std::make_pair(startX, startY));
        visited[startY][startX] = true;

        while (!queue.empty()) {
            std::pair<int, int> current = queue.front();
            int x = current.first, y = current.second;
            queue.pop();

            // Visual feedback
            if (grid[y][x] != 'S' && grid[y][x] != 'E') {
                grid[y][x] = '?';
                system("cls"); // Windows command to clear screen
                printMaze();
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
                grid[y][x] = '.';
            }

            if (grid[y][x] == 'E') {
                std::cout << "Maze solved!\n";
                return;
            }

            for (int i = 0; i < 4; i++) {
                int nx = x + dx[i];
                int ny = y + dy[i];

                if (nx >= 0 && nx < width && ny >= 0 && ny < height &&
                    !visited[ny][nx] && grid[ny][nx] != '#') {
                    visited[ny][nx] = true;
                    queue.push(std::make_pair(nx, ny));
                }
            }
        }
    }
};

int main() {
    std::cout << "=== Maze Generator & Solver ===" << std::endl;

    int width, height;
    std::cout << "Enter maze width (odd number recommended): ";
    std::cin >> width;
    std::cout << "Enter maze height (odd number recommended): ";
    std::cin >> height;

    Maze maze(width, height);

    std::cout << "\nGenerating maze..." << std::endl;
    maze.generateMaze();

    std::cout << "\nGenerated Maze (S=Start, E=End):" << std::endl;
    maze.printMaze();

    int choice;
    do {
        std::cout << "\nChoose an option:" << std::endl;
        std::cout << "1. Solve with BFS (shortest path)" << std::endl;
        std::cout << "2. Solve with DFS" << std::endl;
        std::cout << "3. Animated solve (BFS)" << std::endl;
        std::cout << "4. Generate new maze" << std::endl;
        std::cout << "5. Exit" << std::endl;
        std::cout << "Choice: ";
        std::cin >> choice;

        switch (choice) {
        case 1:
            maze.reset();
            if (maze.solveBFS()) {
                std::cout << "\nBFS Solution (. = path):" << std::endl;
                maze.printMaze();
            }
            else {
                std::cout << "No solution found!" << std::endl;
            }
            break;

        case 2:
            maze.reset();
            if (maze.solveDFS()) {
                std::cout << "\nDFS Solution (* = path):" << std::endl;
                maze.printMaze();
            }
            else {
                std::cout << "No solution found!" << std::endl;
            }
            break;

        case 3:
            maze.reset();
            std::cout << "\nAnimated solving (? = current position, . = visited):" << std::endl;
            maze.animatedSolve();
            break;

        case 4:
            maze = Maze(width, height);
            maze.generateMaze();
            std::cout << "\nNew maze generated:" << std::endl;
            maze.printMaze();
            break;

        case 5:
            std::cout << "Thanks for using the maze generator!" << std::endl;
            break;

        default:
            std::cout << "Invalid choice!" << std::endl;
        }
    } while (choice != 5);

    return 0;
}