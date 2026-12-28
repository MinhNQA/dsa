/*
 * ============================================================================
 * TEMPLATE 07: QUAY LUI N-QUEENS (ĐẶT N QUÂN HẬU KHÔNG ĂN NHAU)
 * ============================================================================
 *
 * 1. CÁCH HOẠT ĐỘNG (Mở rộng từ Template 03 - Hoán vị):
 *    - Do 2 quân hậu không được nằm cùng HÀNG -> mỗi hàng i (từ 1 tới n) chắc chắn
 *      chỉ đặt ĐÚNG 1 quân hậu! Vậy `Try(i)` chỉ cần chọn CỘT `j` (1..n) cho hàng `i`.
 *    - Ngoài cột, quân hậu còn ăn theo 2 đường chéo. Thay vì duyệt cả bàn cờ O(N) để kiểm tra,
 *      ta dùng toán học sơ cấp để kiểm tra trong O(1) bằng 3 mảng đánh dấu:
 *        1. Cùng CỘT j:         mọi ô trên cột j đều có cùng chỉ số `j`       -> `cot[j]`
 *        2. Đường chéo PHỤ (/): mọi ô trên cùng đường `/` đều có tổng `i + j` -> `cheo1[i + j]`
 *           (Ví dụ: (1,4), (2,3), (3,2), (4,1) đều có i + j = 5!)
 *        3. Đường chéo CHÍNH (\): mọi ô trên cùng đường `\` đều có hiệu `i - j` -> `cheo2[i - j + n]`
 *           (Ví dụ: (1,2), (2,3), (3,4) đều có i - j = -1. Cộng thêm `n` để chỉ số luôn dương >= 1!)
 *
 * 2. QUY TẮC BỘ 3:
 *    - Kiểm tra cả 3 mảng đều `false` -> khóa cả 3 thành `true` -> gọi `Try(i + 1)` -> trả cả 3 về `false`.
 *
 * 3. MẸO DÙNG TRONG PHÒNG THI:
 *    - DSA02016 (Đếm số cách đặt N quân hậu): dùng `TryCount(1)` (kết quả nhớ nhanh để kiểm tra:
 *      N=4 -> 2, N=5 -> 10, N=8 -> 92).
 *    - DSA02017 (Cho bàn cờ 8x8 có điểm ở mỗi ô, tìm tổng điểm lớn nhất của 8 quân hậu):
 *      dùng `TryMaxScore(1, 0)` (đặt `n = 8`, nhập `score[1..8][1..8]`, reset `maxScore = 0`).
 *    - Kích thước mảng chéo phải >= `2 * N + 5` (vì `i + j` và `i - j + n` lên tới `2 * n`).
 * ============================================================================
 */
#include <algorithm>
#include <cstring>
#include <iostream>
using namespace std;

int n;
bool cot[30];      // đánh dấu cột j đã có quân hậu
bool cheo1[60];    // đường chéo phụ (/): chỉ số i + j (tối đa 2*n)
bool cheo2[60];    // đường chéo chính (\): chỉ số i - j + n (tối đa 2*n - 1)
int x[30];         // x[i] = cột đặt quân hậu ở hàng i (nếu đề bắt in tọa độ)
int score[20][20]; // bảng điểm cho DSA02017
int cntWays;
int maxScore;

// BẢN 1: Đếm số cách đặt N quân hậu (DSA02016)
void TryCount(int i) {
    if (i == n + 1) {
        cntWays++;
        return;
    }
    for (int j = 1; j <= n; j++) {
        if (!cot[j] && !cheo1[i + j] && !cheo2[i - j + n]) {
            cot[j] = cheo1[i + j] = cheo2[i - j + n] = true;  // 1. Đặt hậu tại (i, j)
            x[i] = j;
            TryCount(i + 1);                                  // 2. Đặt tiếp hàng i + 1
            cot[j] = cheo1[i + j] = cheo2[i - j + n] = false; // 3. Nhấc hậu ra
        }
    }
}

// BẢN 2: Đặt 8 quân hậu có tổng điểm lớn nhất (DSA02017)
void TryMaxScore(int i, int curScore) {
    if (i == n + 1) {
        maxScore = max(maxScore, curScore);
        return;
    }
    for (int j = 1; j <= n; j++) {
        if (!cot[j] && !cheo1[i + j] && !cheo2[i - j + n]) {
            cot[j] = cheo1[i + j] = cheo2[i - j + n] = true;
            TryMaxScore(i + 1, curScore + score[i][j]);
            cot[j] = cheo1[i + j] = cheo2[i - j + n] = false;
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
        memset(cot, false, sizeof(cot));
        memset(cheo1, false, sizeof(cheo1));
        memset(cheo2, false, sizeof(cheo2));
        cntWays = 0;

        TryCount(1);
        cout << cntWays << "\n";
    }
    return 0;
}
