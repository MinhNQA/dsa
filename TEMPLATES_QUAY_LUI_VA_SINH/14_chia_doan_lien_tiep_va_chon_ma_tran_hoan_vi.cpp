/*
 * ============================================================================
 * TEMPLATE 14: CHIA ĐOẠN LIÊN TIẾP (DSA02028) & CHỌN SỐ MA TRẬN VUÔNG (DSA02008)
 * ============================================================================
 * Hai biến thể quay lui/sinh nhỏ gọn nhưng hay làm thí sinh lúng túng khi mới gặp:
 *
 * PHẦN A: DSA02028 - CHIA ĐỀU (Đếm số cách cắt mảng thành K đoạn LIÊN TIẾP tổng bằng nhau)
 *   - PHÂN BIỆT RÕ VỚI `DSA02009` (Chia mảng - tập con bất kỳ):
 *       Ở `DSA02028`, các phần tử có thể ÂM hoặc bằng 0, và mỗi nhóm phải là 1 ĐOẠN LIÊN TIẾP!
 *   - Cách hoạt động (`TryCut(start, groupsDone)`):
 *       + Nếu tổng toàn mảng `total % k != 0` -> chắc chắn có `0` cách!
 *       + Mỗi đoạn phải có tổng đúng bằng `target = total / k`.
 *       + Đứng ở vị trí `start`: cộng dồn `sum += a[j]` từ `j = start` tới `n - 1`.
 *         Mỗi khi thấy `sum == target`: đặt 1 nhát cắt ngay sau `j` và gọi `TryCut(j + 1, groupsDone + 1)`!
 *         *(Cạm bẫy số âm / số 0: KHÔNG được `break` khi `sum == target` hay `sum > target`,
 *         vì phía sau có thể có số `0` hoặc số âm làm tổng quay lại đúng bằng `target` lần nữa!)*
 *       + Điều kiện dừng: khi `groupsDone == k && start == n` (đã chia đủ K đoạn và hết sạch mảng!) -> `ways++`.
 *
 * PHẦN B: DSA02008 - CHỌN SỐ TỪ MA TRẬN VUÔNG CẤP N (Mỗi hàng 1 số, mỗi cột 1 số, tổng = K)
 *   - Tư duy cực thông minh:
 *       Mỗi hàng `i` (0..n-1) chọn 1 cột `p[i]` sao cho các cột đôi một khác nhau
 *       => `p[0..n-1]` chính là một **HOÁN VỊ** của `0..n-1`!
 *   - Chỉ cần dùng `next_permutation` trên mảng `p = {0, 1, ..., n - 1}`, tính tổng `sum += M[i][p[i]]`,
 *     nếu `sum == K` thì lưu lại hoán vị `p` (nhớ cộng +1 khi in vì đề đánh số cột từ 1..N)!
 * ============================================================================
 */
#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;

// ===================== PHẦN A: DSA02028 (CHIA ĐỀU K ĐOẠN LIÊN TIẾP) =====================
int nCut, kCut;
long long arrCut[25];
long long targetCut;
long long waysCut;

void TryCut(int start, int groupsDone) {
    if (groupsDone == kCut) {
        if (start == nCut) waysCut++; // Phải dùng HẾT toàn bộ mảng mới tính là 1 cách hợp lệ!
        return;
    }
    long long sum = 0;
    for (int j = start; j < nCut; j++) {
        sum += arrCut[j];
        if (sum == targetCut) {
            // Đặt nhát cắt sau vị trí j, đi chia tiếp từ j + 1
            TryCut(j + 1, groupsDone + 1);
            // KHÔNG break ở đây vì mảng có thể chứa số 0 hoặc số âm!
        }
    }
}

// ===================== PHẦN B: DSA02008 (CHỌN SỐ MA TRẬN VUÔNG TỔNG = K) =====================
void solveMatrixSelect() {
    int n, K;
    cin >> n >> K;
    vector<vector<int>> mat(n, vector<int>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) cin >> mat[i][j];
    }

    vector<int> p(n);
    iota(p.begin(), p.end(), 0); // p = {0, 1, ..., n - 1}
    vector<vector<int>> res;

    do {
        int sum = 0;
        for (int i = 0; i < n; i++) sum += mat[i][p[i]];
        if (sum == K) res.push_back(p);
    } while (next_permutation(p.begin(), p.end()));

    cout << res.size() << "\n";
    for (const auto &v : res) {
        for (int i = 0; i < n; i++) {
            if (i > 0) cout << " ";
            cout << (v[i] + 1); // In cột đánh số từ 1..N
        }
        cout << "\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Demo chạy PHẦN A (DSA02028 - Chia đều):
    // [ĐỔI SANG DSA02008]: chỉ cần gọi `solveMatrixSelect();`!
    if (cin >> nCut >> kCut) {
        long long total = 0;
        for (int i = 0; i < nCut; i++) {
            cin >> arrCut[i];
            total += arrCut[i];
        }
        if (kCut <= 0 || total % kCut != 0) {
            cout << 0 << "\n";
        } else {
            targetCut = total / kCut;
            waysCut = 0;
            TryCut(0, 0);
            cout << waysCut << "\n";
        }
    }
    return 0;
}
