#ifndef BLOOMFILTER_H
#define BLOOMFILTER_H

#include <bitset>
#include <vector>
using namespace std;

enum HashType {PRIME_MOD, SEED_BASED};

class BloomFilter {
private:
    bitset<100000> bitTable;                // Adjust size as needed
    vector<int> seeds;                      // For seed-based hash
    vector<pair<int, int>> coefficients;    // For prime-mod hash
    HashType hashType;
    int N; 
    int n;
    int k;
    int p;

public:
    BloomFilter(HashType type, int universeSize, int numInputs, int k, int prime);

    void add(int x);
    bool check(int x);

    void testDistribution() const;
    void testFalsePositive();

private:
    int primeModHash(int x, int i) const;
    int seedBasedHash(int x, int i) const;
};

#endif
