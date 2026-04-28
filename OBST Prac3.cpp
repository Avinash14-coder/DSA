#include<iostream>
#include<climits>
using namespace std;

int sum(int freq[], int i, int j) {
    int s = 0;
    for(int k = i; k <= j; k++) {
        s += freq[k];
    }
    return s;
}

int optimalSearchTree(int keys[], int freq[], int n) {
    int** cost = new int*[n];
    for(int i = 0; i < n; i++) {
        cost[i] = new int[n];
    }

    for(int i = 0; i < n; i++) {
        cost[i][i] = freq[i];
    }

    
    for(int L = 2; L <= n; L++) {
        for(int i = 0; i <= n - L; i++) {
            int j = i + L - 1;
            cost[i][j] = INT_MAX;
            int fsum = sum(freq, i, j);

            for(int r = i; r <= j; r++) {
                int left = (r > i) ? cost[i][r - 1] : 0;
                int right = (r < j) ? cost[r + 1][j] : 0;
                int c = left + right + fsum;

                if(c < cost[i][j]) {
                    cost[i][j] = c;
               }
      }
        }
    }

    int result = cost[0][n - 1];
    for(int i = 0; i < n; i++) {
        delete[] cost[i];
    }
    delete[] cost;

    return result;
}

int main() {
    int n;
    cout << "Enter number of keys: ";
    cin >> n;
    int* keys = new int[n];
    int* freq = new int[n];
    cout << "Enter keys:\n";
    for(int i = 0; i < n; i++) {
        cin >> keys[i];
    }
    cout << "Enter frequencies:\n";
    for(int i = 0; i < n; i++) {
        cin >> freq[i];
    }
    cout << "Optimal Cost: " << optimalSearchTree(keys, freq, n);
    delete[] keys;
    delete[] freq;

    return 0;
}

