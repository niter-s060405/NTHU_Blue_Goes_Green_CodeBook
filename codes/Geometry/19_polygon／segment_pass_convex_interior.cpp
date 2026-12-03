//  可以在有 n 個點的凸包內，用 O(log n) 判斷一個線段：
//  {1 : 線段上存在某一點位於凸包內部（邊上不算）,
//   0 : 線段有碰到凸包的邊但線段上任一點均不在凸包內部,
//  -1 : 線段完全在凸包外面}
//  最壞情況 1s 約可跑：n = 1e4 -> 1.5e6 次
//      n = 1e5 -> 1.0e6 次，n = 1.75e5 -> 9.0e5 次
int segment_pass_convex_interior(line<T> L) {
    int c1 = in_convex(L.p1), c2 = in_convex(L.p2);
    if (c1 == 1 || c2 == 1) return 1;
    if (L.p1 == L.p2) return c1;
    auto dis = [&](int p)
        { return (L.p2 - L.p1) ^ (v[p] - L.p1); };
    auto gao = [&](int s) {
        auto f = [&](int i, int j)
            { return sign(dis(i) - dis(j)) == s; };
        return cycle_search(f);
    };
    int x = gao(1), y = gao(-1), n = v.size();
    if (sign(dis(x)) < 0 || sign(dis(y)) > 0) return -1;
    if (sign(dis(x)) == 0 || sign(dis(y)) == 0) {
        int j = ((sign(dis(x)) == 0 ? x : y) + n - 1) % n;
        int a = -1, b = -1;
        for (int i = 0; i < 3; ++i, j = (j + 1) % n)
            if (sign(dis(j)) == 0) (a == -1 ? a : b) = j;
        if (b == -1) b = a;
        return banana(v[a], v[b], L.p1, L.p2) ? 0 : -1;
    }
    auto hit_chain = [&](int l, int r, int s) -> bool {
        while ((l + 1) % n != r) {
            int m = ((l + r + (l < r ? 0 : n)) / 2) % n;
            (sign(dis(m)) == s ? l : r) = m;
        }
        if (sign(dis(r)) == 0) l = r;
        return banana(v[l], v[r], L.p1, L.p2);
    };
    int hits = hit_chain(x, y, 1) + hit_chain(y, x, -1);
    if (hits >= 2) return 1;
    if (hits == 1 || c1 == 0 || c2 == 0) return 0;
    return -1;
}
