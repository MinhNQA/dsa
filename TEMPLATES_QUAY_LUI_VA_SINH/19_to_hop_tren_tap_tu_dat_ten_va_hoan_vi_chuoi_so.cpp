/*
 * ============================================================================
 * TEMPLATE 19: TỔ HỢP TỪ TẬP TỪ LỌC TRÙNG (ĐẶT TÊN - DSA01024, DSA01028, DSA02023)
 *              & HOÁN VỊ CHUỖI SỐ / DÃY SỐ (DSA01011, DSA01027, DSA02035)
 * ============================================================================
 *
 * 1. PHẦN A - ĐẶT TÊN / LIỆT KÊ TỔ HỢP TỪ MẢNG CÓ TRÙNG (DSA01024, DSA01028, DSA02023):
 *    - Đề cho N từ (hoặc N số) CÓ THỂ TRÙNG NHAU, yêu cầu lấy ra các phần tử KHÁC NHAU
 *      rồi liệt kê mọi tổ hợp chập K theo thứ tự từ điển!
 *    - Mẹo 2 dòng C++ cực sạch:
 *        1. Đẩy hết đầu vào vào `set<string> st` (tự động vừa LỌC TRÙNG vừa SẮP XẾP TĂNG DẦN!).
 *        2. Chép sang `vector<string> words(st.begin(), st.end())`, rồi chạy đúng khung
 *           Quay lui Tổ hợp Template 02 trên `words[0..m-1]`!
 *
 * 2. PHẦN B - HOÁN VỊ TIẾP THEO CỦA CHUỖI SỐ (DSA01011) & HOÁN VỊ CHỮ SỐ (DSA02035):
 *    - DSA01011: Cho chuỗi chữ số `s`, tìm hoán vị kế tiếp lớn hơn nó (không có in `"BIGGEST"`):
 *        Chỉ cần đúng 1 lệnh: `if (next_permutation(s.begin(), s.end())) cout << s; else cout << "BIGGEST";`
 *        (STL `next_permutation` xử lý hoàn hảo cả chuỗi dài và có chữ số trùng nhau!)
 *    - DSA02035 (Hoán vị các chữ số): Cho N số cùng độ dài K (`K <= 8`), tìm 1 hoán vị cột
 *      `p[0..K-1]` áp dụng chung cho cả N số sao cho `(maxVal - minVal)` NHỎ NHẤT!
 *      => Dùng `next_permutation` trên mảng cột `p = {0, 1, ..., K - 1}`, dựng lại giá trị
 *         từng số theo thứ tự cột `p`, cập nhật `ans = min(ans, maxVal - minVal)`!
 * ============================================================================
 */
#include <algorithm>
#include <climits>
#include <iostream>
#include <numeric>
#include <set>
#include <string>
#include <vector>
using namespace std;

// ===================== PHẦN A: ĐẶT TÊN (DSA01024 / DSA02023) =====================
int kPick;
vector<string> words;
vector<string> chosen;

void TryWords(int i, int start) {
    if (i == kPick) {
        for (int j = 0; j < kPick; j++) {
            if (j > 0) cout << " ";
            cout << chosen[j];
        }
        cout << "\n";
        return;
    }
    for (int f = start; f < (int)words.size(); f++) {
        chosen.push_back(words[f]);
        TryWords(i + 1, f + 1);
        chosen.pop_back();
    }
}

// ===================== PHẦN B: DSA01011 (HOÁN VỊ CHUỖI SỐ KẾ TIẾP) =====================
void solveNextDigitString() {
    int testIdx;
    string s;
    cin >> testIdx >> s;
    cout << testIdx << " ";
    if (next_permutation(s.begin(), s.end())) cout << s << "\n";
    else                                      cout << "BIGGEST\n";
}

// ===================== PHẦN C: DSA02035 (HOÁN VỊ CÁC CHỮ SỐ MIN HIỆU) =====================
void solveMinDiffDigits() {
    int n, k;
    cin >> n >> k;
    vector<string> nums(n);
    for (int i = 0; i < n; i++) cin >> nums[i];

    vector<int> p(k);
    iota(p.begin(), p.end(), 0);
    int bestDiff = INT_MAX;

    do {
        int mn = INT_MAX, mx = INT_MIN;
        for (int i = 0; i < n; i++) {
            int val = 0;
            for (int j = 0; j < k; j++) val = val * 10 + (nums[i][p[j]] - '0');
            mn = min(mn, val);
            mx = max(mx, val);
        }
        bestDiff = min(bestDiff, mx - mn);
    } while (next_permutation(p.begin(), p.end()));

    cout << bestDiff << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Demo chạy PHẦN A (DSA01024 - Đặt tên 1: nhập N K rồi N từ):
    int n;
    if (cin >> n >> kPick) {
        set<string> st; // Tự lọc trùng & sắp xếp theo thứ tự từ điển
        for (int i = 0; i < n; i++) {
            string w;
            cin >> w;
            st.insert(w);
        }
        words.assign(st.begin(), st.end());
        chosen.clear();
        TryWords(0, 0);
    }
    return 0;
}
