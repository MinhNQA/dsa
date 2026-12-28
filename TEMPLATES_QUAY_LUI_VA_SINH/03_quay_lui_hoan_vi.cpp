/*
 * ============================================================================
 * TEMPLATE 03: QUAY LUI HOÁN VỊ 1..N CÓ RÀNG BUỘC (N <= 10)
 * ============================================================================
 *
 * 1. CÁCH HOẠT ĐỘNG (Mô hình "Hộp i - Lá bài f"):
 *    - Khác với Tổ hợp, Hoán vị CÓ xét thứ tự ([1 2 3] khác [1 3 2]).
 *      Do đó KHÔNG dùng `start`; ở mỗi ô i ta luôn thử mọi lá bài f từ 1..n.
 *    - Để không bốc trùng 1 lá bài 2 lần, dùng mảng đánh dấu `used[f]`:
 *        + `used[f] == false`: lá bài mang số f đang còn trên bàn -> được bốc.
 *        + `used[f] == true`:  lá bài mang số f đã đặt vào hộp trước rồi -> bỏ qua.
 *    - QUY TẮC BỘ 3 BẤT DI BẤT DỊCH (luôn cùng chỉ số f, KHÔNG viết used[i]!):
 *        1. Đánh dấu: used[f] = true;   a[i] = f;
 *        2. Đệ quy:   Try(i + 1);
 *        3. Hoàn trả: used[f] = false;  (bỏ lá bài f lại bàn để nhánh khác còn bốc!)
 *
 * 2. CHẠY TAY NHANH VỚI N = 3:
 *    - Nhánh 1: a[1]=1 (used[1]=T) -> a[2]=2 (used[2]=T) -> a[3]=3 -> in "1 2 3".
 *    - Quay lui về i=2: trả used[2]=F -> thử f=3 -> a[2]=3 (used[3]=T) -> xuống i=3:
 *      bốc lá f=2 (used[2]==F) -> a[3]=2 -> in "1 3 2".
 *    (Chú ý lúc này i=3 còn f=2 -> nếu nhầm thành used[i] là bị chặn mất nghiệm!)
 *
 * 3. MẸO DÙNG TRONG PHÒNG THI:
 *    - Bài có ràng buộc từng bước (vd Số xa cách DSA02033: |a[i]-a[i-1]| != 1):
 *      chặn ngay trong `if (!used[f])` bằng:
 *          `if (i > 1 && abs(f - a[i - 1]) == 1) continue;`
 *      *CẨN THẬN BẪY i = 1*: phải có `i > 1` kẻo so với a[0] = 0 làm mất số 1 đứng đầu!
 *    - Bài khóa cố định số M đứng đầu: trong main() gán `a[1] = M; used[M] = true; Try(2);`
 *    - Nếu đề chỉ hỏi hoán vị THUẦN (không cần cắt nhánh sớm) với N <= 10:
 *      dùng `next_permutation` ở Template 09 sẽ ngắn và ít bug hơn!
 * ============================================================================
 */
#include <cmath>
#include <cstring>
#include <iostream>
using namespace std;

int n;
int a[20];      // a[1..n] lưu hoán vị đang xây dựng
bool used[20];  // used[f] = true nếu số f đã được chọn ở các ô trước
long long cnt;

void inKetQua() {
    for (int i = 1; i <= n; i++) {
        if (i > 1) cout << " "; // Nếu đề yêu cầu viết liền (như Số xa cách) -> xóa dòng này
        cout << a[i];
    }
    cout << "\n";
}

void Try(int i) {
    if (i == n + 1) {
        cnt++;
        // [ĐỔI ĐIỀU KIỆN LỌC CUỐI Ở ĐÂY NẾU CẦN]
        inKetQua();
        return;
    }

    for (int f = 1; f <= n; f++) {
        if (!used[f]) { // Luôn kiểm tra lá bài f, không kiểm tra hộp i!
            // [ĐỔI ĐIỀU KIỆN RÀNG BUỘC TỪNG BƯỚC Ở ĐÂY]
            // Ví dụ Số xa cách (DSA02033):
            // if (i > 1 && abs(f - a[i - 1]) == 1) continue;

            used[f] = true;     // 1. CHỌN: khóa lá bài f
            a[i] = f;           //    bỏ lá bài f vào hộp i
            Try(i + 1);         // 2. ĐỆ QUY: xếp tiếp hộp i + 1
            used[f] = false;    // 3. HOÀN TRẢ: trả lá bài f lại bàn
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
        memset(used, false, sizeof(used)); // Luôn reset mảng used trước mỗi test!
        cnt = 0;
        Try(1);
    }
    return 0;
}
