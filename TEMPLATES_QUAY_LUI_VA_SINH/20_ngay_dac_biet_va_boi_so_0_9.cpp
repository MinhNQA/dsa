/*
 * ============================================================================
 * TEMPLATE 20: NGÀY ĐẶC BIỆT (DSA02022) & TÌM BỘI SỐ CHỈ GỒM 0 VÀ 9 (DSA01015)
 * ============================================================================
 * Hai bài rất hay gặp trong chương Sinh / Quay lui PTIT có cách làm cực gọn:
 *
 * 1. PHẦN A - DSA02022 (NGÀY ĐẶC BIỆT):
 *    - Đề bài: Liệt kê tất cả ngày dạng `dd/mm/yyyy` hợp lệ, năm `>= 2000`, chỉ gồm
 *      2 chữ số `'0'` và `'2'`, theo thứ tự tăng dần.
 *    - Phân tích bằng tư duy tập hợp (không cần sinh hết 2^8 = 256 rồi lọc phức tạp!):
 *        + Ngày hợp lệ chỉ gồm 0, 2: `"02"`, `"20"`, `"22"` (3 ngày — không có `"00"`!).
 *        + Tháng hợp lệ chỉ gồm 0, 2: DUY NHẤT `"02"` (vì không có tháng 00, 20, 22!).
 *        + Năm >= 2000 chỉ gồm 0, 2: chữ số đầu bắt buộc là `'2'`, 3 chữ số sau tùy ý `'0'/'2'`
 *          -> có đúng 2^3 = 8 năm (`2000, 2002, 2020, 2022, 2200, 2202, 2220, 2222`).
 *      => Tổng cộng chỉ có `3 * 1 * 8 = 24` ngày! Chỉ cần 3 vòng lặp (hoặc quay lui 3 vị trí năm)!
 *
 * 2. PHẦN B - DSA01015 / DSA08006 (TÌM BỘI SỐ NHỎ NHẤT CỦA N CHỈ GỒM 0 VÀ 9):
 *    - Tại sao dùng BFS (`queue`) thay vì Quay lui?
 *      Vì `queue` sinh các số theo thứ tự TĂNG DẦN ĐỘ DÀI VÀ GIÁ TRỊ:
 *          `9 -> 90, 99 -> 900, 909, 990, 999 -> ...`
 *      => Số ĐẦU TIÊN chia hết cho `N` (`val % n == 0`) CHẮC CHẮN LÀ BỘI SỐ NHỎ NHẤT!
 *    - Mẹo dùng cho mọi bài sinh số chỉ gồm 2 chữ số (vd `0/1` - Số BDN, `6/8` - Số Lộc Phát):
 *      Chỉ cần đổi giá trị khởi tạo trong `queue` và 2 bước đẩy `u * 10 + d1`, `u * 10 + d2`!
 * ============================================================================
 */
#include <iostream>
#include <queue>
#include <string>
#include <vector>
using namespace std;

// 1. DSA02022: Liệt kê tất cả 24 ngày đặc biệt hợp lệ (chỉ gồm '0' và '2', năm >= 2000)
void solveSpecialDates() {
    vector<string> days = {"02", "20", "22"};
    string month = "02";
    vector<string> years = {"2000", "2002", "2020", "2022", "2200", "2202", "2220", "2222"};

    for (const string &d : days) {
        for (const string &y : years) {
            cout << d << "/" << month << "/" << y << "\n";
        }
    }
}

// 2. DSA01015 / DSA08006: Tìm số nguyên dương nhỏ nhất chỉ gồm chữ số 0 và 9 chia hết cho N
long long smallestMultiple09(int n) {
    queue<long long> q;
    q.push(9);
    while (!q.empty()) {
        long long u = q.front();
        q.pop();
        if (u % n == 0) return u;
        q.push(u * 10);
        q.push(u * 10 + 9);
    }
    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Demo chạy DSA01015 (Tìm bội số 0 và 9):
    // [ĐỔI SANG DSA02022]: chỉ cần gọi `solveSpecialDates();` (không có input)!
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        cout << smallestMultiple09(n) << "\n";
    }
    return 0;
}
