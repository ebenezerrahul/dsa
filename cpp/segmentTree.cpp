#include "utility/debugger.h"
#include <functional>
#include <iostream>
#include <optional>
#include <vector>

template <typename T> class SegmentTree {
  public:
    SegmentTree(
        const std::vector<T> &arr,
        std::function<T(T, T)> compute = [](T a, T b) { return a + b; }) {
        n = arr.size();
        t = std::vector<T>(4 * n);
        this->compute = compute;
        build(arr, 0, 0, n - 1);
    }

    static constexpr int mid(int l, int h) { return (l + (h - l) / 2); }

    T query(int ql, int qh) {
        dbg(ql, qh);
        return queryRec(ql, qh, 0, n - 1, 0).value();
    }

    void update(int incr, int ul, int uh) {
        return updateRec(incr, ul, uh, 0, n - 1, 0);
    }

  private:
    void build(const std::vector<int> &arr, int v, int l, int h) {
        if (l == h) {
            t[v] = arr[l];
        } else {
            int m = mid(l, h);
            build(arr, 2 * v + 1, l, m);
            build(arr, 2 * v + 2, m + 1, h);
            t[v] = compute(t[2 * v + 1], t[2 * v + 2]);
        }
    }

    void updateRec(int incr, int ul, int uh, int l, int h, int v) {
        if (l > uh || h < ul) {
            return;
        } else if (l == h) {
            t[v] += incr;
            return;
        } else {
            int m = mid(l, h);
            updateRec(incr, ul, uh, l, m, 2 * v + 1);
            updateRec(incr, ul, uh, m + 1, h, 2 * v + 2);
            t[v] = compute(t[2 * v + 1], t[2 * v + 2]);
        }
    }

    std::optional<T> queryRec(int ql, int qh, int l, int h, int v) {
        dbg(ql, qh, l, h, v);
        if (l >= ql && h <= qh)
            return std::optional(t[v]);
        else if (l > qh || h < ql)
            return std::optional<T>();
        else {
            int m = mid(l, h);
            std::optional<T> a = queryRec(ql, qh, l, m, 2 * v + 1);
            std::optional<T> b = queryRec(ql, qh, m + 1, h, 2 * v + 2);
            if (a.has_value() && b.has_value()) {
                return compute(a.value(), b.value());
            } else if (a.has_value()) {
                return a.value();
            } else {
                return b.value();
            }
        }
    }
    std::vector<T> t;
    int n;
    std::function<T(T, T)> compute;
};

void test() {
    std::vector<int> arr{1, 2, 3, 4, 5, 6};
    SegmentTree<int> t(arr);
    std::cout << "Total Sum : " << t.query(0, 5) << std::endl;
    t.update(5, 2, 4);
    std::cout << "Total Sum : " << t.query(1, 5) << std::endl;
}

int main() {
    std::cout << "Hello, World, Segment Trees!" << std::endl;
    test();
    return 0;
}
