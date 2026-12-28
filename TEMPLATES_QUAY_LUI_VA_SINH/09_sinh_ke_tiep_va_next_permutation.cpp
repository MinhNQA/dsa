/*
 * ============================================================================
 * TEMPLATE 09: THUẬT TOÁN SINH KẾ TIẾP & MẸO next_permutation
 * ============================================================================
 *
 * 1. KHI NÀO DÙNG SINH THAY VÌ QUAY LUI?
 *    - Đề hỏi thẳng: "cấu hình kế tiếp / liền trước" (DSA01001, DSA01002, DSA01003, DSA01018, DSA01020).
 *    - Hoặc đề sinh TỔ HỢP / HOÁN VỊ THUẦN (DSA01004, DSA01005, DSA01022, DSA01023, DSA_P023):
 *      dùng `next_permutation` cực ngắn (~8 dòng), không bao giờ quên `used[f] = false`!
 *
 * 2. CÁCH HOẠT ĐỘNG CỦA 3 HÀM SINH CHUẨN:
 *    (a) Sinh nhị phân kế tiếp (`nextBinary`):
 *        Đi từ phải sang trái: gặp '1' đổi thành '0'; gặp số '0' đầu tiên thì đổi thành '1' rồi dừng!
 *        (Giống hệt cộng 1 trong hệ nhị phân: 01011 -> 01100).
 *    (b) Sinh tổ hợp kế tiếp (`nextCombination`):
 *        Mỗi vị trí i (1..k) có giá trị cực đại là `n - k + i` (vd N=5, K=3 -> max là [3, 4, 5]).
 *        Đi từ phải sang trái tìm vị trí i đầu tiên CHƯA đạt max (`a[i] < n - k + i`),
 *        tăng `a[i]++`, rồi kéo các vị trí phía sau tăng dần từng 1: `a[j] = a[j-1] + 1`.
 *    (c) MẸO `next_permutation` sinh TỔ HỢP (`genCombinationsWithNextPerm`):
 *        - Tạo xâu `mask` dài N gồm `K` chữ `'0'` đứng đầu và `N - K` chữ `'1'` đứng sau.
 *        - Quy ước: vị trí có `'0'` là ĐƯỢC CHỌN, `'1'` là BỎ QUA.
 *        - TẠI SAO `'0'` LÀ CHỌN MÀ KHÔNG PHẢI `'1'`?
 *          Vì `next_permutation` sinh theo thứ tự từ điển TĂNG DẦN (`'0' < '1'`),
 *          nên `"00011"` (chọn 1,2,3) là nhỏ nhất -> `"00101"` (1,2,4) -> ... -> `"11000"` (3,4,5).
 *          Nếu đặt `'1'` là chọn (`"11100"`), nó đã là xâu lớn nhất nên `next_permutation` dừng ngay!
 *
 * 3. MẸO DÙNG TRONG PHÒNG THI:
 *    - Sinh hoán vị NGƯỢC (DSA01006): khởi tạo `p = {n, n-1, ..., 1}` rồi dùng `prev_permutation`!
 *    - Nhớ dùng vòng `do { ... } while (next_permutation(...));` để KHÔNG bị bỏ sót cấu hình đầu tiên.
 *    - Nếu mảng có phần tử TRÙNG NHAU (vd hoán vị xâu `"AAB"`): `next_permutation` TỰ ĐỘNG bỏ trùng!
 * ============================================================================
 */
#include <algorithm>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>
using namespace std;

// 1. Sinh xâu nhị phân kế tiếp (trả false nếu đã là cấu hình cuối 111...1)
bool nextBinary(string &s) {
    int i = (int)s.size() - 1;
    while (i >= 0 && s[i] == '1') {
        s[i] = '0';
        i--;
    }
    if (i < 0) return false; // Toàn số 1 -> đã hết cấu hình
    s[i] = '1';
    return true;
}

// 2. Sinh tổ hợp chập K của 1..N kế tiếp (a dùng 1-based: a[1..k])
bool nextCombination(vector<int> &a, int n, int k) {
    int i = k;
    while (i >= 1 && a[i] == n - k + i) i--; // Tìm vị trí đầu tiên từ phải chưa đạt max
    if (i < 1) return false;                 // Đã là cấu hình cuối (n-k+1 .. n)
    a[i]++;
    for (int j = i + 1; j <= k; j++) {
        a[j] = a[j - 1] + 1;
    }
    return true;
}

// 3. Mẹo dùng next_permutation sinh TỔ HỢP chập K của 1..N đúng thứ tự từ điển
void genCombinationsWithNextPerm(int n, int k) {
    string mask = string(k, '0') + string(n - k, '1'); // '0' = chọn, '1' = bỏ
    do {
        bool first = true;
        for (int i = 0; i < n; i++) {
            if (mask[i] == '0') {
                if (!first) cout << " ";
                cout << (i + 1);
                first = false;
            }
        }
        cout << "\n";
    } while (next_permutation(mask.begin(), mask.end()));
}

// 4. Sinh HOÁN VỊ 1..N bằng next_permutation (đổi sang prev_permutation nếu cần sinh ngược)
void genPermutations(int n) {
    vector<int> p(n);
    iota(p.begin(), p.end(), 1); // Tạo nhanh {1, 2, ..., n}
    do {
        for (int i = 0; i < n; i++) {
            if (i > 0) cout << " ";
            cout << p[i];
        }
        cout << "\n";
    } while (next_permutation(p.begin(), p.end()));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Demo: nhập N, K -> in toàn bộ tổ hợp chập K của 1..N bằng mẹo next_permutation
    int n, k;
    if (cin >> n >> k) {
        genCombinationsWithNextPerm(n, k);
    }
    return 0;
}
