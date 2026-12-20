// ============================================================
// DATA STRUCTURES AND ALGORITHMS - ASSIGNMENT 4
// Student Name : Muhammad Hammad
// Roll Number  : F24-0613
// RR = 13, T = 1, U = 3
// ============================================================
#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
using namespace std;

const int RR = 13;
const string STUDENT_NAME = "Muhammad Hammad";
const string ROLL_NO = "F24-0613";
const int M = 11 + (RR % 5);          // hash table size = 14
const int START = RR % 7;             // 6
const int DEST = (RR + 3) % 7;        // 2

void banner() {
    time_t now = time(0);
    tm* lt = localtime(&now);
    char d[32], t[32];
    strftime(d, sizeof d, "%d-%m-%Y", lt);
    strftime(t, sizeof t, "%H:%M:%S", lt);
    cout << "========================================================\n"
         << "DATA STRUCTURES AND ALGORITHMS\n"
         << "ASSIGNMENT 4\n"
         << "Student Name : Muhammad Hammad\n"
         << "Roll Number  : F24-0613\n"
         << "Date         : " << d << "\n"
         << "Time         : " << t << "\n"
         << "========================================================\n";
}

// ====================== PART 1 : HASHING ======================
// 10 distinct places (EDIT these to your own real places if you want; keep exact spelling when searching)
const int NK = 10;
string KEYS[NK] = {
    "Home of Muhammad Hammad", "Haripur University", "DHQ Hospital Haripur", "Haripur Main Bazaar",
    "Haripur Bus Stand", "Hattar Industrial Estate", "Khanpur Dam", "Tarbela Dam",
    "Fruit Mandi Haripur", "Government College Haripur"};

int asciiSum(const string& s) { int sum = 0; for (size_t i = 0; i < s.size(); i++) sum += (unsigned char)s[i]; return sum; }
int hashKey(const string& s) { return (asciiSum(s) + RR) % M; }

void showHashCalc() {
    cout << "Hash table size m = 11 + (" << RR << " mod 5) = " << M << "\n"
         << "h(key) = (ASCII sum + " << RR << ") mod " << M << "\n\n";
    cout << left << setw(4) << "No" << setw(30) << "Key" << setw(12) << "ASCII sum" << "Index\n";
    for (int i = 0; i < NK; i++)
        cout << setw(4) << i + 1 << setw(30) << KEYS[i] << setw(12) << asciiSum(KEYS[i]) << hashKey(KEYS[i]) << "\n";
}

struct CNode { string key; CNode* next; };
class ChainTable {
    CNode* t[M]; int count, collisions;
public:
    ChainTable() : count(0), collisions(0) { for (int i = 0; i < M; i++) t[i] = 0; }
    ~ChainTable() { for (int i = 0; i < M; i++) while (t[i]) { CNode* x = t[i]; t[i] = x->next; delete x; } }
    void insert(const string& k) {
        int idx = hashKey(k);
        CNode* n = new CNode{k, 0};
        cout << "  " << left << setw(28) << k << " sum=" << setw(5) << asciiSum(k) << " index=" << setw(2) << idx << right;
        if (!t[idx]) { t[idx] = n; cout << "\n"; }
        else {
            collisions++;
            cout << "  <-- COLLISION\n";
            CNode* c = t[idx]; while (c->next) c = c->next; c->next = n;
        }
        count++;
    }
    bool search(const string& k) {
        int idx = hashKey(k); int steps = 0;
        for (CNode* c = t[idx]; c; c = c->next) { steps++; if (c->key == k) { cout << "  \"" << k << "\" FOUND at index " << idx << " (position " << steps << " in chain)\n"; return true; } }
        cout << "  \"" << k << "\" NOT FOUND (checked index " << idx << ", " << steps << " node(s))\n"; return false;
    }
    bool remove(const string& k) {
        int idx = hashKey(k); CNode *c = t[idx], *p = 0;
        while (c && c->key != k) { p = c; c = c->next; }
        if (!c) { cout << "  Delete failed: \"" << k << "\" not present\n"; return false; }
        if (p) p->next = c->next; else t[idx] = c->next;
        delete c; count--; cout << "  Deleted \"" << k << "\" from index " << idx << "\n"; return true;
    }
    void display() {
        for (int i = 0; i < M; i++) {
            cout << "  [" << setw(2) << i << "] ";
            int len = 0;
            for (CNode* c = t[i]; c; c = c->next) { cout << c->key << " -> "; len++; }
            cout << "NULL";
            if (len > 1) cout << "   <-- COLLISION CHAIN (" << len << " keys)";
            cout << "\n";
        }
    }
    int getCollisions() { return collisions; }
    double loadFactor() { return (double)count / M; }
    int getCount() { return count; }
};

