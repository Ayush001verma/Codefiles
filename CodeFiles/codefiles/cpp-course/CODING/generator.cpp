#include <bits/stdc++.h>
using namespace std;

int main(int argc, char* argv[]) {
    int seed = argc > 1 ? atoi(argv[1]) : time(0);
    srand(seed);
    
    int t = 1;  // Number of test cases
    if (argc > 2) t = atoi(argv[2]);
    int n = argc > 3 ? atoi(argv[3]) : 10;
    
    cout << t << endl;
    
    for (int tc = 0; tc < t; tc++) {
        cout << n << endl;
        
        vector<int> perm(n);
        for (int i = 0; i < n; i++) perm[i] = i + 1;
        random_shuffle(perm.begin(), perm.end());
        
        for (int i = 0; i < n; i++) {
            cout << perm[i];
            if (i < n - 1) cout << " ";
        }
        cout << endl;
    }
    
    return 0;
}