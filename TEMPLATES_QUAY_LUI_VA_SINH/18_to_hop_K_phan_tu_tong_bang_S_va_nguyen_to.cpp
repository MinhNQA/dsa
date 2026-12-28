/*
 * ============================================================================
 * TEMPLATE 18: TỔ HỢP ĐÚNG K PHẦN TỬ CÓ TỔNG BẰNG S (DSA01014, DSA02013, DSA02038)
 * ============================================================================
 * Template này KẾT HỢP đồng thời 2 ràng buộc:
 *   - Đúng `K` phần tử (`i == k`)  **VÀ**  - Tổng đúng bằng `S` (`sum == S`)!
 *
 * 1. ÁP DỤNG TRỰC TIẾP CHO 3 BÀI KINH ĐIỂN PTIT:
 *    - DSA01014 (Tập hợp): Cho `N, K, S` (nhập nhiều dòng tới khi `0 0 0`).
 *      Đếm số tập con gồm ĐÚNG `K` số khác nhau trong `1..N` có tổng bằng `S`.
 *    - DSA02013 (Số nguyên tố): Cho `N, P, S`. Liệt kê tất cả tập gồm ĐÚNG `N`
 *      số nguyên tố LỚN HƠN `P` có tổng bằng `S`.
 *      => Mẹo: Lọc trước mảng `pool[]` chứa mọi số nguyên tố trong `(P, S]`, rồi chạy
 *         đúng 1 hàm `TryPool(0, 0, 0)`!
 *    - DSA02038 (Dãy con có K phần tử tăng dần): Sort mảng đầu vào rồi chạy `TryPool`
 *      bỏ điều kiện `sum == S`!
 *
 * 2. CÁCH HOẠT ĐỘNG & CẮT NHÁNH:
 *    - Hàm `TryPool(int idx, int start, int sum)`:
 *        + Khi đã chọn đủ `K` số (`idx == K`): chỉ lưu nếu `sum == S`, rồi `return;` ngay!
 *        + Trong vòng `for (int f = start; f < pool.size(); f++)`:
 *            * Cắt nhánh 1: `if (sum + pool[f] > S) break;` (vì `pool` tăng dần!).
 *            * Cắt nhánh 2: nếu số phần tử còn lại trong `pool` không đủ chọn thêm `K - idx` số -> `break;`!
 * ============================================================================
 */
#include <iostream>
#include <vector>
using namespace std;

int K, S;
vector<int> pool; // Tập ứng viên (1..N với DSA01014, hoặc các số nguyên tố > P với DSA02013)
vector<int> cur;
vector<vector<int>> ans;

bool isPrime(int x) {
    if (x < 2) return false;
    for (int d = 2; d * d <= x; d++) {
        if (x % d == 0) return false;
    }
    return true;
}

void TryPool(int idx, int start, int sum) {
    if (idx == K) {
        if (sum == S) ans.push_back(cur);
        return; // Luôn return khi đã đủ K phần tử
    }

    int need = K - idx; // Số phần tử còn cần chọn thêm
    for (int f = start; f <= (int)pool.size() - need; f++) {
        if (sum + pool[f] > S) break; // Cắt nhánh vì pool đã tăng dần
        cur.push_back(pool[f]);
        TryPool(idx + 1, f + 1, sum + pool[f]);
        cur.pop_back();
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Demo chạy DSA02013 (N số nguyên tố > P có tổng bằng S):
    // [ĐỔI SANG DSA01014]: while (cin >> n >> K >> S && (n || K || S)) { tạo pool = 1..n; TryPool; cout << ans.size(); }
    int t;
    cin >> t;
    while (t--) {
        int P;
        cin >> K >> P >> S;
        pool.clear();
        for (int x = P + 1; x <= S; x++) {
            if (isPrime(x)) pool.push_back(x);
        }

        cur.clear();
        ans.clear();
        TryPool(0, 0, 0);

        cout << ans.size() << "\n";
        for (const auto &v : ans) {
            for (int i = 0; i < K; i++) {
                if (i > 0) cout << " ";
                cout << v[i];
            }
            cout << "\n";
        }
    }
    return 0;
}
