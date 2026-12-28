/*
 * ============================================================================
 * QUAY LUI NÂNG CAO 04: BIỂU THỨC TOÁN HỌC (DSA02018) & ĐIỀN DẤU / CHỮ SỐ
 * ============================================================================
 *
 * 1. TÓM TẮT ĐỀ BÀI (DSA02018):
 *    Cho 5 số nguyên A, B, C, D, E. Kiểm tra xem có thể sắp xếp lại thứ tự 5 số này
 *    và điền 4 phép toán trong {+, -, *} vào giữa chúng sao cho biểu thức tính từ
 *    trái sang phải: (((x1 o1 x2) o2 x3) o3 x4) o4 x5 == 23 hay không? (YES / NO)
 *
 * 2. CÁCH HOẠT ĐỘNG (Kết hợp 2 tầng Quay lui cực gọn):
 *    - Tầng ngoài: Sắp xếp thứ tự 5 số -> dùng `sort` + `next_permutation` (tối đa 5! = 120 hoán vị).
 *    - Tầng trong: Với mỗi thứ tự 5 số `p[0..4]`, dùng Quay lui `TryOp(idx, curVal)` thử
 *      lần lượt 3 phép toán (`+`, `-`, `*`) tại mỗi vị trí `idx = 1..4` (3^4 = 81 cách).
 *    - Tổng số trạng thái tối đa: `120 * 81 = 9,720` bước (siêu nhanh!).
 *    - Cờ dừng sớm `if (ok) return;`: hễ tìm được đúng 1 cách ra `23` thì thoát ngay toàn bộ!
 *
 * 3. MẸO ÁP DỤNG CHO CÁC BÀI ĐIỀN DẤU / ĐIỀN CHỮ SỐ KHÁC (NHƯ DSA02026 - PHÉP TOÁN CƠ BẢN):
 *    - Gặp bài có các dấu `?` cần điền (vd `"1? + ?2 = 45"`):
 *        + Tìm danh sách vị trí các dấu `?` trong xâu.
 *        + Dùng đúng tư duy `Try(pos)`: tại dấu `?` thứ `pos`, nếu là vị trí toán tử thì thử
 *          `'+'`, `'-'` (hoặc `'*'`, `'/'`), nếu là chữ số thì thử `'0'..'9'` (chú ý chữ số đầu của
 *          số có 2 chữ số phải từ `'1'..'9'`, không được `'0'`).
 *        + Điền hết các dấu `?` -> kiểm tra vế trái == vế phải -> bật `ok = true` và in kết quả!
 * ============================================================================
 */
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

vector<int> p(5);
bool ok;

// Quay lui điền 4 phép toán (+, -, *) tính từ trái sang phải
void TryOp(int idx, long long curVal) {
    if (ok) return;                 // Đã tìm được nghiệm -> thoát toàn bộ ngay!
    if (idx == 5) {                 // Đã ghép xong cả 5 số
        if (curVal == 23) ok = true; // [ĐỔI SỐ MỤC TIÊU Ở ĐÂY NẾU ĐỀ KHÁC 23]
        return;
    }

    // Thử lần lượt 3 phép toán +, -, * với số tiếp theo p[idx]
    TryOp(idx + 1, curVal + p[idx]);
    TryOp(idx + 1, curVal - p[idx]);
    TryOp(idx + 1, curVal * p[idx]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        for (int i = 0; i < 5; i++) cin >> p[i];
        sort(p.begin(), p.end()); // Bắt buộc sort trước khi dùng next_permutation!

        ok = false;
        do {
            TryOp(1, p[0]);       // Bắt đầu từ giá trị đầu tiên p[0], điền dấu cho p[1..4]
            if (ok) break;
        } while (next_permutation(p.begin(), p.end()));

        cout << (ok ? "YES" : "NO") << "\n";
    }
    return 0;
}
