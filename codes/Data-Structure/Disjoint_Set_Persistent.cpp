/*
Tested : Random stress test (200 branching version trees, 26,778 queries)
Author : Antigravity (AI generated code)
*/
// 1-based [1, n]，搭配 Segment_Tree_Persistent.cpp
// 宣告：Persistent_Disjoint_Set dsu(n); // 初始版本 0
// unite(ver, a, b)：從版本 ver 合併並回傳新版本編號
// find / same / size(ver, ...)：查詢版本 ver
struct Persistent_Disjoint_Set {
    int n;
    Persistent_Segment_Tree seg;
    vector<pair<int, int>> rt; // {fa_root, sz_root}

    Persistent_Disjoint_Set(int _n = 0) {
        if (_n > 0) init(_n);
    }

    void init(int _n) {
        n = _n;
        seg = Persistent_Segment_Tree();
        rt.clear();
        vector<int> fa(n + 1), sz(n + 1, 1);
        iota(fa.begin(), fa.end(), 0);
        int fr = seg.build(1, n, fa);
        int sr = seg.build(1, n, sz);
        rt.push_back({fr, sr});
    }

    int find(int ver, int a) {
        int p = seg.query(rt[ver].first, 1, n, a, a).sum;
        return (p == a) ? a : find(ver, p);
    }

    bool same(int ver, int a, int b) {
        return find(ver, a) == find(ver, b);
    }

    int size(int ver, int a) {
        a = find(ver, a);
        return seg.query(rt[ver].second, 1, n, a, a).sum;
    }

    int unite(int ver, int a, int b) {
        a = find(ver, a);
        b = find(ver, b);
        auto [fr, sr] = rt[ver];
        if (a != b) {
            int sza = seg.query(sr, 1, n, a, a).sum;
            int szb = seg.query(sr, 1, n, b, b).sum;
            if (sza > szb) swap(a, b), swap(sza, szb);
            fr = seg.update(fr, 1, n, a, a, b - a);
            sr = seg.update(sr, 1, n, b, b, sza);
        }
        rt.push_back({fr, sr});
        return (int)rt.size() - 1;
    }
};
