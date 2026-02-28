template <typename T>
struct HLD {
    int N;
    vector<vector<int>> adj;
    vector<int> parent, depth, heavy, head, pos, subtree;
    int cur_pos;
    LazySegmentTree<T> seg;

    HLD(int n) :
        N(n),
        adj(n),
        parent(n),
        depth(n),
        heavy(n, -1),
        head(n),
        pos(n),
        subtree(n),
        cur_pos(0),
        seg(n, T()) {}
    
    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    int dfs(int node, int par) {
        parent[node] = par;
        subtree[node] = 1;
        int max_size = 0;

        for(auto child : adj[node]) {
            if(child == par) continue;
            depth[child] = depth[node] + 1;
            int sz = dfs(child, node);
            subtree[node] += sz;
            if(sz > max_size) {
                max_size = sz;
                heavy[node] = child;
            }
        }
        return subtree[node];
    }

    void decompose(int node, int chain_head) {
        head[node] = chain_head;
        pos[node] = cur_pos++;

        if(heavy[node] != -1) {
            decompose(heavy[node], chain_head);
        }

        for(auto child : adj[node]) {
            if(child == parent[node] || child == heavy[node]) continue;
            decompose(child, child);
        }
    }

    void build(vector<T> &val) {
        depth[0] = 0;
        dfs(0, -1);
        decompose(0, 0);
        vector<T> base(N);
        for(int node = 0; node < N; node++) {
            base[pos[node]] = val[node];
        }
        seg.Build(base);
    }

    T Query(int u, int v) {
        T res = 0;
        while(head[u] != head[v]) {
            if(depth[head[u]] < depth[head[v]]) {
                swap(u, v);
            }

            res += seg.Query(pos[head[u]], pos[u]);
            u = parent[head[u]];
        }
        if(depth[u] > depth[v]) {
            swap(u, v);
        }
        res += seg.Query(pos[u], pos[v]);
        return res;
    }

    void Update(int u, int v, T val) {
        while(head[u] != head[v]) {
            if(depth[head[u]] < depth[head[v]]) {
                swap(u, v);
            }
            seg.Update(pos[head[u]], pos[u], val);
            u = parent[head[u]];
        }
        
        if(depth[u] > depth[v]) {
            swap(u, v);
        }
        seg.Update(pos[u], pos[v], val);
    }
};
