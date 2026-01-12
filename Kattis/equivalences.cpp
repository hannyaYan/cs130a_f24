#include <iostream>
#include <vector>
#include <stack>
#include <unordered_set>
using namespace std;

struct Statement{
    int num;
    int cc_num;
    bool visited;
    vector<Statement*> impliesTo;
    vector<Statement*> impliesBy;
};

void DFS(Statement* v, stack<int>& post) {
    v->visited = true;
    for (Statement* w : v->impliesTo) {
        if (!w->visited) DFS(w, post);
    }
    post.push(v->num);
}

void explore(Statement* v, int component_num, vector<Statement*>& components) {
    v->visited = true;
    v->cc_num = component_num;
    components.push_back(v);
    for (Statement* w : v->impliesTo) {
        if (!w->visited) explore(w, component_num, components);
    }
}

void findSCCs(int n, vector<Statement*>& adj_list, vector<unordered_set<Statement*>>& SCCs) {
    stack<int> postNumStack;
    vector<Statement*> reversed_adj_list(n + 1);
    for (int i = 1; i <= n; i++) {
        reversed_adj_list[i] = new Statement{i, 0, false, {}, {}};
    }
    for (int i = 1; i <= n; i++) {
        for (Statement* stmt : adj_list[i]->impliesTo) {
            reversed_adj_list[stmt->num]->impliesTo.push_back(reversed_adj_list[i]);
        }
    }

    for (int i = 1; i <= n; i++) {
        if (!reversed_adj_list[i]->visited) {
            DFS(reversed_adj_list[i], postNumStack);
        }
    }
    for (int i = 1; i <= n; i++) {
        delete reversed_adj_list[i];
    }

    int component_num = 0;
    vector<Statement*> components;
    while (!postNumStack.empty()) {
        int v = postNumStack.top();
        postNumStack.pop();

        if (!adj_list[v]->visited) {
            explore(adj_list[v], component_num, components);
            unordered_set<Statement*> componentSet(components.begin(), components.end());
            SCCs.push_back(componentSet);
            components.clear();
            component_num++;
        }
    }
}

int countSourceSinkSSC(int n, vector<Statement*>& adj_list) {
    vector<unordered_set<Statement*>> SCCs;
    findSCCs(n, adj_list, SCCs);

    if (SCCs.size() == 1) return 0;

    int source = 0;
    int sink = 0;
    int solo = 0;

    for (const auto& SCC : SCCs) {
        int incomes = 0;
        int outcomes = 0;

        for (Statement* v : SCC) {
            for (Statement* u : v->impliesBy) {
                if (SCC.find(u) == SCC.end()) {
                    incomes++;
                    if (incomes > 0 && outcomes > 0) break;
                }
            }

            for (Statement* w : v->impliesTo) {
                if (SCC.find(w) == SCC.end()) {
                    outcomes++;
                    if (incomes > 0 && outcomes > 0) break;
                }
            }

            if (incomes > 0 && outcomes > 0) break;
        }

        if (incomes == 0 && outcomes == 0) {
            solo++;
        } else {
            if (incomes == 0) source++;
            if (outcomes == 0) sink++;
        }
        
    }

    return max(source, sink)+solo;
}


int main() {
    std::ios::sync_with_stdio(false); std::cin.tie(NULL);
    int testcases;
    cin >> testcases;

    for (int i = 0; i < testcases; i++) {
        int n, m;
        cin >> n >> m;

        if (n<=1) {
            cout << 0 << '\n';
        } else if (m==0) {
            cout << n << '\n';
        } else {
            vector<Statement*> adj_list(n+1);

            for (int j = 1; j <= n; j++) {
                adj_list[j] = new Statement{j, 0, false, {}, {}};
            }

            for (int j = 0; j < m; j++) {
                int s1, s2;
                cin >> s1 >> s2;
                adj_list[s1]->impliesTo.push_back(adj_list[s2]);
                adj_list[s2]->impliesBy.push_back(adj_list[s1]);
            }

            cout << countSourceSinkSSC(n, adj_list) << '\n';

            for (int j = 1; j <= n; j++) {
                delete adj_list[j];
            }
        }
    }

    return 0;
}