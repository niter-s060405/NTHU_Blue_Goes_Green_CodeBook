static polygon<T> halfplane_intersection(vector<line<T>> s) {
    using pt = point<T>;
    const T INF = 1e6; // [記得修改] double 下建議 <= 1e7
    s.emplace_back(pt(0, -INF), pt(+1, -INF));
    s.emplace_back(pt(+INF, 0), pt(+INF, +1));
    s.emplace_back(pt(0, +INF), pt(-1, +INF));
    s.emplace_back(pt(-INF, 0), pt(-INF, -1));
    auto dv = [](auto &x) { return x.p2 - x.p1; };
    sort(s.begin(), s.end(), [&](auto &x, auto &y) {
        return dv(x) < dv(y);
    }); // 線段左側為該線段半平面
    int l = 0, r = 0, n = s.size();
    vector<pt> px(n);
    vector<line<T>> q(n);
    q[0] = s[0];
    for(int i = 1; i < n; ++i) {
        while(l < r && s[i].ori(px[r-1]) <= 0) --r;
        while(l < r && s[i].ori(px[l])   <= 0) ++l;
        q[++r] = s[i];
        if(sign(dv(q[r]) ^ dv(q[r-1])) == 0) {
            if(dv(q[--r]) * dv(s[i]) < 0) return {};
            if(q[r].ori(s[i].p1) > 0) q[r] = s[i];
        }
        if(l < r) px[r-1] = q[r-1].line_intersection(q[r]);
    }
    while(l < r && q[l].ori(px[r-1]) <= 0) --r;
    if(r - l <= 1) return {};
    px[r] = q[r].line_intersection(q[l]);
    return {{px.begin() + l, px.begin() + r + 1}};
}
