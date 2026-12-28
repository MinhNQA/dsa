/*
 * ============================================================================
 * BỔ SUNG 06: KHOẢNG CÁCH THỨ TỰ GIỮA HAI HOÁN VỊ HOẶC HAI TỔ HỢP
 * ============================================================================
 *
 * 1. TÓM TẮT ĐỀ BÀI (Nâng cấp trực tiếp từ DSA01022 và DSA01023):
 *    Cho N, K và 2 cấu hình c1, c2 (nếu K == N là 2 hoán vị của 1..N; nếu K < N là
 *    2 tổ hợp chập K của 1..N). Tìm số thứ tự (tính từ 1) của c1, c2 và khoảng cách
 *    giữa chúng: |pos(c1) - pos(c2)|.
 *
 * 2. CÁCH HOẠT ĐỘNG (Dùng `next_permutation` siêu gọn):
 *    - Với HOÁN VỊ (`rankPermutation`):
 *        Khởi tạo mảng đầu tiên `cur = {1, 2, ..., n}` bằng `iota`.
 *        Mỗi bước `next_permutation` tăng `idx++`, đến khi `cur == target` thì trả về `idx`!
 *    - Với TỔ HỢP (`rankCombination`):
 *        Áp dụng mẹo mã hóa xâu `'0'/'1'` (giống Template 09):
 *          + `targetMask`: xâu dài N toàn `'1'`, với mỗi số `x` trong `target` thì đặt `targetMask[x - 1] = '0'`.
 *          + `curMask`: bắt đầu từ tổ hợp nhỏ nhất `string(k, '0') + string(n - k, '1')`.
 *          + Chạy `next_permutation(curMask)` tăng `idx++`, khớp `curMask == targetMask` thì trả về `idx`!
 *
 * 3. MẸO DÙNG TRONG PHÒNG THI:
 *    - Đề hỏi "có bao nhiêu cấu hình nằm GIỮA c1 và c2 (không tính 2 đầu mút)" -> in `max(0LL, llabs(r1 - r2) - 1)`.
 *    - Đề hỏi "khoảng cách giữa c1 và c2" -> in `llabs(r1 - r2)`.
 *    - Lưu ý giới hạn: cách duyệt `next_permutation` chạy cực nhanh khi `N <= 10` (với hoán vị, 10! = 3.6 triệu)
 *      và `N <= 20` (với tổ hợp, C(20, 10) = 184,756). Nếu đề cho N lớn hơn (vd N = 15 hoán vị),
 *      cần dùng công thức giai thừa (hệ đếm Cantor) thay vì duyệt từng bước.
 * ============================================================================
 */
#include <algorithm>
#include <cmath>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>
using namespace std;

// Đếm số thứ tự (1-based) của hoán vị target trong 1..n
long long rankPermutation(int n, const vector<int> &target) {
    vector<int> cur(n);
    iota(cur.begin(), cur.end(), 1); // cur = {1, 2, ..., n}
    long long idx = 0;
    do {
        idx++;
        if (cur == target) return idx;
    } while (next_permutation(cur.begin(), cur.end()));
    return -1;
}

// Đếm số thứ tự (1-based) của tổ hợp chập k của 1..n bằng mẹo mask '0'/'1'
long long rankCombination(int n, int k, const vector<int> &target) {
    string targetMask(n, '1');
    for (int x : target) targetMask[x - 1] = '0'; // '0' = được chọn

    string curMask = string(k, '0') + string(n - k, '1'); // Tổ hợp đầu tiên: 1 2 ... k
    long long idx = 0;
    do {
        idx++;
        if (curMask == targetMask) return idx;
    } while (next_permutation(curMask.begin(), curMask.end()));
    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    if (cin >> n >> k) {
        vector<int> c1(k), c2(k);
        for (int i = 0; i < k; i++) cin >> c1[i];
        for (int i = 0; i < k; i++) cin >> c2[i];

        long long r1, r2;
        if (k == n) {
            r1 = rankPermutation(n, c1);
            r2 = rankPermutation(n, c2);
        } else {
            r1 = rankCombination(n, k, c1);
            r2 = rankCombination(n, k, c2);
        }
        // In: thứ tự cấu hình 1, thứ tự cấu hình 2, và khoảng cách |r1 - r2|
        cout << r1 << " " << r2 << " " << llabs(r1 - r2) << "\n";
    }
    return 0;
}
