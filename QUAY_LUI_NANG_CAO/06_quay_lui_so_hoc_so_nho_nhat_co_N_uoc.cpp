/*
 * ============================================================================
 * QUAY LUI NÂNG CAO 06: SỐ NHỎ NHẤT CÓ ĐÚNG N ƯỚC SỐ (DSA02020)
 * ============================================================================
 *
 * 1. TÓM TẮT ĐỀ BÀI:
 *    Cho số nguyên dương N (1 <= N <= 1000). Tìm số nguyên dương NHỎ NHẤT có đúng N ước số.
 *    (Đảm bảo kết quả <= 10^18).
 *    Ví dụ: N = 4 -> 6 (ước: 1, 2, 3, 6) | N = 6 -> 12 (ước: 1, 2, 3, 4, 6, 12).
 *
 * 2. CÁCH HOẠT ĐỘNG (Toán học + Nhánh cận siêu mượt):
 *    - Nhắc lại công thức số ước: nếu phân tích thừa số nguyên tố là
 *          X = p0^e0 * p1^e1 * p2^e2 * ...
 *      thì tổng số ước của X là:  `(e0 + 1) * (e1 + 1) * (e2 + 1) * ...`
 *    - 2 TÍNH CHẤT VÀNG giúp thu hẹp không gian tìm kiếm xuống còn vài trăm bước:
 *        (1) Để X NHỎ NHẤT, các thừa số nguyên tố bắt buộc là những số nguyên tố NHỎ NHẤT
 *            liên tiếp: `2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31` (tối đa 10-11 số vì tích > 10^18!).
 *        (2) Số mũ phải KHÔNG TĂNG (`e0 >= e1 >= e2 >= ...`):
 *            vì `2^2 * 3^1 = 12` luôn nhỏ hơn `2^1 * 3^2 = 18` dù cùng có `(2+1)*(1+1) = 6` ước!
 *    - Hàm `Try(idx, curVal, curDiv, maxExp)`:
 *        + `idx`:    đang chọn số mũ `e` cho số nguyên tố `primes[idx]`.
 *        + `curVal`: giá trị số X hiện tại.
 *        + `curDiv`: số ước hiện tại (nếu `curDiv == n` -> cập nhật `bestAns = min(bestAns, curVal)`).
 *        + `maxExp`: số mũ lớn nhất được phép chọn (bằng số mũ của số nguyên tố đứng trước!).
 *
 * 3. MẸO CHỐNG TRÀN `long long` (CẠM BẪY SỐ 1 CỦA BÀI NÀY!):
 *    - TUYỆT ĐỐI KHÔNG viết `if (curVal * primes[idx] >= bestAns) break;`!
 *      Vì `curVal * primes[idx]` có thể tràn quá `9 * 10^18` thành số ÂM -> vòng lặp chạy lỗi!
 *    - BẮT BUỘC viết phép chia an toàn: **`if (curVal > bestAns / primes[idx]) break;`**
 *      (hoặc `curVal >= (bestAns + primes[idx] - 1) / primes[idx]`).
 *    - Cắt nhánh thêm: chỉ thử số mũ `e` sao cho `curDiv * (e + 1) <= n` và `n % (curDiv * (e + 1)) == 0`!
 * ============================================================================
 */
#include <algorithm>
#include <iostream>
using namespace std;

const int primes[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31};
const int NUM_PRIMES = 11;

int n;
long long bestAns;

void Try(int idx, long long curVal, int curDiv, int maxExp) {
    if (curDiv == n) {
        bestAns = min(bestAns, curVal);
        return;
    }
    if (idx >= NUM_PRIMES) return;

    long long val = curVal;
    for (int e = 1; e <= maxExp; e++) {
        // CHỐNG TRÀN LONG LONG + CẮT NHÁNH: kiểm tra trước khi nhân!
        if (val > bestAns / primes[idx]) break;
        val *= primes[idx];

        // Chỉ đi tiếp nếu số ước mới là ƯỚC CỦA N (vì tích các (e_i + 1) phải bằng đúng N!)
        if (curDiv * (e + 1) > n) break;
        if (n % (curDiv * (e + 1)) == 0) {
            Try(idx + 1, val, curDiv * (e + 1), e); // Số mũ sau <= số mũ hiện tại `e`
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        cin >> n;
        if (n == 1) {
            cout << 1 << "\n";
            continue;
        }
        bestAns = (long long)4e18; // Giá trị vô cực an toàn cho long long
        Try(0, 1, 1, 60);          // Bắt đầu từ số nguyên tố 2, số mũ tối đa <= 60 (vì 2^60 > 10^18)
        cout << bestAns << "\n";
    }
    return 0;
}
