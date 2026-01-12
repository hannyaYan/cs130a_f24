#include <map>
#include <set>
#include <random>
#include <iostream>
#include <fstream>
#include "BloomFilter.h"
using namespace std;


BloomFilter::BloomFilter(HashType type, int universeSize, int numInputs, int k, int prime) : hashType(type), N(universeSize), n(numInputs), k(k), p(prime) {
    if (hashType == SEED_BASED) {
        random_device rd;       // Non-deterministic random seed
        mt19937 rng(rd());      // Mersenne Twister random number generator
        for (int i = 0; i < k; ++i) {
            seeds.push_back(rng() % N);
        }
    } else if (hashType == PRIME_MOD) {
        random_device rd;       // Non-deterministic random seed
        mt19937 rng(rd());      // Mersenne Twister random number generator
        uniform_int_distribution<int> dist_a(1, p - 1);
        uniform_int_distribution<int> dist_b(0, p - 1);
        for (int i = 0; i < k; ++i) {
            int a = dist_a(rng);
            int b = dist_b(rng);
            coefficients.push_back(make_pair(a, b));
        }
    } else {
        cout << "Invalid HashType" << endl;
    }
}

void BloomFilter::add(int x) {
    for (int i = 0; i < k; ++i) {
        int index = (hashType == SEED_BASED) ? seedBasedHash(x, i) : primeModHash(x, i);
        bitTable.set(index);
    }
}

bool BloomFilter::check(int x) {
    for (int i = 0; i < k; ++i) {
        int index = (hashType == SEED_BASED) ? seedBasedHash(x, i) : primeModHash(x, i);
        if (!bitTable.test(index)) {
            return false;  // If any bit is not set, return false
        }
    }
    return true;  // All bits are set
}

int BloomFilter::primeModHash(int x, int i) const {
    int a = coefficients[i].first;
    int b = coefficients[i].second;
    return ((a * x + b) % p) % bitTable.size();
}

int BloomFilter::seedBasedHash(int x, int i) const {
    mt19937 rng(x + seeds[i]);
    return rng() % bitTable.size();
}

void BloomFilter::testDistribution() const {
    map<int, int> frequency;

    random_device rd;       // Non-deterministic random seed
    mt19937 rng(rd());      // Mersenne Twister random number generator

    for (int i = 0; i < n; ++i) {
        int x = rng() % N;  // Generate random input
        
        for (int j = 0; j < k; ++j) {
            int index = (hashType == SEED_BASED) ? seedBasedHash(x, j) : primeModHash(x, j);
            frequency[index]++;
        }
    }

    // Open a file to write the output
    //ofstream outFile("primeHash.txt");
    ofstream outFile("seedHash.txt");
    if (!outFile) {
        cerr << "Failed to open output file." << endl;
        return;
    }

    // Write results to the file
    for (const auto& [index, freq] : frequency) {
        outFile << index << ", " << freq << endl;
    }

    // Close the file
    outFile.close();
}

void BloomFilter::testFalsePositive() {
    int falsePositives = 0;
    set<int> added;

    random_device rd;       // Non-deterministic random seed
    mt19937 rng(rd());      // Mersenne Twister random number generator

    for (int i = 0; i < n; ++i) {
        int x = rng() % N;  // Generate random input
        added.insert(x);

        if (check(x) && added.find(x) != added.end()) {
            falsePositives++;
        }
        add(x);
    }

    // Open a file to append the output
    ofstream outFile("primeHashFP.txt", ios::app);
    //ofstream outFile("seedHashFP.txt", ios::app);
    if (!outFile) {
        cerr << "Failed to open output file." << endl;
        return;
    }

    // Write results to the file
    outFile << static_cast<double>(falsePositives) /n << endl;

    // Close the file
    outFile.close();
    cout << "Results written to primeHashFP.txt" << endl;
    //cout << "Results written to seedHashFP.txt" << endl;
}