int chainCollisions = 0, probeCollInsertions = 0;

void part1B() {
    cout << "\n===== PART 1B: HASH TABLE USING SEPARATE CHAINING =====\n";
    cout << "m = " << M << ", h(key) = (ASCII sum + " << RR << ") mod " << M << "\n";
    cout << "\n-- Inserting all 10 keys --\n";
    ChainTable ct;
    for (int i = 0; i < NK; i++) { ct.insert(KEYS[i]); }
    chainCollisions = ct.getCollisions();
    cout << "\n-- Complete hash table --\n"; ct.display();
    cout << "\nInsertion collisions (chaining): " << chainCollisions << "\n";
    cout << "\n-- Search existing key --\n"; ct.search(KEYS[1]);
    cout << "-- Search missing key --\n"; ct.search("Haripur Zoo");
    cout << "\n-- Delete existing key --\n"; ct.remove(KEYS[3]);
    ct.display();
    cout << fixed << setprecision(4) << "\nLoad factor = " << ct.getCount() << " / " << M << " = " << ct.loadFactor() << "\n";
}

class ProbeTable {
    string slot[M]; bool used[M]; int collisions, collInsertions;
public:
    ProbeTable() : collisions(0), collInsertions(0) { for (int i = 0; i < M; i++) used[i] = false; }
    void insert(const string& k) {
        int home = hashKey(k), idx = home; bool coll = false;
        while (used[idx]) {
            if (!coll) { coll = true; collInsertions++; }
            collisions++;
            idx = (idx + 1) % M;
        }
        slot[idx] = k; used[idx] = true;
        cout << "  " << left << setw(28) << k << " home=" << setw(2) << home << " final=" << setw(2) << idx << right
             << (coll ? "  <-- COLLISION (probed)" : "") << "\n";
    }
    void display() {
        for (int i = 0; i < M; i++) cout << "  [" << setw(2) << i << "] " << (used[i] ? slot[i] : string("--- empty ---")) << "\n";
    }
    int getCollisions() { return collisions; }
    int getCollInsertions() { return collInsertions; }
};

void part1C() {
    cout << "\n===== PART 1C: HASH TABLE USING LINEAR PROBING =====\n";
    ProbeTable pt;
    for (int i = 0; i < NK; i++) pt.insert(KEYS[i]);
    cout << "\n-- Complete hash table --\n"; pt.display();
    cout << "\nInsertions that collided     : " << pt.getCollInsertions()
         << "\nTotal occupied positions hit : " << pt.getCollisions() << " (extra probes)\n";
    cout << "Chaining collisions (same 10 keys): ";
    int ch = 0, seen[M]; for (int i = 0; i < M; i++) seen[i] = 0;
    for (int i = 0; i < NK; i++) { int h = hashKey(KEYS[i]); if (seen[h]) ch++; seen[h]++; }
    cout << ch << "\n";
    cout << "Comparison: chaining stores colliding keys in the same bucket's list, so it only counts a collision when the home bucket is already used.\n"
         << "Linear probing can collide more, because keys pushed to neighbouring slots occupy positions that other keys need (clustering).\n";
}

