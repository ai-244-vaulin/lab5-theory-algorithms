#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric> 

using namespace std;

#define edge pair<int, int>

class Graph {
private:
    vector<pair<int, edge>> G; 
    vector<pair<int, edge>> T; 
    int *parent;
    int V; 
public:
    Graph(int V);
    void AddWeightedEdge(int u, int v, int w);
    int find_set(int i);
    void union_set(int u, int v);
    void kruskal();
    void print();
};

Graph::Graph(int V) {
    this->V = V;
    parent = new int[V];
    for (int i = 0; i < V; i++)
        parent[i] = i;
    G.clear();
    T.clear();
}

void Graph::AddWeightedEdge(int u, int v, int w) {
    G.push_back(make_pair(w, edge(u, v)));
}

int Graph::find_set(int i) {
    if (i == parent[i])
        return i;
    return parent[i] = find_set(parent[i]); 
}

void Graph::union_set(int u, int v) {
    parent[u] = parent[v];
}

void Graph::kruskal() {
    int i, uRep, vRep;
    
    sort(G.begin(), G.end()); 
    
    for (i = 0; i < G.size(); i++) {
        uRep = find_set(G[i].second.first);
        vRep = find_set(G[i].second.second);

        if (uRep != vRep) {
            T.push_back(G[i]); 
            union_set(uRep, vRep); 
        }
    }
}

void Graph::print() {
    long long total_weight = 0;
    cout << "\n--- Minimum Spanning Tree (Kruskal) ---\n";
    cout << "Edge (0-7): Weight" << endl;
    for (int i = 0; i < T.size(); i++) {
        cout << T[i].second.first << " - " << T[i].second.second << " : "
             << T[i].first;
        total_weight += T[i].first;
        cout << endl;
    }
    cout << "----------------------------------------\n";
    cout << "Total MST Weight: " << total_weight << endl;
}

int main() {
    Graph g(8);

    g.AddWeightedEdge(0, 1, 1); // 1-2, w=1
    g.AddWeightedEdge(0, 2, 6); // 1-3, w=6
    g.AddWeightedEdge(0, 3, 2); // 1-4, w=2

    g.AddWeightedEdge(1, 4, 9); // 2-5, w=9
    g.AddWeightedEdge(1, 5, 5); // 2-6, w=5

    g.AddWeightedEdge(2, 3, 4); // 3-4, w=4
    g.AddWeightedEdge(2, 5, 8); // 3-6, w=8
    g.AddWeightedEdge(2, 7, 9); // 3-8, w=9
    
    g.AddWeightedEdge(3, 4, 1); // 4-5, w=1
    
    g.AddWeightedEdge(4, 6, 6); // 5-7, w=6
    
    g.AddWeightedEdge(5, 6, 2); // 6-7, w=2
    
    g.AddWeightedEdge(6, 7, 4); // 7-8, w=4

    g.kruskal();
    g.print();

    return 0;
}