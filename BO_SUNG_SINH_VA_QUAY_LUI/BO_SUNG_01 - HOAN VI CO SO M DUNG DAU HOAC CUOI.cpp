/*
 * ============================================================================
 * BỔ SUNG 01: HOÁN VỊ 1..N CÓ SỐ M LUÔN ĐỨNG ĐẦU (HOẶC ĐỨNG CUỐI)
 * ============================================================================
 *
 * 1. TÓM TẮT ĐỀ BÀI:
 *    Cho N và M (1 <= M <= N <= 10). Liệt kê tất cả hoán vị của 1..N theo thứ tự
 *    từ điển sao cho số M luôn đứng ở vị trí đầu tiên.
 *    Ví dụ Input: 3 2 -> Output:
 *      2 1 3
 *      2 3 1
 *
 * 2. CÁCH HOẠT ĐỘNG:
 *    - Dựa trên Template 03 (Quay lui hoán vị dùng `used[f]`).
 *    - Thay vì sinh hết N! hoán vị rồi lọc `a[1] == m` (tốn công gấp N lần), ta
 *      KHÓA CỨNG ô số 1 ngay trong main():
 *        1. Đặt `a[1] = m;`
 *        2. Đánh dấu `used[m] = true;` (để các ô sau không bao giờ chọn lại số m)
 *        3. Gọi `Try(2);` (bắt đầu xếp từ ô số 2 trở đi).
 *    - TẠI SAO vòng for vẫn phải chạy `f = 1` đến `n` (KHÔNG chạy từ 2)?
 *      Vì `m` có thể khác 1 (vd n = 3, m = 2 -> số 1 vẫn cần được điền vào ô 2 hoặc 3!).
 *      Còn khi `m = 1` thì đã có `used[1] = true` tự động bỏ qua rồi.
 *
 * 3. MẸO DÙNG TRONG PHÒNG THI:
 *    - ĐỔI SANG "SỐ M LUÔN ĐỨNG CUỐI":
 *        + Trong main(): gán `a[n] = m; used[m] = true; Try(1);`
 *        + Trong Try(i): đổi điều kiện dừng từ `if (i == n + 1)` thành `if (i == n)`
 *          (vì chỉ cần điền ô 1..n-1, ô n đã có sẵn m -> in vẫn in đủ `1..n`!).
 *    - ĐỔI SANG "CỐ ĐỊNH SỐ M Ở VỊ TRÍ POS BẤT KỲ":
 *        + Trong main(): `a[pos] = m; used[m] = true; Try(1);`
 *        + Ngay đầu Try(i): thêm `if (i == pos) { Try(i + 1); return; }` (gặp ô pos thì nhảy qua!).
 * ============================================================================
 */
#include <cstring>
#include <iostream>
using namespace std;

int n, m;
int a[15];
bool used[15];

void Try(int i) {
    if (i == n + 1) {
        for (int z = 1; z <= n; z++) {
            if (z > 1) cout << " ";
            cout << a[z];
        }
        cout << "\n";
        return;
    }

    for (int f = 1; f <= n; f++) { // Luôn duyệt từ 1..n (không bỏ số 1!)
        if (!used[f]) {
            used[f] = true;        // 1. Chọn lá bài f
            a[i] = f;              //    đặt vào ô i
            Try(i + 1);            // 2. Xếp ô kế tiếp
            used[f] = false;       // 3. Hoàn trả lá bài f
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (cin >> n >> m) {
        memset(used, false, sizeof(used));
        a[1] = m;       // Khóa cứng ô 1 bằng m
        used[m] = true; // Đánh dấu số m đã được dùng
        Try(2);         // Bắt đầu quay lui từ ô số 2 (chạy đúng cả khi n = 1!)
    }
    return 0;
}