// ====================== PART 2 : BST ======================
struct BNode { int key; BNode *l, *r; };
BNode* bInsert(BNode* n, int k) {
    if (!n) return new BNode{k, 0, 0};
    if (k < n->key) n->l = bInsert(n->l, k); else if (k > n->key) n->r = bInsert(n->r, k);
    return n;
}
bool bSearch(BNode* n, int k, int& steps) {
    while (n) { steps++; if (k == n->key) return true; n = (k < n->key) ? n->l : n->r; }
    return false;
}
BNode* bMin(BNode* n) { while (n->l) n = n->l; return n; }
BNode* bMax(BNode* n) { while (n->r) n = n->r; return n; }
BNode* bDelete(BNode* n, int k) {
    if (!n) return 0;
    if (k < n->key) n->l = bDelete(n->l, k);
    else if (k > n->key) n->r = bDelete(n->r, k);
    else {
        if (!n->l) { BNode* t = n->r; delete n; return t; }
        if (!n->r) { BNode* t = n->l; delete n; return t; }
        BNode* s = bMin(n->r);            // inorder successor
        n->key = s->key;
        n->r = bDelete(n->r, s->key);
    }
    return n;
}
int bHeight(BNode* n) { if (!n) return -1; int a = bHeight(n->l), b = bHeight(n->r); return 1 + (a > b ? a : b); }
void inorder(BNode* n) { if (n) { inorder(n->l); cout << n->key << " "; inorder(n->r); } }
void preorder(BNode* n) { if (n) { cout << n->key << " "; preorder(n->l); preorder(n->r); } }
void postorder(BNode* n) { if (n) { postorder(n->l); postorder(n->r); cout << n->key << " "; } }
void bShape(BNode* n, int d) {            // sideways: right on top, left at bottom
    if (!n) return;
    bShape(n->r, d + 1);
    cout << string(d * 6, ' ') << n->key << "\n";
    bShape(n->l, d + 1);
}
void bLinks(BNode* n) {
    if (!n) return;
    cout << "  " << setw(3) << n->key << " : left = ";
    if (n->l) cout << n->l->key; else cout << "NULL";
    cout << ", right = ";
    if (n->r) cout << n->r->key; else cout << "NULL";
    cout << "\n";
    bLinks(n->l); bLinks(n->r);
}
void part2() {
    cout << "\n===== PART 2: BINARY SEARCH TREE =====\n";
    int keys[10];
    cout << "key_i = (" << RR << " + 13 x i) mod 100\n";
    cout << "Generated keys: ";
    for (int i = 0; i < 10; i++) { keys[i] = (RR + 13 * i) % 100; cout << keys[i] << (i < 9 ? ", " : "\n"); }
    BNode* root = 0;
    for (int i = 0; i < 10; i++) root = bInsert(root, keys[i]);
    cout << "Inserted in order i = 0..9\n";
    cout << "\n-- BST structure (rotated: right subtree on top, root at left) --\n"; bShape(root, 0);
    cout << "\nInorder   : "; inorder(root);
    cout << "\nPreorder  : "; preorder(root);
    cout << "\nPostorder : "; postorder(root);
    cout << "\n\nHeight (edges) = " << bHeight(root);
    cout << "\nSmallest key = " << bMin(root)->key << ", Largest key = " << bMax(root)->key << "\n";
    int steps = 0; bool f = bSearch(root, keys[5], steps);
    cout << "\nSearch key_5 = " << keys[5] << ": " << (f ? "FOUND" : "NOT FOUND") << " in " << steps << " step(s)\n";
    cout << "\n-- Delete root (key_0 = " << keys[0] << "), inorder successor = " << bMin(root->r)->key << " --\n";
    root = bDelete(root, keys[0]);
    bShape(root, 0);
    cout << "\nNew root = " << root->key << ", new height = " << bHeight(root);
    cout << "\nInorder after deletion: "; inorder(root); cout << "\n";
}

// ====================== PART 3 : GRAPH ======================
const int V = 7;
// EDIT to your own real places (keep 7).
string LOC[V] = {"Haripur University", "DHQ Hospital Haripur", "Haripur Main Bazaar", "Haripur Bus Stand",
                 "Hattar Industrial Estate", "Khanpur Dam", "Tarbela Dam"};
