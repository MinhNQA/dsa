/*
 * ============================================================================
 * TEMPLATE 17: TẬP QUÂN SỰ & TỔ HỢP TIẾP THEO (DSA01010, DSA01021)
 * ============================================================================
 *
 * 1. TÓM TẮT ĐỀ BÀI:
 *    Cho N, K và một tổ hợp chập K của 1..N (đại diện cho K chiến sĩ đang tập).
 *    Hãy sinh ra TỔ HỢP KẾ TIẾP và đếm xem có bao nhiêu phần tử MỚI xuất hiện
 *    trong tổ hợp kế tiếp mà KHÔNG có trong tổ hợp cũ!
 *    *Lưu ý trường hợp biên*: Nếu tổ hợp ban đầu đã là cấu hình CUỐI CÙNG
 *    (`n-k+1, ..., n`) thì tất cả K người đều được nghỉ -> đáp án là **`K`**!
 *
 * 2. CÁCH HOẠT ĐỘNG:
 *    - Bước 1: Lưu các phần tử của tổ hợp ban đầu vào `unordered_set<int> oldSet` (hoặc mảng đánh dấu).
 *    - Bước 2: Dùng đúng thuật toán sinh tổ hợp kế tiếp (Template 09):
 *        + Tìm từ phải sang trái vị trí `i` đầu tiên mà `a[i] < n - k + i`.
 *        + Nếu `i < 1` (tức đã là cấu hình cuối cùng) -> in ngay **`k`**!
 *        + Ngược lại: tăng `a[i]++`, và gán `a[j] = a[j - 1] + 1` với `j = i + 1 .. k`.
 *    - Bước 3: Duyệt tổ hợp mới `a[1..k]`, đếm bao nhiêu số `x` thỏa `!oldSet.count(x)`!
 *
 * 3. MẸO DÙNG TRONG PHÒNG THI:
 *    - `DSA01010` (Tập quân sự) và `DSA01021` (Tổ hợp tiếp theo) có ĐỀ GIỐNG NHAU 100%!
 *      Thuộc 1 file này là ăn trọn cả 2 bài.
 *    - Kiểm tra nhanh tay: `N = 5, K = 3`, tổ hợp `1 3 5` -> kế tiếp là `1 4 5` ->
 *      chỉ có 1 số mới là `4` -> đáp án `1`. Với `3 4 5` -> cấu hình cuối -> đáp án `3`.
 * ============================================================================
 */
#include <iostream>
#include <unordered_set>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> n >> k;
        vector<int> a(k + 1);
        unordered_set<int> oldSet;
        for (int i = 1; i <= k; i++) {
            cin >> a[i];
            oldSet.insert(a[i]);
        }

        // Sinh tổ hợp kế tiếp
        int i = k;
        while (i >= 1 && a[i] == n - k + i) i--;

        if (i < 1) {
            // Đã là tổ hợp cuối cùng -> toàn bộ K người đều nghỉ!
            cout << k << "\n";
        } else {
            a[i]++;
            for (int j = i + 1; j <= k; j++) a[j] = a[j - 1] + 1;

            int newCount = 0;
            for (int j = 1; j <= k; j++) {
                if (!oldSet.count(a[j])) newCount++;
            }
            cout << newCount << "\n";
        }
    }
    return 0;
}
