//2481102419ManasJyotiNath2024-2028

#include <bits/stdc++.h>
#define N 3
using namespace std;

class State {
public:
    int board[N][N];
    int g, f;

    State() {
        g = 0;
        f = 0;
    }

    // Count misplaced tiles (excluding blank)
    static int heuristic(State a, State b) {
        int count = 0;

        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (a.board[i][j] != 0 &&
                    a.board[i][j] != b.board[i][j]) {
                    count++;
                }
            }
        }
        return count;
    }

    bool operator == (const State& a) const {
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (board[i][j] != a.board[i][j])
                    return false;
            }
        }
        return true;
    }

    void print() const {
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++)
                cout << board[i][j] << " ";
            cout << "\n";
        }

        cout << "g = " << g << " | f = " << f << "\n\n";
    }
};

string getKey(State s) {
    string key = "";

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            key += char('0' + s.board[i][j]);

    return key;
}

bool lowerF(State a, State b) {
    return a.f < b.f;
}

bool isValidPuzzle(State s) {
    bool found[9] = {false};

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int value = s.board[i][j];

            if (value < 0 || value > 8 || found[value])
                return false;

            found[value] = true;
        }
    }
    return true;
}

// Check whether start and goal have matching inversion parity
int getParity(State s) {
    int arr[9], k = 0, inversions = 0;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (s.board[i][j] != 0)
                arr[k++] = s.board[i][j];
        }
    }

    for (int i = 0; i < k; i++) {
        for (int j = i + 1; j < k; j++) {
            if (arr[i] > arr[j])
                inversions++;
        }
    }

    return inversions % 2;
}

void reconstructPath(
    string key,
    unordered_map<string, string>& parent,
    unordered_map<string, State>& states
) {
    vector<string> path;

    while (true) {
        path.push_back(key);

        if (parent.find(key) == parent.end())
            break;

        key = parent[key];
    }

    reverse(path.begin(), path.end());

    cout << "\nSolution path:\n\n";

    for (string k : path)
        states[k].print();

    cout << "Total moves: " << path.size() - 1 << "\n";
}

bool astar(State start, State goal) {

    vector<State> openSet;
    unordered_set<string> closedSet;

    unordered_map<string, string> parent;
    unordered_map<string, State> states;
    unordered_map<string, int> bestG;

    start.g = 0;
    start.f = State::heuristic(start, goal);

    openSet.push_back(start);

    string startKey = getKey(start);
    states[startKey] = start;
    bestG[startKey] = 0;

    while (!openSet.empty()) {

        sort(openSet.begin(), openSet.end(), lowerF);

        State current = openSet[0];
        openSet.erase(openSet.begin());

        string currentKey = getKey(current);

        if (closedSet.count(currentKey))
            continue;

        if (current == goal) {
            reconstructPath(currentKey, parent, states);
            return true;
        }

        closedSet.insert(currentKey);

        int x = 0, y = 0;

        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (current.board[i][j] == 0) {
                    x = i;
                    y = j;
                }
            }
        }

        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, 1, -1};

        for (int k = 0; k < 4; k++) {

            int nx = x + dx[k];
            int ny = y + dy[k];

            if (nx < 0 || nx >= N || ny < 0 || ny >= N)
                continue;

            State next = current;

            swap(next.board[x][y], next.board[nx][ny]);

            string nextKey = getKey(next);

            if (closedSet.count(nextKey))
                continue;

            int newG = current.g + 1;

            if (bestG.find(nextKey) == bestG.end() ||
                newG < bestG[nextKey]) {

                next.g = newG;
                next.f = next.g + State::heuristic(next, goal);

                bestG[nextKey] = newG;
                parent[nextKey] = currentKey;
                states[nextKey] = next;

                // Update existing state or insert a new one
                bool exists = false;

                for (State& s : openSet) {
                    if (s == next) {
                        s = next;
                        exists = true;
                        break;
                    }
                }

                if (!exists)
                    openSet.push_back(next);
            }
        }
    }

    return false;
}

int main() {

    State start, goal;

    cout << "Enter initial puzzle (use 0 for blank):\n";

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            cin >> start.board[i][j];
    }

    cout << "\nEnter goal puzzle:\n";

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            cin >> goal.board[i][j];
    }

    if (!isValidPuzzle(start) || !isValidPuzzle(goal)) {
        cout << "\nInvalid puzzle! Enter numbers 0 to 8 exactly once.\n";
        return 0;
    }

    if (getParity(start) != getParity(goal)) {
        cout << "\nNo solution exists for this initial and goal configuration.\n";
        return 0;
    }

    if (astar(start, goal))
        cout << "\nSUCCESS! Goal state reached.\n";
    else
        cout << "\nFAIL! No solution found.\n";

    return 0;
}

