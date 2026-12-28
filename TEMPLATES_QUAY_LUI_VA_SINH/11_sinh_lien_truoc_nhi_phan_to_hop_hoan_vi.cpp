/*
 * ============================================================================
 * TEMPLATE 11: THUẬT TOÁN SINH LIỀN TRƯỚC (DSA01020, DSA01018, HOÁN VỊ TRƯỚC)
 * ============================================================================
 * Template 09 lo sinh KẾ TIẾP (tiến lên), còn file này lo trọn gói SINH LIỀN TRƯỚC
 * (lùi về 1 bước) — cực hay ra trong đề kiểm tra PTIT!
 *
 * 1. CÁCH HOẠT ĐỘNG & XỬ LÝ TRƯỜNG HỢP BIÊN (QUAY VÒNG VỀ CẤU HÌNH CUỐI):
 *    (A) Xâu nhị phân liền trước (DSA01020):
 *        - Đi từ phải sang trái: gặp `'0'` đổi thành `'1'`; gặp `'1'` đầu tiên thì đổi thành `'0'` rồi dừng!
 *          (Giống hệt phép TRỪ 1 trong hệ nhị phân: `01100` -> `01011`).
 *        - Trường hợp biên: nếu xâu toàn `'0'` (`0000`) -> quay vòng về toàn `'1'` (`1111`)!
 *
 *    (B) Tập con chập K liền kề phía trước (DSA01018):
 *        - Cách 1 (Mẹo `prev_permutation` siêu ngắn 4 dòng - KHÔNG BAO GIỜ NHẦM!):
 *            + Tạo `mask` dài N toàn `'1'`, đánh dấu các vị trí đã chọn bằng `'0'` (`mask[x - 1] = '0'`).
 *            + Gọi ĐÚNG 1 lệnh: `prev_permutation(mask.begin(), mask.end());`
 *            + Điều kỳ diệu của C++ STL: nếu `mask` đã là cấu hình NHỎ NHẤT (`00011` = `1 2 3`),
 *              `prev_permutation` TỰ ĐỘNG quay vòng về cấu hình LỚN NHẤT (`11000` = `3 4 5`) luôn!
 *        - Cách 2 (Sinh lùi thuần không dùng STL):
 *            + Tìm vị trí `i` cuối cùng sao cho `a[i] > a[i - 1] + 1` (quy ước `a[0] = 0`).
 *            + Nếu không có (`i == 0`, tức đang là `1 2 ... k`) -> quay về `n-k+1 .. n`.
 *            + Ngược lại: giảm `a[i]--`, và đẩy các phần tử sau `a[j]` lên sát mức tối đa `n - k + j`!
 *
 *    (C) Hoán vị liền trước:
 *        - Chỉ cần 1 dòng: `prev_permutation(p.begin(), p.end());`
 *          (Cũng tự động quay vòng từ `1 2 ... n` về `n ... 2 1`!).
 *
 * 2. MẸO DÙNG TRONG PHÒNG THI:
 *    - Với bài `DSA01018` (Tập con liền kề phía trước), dùng Cách 1 (`prev_permutation` trên mask '0'/'1')
 *      chỉ 5 dòng code, đúng cả trường hợp biên `1 2 3 -> 3 4 5`, không thể sai được!
 * ============================================================================
 */
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// 1. DSA01020: Xâu nhị phân liền trước (tự quay vòng "000" -> "111")
string prevBinary(string s) {
    int i = (int)s.size() - 1;
    while (i >= 0 && s[i] == '0') {
        s[i] = '1';
        i--;
    }
    if (i >= 0) s[i] = '0';
    return s;
}

// 2. DSA01018 (Cách 1 - KHUYÊN DÙNG): Tập con chập K liền trước bằng prev_permutation
vector<int> prevCombinationFast(int n, const vector<int> &a) {
    string mask(n, '1');
    for (int x : a) mask[x - 1] = '0'; // '0' = được chọn
    prev_permutation(mask.begin(), mask.end()); // Tự quay vòng nếu đang là 1..k!

    vector<int> res;
    for (int i = 0; i < n; i++) {
        if (mask[i] == '0') res.push_back(i + 1);
    }
    return res;
}

// 3. DSA01018 (Cách 2 - Sinh lùi thuần, a là mảng 1-based a[1..k])
void prevCombinationManual(vector<int> &a, int n, int k) {
    a[0] = 0;
    int i = k;
    while (i >= 1 && a[i] == a[i - 1] + 1) i--;
    if (i == 0) {
        // Đang là cấu hình đầu tiên 1..k -> quay về cấu hình cuối (n-k+1 .. n)
        for (int j = 1; j <= k; j++) a[j] = n - k + j;
    } else {
        a[i]--;
        for (int j = i + 1; j <= k; j++) a[j] = n - k + j;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Demo chạy DSA01018 (Tập con liền kề phía trước):
    // [ĐỔI SANG DSA01020]: string s; cin >> s; cout << prevBinary(s) << "\n";
    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> n >> k;
        vector<int> a(k);
        for (int i = 0; i < k; i++) cin >> a[i];

        vector<int> ans = prevCombinationFast(n, a);
        for (int i = 0; i < k; i++) {
            if (i > 0) cout << " ";
            cout << ans[i];
        }
        cout << "\n";
    }
    return 0;
}