struct Edge { int to; double w; Edge* next; };
Edge* adj[V];

bool hasEdge(int u, int v) { for (Edge* e = adj[u]; e; e = e->next) if (e->to == v) return true; return false; }
void insertSorted(int u, int v, double w) {   // keeps each list alphabetical by neighbour name
    Edge* n = new Edge{v, w, 0};
    if (!adj[u] || LOC[v] < LOC[adj[u]->to]) { n->next = adj[u]; adj[u] = n; return; }
    Edge* c = adj[u];
    while (c->next && LOC[c->next->to] < LOC[v]) c = c->next;
    n->next = c->next; c->next = n;
}
bool addEdge(int u, int v, double w) {
    if (u == v || u < 0 || v < 0 || u >= V || v >= V || w <= 0 || hasEdge(u, v)) { cout << "Rejected edge " << u << "-" << v << "\n"; return false; }
    insertSorted(u, v, w); insertSorted(v, u, w); return true;
}
bool graphBuilt = false;
// !!! Distances below are PLACEHOLDER estimates (km). Replace with your Google Maps (driving) values. !!!
void buildGraph() {
    if (graphBuilt) return;
    for (int i = 0; i < V; i++) adj[i] = 0;
    addEdge(0, 1, 5.0);  addEdge(0, 2, 6.0);  addEdge(0, 3, 7.0);
    addEdge(1, 2, 2.0);  addEdge(1, 3, 3.0);  addEdge(2, 3, 2.0);
    addEdge(2, 4, 14.0); addEdge(3, 4, 13.0); addEdge(3, 5, 18.0);
    addEdge(4, 5, 20.0); addEdge(3, 6, 38.0); addEdge(4, 6, 35.0);
    graphBuilt = true;
}
void showVertices() {
    cout << "Travel mode used for distances: DRIVING (Google Maps)\n";
    for (int i = 0; i < V; i++) cout << "  Vertex " << i << " : " << LOC[i] << "\n";
}
void showAdj() {
    cout << fixed << setprecision(1);
    for (int i = 0; i < V; i++) {
        cout << "  " << i << " -> ";
        for (Edge* e = adj[i]; e; e = e->next) cout << "[" << e->to << ", " << e->w << " km] ";
        cout << "\n";
    }
    int cnt = 0; for (int i = 0; i < V; i++) for (Edge* e = adj[i]; e; e = e->next) if (i < e->to) cnt++;
    cout << "Total unique roads: " << cnt << "\n";
}
void bfs(int s) {
    bool vis[V] = {false}; int q[V], f = 0, r = 0, cnt = 0;
    q[r++] = s; vis[s] = true;
    cout << "BFS order: ";
    while (f < r) {
        int u = q[f++]; cnt++;
        cout << u << (f < r || cnt < V ? " -> " : "");
        for (Edge* e = adj[u]; e; e = e->next) if (!vis[e->to]) { vis[e->to] = true; q[r++] = e->to; }
    }
    cout << "\nVisited " << cnt << " of " << V << " vertices (" << (cnt == V ? "graph is connected" : "NOT connected") << ")\n";
}
void dfsRec(int u, bool vis[], int& cnt) {
    vis[u] = true; cnt++;
    cout << u << (cnt < V ? " -> " : "");
    for (Edge* e = adj[u]; e; e = e->next) if (!vis[e->to]) dfsRec(e->to, vis, cnt);
}
void dfs(int s) {
    bool vis[V] = {false}; int cnt = 0;
    cout << "DFS order: "; dfsRec(s, vis, cnt); cout << "\n";
}
void part3() {
    cout << "\n===== PART 3: GRAPH (ADJACENCY LIST), BFS AND DFS =====\n";
    buildGraph();
    cout << "Start vertex = " << RR << " mod 7 = " << START << " (" << LOC[START] << ")\n\n";
    showVertices();
    cout << "\n-- Adjacency list: vertex -> [neighbour, distance], alphabetical by name --\n"; showAdj();
    cout << "\n-- Traversals from vertex " << START << " --\n";
    bfs(START); cout << "\n"; dfs(START);
}

