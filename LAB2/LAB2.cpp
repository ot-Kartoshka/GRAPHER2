#include <iostream>
#include <vector>
#include <list>
#include <random>
#include <ctime>
#include <iomanip>

using namespace std;


class Graph {
protected:
    int n;          
    bool weighted;  
    bool directed;  

public:
    Graph(int n, bool directed = false, bool weighted = false)
        : n(n), weighted(weighted), directed(directed) {
    }

    virtual void addVertex() = 0;
    virtual void addEdge(int u, int v, int w = 1) = 0;
    virtual void removeVertex(int v) = 0;
    virtual void removeEdge(int u, int v) = 0;
    virtual void print() const = 0;

    virtual vector<vector<int>> toAdjMatrix() const = 0;
    virtual void fromAdjMatrix(const vector<vector<int>>& mat) = 0;

    bool isDirected() const { return directed; }
    bool isWeighted() const { return weighted; }
    int verticesCount() const { return n; }

    virtual ~Graph() {}
};

// Список суміжності
class AdjacencyListGraph : public Graph {
protected:
    vector<list<pair<int, int>>> adj;

public:
    AdjacencyListGraph(int n, bool directed = false, bool weighted = false)
        : Graph(n, directed, weighted), adj(n) {
    }

    void addVertex() override {
        adj.push_back(list<pair<int, int>>());
        n++;
    }

    void addEdge(int u, int v, int w = 1) override {
        if (!weighted) w = 1;
        adj[u].push_back(make_pair(v, w));
        if (!directed) adj[v].push_back(make_pair(u, w));
    }

    void removeVertex(int v) override {
        if (v >= n) return;
        adj.erase(adj.begin() + v);
        n--;
        for (size_t i = 0; i < adj.size(); i++) {
            for (auto it = adj[i].begin(); it != adj[i].end();) {
                if (it->first == v) {
                    it = adj[i].erase(it);
                }
                else {
                    if (it->first > v) it->first--;
                    ++it;
                }
            }
        }
    }

    void removeEdge(int u, int v) override {
        adj[u].remove_if([&](pair<int, int> p) { return p.first == v; });
        if (!directed)
            adj[v].remove_if([&](pair<int, int> p) { return p.first == u; });
    }

    vector<vector<int>> toAdjMatrix() const override {
        vector<vector<int>> mat(n, vector<int>(n, 0));
        for (size_t u = 0; u < adj.size(); u++) {
            for (auto it = adj[u].begin(); it != adj[u].end(); ++it) {
                int v = it->first;
                int w = it->second;
                mat[u][v] = w;
            }
        }
        return mat;
    }

    void fromAdjMatrix(const vector<vector<int>>& mat) override {
        n = (int)mat.size();
        adj.assign(n, list<pair<int, int>>());
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (mat[i][j] != 0) {
                    adj[i].push_back(make_pair(j, mat[i][j]));
                }
            }
        }
    }

    void print() const override {
        for (size_t i = 0; i < adj.size(); i++) {
            cout << i << ": ";
            for (auto it = adj[i].begin(); it != adj[i].end(); ++it) {
                int v = it->first;
                int w = it->second;
                if (weighted) cout << "(" << v << "," << w << ") ";
                else cout << v << " ";
            }
            cout << "\n";
        }
    }
};

// Неорієнтований
class UndirectedGraph : public AdjacencyListGraph {
public:
    UndirectedGraph(int n, bool weighted = false)
        : AdjacencyListGraph(n, false, weighted) {
    }
};

// Орієнтований
class DirectedGraph : public AdjacencyListGraph {
public:
    DirectedGraph(int n, bool weighted = false)
        : AdjacencyListGraph(n, true, weighted) {
    }
};

// Зважений
class WeightedGraph : public AdjacencyListGraph {
public:
    WeightedGraph(int n, bool directed = false)
        : AdjacencyListGraph(n, directed, true) {
    }
};

// Генерація графа
class RandomGraphGenerator {
public:
    template <typename G>
    static G generate(int n, double p, int minW = 1, int maxW = 10) {
        G g(n);
        random_device rd;
        mt19937 gen(rd());
        uniform_real_distribution<> prob(0.0, 1.0);
        uniform_int_distribution<> weight(minW, maxW);

        for (int i = 0; i < n; i++) {
            for (int j = (g.isDirected() ? 0 : i + 1); j < n; j++) {
                if (i == j) continue;
                if (prob(gen) < p) {
                    int w = g.isWeighted() ? weight(gen) : 1;
                    g.addEdge(i, j, w);
                }
            }
        }
        return g;
    }
};

// Tasting
int main() {
    cout << "Undirected Graph: \n";
    UndirectedGraph g1(5);
    g1.addEdge(0, 1);
    g1.addEdge(0, 2);
    g1.addEdge(3, 4);
    g1.print();

    cout << "\nDirected Graph: \n";
    DirectedGraph g2(4);
    g2.addEdge(0, 1);
    g2.addEdge(1, 2);
    g2.addEdge(2, 3);
    g2.print();

    cout << "\nWeighted Graph: \n";
    WeightedGraph g3(4, false);
    g3.addEdge(0, 1, 5);
    g3.addEdge(1, 2, 7);
    g3.addEdge(2, 3, 2);
    g3.print();

    cout << "\nRandom Graph:\n";
    auto g4 = RandomGraphGenerator::generate<WeightedGraph>(6, 0.4, 1, 20);
    g4.print();

    cout << "\nAdjacency List Graph g4: \n";
    auto mat = g4.toAdjMatrix();
    for (size_t i = 0; i < mat.size(); i++) {
        for (size_t j = 0; j < mat[i].size(); j++) {
            cout << setw(5) << mat[i][j] << " ";
        }
        cout << "\n";
    }

    return 0;
}
