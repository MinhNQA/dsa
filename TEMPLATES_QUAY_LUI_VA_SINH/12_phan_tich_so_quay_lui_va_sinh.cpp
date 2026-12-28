/*
 * ============================================================================
 * TEMPLATE 12: PHÂN TÍCH SỐ N THÀNH TỔNG CÁC SỐ NGUYÊN DƯƠNG (DSA01016, DSA02039)
 * ============================================================================
 *
 * 1. TÓM TẮT ĐỀ BÀI:
 *    Cho số nguyên dương N (N <= 10..20). Liệt kê tất cả các cách phân tích N thành
 *    tổng các số nguyên dương theo thứ tự KHÔNG TĂNG (lớn trước, bé sau), không tính
 *    hoán vị trùng nhau.
 *    Ví dụ N = 4 -> (4) (3 1) (2 2) (2 1 1) (1 1 1 1)   [DSA02039 in thêm tổng số cách = 5 ở dòng đầu].
 *
 * 2. CÁCH HOẠT ĐỘNG:
 *    - Bản 1 (QUAY LUI - Siêu ngắn, dễ hiểu nhất):
 *        + Hàm `Try(int maxVal, int remain)`:
 *            * `maxVal`: giá trị lớn nhất được phép chọn ở bước hiện tại (để ép dãy giảm dần,
 *              không bao giờ sinh trùng `(3 1)` và `(1 3)`!).
 *            * `remain`: phần tổng CÒN LẠI cần phân tích (khởi tạo = `n`).
 *        + Tại mỗi bước, duyệt `f` giảm dần từ `min(maxVal, remain)` xuống `1`:
 *            * Chọn `f` -> bỏ vào `cur` -> gọi `Try(f, remain - f)` (truyền `f` vì được chọn lặp lại `f`, vd `2 + 2`!).
 *            * Quay lui -> `cur.pop_back()`.
 *        + Khi `remain == 0` -> lưu 1 cách phân tích hoàn chỉnh!
 *
 *    - Bản 2 (THUẬT TOÁN SINH KẾ TIẾP - Dùng khi đề bắt viết Sinh thuần):
 *        + Khởi tạo: `a = {n}` (1 phần tử bằng n).
 *        + Tìm từ phải sang trái số đầu tiên `a[i] > 1`:
 *            * Giảm `a[i]--`.
 *            * Phần tổng thiếu `rem = (số số 1 ở bên phải) + 1`.
 *            * Chia phần thiếu `rem` thành nhiều nhất các số bằng `a[i]` (`q = rem / a[i]`),
 *              nếu còn dư `r = rem % a[i] > 0` thì nối thêm `r` vào cuối!
 *
 * 3. MẸO DÙNG TRONG PHÒNG THI:
 *    - `DSA01016` (Phân tích số 1): chỉ in các cách phân tích `(4) (3 1) ...`
 *    - `DSA02039` (Phân tích số 2): dòng 1 in `ans.size()`, dòng 2 in các cách phân tích.
 *    - Nếu đề hỏi "chỉ đếm số cách phân tích với N lớn (N <= 100)": phải dùng Quy hoạch động
 *      (Coin Change `dp[j] += dp[j - i]`), không dùng Quay lui!
 * ============================================================================
 */
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

vector<int> cur;
vector<vector<int>> ans;

// BẢN 1 (KHUYÊN DÙNG): Quay lui phân tích số N theo thứ tự từ điển giảm dần
void TryPartition(int maxVal, int remain) {
    if (remain == 0) {
        ans.push_back(cur);
        return;
    }
    // Duyệt từ lớn về bé (<= maxVal để không trùng hoán vị, <= remain để không vượt tổng)
    for (int f = min(maxVal, remain); f >= 1; f--) {
        cur.push_back(f);
        TryPartition(f, remain - f); // Truyền f (không phải f - 1) vì được phép lặp cùng 1 số!
        cur.pop_back();
    }
}

// BẢN 2: Thuật toán Sinh phân tích số kế tiếp (trả false khi toàn số 1)
bool nextPartition(vector<int> &a) {
    int i = (int)a.size() - 1;
    while (i >= 0 && a[i] == 1) i--;
    if (i < 0) return false; // Đã là (1 1 ... 1)

    int onesCount = (int)a.size() - 1 - i;
    a[i]--;
    int val = a[i];
    int rem = onesCount + 1;

    a.resize(i + 1);
    while (rem >= val) {
        a.push_back(val);
        rem -= val;
    }
    if (rem > 0) a.push_back(rem);
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Demo chạy DSA02039 (Phân tích số 2 - in số lượng + danh sách):
    // [ĐỔI SANG DSA01016]: chỉ cần bỏ dòng `cout << ans.size() << "\n";`!
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        cur.clear();
        ans.clear();
        TryPartition(n, n);

        cout << ans.size() << "\n";
        for (size_t i = 0; i < ans.size(); i++) {
            if (i > 0) cout << " ";
            cout << "(";
            for (size_t j = 0; j < ans[i].size(); j++) {
                if (j > 0) cout << " ";
                cout << ans[i][j];
            }
            cout << ")";
        }
        cout << "\n";
    }
    return 0;
}