// ====================== PART 4 : MIN-HEAP + DIJKSTRA ======================
struct HE { double d; int v; };
class MinHeap {
    HE a[100]; int n; int ops; bool trace;
    bool lessThan(const HE& x, const HE& y) { return x.d < y.d || (x.d == y.d && x.v < y.v); }
    void swp(int i, int j) { HE t = a[i]; a[i] = a[j]; a[j] = t; }
public:
    MinHeap() : n(0), ops(0), trace(false) {}
    void setTrace(bool t) { trace = t; }
    bool empty() { return n == 0; }
    void display() {
        cout << "    Heap array: [";
        for (int i = 0; i < n; i++) cout << (i ? ", " : "") << "(" << a[i].d << "," << a[i].v << ")";
        cout << "]\n";
    }
    void insert(double d, int v) {
        a[n] = HE{d, v}; int i = n++;
        while (i > 0 && lessThan(a[i], a[(i - 1) / 2])) { swp(i, (i - 1) / 2); i = (i - 1) / 2; }
        ops++;
        if (trace && ops <= 5) { cout << "  Heap operation #" << ops << ": insert(" << d << ", vertex " << v << ")\n"; display(); }
    }
    HE extractMin() {
        HE top = a[0]; a[0] = a[--n]; int i = 0;
        while (true) {
            int l = 2 * i + 1, r = l + 1, m = i;
            if (l < n && lessThan(a[l], a[m])) m = l;
            if (r < n && lessThan(a[r], a[m])) m = r;
            if (m == i) break;
            swp(i, m); i = m;
        }
        ops++;
        if (trace && ops <= 5) { cout << "  Heap operation #" << ops << ": extractMin() -> (" << top.d << ", vertex " << top.v << ")\n"; display(); }
        return top;
    }
};
void part4() {
    cout << "\n===== PART 4: DIJKSTRA WITH OWN MIN-HEAP =====\n";
    buildGraph();
    cout << fixed << setprecision(1);
    cout << "Start = " << START << " (" << LOC[START] << "), Destination = " << DEST << " (" << LOC[DEST] << ")\n\n";
    const double INF = 1e9;
    double dist[V]; int pred[V]; bool done[V];
    for (int i = 0; i < V; i++) { dist[i] = INF; pred[i] = -1; done[i] = false; }
    MinHeap h; h.setTrace(true);
    dist[START] = 0; h.insert(0, START);
    while (!h.empty()) {
        HE t = h.extractMin();
        if (t.d > dist[t.v]) { continue; }       // lazy deletion: stale entry
        if (done[t.v]) continue;
        done[t.v] = true;
        for (Edge* e = adj[t.v]; e; e = e->next) {
            if (dist[t.v] + e->w < dist[e->to]) {
                dist[e->to] = dist[t.v] + e->w; pred[e->to] = t.v;
                h.insert(dist[e->to], e->to);
            }
        }
    }
    cout << "\n-- Shortest distances from vertex " << START << " --\n";
    for (int i = 0; i < V; i++) cout << "  To " << i << " (" << LOC[i] << "): " << dist[i] << " km, predecessor = " << pred[i] << "\n";
    int path[V], len = 0;
    for (int v = DEST; v != -1; v = pred[v]) path[len++] = v;
    cout << "\nShortest path to destination " << DEST << ": ";
    for (int i = len - 1; i >= 0; i--) cout << path[i] << " (" << LOC[path[i]] << ")" << (i ? " -> " : "");
    cout << "\nTotal distance = " << dist[DEST] << " km\n";
}

// ====================== PART 5 : TOPOLOGICAL SORT ======================
const int C = 6;
string COURSE[C] = {"Programming Fundamentals", "Object-Oriented Programming", "Data Structures",
                    "Algorithms", "Database Systems", "Software Engineering"};
