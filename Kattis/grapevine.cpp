#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <queue>
using namespace std;

struct Person{
    string name;
    int level;
    vector<Person*> neighbors;
    unordered_set<Person*> heardFrom;
};

int rumorSpread(int d, unordered_map<string, Person*>& people, const string& r) {
    unordered_set<Person*> haveHeardRumor;
    haveHeardRumor.insert(people[r]);

    queue<Person*> spreaders;
    spreaders.push(people[r]);

    for (int i = 0; i < d; i++) {
        unordered_set<Person*> newSpreadersForTmr;
        for (int j = 0; j < spreaders.size(); j++) {
            Person* s = spreaders.front();
            spreaders.pop();
            for (auto& n : s->neighbors) {
                if (n->heardFrom.find(s) == n->heardFrom.end()) {
                    n->heardFrom.insert(s);
                    haveHeardRumor.insert(n);
                }
                if (n->heardFrom.size() == n->level) {
                    newSpreadersForTmr.insert(n);
                }
            }
        }
        for (auto& newS : newSpreadersForTmr) {
            spreaders.push(newS);
        }
    }

    return haveHeardRumor.size()-1;
}

int main() {
    std::ios::sync_with_stdio(false); std::cin.tie(NULL);

    int n, m ,d;
    cin >> n >> m >> d;

    unordered_map<string, Person*> people;
    for (int i = 0; i < n; i++) {
        string s;
        int t;
        cin >> s >> t;
        people[s] = new Person{s, t, {}, {}};
    }

    for (int i = 0; i < m; i++) {
        string u, v;
        cin >> u >> v;
        people[u]->neighbors.push_back(people[v]);
        people[v]->neighbors.push_back(people[u]);
    }

    string r;
    cin >> r;
    cout << rumorSpread(d, people, r) << '\n';

    for (auto& p : people) {
        delete p.second;
    }

    return 0;
}