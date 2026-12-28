/*
 * ============================================================================
 * BỔ SUNG 07: TỔ HỢP NGƯỢC & TỔ HỢP BƯỚC NHẢY M (THỨ TỰ CHIA HẾT CHO M)
 * ============================================================================
 *
 * 1. TÓM TẮT ĐỀ BÀI:
 *    Biến thể rất hay gặp trong đề kiểm tra thực hành PTIT:
 *      - Liệt kê tất cả tổ hợp chập K của 1..N theo THỨ TỰ TỪ ĐIỂN GIẢM DẦN (ngược),
 *      - Hoặc chỉ in các tổ hợp ở vị trí bước nhảy M (ví dụ thứ tự chia hết cho M,
 *        hoặc 1, 1 + M, 1 + 2M, ...).
 *    Input: N K M (nếu M == 0: in toàn bộ tổ hợp ngược; nếu M > 0: chỉ in tổ hợp có
 *           thứ tự 1-based chia hết cho M).
 *
 * 2. CÁCH HOẠT ĐỘNG (Mẹo "Sinh xuôi -> Lưu vector -> In ngược"):
 *    - Rất nhiều bạn cố viết thuật toán sinh lùi tổ hợp rồi bị nhầm cận và WA.
 *    - Cách vừa NHANH vừa AN TOÀN 100% trong phòng thi:
 *        1. Dùng đúng khung Quay lui xuôi Template 02 (`Try(1, 1)`) như bình thường.
 *        2. Thay vì `cout` ngay, ta `push_back` từng tổ hợp vào `vector<vector<int>> allComb`.
 *        3. Xong xuôi, chỉ cần chạy vòng `for` ngược từ `allComb.size() - 1` về `0` để in!
 *    - Do `allComb` đã tăng dần theo thứ tự từ điển, duyệt ngược lại CHẮC CHẮN giảm dần chuẩn 100%!
 *
 * 3. MẸO DÙNG TRONG PHÒNG THI:
 *    - Mẹo "lưu vào vector rồi in ngược" này áp dụng được cho MỌI bài liệt kê ngược:
 *      Hoán vị ngược (DSA01006), Xâu nhị phân ngược, Phân tích số ngược, Duyệt cây ngược!
 *    - Nếu đề yêu cầu in các vị trí `1, 1 + M, 1 + 2M, ...` (bắt đầu từ 1 thay vì M):
 *      chỉ cần đổi `order % m != 0` thành `(order - 1) % m != 0`!
 *    - Nhớ `allComb.clear();` ở đầu mỗi test nếu bài có nhiều bộ test `while (t--)`.
 * ============================================================================
 */
#include <iostream>
#include <vector>
using namespace std;

int n, k, m;
int a[25];
vector<vector<int>> allComb;

void Try(int i, int start) {
    if (i == k + 1) {
        // Lưu bản sao tổ hợp a[1..k] vào danh sách allComb
        vector<int> cur(a + 1, a + k + 1);
        allComb.push_back(cur);
        return;
    }
    for (int f = start; f <= n; f++) {
        a[i] = f;
        Try(i + 1, f + 1);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (cin >> n >> k >> m) {
        allComb.clear();
        Try(1, 1);

        // In ngược từ tổ hợp cuối về đầu; nếu m > 0 chỉ in các vị trí chia hết cho m
        int order = 0;
        for (int idx = (int)allComb.size() - 1; idx >= 0; idx--) {
            order++;
            if (m > 0 && order % m != 0) continue; // [ĐỔI THÀNH (order - 1) % m != 0 NẾU BẮT ĐẦU TỪ 1]
            for (int j = 0; j < k; j++) {
                if (j > 0) cout << " ";
                cout << allComb[idx][j];
            }
            cout << "\n";
        }
    }
    return 0;
}
