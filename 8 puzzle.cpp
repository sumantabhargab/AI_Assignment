#include <iostream>
#include <queue>
#include <unordered_map>
#include <string>
#include <algorithm>
#include <set>
using namespace std;

string goal = "123456780";

int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

char moves[] = {'U', 'D', 'L', 'R'};

bool isValid(int x, int y) {
    return x >= 0 && x < 3 && y >= 0 && y < 3;
}

// Check whether puzzle is solvable
bool isSolvable(string s) {
    int inversions = 0;

    for (int i = 0; i < 9; i++) {
        for (int j = i + 1; j < 9; j++) {
            if (s[i] != '0' && s[j] != '0' &&
                s[i] > s[j]) {
                inversions++;
            }
        }
    }

    return inversions % 2 == 0;
}

// Display puzzle
void display(string s) {
    for (int i = 0; i < 9; i++) {
        cout << s[i] << " ";

        if (i % 3 == 2)
            cout << endl;
    }
    cout << endl;
}

// BFS algorithm
void solve(string start) {
    queue<string> q;

    unordered_map<string, string> parent;
    unordered_map<string, char> direction;

    q.push(start);
    parent[start] = "";

    while (!q.empty()) {
        string current = q.front();
        q.pop();

        if (current == goal) {
            string path = "";
            string state = goal;

            while (state != start) {
                path += direction[state];
                state = parent[state];
            }

            reverse(path.begin(), path.end());

            cout << "\nSolution Found!\n";
            cout << "Number of moves: "
                 << path.length() << endl;
            cout << "Moves: " << path << endl;

            // Display all states in solution
            state = start;
            cout << "\nInitial State:\n";
            display(state);

            for (char move : path) {
                int pos = state.find('0');
                int x = pos / 3;
                int y = pos % 3;

                int k = 0;
                while (moves[k] != move)
                    k++;

                int nx = x + dx[k];
                int ny = y + dy[k];

                swap(state[x * 3 + y],
                     state[nx * 3 + ny]);

                cout << "Move " << move << ":\n";
                display(state);
            }

            return;
        }

        int pos = current.find('0');
        int x = pos / 3;
        int y = pos % 3;

        for (int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            if (isValid(nx, ny)) {
                string next = current;

                swap(next[x * 3 + y],
                     next[nx * 3 + ny]);

                if (parent.find(next) == parent.end()) {
                    q.push(next);
                    parent[next] = current;
                    direction[next] = moves[i];
                }
            }
        }
    }

    cout << "No solution exists!\n";
}

int main() {
    string start = "";
    set<char> digits;

    cout << "Enter the 8 puzzle (0 for blank):\n";

    for (int i = 0; i < 9; i++) {
        char c;
        cin >> c;

        if (c < '0' || c > '8' || digits.count(c)) {
            cout << "Invalid input! Enter digits 0 to 8 exactly once.\n";
            return 0;
        }

        digits.insert(c);
        start += c;
    }

    if (!isSolvable(start)) {
        cout << "No solution exists!\n";
        return 0;
    }

    solve(start);

    return 0;
}
