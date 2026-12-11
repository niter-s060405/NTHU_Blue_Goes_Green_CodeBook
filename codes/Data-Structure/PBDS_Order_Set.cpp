// .find_by_order(k) 回傳第 k 小元素的 iterator (0-based)
// .order_of_key(v) 回傳有多少元素嚴格小於 v
// 不能在 #define int long long 後 #include 檔案
#include <ext/pb_ds/tree_policy.hpp>
#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;

template<class T>
using ordered_set = tree<T, null_type, less<T>,
    rb_tree_tag, tree_order_statistics_node_update>;
    
template<class T>
using ordered_multiset = tree<T, null_type, less_equal<T>,
    rb_tree_tag, tree_order_statistics_node_update>;
// ordered_multiset(lower 和 upper_bound 功能相反!!!):
// lower_bound(v): first element > v
// upper_bound(v): first element >= v
// Do not use find(v) or erase(v).
// Use myerase(s, v) or erase(iterator).

template<class T>
void myerase(ordered_multiset<T>& s,
             typename ordered_multiset<T>::key_type v) {
    auto it = s.upper_bound(v);
    if (it == s.end() || *it != v) return;
    s.erase(it);
}
