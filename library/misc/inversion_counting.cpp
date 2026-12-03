#include <vector>
#include <iostream>

using namespace std;

/**
 * compute the number of inversion and sort the vector
 * 
 * on a vector v of size n: long long inversion = inversion_count(v, 0, n - 1)
 */

template <typename T>
long long merge(vector<T>& v, int l1, int r1, int l2, int r2) {
    vector<T> sorted;
    int ite1 = l1;
    int ite2 = l2;
    long long count = 0;
    while (ite1 <= r1 && ite2 <= r2) {
        if (v[ite2] < v[ite1]) {
            sorted.push_back(v[ite2]);
            count += r1 - ite1 + 1;
            ite2++;
        }
        else {
            sorted.push_back(v[ite1]);
            ite1++;
        }
    }
    while (ite1 <= r1) {
        sorted.push_back(v[ite1]);
        ite1++;
    }
    while (ite2 <= r2) {
        sorted.push_back(v[ite2]);
        ite2++;
    }
    for (int i = 0; i < r2 - l1 + 1; i++) {
        v[l1 + i] = sorted[i];
    }
    return count;
}

template <typename T>
long long inversionCount(vector<T>& v, int l, int r) {
    long long count = 0;
    if (l == r) {
        return 0; // already sort
    }
    int mid = (0ll + r + l) / 2;
    count += inversionCount(v, l, mid);
    count += inversionCount(v, mid + 1, r);
    count += merge(v, l, mid, mid + 1, r);
    return count;
}

int main() {
    vector<int> v = {5, 4, 2, 1, 2};
    int inversion = inversionCount(v, 0, v.size() - 1);

    cout << "Inversion: " << inversion << endl; // 8
}