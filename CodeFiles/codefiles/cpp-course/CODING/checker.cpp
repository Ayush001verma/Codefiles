#include "testlib.h"
#include <vector>
#include <algorithm>
#include <set>
using namespace std;

vector<int> readPermutation(InStream& stream, int n, int testCase) {
    vector<int> perm(n);
    set<int> seen;
    
    for (int i = 0; i < n; i++) {
        perm[i] = stream.readInt(1, n, format("perm[%d] in test case %d", i + 1, testCase).c_str());
        if (seen.count(perm[i])) {
            quitf(_pe, "Test case %d: Array is not a permutation - duplicate element %d", testCase, perm[i]);
        }
        seen.insert(perm[i]);
    }
    
    return perm;
}

int main(int argc, char* argv[]) {
    registerTestlibCmd(argc, argv);
    
    int t = inf.readInt(); // number of test cases
    
    for (int testCase = 1; testCase <= t; testCase++) {
        int n = inf.readInt();
        vector<int> original = readPermutation(inf, n, testCase);
        
        // Read participant's output
        int participantElement = ouf.readInt(1, n, format("element to move in test case %d", testCase).c_str());
        vector<int> participantArray = readPermutation(ouf, n, testCase);
        
        // Read jury's output  
        int juryElement = ans.readInt(1, n, format("jury element to move in test case %d", testCase).c_str());
        vector<int> juryArray = readPermutation(ans, n, testCase);
        
        // Check if participant's move is valid
        // The moved element should appear exactly once in the original array
        int countInOriginal = 0;
        for (int x : original) {
            if (x == participantElement) countInOriginal++;
        }
        if (countInOriginal != 1) {
            quitf(_wa, "Test case %d: Element %d to move doesn't exist exactly once in original array", 
                  testCase, participantElement);
        }
        
        // Check if the participant's final array is a valid permutation of the original
        vector<int> sortedOriginal = original;
        vector<int> sortedParticipant = participantArray;
        sort(sortedOriginal.begin(), sortedOriginal.end());
        sort(sortedParticipant.begin(), sortedParticipant.end());
        
        if (sortedOriginal != sortedParticipant) {
            quitf(_wa, "Test case %d: Final array is not a permutation of original array", testCase);
        }
        
        // Check if the move was done correctly (element removed from one position and inserted in another)
        vector<int> originalWithoutElement;
        for (int x : original) {
            if (x != participantElement) {
                originalWithoutElement.push_back(x);
            }
        }
        
        vector<int> finalWithoutElement;
        int insertPosition = -1;
        for (int i = 0; i < n; i++) {
            if (participantArray[i] == participantElement) {
                insertPosition = i;
            } else {
                finalWithoutElement.push_back(participantArray[i]);
            }
        }
        
        if (originalWithoutElement != finalWithoutElement) {
            quitf(_wa, "Test case %d: Invalid move operation - other elements were changed", testCase);
        }
        
        // EXACT MATCH CHECK - No multiple solutions allowed
        if (participantElement != juryElement) {
            quitf(_wa, "Test case %d: Wrong element moved. Expected to move %d, but moved %d", 
                  testCase, juryElement, participantElement);
        }
        
        if (participantArray != juryArray) {
            quitf(_wa, "Test case %d: Final permutation doesn't match expected output", testCase);
        }
    }
    
    quitf(_ok, "%d test cases passed", t);
}