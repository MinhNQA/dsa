/*
 * ============================================================================
 * DSA_P023 - TỔ HỢP CÓ THỨ TỰ NGUYÊN TỐ
 * ============================================================================
 *
 * 1. TÓM TẮT ĐỀ BÀI:
 *    Cho N, K (1 < K < N < 20). Liệt kê tất cả tổ hợp chập K của 1..N theo
 *    thứ tự từ điển, nhưng CHỈ IN các tổ hợp có số thứ tự (tính từ 1) là SỐ NGUYÊN TỐ.
 *    Ví dụ Input: 5 3 -> Output:
 *      2: 1 2 4
 *      3: 1 2 5
 *      5: 1 3 5
 *      7: 2 3 4
 *
 * 2. CÁCH HOẠT ĐỘNG:
 *    - Dùng đúng khung Template 02 (Quay lui tổ hợp `Try(i, start)`):
 *      vì vòng for chạy từ nhỏ đến lớn và truyền `f + 1`, mọi tổ hợp sinh ra
 *      CHẮC CHẮN đúng thứ tự từ điển tăng dần (1, 2, 3, ..., C(N, K)).
 *    - Chỉ khi chạm điều kiện dừng `if (i == k + 1)` (đã điền đủ K số) ta mới
 *      tăng `cnt++` (tuyệt đối KHÔNG đặt `cnt++` bên trong vòng for!).
 *    - Hàm kiểm tra nguyên tố `isPrime(x)`: loại `x < 2`, duyệt ước `d` từ 2
 *      với `d * d <= x` (chú ý bình phương nằm ở vế `d`, và phải có dấu `<=`!).
 *
 * 3. MẸO DÙNG TRONG PHÒNG THI:
 *    - Nếu đề đổi điều kiện số thứ tự (vd: thứ tự là số chẵn, chia hết cho M,
 *      số chính phương, số Fibonacci...): chỉ cần thay đúng hàm `isPrime(cnt)`!
 *    - Cách thay thế ngắn gọn hơn (nếu muốn): dùng mẹo `next_permutation` với
 *      `string mask = string(k, '0') + string(n - k, '1')` ở Template 09.
 *    - Bẫy hay gặp: để `cout << "\n"` nằm NGOÀI `if (isPrime(cnt))` -> in thừa
 *      rất nhiều dòng trống và bị WA ngay!
 * ============================================================================
 */
#include <iostream>
using namespace std;

int n, k;
int a[25];      // a[1..k] lưu tổ hợp hiện tại
int cnt = 0;    // đếm số thứ tự tổ hợp (bắt đầu từ 1)

bool isPrime(int x) {
    if (x < 2) return false;            // 0 và 1 không phải số nguyên tố
    for (int d = 2; d * d <= x; d++) {  // chỉ cần duyệt tới căn bậc 2 của x
        if (x % d == 0) return false;
    }
    return true;                        // chạy hết vòng for không chia hết -> nguyên tố
}

void Try(int i, int start) {
    if (i == k + 1) {
        cnt++;                          // Hoàn thành 1 tổ hợp mới -> tăng số thứ tự
        if (isPrime(cnt)) {
            cout << cnt << ": ";
            for (int j = 1; j <= k; j++) {
                if (j > 1) cout << " ";
                cout << a[j];
            }
            cout << "\n";               // Bắt buộc nằm TRONG if (isPrime(cnt))
        }
        return;                         // Bắt buộc nằm NGOÀI if (isPrime(cnt))
    }

    for (int f = start; f <= n; f++) {
        a[i] = f;
        Try(i + 1, f + 1);              // Tổ hợp không lặp -> truyền f + 1
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (cin >> n >> k) {
        cnt = 0;
        Try(1, 1);
    }
    return 0;
}
