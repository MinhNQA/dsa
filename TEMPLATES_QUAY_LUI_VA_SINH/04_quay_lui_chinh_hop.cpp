/*
 * ============================================================================
 * TEMPLATE 04: QUAY LUI CHỈNH HỢP CHẬP K CỦA N (CÓ XÉT THỨ TỰ)
 * ============================================================================
 *
 * 1. PHÂN BIỆT NHANH 3 KHÁI NIỆM ĐỂ KHÔNG NHẦM KHUNG:
 *    - Tổ hợp chập K:    chọn K số, KHÔNG xét thứ tự ([1 2] == [2 1]) -> dùng `start` (Template 02).
 *    - Hoán vị của N:    xếp CẢ N số, CÓ xét thứ tự                   -> dùng `used[]`, dừng `i == n + 1` (Template 03).
 *    - Chỉnh hợp chập K: chọn K số, CÓ xét thứ tự ([1 2] != [2 1])    -> dừng `i == k + 1`:
 *        + KHÔNG LẶP (A(N, K) = N!/(N-K)!): dùng `used[f]` để không chọn trùng số.
 *        + CÓ LẶP    (N^K cấu hình):        KHÔNG dùng `used[f]`, mỗi ô tự do chọn 1..N.
 *
 * 2. CÁCH HOẠT ĐỘNG:
 *    - Ví dụ N = 3, K = 2:
 *        + Chỉnh hợp không lặp: (1 2), (1 3), (2 1), (2 3), (3 1), (3 2) -> 6 cấu hình.
 *        + Chỉnh hợp có lặp:    thêm cả (1 1), (2 2), (3 3)             -> 9 cấu hình.
 *
 * 3. MẸO DÙNG TRONG PHÒNG THI:
 *    - Dạng "điền dấu +, -, * vào 4 vị trí" (DSA02018 - Biểu thức toán học) hay
 *      "điền chữ số 0..9 vào K dấu ?" (DSA02026 - Phép toán cơ bản) chính là
 *      CHỈNH HỢP CÓ LẶP (TryCoLap) với tập lựa chọn là {+, -, *} hoặc {0..9}!
 *    - Cẩn thận giới hạn: chỉnh hợp có lặp tăng rất nhanh (N^K), chỉ dùng khi N^K <= 10^6.
 * ============================================================================
 */
#include <cstring>
#include <iostream>
using namespace std;

int n, k;
int a[20];
bool used[20];

void inKetQua() {
    for (int i = 1; i <= k; i++) {
        if (i > 1) cout << " ";
        cout << a[i];
    }
    cout << "\n";
}

// BẢN 1: Chỉnh hợp KHÔNG LẶP chập K của 1..N (mỗi số xuất hiện tối đa 1 lần)
void TryKhongLap(int i) {
    if (i == k + 1) { // Đủ K ô là dừng (khác Hoán vị ở chỗ dừng ở k + 1 thay vì n + 1)
        inKetQua();
        return;
    }
    for (int f = 1; f <= n; f++) {
        if (!used[f]) {
            used[f] = true;
            a[i] = f;
            TryKhongLap(i + 1);
            used[f] = false;
        }
    }
}

// BẢN 2: Chỉnh hợp CÓ LẶP chập K của 1..N (ô nào cũng được chọn từ 1..N)
void TryCoLap(int i) {
    if (i == k + 1) {
        inKetQua();
        return;
    }
    for (int f = 1; f <= n; f++) {
        a[i] = f;
        TryCoLap(i + 1);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        cin >> n >> k;
        memset(used, false, sizeof(used));
        TryKhongLap(1); // [ĐỔI THÀNH TryCoLap(1) NẾU ĐỀ CHO PHÉP CHỌN LẶP]
    }
    return 0;
}
