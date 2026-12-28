/*
 * ============================================================================
 * TEMPLATE 02: QUAY LUI TỔ HỢP CHẬP K CỦA N (CÓ / KHÔNG LẶP)
 * ============================================================================
 *
 * 1. CÁCH HOẠT ĐỘNG (Tại sao có biến `start` và phải truyền `f + 1`?):
 *    - Trong tổ hợp, thứ tự KHÔNG quan trọng ([1 2] và [2 1] là một).
 *    - Để không bao giờ sinh trùng hay ngược thứ tự, ta ép quy tắc:
 *      "Ô đứng sau luôn chọn số nằm BÊN PHẢI số vừa chọn ở ô trước."
 *    - Ví dụ N = 4, K = 2 (gọi Try(1, 1)):
 *        Try(i=1, start=1):
 *          + f=1 -> a[1]=1 -> gọi Try(2, 2): f chạy 2..4 -> ra "1 2", "1 3", "1 4"
 *          + f=2 -> a[1]=2 -> gọi Try(2, 3): f chạy 3..4 -> ra "2 3", "2 4"
 *          + f=3 -> a[1]=3 -> gọi Try(2, 4): f chạy 4..4 -> ra "3 4"
 *          + f=4 -> a[1]=4 -> gọi Try(2, 5): vòng for (5..4) không chạy -> dừng!
 *    - LƯU Ý CỰC QUAN TRỌNG: Phải truyền `f + 1` (KHÔNG truyền `start + 1`!),
 *      vì trong suốt vòng for, `start` đứng yên không đổi, chỉ có `f` di chuyển!
 *
 * 2. Ý NGHĨA CÁC BIẾN:
 *    - i:     vị trí ô đang điền trong tổ hợp (từ 1 tới K). Đủ K ô -> dừng ở `i == k + 1`.
 *    - start: chỉ số nhỏ nhất được phép chọn ở ô i.
 *    - f:     số (hoặc chỉ số mảng) thực sự đang được thử ở vòng for.
 *
 * 3. MẸO DÙNG TRONG PHÒNG THI:
 *    - Chọn KHÔNG LẶP (mỗi số dùng tối đa 1 lần):  Try(i + 1, f + 1)
 *    - Chọn CÓ LẶP    (1 số được chọn nhiều lần):  Try(i + 1, f)  (vd: DSA02030)
 *    - Đề cho mảng đầu vào b[1..n] (hoặc mảng xâu tên như DSA01024 - Đặt tên):
 *        + Bắt buộc `sort(b + 1, b + n + 1)` trước khi chạy Try.
 *        + Gán `a[i] = b[f]` (lấy GIÁ TRỊ b[f], không lấy chỉ số f!).
 *        + Nếu mảng b có phần tử trùng nhau: thêm 1 dòng `if (f > start && b[f] == b[f-1]) continue;`
 *    - Nếu đề hỏi số thứ tự (DSA01023, DSA_P023): tăng `cnt++` ngay đầu `if (i == k + 1)`.
 * ============================================================================
 */
#include <algorithm>
#include <iostream>
using namespace std;

int n, k;
int a[30];      // lưu K phần tử đã chọn (1-based: a[1..k])
int b[30];      // dùng cho Bản 2 khi chọn từ mảng đầu vào
long long cnt;  // đếm thứ tự tổ hợp (1-based) nếu đề yêu cầu

void inKetQua() {
    for (int i = 1; i <= k; i++) {
        if (i > 1) cout << " "; // Mẹo in dấu cách chuẩn: không thừa khoảng trắng cuối dòng
        cout << a[i];
    }
    cout << "\n";
}

// BẢN 1: Tổ hợp chập K của các số từ 1..N
void Try(int i, int start) {
    if (i == k + 1) { // Đã điền đủ K ô từ a[1]..a[k]
        cnt++;
        // [ĐỔI ĐIỀU KIỆN Ở ĐÂY] Ví dụ: chỉ in khi cnt là số nguyên tố / chẵn / ...
        inKetQua();
        return;
    }

    for (int f = start; f <= n; f++) {
        a[i] = f;
        Try(i + 1, f + 1); // [ĐỔI THÀNH Try(i + 1, f) NẾU ĐƯỢC CHỌN LẶP LẠI]
    }
}

// BẢN 2: Tổ hợp K phần tử từ mảng b[1..n] (đã sort, tự động loại trùng cấu hình)
void TryArray(int i, int start) {
    if (i == k + 1) {
        inKetQua();
        return;
    }
    for (int f = start; f <= n; f++) {
        // Nếu ở cùng 1 tầng gặp 2 phần tử bằng nhau, bỏ qua phần tử sau để không in trùng:
        if (f > start && b[f] == b[f - 1]) continue;
        a[i] = b[f];
        TryArray(i + 1, f + 1);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        cin >> n >> k;
        cnt = 0;   // Reset số thứ tự cho mỗi bộ test
        Try(1, 1); // Bắt đầu điền ô 1, chọn từ số 1 trở đi
    }
    return 0;
}