bool dep[C][C];
int kahn() {
    int indeg[C] = {0}, q[C], f = 0, r = 0, order[C], cnt = 0;
    for (int i = 0; i < C; i++) for (int j = 0; j < C; j++) if (dep[i][j]) indeg[j]++;
    cout << "  Indegrees: ";
    for (int i = 0; i < C; i++) cout << i << ":" << indeg[i] << " ";
    cout << "\n  Zero-indegree vertices: ";
    for (int i = 0; i < C; i++) if (indeg[i] == 0) { q[r++] = i; cout << i << " "; }
    cout << "\n";
    while (f < r) {
        int u = q[f++]; order[cnt++] = u;
        cout << "  Process " << u << " (" << COURSE[u] << ")";
        for (int j = 0; j < C; j++) if (dep[u][j]) {
            indeg[j]--;
            cout << "; indegree[" << j << "] -> " << indeg[j];
            if (indeg[j] == 0) { q[r++] = j; cout << " (enqueued)"; }
        }
        cout << "\n";
    }
    cout << "  Processed " << cnt << " of " << C << " vertices\n";
    if (cnt == C) {
        cout << "  VALID topological order: ";
        for (int i = 0; i < cnt; i++) cout << COURSE[order[i]] << (i < cnt - 1 ? " -> " : "\n");
    } else {
        cout << "  CYCLE DETECTED: no valid topological ordering exists (processed < total).\n  Vertices stuck in/after cycle: ";
        bool in[C] = {false}; for (int i = 0; i < cnt; i++) in[order[i]] = true;
        for (int i = 0; i < C; i++) if (!in[i]) cout << COURSE[i] << "; ";
        cout << "\n";
    }
    return cnt;
}
void part5() {
    cout << "\n===== PART 5: TOPOLOGICAL SORT (KAHN) AND CYCLE DETECTION =====\n";
    for (int i = 0; i < C; i++) for (int j = 0; j < C; j++) dep[i][j] = false;
    int E[7][2] = {{0,1},{0,2},{1,2},{2,3},{2,4},{3,5},{4,5}};
    cout << "Dependencies (A -> B means A before B):\n";
    for (int i = 0; i < 7; i++) { dep[E[i][0]][E[i][1]] = true; cout << "  " << COURSE[E[i][0]] << " -> " << COURSE[E[i][1]] << "\n"; }
    cout << "\n-- Kahn's algorithm on original graph --\n"; kahn();
    int a = 2, b = 3;
    cout << "\n-- Add reverse edge of existing dependency " << COURSE[a] << " -> " << COURSE[b]
         << ": now " << COURSE[b] << " -> " << COURSE[a] << " --\n";
    dep[b][a] = true;
    kahn();
    dep[b][a] = false;
}

int readChoice() { int c; if (!(cin >> c)) { cin.clear(); cin.ignore(10000, '\n'); return -1; } return c; }

int main() {
    banner();
    int ch;
    do {
        cout << "\n=========== INFORMATION & NAVIGATION SYSTEM ===========\n"
             << "1. Hash table - Separate Chaining\n"
             << "2. Hash table - Linear Probing\n"
             << "3. Binary Search Tree\n"
             << "4. Graph - Adjacency List, BFS, DFS\n"
             << "5. Dijkstra (own min-heap)\n"
             << "6. Topological Sort & Cycle Detection\n"
             << "7. Run all parts\n"
             << "0. Exit\nChoice: ";
        ch = readChoice();
        cout << right;
        if (ch >= 1 && ch <= 7) cout << "\n[ " << STUDENT_NAME << " | " << ROLL_NO << " | ASSIGNMENT 4 ]\n";
        switch (ch) {
            case 1: part1B(); break;
            case 2: part1C(); break;
            case 3: part2(); break;
            case 4: part3(); break;
            case 5: part4(); break;
            case 6: part5(); break;
            case 7: part1B(); part1C(); part2(); part3(); part4(); part5(); break;
            case 0: cout << "Goodbye.\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (ch != 0);
    return 0;
}
