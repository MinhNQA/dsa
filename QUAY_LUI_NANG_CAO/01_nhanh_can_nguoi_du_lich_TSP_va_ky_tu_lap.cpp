/*
 * ============================================================================
 * QUAY LUI NÂNG CAO 01: NHÁNH CẬN NGƯỜI DU LỊCH (DSA02022) & KÝ TỰ LẶP (DSA02025)
 * ============================================================================
 *
 * 1. TÓM TẮT ĐỀ BÀI:
 *    - DSA02022 (Người du lịch - TSP): Cho N thành phố (N <= 15) và ma trận chi phí
 *      C[i][j]. Xuất phát từ thành phố 1, đi qua tất cả N thành phố mỗi nơi đúng 1 lần
 *      rồi QUAY VỀ thành phố 1 sao cho tổng chi phí NHỎ NHẤT.
 *    - DSA02025 (Ký tự lặp): Cho N xâu (N <= 10). Sắp xếp thứ tự N xâu sao cho tổng số
 *      ký tự lặp lại giữa 2 xâu liên tiếp là NHỎ NHẤT.
 *      => BÍ MẬT: Ký tự lặp CHÍNH LÀ bài TSP KHÔNG CẦN QUAY VỀ ĐỈNH 1, với
 *         `C[i][j]` = số ký tự chung giữa xâu i và xâu j!
 *
 * 2. CÁCH HOẠT ĐỘNG CỦA CẮT NHÁNH CẬN DƯỚI (`cmin`):
 *    - Nếu thử hết (N - 1)! = 14! ≈ 87 tỷ đường đi -> TLE chắc chắn!
 *    - Trước khi chạy, tìm `cmin` = chi phí cạnh NHỎ NHẤT (khác 0) trong toàn ma trận C[][].
 *    - Giả sử đang đứng ở thành phố `u`, đã thăm `cnt` thành phố với chi phí `curCost`:
 *        + Còn phải đi thêm `(n - cnt)` thành phố nữa + 1 cạnh quay về thành phố 1
 *          -> tổng cộng còn đúng `(n - cnt + 1)` cạnh chưa đi.
 *        + Mỗi cạnh đó TỐT NHẤT cũng tốn ít nhất `cmin`.
 *        + Vậy nếu `curCost + cmin * (n - cnt + 1) >= bestAns` -> nhánh này VÔ VỌNG -> `return;` ngay!
 *    - Nhờ dòng cắt nhánh duy nhất này, N = 15 chạy chỉ mất vài mili-giây!
 *
 * 3. MẸO ĐỔI SANG BÀI KÝ TỰ LẶP (DSA02025):
 *    - Đọc N xâu `s[1..n]`, tính trước ma trận `C[i][j] = countCommonChars(s[i], s[j])` (và `C[0][j] = 0`).
 *    - Bắt đầu từ đỉnh ảo `0` (`Try(0, 0, 0)`), duyệt `v` từ `1..n`.
 *    - Khi `cnt == n`: cập nhật `bestAns = min(bestAns, curCost)` (KHÔNG cộng cạnh quay về!).
 *    - Cắt nhánh: `if (curCost >= bestAns) return;` (vì `cmin` có thể bằng 0).
 * ============================================================================
 */
#include <algorithm>
#include <climits>
#include <cstring>
#include <iostream>
#include <string>
using namespace std;

int n;
long long C[20][20];
bool vis[20];
long long cmin, bestAns;

// Hàm phụ dùng cho DSA02025 (đếm số ký tự chung giữa 2 xâu đã sắp xếp hoặc bất kỳ)
int countCommonChars(const string &a, const string &b) {
    int cnt = 0;
    for (char ch : a) {
        if (b.find(ch) != string::npos) cnt++;
    }
    return cnt;
}

// Khung Nhánh cận TSP chuẩn (DSA02022)
void TryTSP(int u, int cnt, long long curCost) {
    // CẮT NHÁNH CẬN DƯỚI: còn (n - cnt) cạnh đi tiếp + 1 cạnh về đỉnh 1
    if (curCost + cmin * (n - cnt + 1) >= bestAns) return;

    if (cnt == n) {
        // Đã đi đủ N thành phố -> cộng thêm chi phí từ u quay về 1
        bestAns = min(bestAns, curCost + C[u][1]);
        return;
    }

    for (int v = 2; v <= n; v++) {
        if (!vis[v]) {
            vis[v] = true;                          // 1. Chọn đi tới thành phố v
            TryTSP(v, cnt + 1, curCost + C[u][v]);  // 2. Đệ quy tiếp
            vis[v] = false;                         // 3. Hoàn trả
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Chạy chuẩn bài DSA02022 (Người du lịch):
    if (cin >> n) {
        cmin = LLONG_MAX;
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                cin >> C[i][j];
                if (i != j && C[i][j] > 0) cmin = min(cmin, C[i][j]);
            }
        }
        if (cmin == LLONG_MAX) cmin = 0;

        memset(vis, false, sizeof(vis));
        vis[1] = true; // Xuất phát từ thành phố 1
        bestAns = LLONG_MAX;

        TryTSP(1, 1, 0);
        cout << bestAns << "\n";
    }
    return 0;
}
