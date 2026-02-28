template <typename T>
struct LazySegmentTree {

    struct Node {
        T val;
        Node(T _val) : val(_val) {}
    };

    int N;
    T _Identity;
    vector<Node> Tree;
    vector<T> Lazy;

    LazySegmentTree(int n, T Identity = 0) {
        N = n;
        _Identity = Identity;
        Tree.assign(4 * N + 1, Node(_Identity));
        Lazy.assign(4 * N + 1, 0);
    }

    Node Merge(const Node &a, const Node &b) {
        return Node(a.val + b.val);
    }

    void Apply(int start, int end, int node, T val) {
        Tree[node].val += (end - start + 1) * val;
        Lazy[node] += val;
    }

    void Push(int start, int end, int node) {
        if(Lazy[node] != 0) {
            int mid = (start + end) >> 1;
            Apply(start, mid, node << 1, Lazy[node]);
            Apply(mid + 1, end, node << 1 | 1, Lazy[node]);
            Lazy[node] = 0;
        }
    }

    void Build(int start, int end, int node, const vector<T> &arr) {
        if(start == end) {
            Tree[node] = Node(arr[start]);
            return;
        }
        int mid = (start + end) >> 1;
        Build(start, mid, node << 1, arr);
        Build(mid + 1, end, node << 1 | 1, arr);
        Tree[node] = Merge(Tree[node << 1], Tree[node << 1 | 1]);
    }

    void Build(const vector<T> &arr) {
        Build(0, N - 1, 1, arr);
    }

    void Update(int start, int end, int node, int l, int r, T val) {
        // l <= start <= end <= r
        if(l > end || r < start) return;

        if(l <= start && end <= r) {
            Apply(start, end, node, val);
            return;
        }
        Push(start, end, node);
        int mid = (start + end) >> 1;
        Update(start, mid, node << 1, l, r, val);
        Update(mid + 1, end, node << 1 | 1, l, r, val);
        Tree[node] = Merge(Tree[node << 1], Tree[node << 1 | 1]);
    }

    void Update(int l, int r, T val) {
        Update(0, N - 1, 1, l, r, val);
    }

    Node Query(int start, int end, int node, int l, int r) {
        // l <= start <= end <= r
        if(l > end || r < start) return Node(_Identity);

        if(l <= start && end <= r) {
            return Tree[node];
        }
        Push(start, end, node);
        int mid = (start + end) >> 1;
        return Merge(Query(start, mid, node << 1, l, r), Query(mid + 1, end, node << 1 | 1, l, r));
    }

    T Query(int l, int r) {
        return Query(0, N - 1, 1, l, r).val;
    }
};
