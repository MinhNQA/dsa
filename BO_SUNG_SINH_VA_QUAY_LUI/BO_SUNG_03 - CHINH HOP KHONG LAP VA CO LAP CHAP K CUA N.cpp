/*
 * ============================================================================
 * BỔ SUNG 03: CHỈNH HỢP KHÔNG LẶP VÀ CÓ LẶP CHẬP K CỦA N
 * ============================================================================
 *
 * 1. TÓM TẮT ĐỀ BÀI:
 *    Cho N, K và chế độ `typeMode`:
 *      - `typeMode = 0`: Liệt kê chỉnh hợp KHÔNG LẶP chập K của 1..N (số lượng = N!/(N-K)!).
 *      - `typeMode = 1`: Liệt kê chỉnh hợp CÓ LẶP    chập K của 1..N (số lượng = N^K).
 *    Ví dụ N = 3, K = 2, typeMode = 0 -> 1 2, 1 3, 2 1, 2 3, 3 1, 3 2.
 *
 * 2. CÁCH HOẠT ĐỘNG:
 *    - Khác với Tổ hợp (Template 02): Chỉnh hợp CÓ quan tâm thứ tự (1 2 khác 2 1)
 *      nên vòng for LUÔN chạy từ `f = 1` đến `n` (không dùng `start`).
 *    - Khác với Hoán vị (Template 03): Chỉnh hợp chỉ điền `K` ô nên dừng ở `i == k + 1`
 *      (thay vì `n + 1`).
 *    - Với chế độ KHÔNG LẶP (`typeMode == 0`), ta dùng bộ 3 `used[f]` để không chọn
 *      lại số đã dùng. Với chế độ CÓ LẶP (`typeMode == 1`), ta bỏ qua `used[f]`.
 *
 * 3. MẸO DÙNG TRONG PHÒNG THI:
 *    - Gặp bài "tạo mật khẩu dài K từ tập N ký tự", "điền K dấu phép toán (+, -, *)",
 *      hay "tìm số có K chữ số khác nhau từ tập chữ số cho trước" -> dùng ngay khung này!
 *    - Nếu chọn từ mảng `b[1..n]` thay vì `1..n`: chỉ cần `sort` mảng `b` rồi gán `a[i] = b[f]`.
 * ============================================================================
 */
#include <cstring>
#include <iostream>
using namespace std;

int n, k, typeMode;
int a[20];
bool used[20];

void Try(int i) {
    if (i == k + 1) { // Đủ K phần tử -> in kết quả
        for (int j = 1; j <= k; j++) {
            if (j > 1) cout << " ";
            cout << a[j];
        }
        cout << "\n";
        return;
    }

    for (int f = 1; f <= n; f++) {
        if (typeMode == 0) {
            // Chỉnh hợp KHÔNG LẶP: dùng bộ 3 đánh dấu used[f]
            if (used[f]) continue;
            used[f] = true;
            a[i] = f;
            Try(i + 1);
            used[f] = false;
        } else {
            // Chỉnh hợp CÓ LẶP: chọn thoải mái mọi giá trị 1..n
            a[i] = f;
            Try(i + 1);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (cin >> n >> k >> typeMode) {
        memset(used, false, sizeof(used));
        Try(1);
    }
    return 0;
}
