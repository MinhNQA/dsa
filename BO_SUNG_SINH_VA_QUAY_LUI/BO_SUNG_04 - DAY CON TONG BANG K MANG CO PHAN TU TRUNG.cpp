/*
 * ============================================================================
 * BỔ SUNG 04: DÃY CON TỔNG BẰNG K KHI MẢNG ĐẦU VÀO CÓ PHẦN TỬ TRÙNG NHAU
 * ============================================================================
 *
 * 1. TÓM TẮT ĐỀ BÀI:
 *    Cho mảng b gồm N số nguyên dương (CÓ THỂ TRÙNG NHAU) và số K.
 *    Liệt kê tất cả các dãy con (mỗi vị trí dùng tối đa 1 lần) có tổng bằng K,
 *    KHÔNG IN TRÙNG CẤU HÌNH, theo thứ tự từ điển. Không có in -1.
 *    Ví dụ: b = [1, 1, 2, 5], K = 7 -> Output: [1 1 5] [2 5]
 *    (Nếu dùng code DSA02006 thường sẽ bị lỗi nếu có b = [1, 1, 6], K = 7 -> in 2 lần [1 6]!)
 *
 * 2. CÁCH HOẠT ĐỘNG CỦA DÒNG MA THUẬT `if (f > start && b[f] == b[f - 1]) continue;`:
 *    - Giả sử sau khi sort ta có `b = [1, 1, 6]`, K = 7 (chỉ số 0, 1, 2):
 *        + Ở tầng `i = 0` (`start = 0`):
 *            * `f = 0` (`b[0] = 1`): vì `f == start` nên ĐƯỢC CHỌN -> đi xuống tầng `i = 1`
 *              với `start = 1`. Tại tầng con này, `f = 1` (`b[1] = 1`) vẫn có `f == start`
 *              nên VẪN CHỌN ĐƯỢC CẢ 2 SỐ `1` (tạo ra `[1 1 ...]`, KHÔNG bị mất nghiệm!).
 *            * Sau khi quay lui về lại tầng `i = 0`, vòng for tăng lên `f = 1` (`b[1] = 1`):
 *              lúc này `f > start` (1 > 0) VÀ `b[1] == b[0]` -> BỎ QUA! Vì mọi cấu hình bắt đầu
 *              bằng số `1` ở tầng 0 đã được nhánh `f = 0` sinh sạch rồi!
 *    - Nói gọn 1 câu: **"Cùng 1 tầng thì không chọn 2 số giống nhau; khác tầng (cha - con) vẫn chọn bình thường!"**
 *
 * 3. MẸO DÙNG TRONG PHÒNG THI:
 *    - Gặp bất kỳ bài tập con / tổ hợp nào mà đề KHÔNG nói "các phần tử đôi một khác nhau"
 *      -> nhớ `sort` rồi thêm đúng 1 dòng `if (f > start && b[f] == b[f - 1]) continue;` là an toàn tuyệt đối!
 *    - Không cần nhét kết quả vào `set<vector<int>>` (vừa chậm vừa tốn bộ nhớ).
 * ============================================================================
 */
#include <algorithm>
#include <iostream>
using namespace std;

int n;
long long K;
long long b[50], a[50];
bool found;

void Try(int start, int i, long long sum) {
    if (sum == K) {
        found = true;
        cout << "[";
        for (int z = 0; z < i; z++) {
            if (z > 0) cout << " ";
            cout << a[z];
        }
        cout << "] ";
        return;
    }

    for (int f = start; f < n; f++) {
        // BÍ QUYẾT CHỐNG TRÙNG: cùng 1 tầng (f > start) gặp số giống số liền trước -> bỏ qua
        if (f > start && b[f] == b[f - 1]) continue;

        if (sum + b[f] > K) break;      // Cắt nhánh nhờ mảng b đã sort tăng dần
        a[i] = b[f];
        Try(f + 1, i + 1, sum + b[f]);  // Mỗi vị trí trong mảng b dùng tối đa 1 lần -> f + 1
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        cin >> n >> K;
        for (int i = 0; i < n; i++) cin >> b[i];
        sort(b, b + n); // Bắt buộc sort để các số giống nhau đứng sát nhau

        found = false;
        Try(0, 0, 0);
        if (!found) cout << -1;
        cout << "\n";
    }
    return 0;
}
