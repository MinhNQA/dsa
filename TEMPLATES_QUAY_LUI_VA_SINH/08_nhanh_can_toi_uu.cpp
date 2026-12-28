/*
 * ============================================================================
 * TEMPLATE 08: NHÁNH CẬN (BRANCH AND BOUND) - TÌM TỐI ƯU NHỎ NHẤT (MIN)
 * ============================================================================
 *
 * 1. NHÁNH CẬN KHÁC QUAY LUI THƯỜNG Ở ĐIỂM NÀO?
 *    - Quay lui thường: đi hết mọi nhánh hợp lệ -> dễ bị TLE (quá thời gian) khi N = 15..30.
 *    - Nhánh cận = Quay lui + 2 vũ khí:
 *        (a) Giữ kỷ lục tốt nhất hiện tại `best` (khởi tạo = vô cực `INT_MAX` hoặc `1e18`).
 *        (b) Đánh giá CẬN DƯỚI (giá trị lạc quan nhất mà nhánh hiện tại CÓ THỂ đạt được).
 *            Nếu `cận dưới >= best` -> dù cố đi tiếp cũng CHẮC CHẮN không thể tốt hơn kỷ lục
 *            -> `return;` CẮT PHĂNG cả triệu nhánh phía dưới ngay lập tức!
 *
 * 2. CÁCH HOẠT ĐỘNG CỦA 2 BÀI KINH ĐIỂN NHẤT PTIT:
 *    - KHUNG A (Máy ATM / Đổi tiền - DSA02011, DSAKT012):
 *        + Bước mấu chốt: `sort` mệnh giá GIẢM DẦN và thử CHỌN tờ lớn trước.
 *          Nhờ vậy rất nhanh tìm được 1 nghiệm `bestATM` nhỏ -> các nhánh sau bị cắt hàng loạt!
 *        + Cắt nhánh 1: `if (cnt >= bestATM) return;`
 *        + Cắt nhánh 2 (cực mạnh): ta chỉ được dùng thêm tối đa `(bestATM - 1 - cnt)` tờ nữa,
 *          mà tờ lớn nhất còn lại là `coins[idx]`. Nếu ngay cả khi toàn lấy tờ `coins[idx]`
 *          mà `sum + (bestATM - 1 - cnt) * coins[idx] < targetS` -> không bao giờ đủ -> `return;`!
 *
 *    - KHUNG B (Người du lịch TSP - DSA02022):
 *        + Bắt buộc tìm cạnh nhỏ nhất toàn đồ thị `cmin` (khác 0) trước khi gọi TryTSP.
 *        + Đã đi qua `cnt` thành phố (từ đỉnh 1), còn lại `(nTSP - cnt)` bước đi tiếp + 1 bước về đỉnh 1,
 *          tổng cộng `(nTSP - cnt + 1)` cạnh nữa, mỗi cạnh ít nhất tốn `cmin`.
 *        + Cắt nhánh: `if (curCost + cmin * (nTSP - cnt + 1) >= bestTSP) return;`
 *
 * 3. MẸO DÙNG TRONG PHÒNG THI:
 *    - Gặp bài tối ưu tìm MIN với N <= 15 (hoán vị như TSP, Ký tự lặp DSA02025) hoặc N <= 30 (chọn tập con như ATM)
 *      -> 90% là Nhánh cận!
 *    - Luôn dùng `long long` cho `sum`, `targetS`, `curCost`, `bestTSP` tránh tràn số.
 *    - Đừng quên in `-1` nếu cuối cùng `bestATM == INT_MAX` (không đổi được tiền).
 * ============================================================================
 */
#include <algorithm>
#include <climits>
#include <cstring>
#include <iostream>
using namespace std;

// ===================== KHUNG A: MÁY ATM / ĐỔI TIỀN =====================
int nATM;
long long targetS;
long long coins[35];
int bestATM;

void TryATM(int idx, int cnt, long long sum) {
    if (cnt >= bestATM) return; // Cắt nhánh 1: số tờ hiện tại đã không tốt hơn kỷ lục
    if (sum == targetS) {
        bestATM = cnt;          // Cập nhật kỷ lục mới nhỏ hơn
        return;
    }
    if (idx == nATM || sum > targetS) return;

    // Cắt nhánh 2: với mệnh giá lớn nhất còn lại coins[idx], dùng tối đa (bestATM - 1 - cnt) tờ
    // vẫn không thể chạm tới targetS -> vô vọng, cắt nhánh ngay!
    if (sum + 1LL * (bestATM - 1 - cnt) * coins[idx] < targetS) return;

    // Nhánh 1: ưu tiên thử CHỌN tờ tiền lớn coins[idx] trước để sớm hạ bestATM
    TryATM(idx + 1, cnt + 1, sum + coins[idx]);
    // Nhánh 2: thử KHÔNG CHỌN coins[idx]
    TryATM(idx + 1, cnt, sum);
}

// ===================== KHUNG B: NGƯỜI DU LỊCH (TSP) =====================
int nTSP;
long long C[20][20];
bool visTSP[20];
long long cmin, bestTSP;

void TryTSP(int u, int cnt, long long curCost) {
    // Cận dưới: chi phí hiện tại + ít nhất (nTSP - cnt + 1) cạnh nhỏ nhất cmin
    if (curCost + cmin * (nTSP - cnt + 1) >= bestTSP) return;

    if (cnt == nTSP) {
        // Đã đi đủ N thành phố -> cộng thêm chi phí quay về thành phố 1
        bestTSP = min(bestTSP, curCost + C[u][1]);
        return;
    }

    for (int v = 2; v <= nTSP; v++) {
        if (!visTSP[v]) {
            visTSP[v] = true;
            TryTSP(v, cnt + 1, curCost + C[u][v]);
            visTSP[v] = false;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Demo chạy KHUNG A (Máy ATM - DSA02011 / DSAKT012):
    // Input: n S rồi n mệnh giá
    if (cin >> nATM >> targetS) {
        for (int i = 0; i < nATM; i++) cin >> coins[i];
        sort(coins, coins + nATM, greater<long long>()); // Sort GIẢM DẦN để cắt nhánh cực nhanh
        bestATM = INT_MAX;
        TryATM(0, 0, 0);
        cout << (bestATM == INT_MAX ? -1 : bestATM) << "\n";
    }
    return 0;
}
