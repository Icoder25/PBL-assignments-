#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

class NQueenSolver {
public:
    int n;
    vector<int> x;

    bool place(int k, int i) {
        for (int j = 1; j < k; j++) {
            if (x[j] == i || abs(x[j] - i) == abs(j - k)) {
                return false;
            }
        }
        return true;
    }

    void solve(int k) {
        for (int i = 1; i <= n; i++) {
            if (place(k, i)) {
                x[k] = i;
                if (k == n) {
                    for (int j = 1; j <= n; j++) {
                        cout << x[j] << " ";
                    }
                    cout << endl;
                } else {
                    solve(k + 1);
                }
            }
        }
    }

public:
    NQueenSolver(int num) {
        n = num;
        x.resize(n + 1);
    }

    void findSolutions() {
        solve(1);
    }
};

int main() {
    int n;
    cin >> n;

    NQueenSolver queen(n);
    queen.findSolutions();

    return 0;
}