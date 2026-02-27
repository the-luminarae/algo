template <typename T>
struct SegmentTree {

    struct Node {
        T val;
        Node() : val(T()) {}
        Node(T _val) : val(_val) {}
    };

    int N;
    vector<Node> Tree;

    Node Merge(const Node &a, const Node &b) {
        return Node(a.val + b.val);
    }

    SegmentTree(int n) {
        N = n;
        Tree.assign(4 * n + 1, Node());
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

    void Update(int start, int end, int node, int pos, T val) {
        if(start == end) {
            Tree[node] = Node(val);
            return;
        }

        int mid = (start + end) >> 1;
        if(pos <= mid) {
            Update(start, mid, node << 1, pos, val);
        }
        else {
            Update(mid + 1, end, node << 1 | 1, pos, val);
        }
        Tree[node] = Merge(Tree[node << 1], Tree[node << 1 | 1]);
    }

    void Update(int pos, T val) {
        Update(0, N - 1, 1, pos, val);
    }

    Node Query(int start, int end, int node, int l, int r) {
        // l <= start <= end <= r
        if(l > end || r < start) {
            return Node();
        }
        if(l <= start && end <= r) {
            return Tree[node];
        }
        int mid = (start + end) >> 1;
        return Merge(Query(start, mid, node << 1, l, r), Query(mid + 1, end, node << 1 | 1, l, r));
    }

    T Query(int l, int r) {
        return Query(0, N - 1, 1, l, r).val;
    }
};
