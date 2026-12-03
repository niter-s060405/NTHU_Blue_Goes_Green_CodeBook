/*
Tested : Random stress test (50,000 mixed add/set/query ops)
Author : Antigravity (AI generated code)
*/
// 線段樹（閉區間 [L, R]，區間加值 / 賦值 / 和與最大值）
// 宣告：Segment_Tree st(L, R); // 如 [0, n-1] 或 [1, n]
// build(v)       : 用 v[L..R] 建樹（可省略，預設全 0）
// add(ql, qr, v) : [ql, qr] 區間加 v
// set(ql, qr, v) : [ql, qr] 區間賦值 v（支援 v = 0）
// query(ql, qr)  : 回傳 Node {sum, ma}
struct Segment_Tree {
    struct Node {
        int sum = 0, ma = 0, add = 0, set = 0;
        bool has_set = false;
    };
    int L, R;
    vector<Node> arr;

    Segment_Tree(int l, int r) : L(l), R(r),
        arr(4 * (r - l + 1) + 5) {}

    Node merg(Node a, Node b) {
        return {a.sum + b.sum, max(a.ma, b.ma),
                0, 0, false};
    }

    void apply(int u, int len, int v, bool is_set) {
        if (is_set) {
            arr[u] = {v * len, v, 0, v, true};
        } else {
            arr[u].sum += v * len;
            arr[u].ma += v;
            arr[u].add += v;
        }
    }

    void push(int u, int l, int r) {
        int m = (l + r) >> 1, lc = u << 1, rc = lc | 1;
        if (arr[u].has_set) {
            apply(lc, m - l + 1, arr[u].set, true);
            apply(rc, r - m, arr[u].set, true);
            arr[u].has_set = false;
        }
        if (arr[u].add) {
            apply(lc, m - l + 1, arr[u].add, false);
            apply(rc, r - m, arr[u].add, false);
            arr[u].add = 0;
        }
    }

    void build(vector<int> &v, int u, int l, int r) {
        arr[u] = {};
        if (l == r) {
            arr[u].sum = arr[u].ma = v[l];
            return;
        }
        int m = (l + r) >> 1, lc = u << 1, rc = lc | 1;
        build(v, lc, l, m);
        build(v, rc, m + 1, r);
        arr[u] = merg(arr[lc], arr[rc]);
    }

    void upd(int ql, int qr, int val, bool is_set,
             int u, int l, int r) {
        if (ql > r || qr < l) return;
        if (ql <= l && r <= qr)
            return apply(u, r - l + 1, val, is_set);
        push(u, l, r);
        int m = (l + r) >> 1, lc = u << 1, rc = lc | 1;
        if (ql <= m) upd(ql, qr, val, is_set, lc, l, m);
        if (qr > m)  upd(ql, qr, val, is_set, rc, m + 1, r);
        arr[u] = merg(arr[lc], arr[rc]);
    }

    Node qry(int ql, int qr, int u, int l, int r) {
        if (ql <= l && r <= qr) return arr[u];
        push(u, l, r);
        int m = (l + r) >> 1, lc = u << 1, rc = lc | 1;
        if (qr <= m) return qry(ql, qr, lc, l, m);
        if (ql > m)  return qry(ql, qr, rc, m + 1, r);
        return merg(qry(ql, qr, lc, l, m),
                    qry(ql, qr, rc, m + 1, r));
    }

    void build(vector<int> &v) { build(v, 1, L, R); }
    void add(int ql, int qr, int v) {
        upd(ql, qr, v, false, 1, L, R);
    }
    void set(int ql, int qr, int v) {
        upd(ql, qr, v, true, 1, L, R);
    }
    Node query(int ql, int qr) {
        return qry(ql, qr, 1, L, R);
    }
};
