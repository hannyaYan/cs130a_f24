#include <iostream>
#include "BloomFilter.h"
using namespace std;

int main() {
    int universeSize = 1000000;
    int numInputs = 10000;
    //int numFunctions = 9;

    // BloomFilter primeFilter(PRIME_MOD, numFunctions, 1000003);
    // cout << "Testing Prime-Mod Hash Function:" << endl;
    // primeFilter.testDistribution(universeSize, numInputs);

    // BloomFilter seedFilter(SEED_BASED, numFunctions, 0);
    // cout << "Testing Seed-Based Hash Function:" << endl;
    // seedFilter.testDistribution(universeSize, numInputs);

    for (int k = 1; k <= 40; k++) {
        BloomFilter primeFilter(SEED_BASED, universeSize, numInputs, k, 1000003);
        primeFilter.testFalsePositive();
        
        // BloomFilter seedFilter(SEED_BASED, universeSize, numInputs, k, 0);
        // seedFilter.testFalsePositive();
    }

    return 0;
}
