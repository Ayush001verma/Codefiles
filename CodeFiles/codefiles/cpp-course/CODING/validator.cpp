#include "testlib.h"
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int t = inf.readInt(1, 100'000, "t"); // number of test cases
    inf.readEoln();

    long long sumsq = 0;

    for (int tc = 1; tc <= t; ++tc) {
        setTestCase(tc); // Add setTestCase call
        
        int n = inf.readInt(1, 5000, "n");
        inf.readEoln();

        vector<int> a = inf.readInts(n, 1, n, "a_i");
        inf.readEoln();

        // Check permutation validity (all distinct)
        vector<int> seen(n + 1, 0);
        for (int x : a) {
            ensuref(!seen[x], "Duplicate element %d in test case %d", x, tc);
            seen[x] = 1;
        }

        sumsq += 1LL * n * n;
        ensuref(sumsq <= 100'000, "Sum of n^2 exceeds 1e5 (current sum = %lld)", sumsq);
    }

    inf.readEof();
}