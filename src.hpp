// Implementation for Problem 114 - pointer-style vector
#include <algorithm>

// For each inner vector (if allocated):
// a[0] = capacity, a[1] = size, a[2..] = elements

void Init(int **&p, int n) { // 初始化，n为vector的个数,传入的p指向nullptr
    p = new int*[n];
    std::fill(p, p + n, nullptr);
}

void Add_element(int **&p, int x, int y) { // 在第x(1base)个vector后面添加一个元素y
    int idx = x - 1;
    int *a = p[idx];
    if (!a) {
        // initial allocation with capacity 1
        a = new int[3];
        a[0] = 1; // capacity
        a[1] = 0; // size
        p[idx] = a;
    }
    if (a[1] == a[0]) {
        int newcap = a[0] << 1;
        if (newcap == 0) newcap = 1;
        int *b = new int[newcap + 2];
        b[0] = newcap;
        b[1] = a[1];
        for (int i = 0; i < a[1]; ++i) b[2 + i] = a[2 + i];
        delete [] a;
        a = b;
        p[idx] = a;
    }
    a[2 + a[1]] = y;
    a[1] += 1;
}

int Get_element(int **&p, int x, int k) { // 获取第x(1base)个vector中第k个(1-base)元素的值
    int *a = p[x - 1];
    return a[2 + (k - 1)];
}

void Clear(int **&p, int n) { // 回收空间
    for (int i = 0; i < n; ++i) {
        if (p[i]) delete [] p[i];
    }
    delete [] p;
    p = nullptr;
}

