#include <iostream>
using namespace std;

int sum(int freq[], int i, int j) {
    int s = 0;
    for (int k = i; k <= j; k++)
        s += freq[k];
    return s;
}

// OBST function
int obst(int keys[], int freq[], int n) {
    int cost[n][n];

    // Cost for single key
    for (int i = 0; i < n; i++)
        cost[i][i] = freq[i];

    // Length of chain
    for (int L = 2; L <= n; L++) {
        for (int i = 0; i <= n - L; i++) {
            int j = i + L - 1;
            cost[i][j] = 9999;

            for (int r = i; r <= j; r++) {
                int c = ((r > i) ? cost[i][r - 1] : 0) +
                        ((r < j) ? cost[r + 1][j] : 0) +
                        sum(freq, i, j);

                if (c < cost[i][j])
                    cost[i][j] = c;
            }
        }
    }

    return cost[0][n - 1];
}

int main() {
    int keys[] = {10, 20, 30};
    int freq[] = {2, 5, 1};
    int n = 3;

    cout << "Minimum cost of OBST: " << obst(keys, freq, n);

    return 0;
}