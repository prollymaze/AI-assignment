#include <iostream>
#include <string>
#include <queue>
#include <unordered_map>
#include <vector>
#include <algorithm>
using namespace std;

const string GOAL = "123456780";

void printState(const string& s) {
    for (int i = 0; i < 9; i++) {
        cout << (s[i] == '0' ? ' ' : s[i]) << ' ';
        if (i % 3 == 2) cout << '\n';
    }
    cout << '\n';
}

bool isSolvable(const string& s) {
    int inv = 0;
    for (int i = 0; i < 9; i++)
        for (int j = i + 1; j < 9; j++)
            if (s[i] != '0' && s[j] != '0' && s[i] > s[j])
                inv++;
    return inv % 2 == 0;
}

void solve(const string& start) {
    queue<string> q;
    unordered_map<string, string> parent;  

    q.push(start);
    parent[start] = "";

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    while (!q.empty()) {
        string cur = q.front();
        q.pop();

        if (cur == GOAL) break;

        int pos = cur.find('0');
        int r = pos / 3, c = pos % 3;

        for (int k = 0; k < 4; k++) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr < 0 || nr >= 3 || nc < 0 || nc >= 3) continue;

            string next = cur;
            swap(next[pos], next[nr * 3 + nc]);

            if (!parent.count(next)) {
                parent[next] = cur;
                q.push(next);
            }
        }
    }

    
    vector<string> path;
    for (string s = GOAL; s != ""; s = parent[s])
        path.push_back(s);
    reverse(path.begin(), path.end());

    for (const string& s : path)
        printState(s);

    cout << "Total moves: " << path.size() - 1 << endl;
}

int main() {
    string start;
    cout << "Enter 9 digits row-wise (0 = blank), e.g. 123405786: ";
    cin >> start;

    string check = start;
    sort(check.begin(), check.end());
    if (check != "012345678") {
        cout << "Invalid input!\n";
        return 0;
    }

    if (!isSolvable(start)) {
        cout << "This puzzle is not solvable.\n";
        return 0;
    }

    solve(start);
    return 0;
}
