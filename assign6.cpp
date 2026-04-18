    #include <iostream>
using namespace std;

int main() {
    int n, W;
    cout << "Enter number of items: ";
    cin >> n;

    int p[n], w[n];

    cout << "Enter profits: ";
    for(int i = 0; i < n; i++) {
        cin >> p[i];
    }

    cout << "Enter weights: ";
    for(int i = 0; i < n; i++) {
        cin >> w[i];
    }

    cout << "Enter capacity: ";
    cin >> W;

    int dp[n+1][W+1];

    for(int i = 0; i <= n; i++) {
        for(int j = 0; j <= W; j++) {
            if(i == 0 || j == 0)
                dp[i][j] = 0;
        }
    }

    for(int i = 1; i <= n; i++) {
        for(int j = 0; j <= W; j++) {
            if(w[i-1] <= j) {
                dp[i][j] = max(dp[i-1][j], dp[i-1][j-w[i-1]] + p[i-1]);
            } else {
                dp[i][j] = dp[i-1][j];
            }
        }
    }

    cout << "\nDP Table:\n";
    for(int i = 0; i <= n; i++) {
        for(int j = 0; j <= W; j++) {
            cout << dp[i][j] << " ";
        }
        cout << endl;
    }

    cout << "\nMaximum profit: " << dp[n][W] << endl;

    cout << "\nSelected items:\n";

    int j = W;
    for(int i = n; i > 0; i--) {
        if(dp[i][j] != dp[i-1][j]) {
            cout << "Item " << i 
             << " (Profit=" << p[i-1] 
             << ", Weight=" << w[i-1] << ")\n";
            j = j - w[i-1];
        }
    }

    return 0;
}


