/*
Tested : https://cses.fi/paste/2c993bd8a0fd3cd31299798/
         Random stress test (online [L, R] + offline [-1e9, 1e9])
Author : Antigravity (AI generated code)
*/
// 李超線段樹（在線 [L, R] + 離線離散化）
// 宣告：
//   st(L, R) : 在線值域 [L, R]（支援負數）
//   st(qx)   : 離線查詢點集（可重複、未排序、[-1e9,1e9]）
// 介面（add_line 與 add_segment 可任意交叉呼叫）：
//   add_line({a, b})            : O(log V) 全域直線
//   add_segment({a, b}, ql, qr) : O(log^2 V) 閉區間線段
//   query(x) : O(log V) 最小值（最大插 {-a,-b} 後取負）
// 若只插全域直線，可省略 add_segment 與 _seg
// Hash：完整版 [a66506] / 僅全域直線 [0bf45a]
struct LC_Segment_Tree {
    struct Line { int a = 0, b = INF; }; // y = ax + b

    LC_Segment_Tree(int l, int r) {
        if (l > r) return;
        qx.resize(r - l + 1);
        iota(all(qx), l);
        arr.resize(4 * qx.size() + 5);
    }
    LC_Segment_Tree(vector<int> pts) : qx(move(pts)) {
        sort(all(qx));
        qx.erase(unique(all(qx)), qx.end());
        arr.resize(4 * qx.size() + 5);
    }

    void add_line(Line val) {
        if (!qx.empty())
            _ins(val, 1, 0, (int)qx.size() - 1);
    }
    // [僅插直線可略]
    void add_segment(Line val, int ql, int qr) {
        if (qx.empty() || ql > qr) return;
        int il = lower_bound(all(qx), ql) - qx.begin();
        int ir = upper_bound(all(qx), qr)
                 - qx.begin() - 1;
        if (il <= ir)
            _seg(val, il, ir, 1, 0, (int)qx.size() - 1);
    }
    int query(int x) const {
        int pos = lower_bound(all(qx), x) - qx.begin();
        return _qry(pos, 1, 0, (int)qx.size() - 1);
    }

private: // ===== 內部資料與函式，勿從外部呼叫 =====
    vector<int> qx;
    vector<Line> arr;

    int f(Line ln, int pos) const {
        return ln.a * qx[pos] + ln.b;
    }

    void _ins(Line val, int idx, int l, int r) {
        if (arr[idx].a > val.a) swap(arr[idx], val);
        if (arr[idx].a == val.a) {
            arr[idx].b = min(arr[idx].b, val.b);
            return;
        }
        if (f(val, l) >= f(arr[idx], l)) return;
        if (f(val, r) <= f(arr[idx], r)) {
            arr[idx] = val;
            return;
        }
        int mid = (l + r) >> 1;
        if (f(val, mid) < f(arr[idx], mid)) {
            swap(arr[idx], val);
            _ins(val, idx << 1 | 1, mid + 1, r);
        } else {
            _ins(val, idx << 1, l, mid);
        }
    }

    // [僅插直線可略]
    void _seg(Line val, int ql, int qr,
              int idx, int l, int r) {
        if (ql > r || qr < l) return;
        if (ql <= l && r <= qr) {
            _ins(val, idx, l, r);
            return;
        }
        int mid = (l + r) >> 1;
        if (ql <= mid)
            _seg(val, ql, qr, idx << 1, l, mid);
        if (qr > mid)
            _seg(val, ql, qr, idx << 1 | 1, mid + 1, r);
    }

    int _qry(int pos, int idx, int l, int r) const {
        int res = f(arr[idx], pos);
        if (l == r) return res;
        int mid = (l + r) >> 1;
        if (pos <= mid)
            return min(res, _qry(pos, idx << 1, l, mid));
        return min(res,
            _qry(pos, idx << 1 | 1, mid + 1, r));
    }
};
