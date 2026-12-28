/*
 * ============================================================================
 * TEMPLATE 01: QUAY LUI XÂU NHỊ PHÂN ĐỘ DÀI N (N <= 20)
 * ============================================================================
 *
 * 1. CÁCH HOẠT ĐỘNG (Tư duy từng bước):
 *    - Tưởng tượng có N cái ô trống: a[1], a[2], ..., a[n].
 *    - Hàm Try(i) có nhiệm vụ điền giá trị cho ô thứ i (chỉ chọn 0 hoặc 1).
 *    - Ví dụ với N = 2 (gọi Try(1)):
 *        Try(1): thử a[1] = 0 -> gọi Try(2):
 *                   thử a[2] = 0 -> gọi Try(3) [i == n+1 -> DỪNG, in "00"]
 *                   quay lại Try(2), thử a[2] = 1 -> gọi Try(3) [in "01"]
 *        quay lại Try(1), thử a[1] = 1 -> gọi Try(2):
 *                   thử a[2] = 0 -> in "10"
 *                   thử a[2] = 1 -> in "11"
 *    - Do luôn thử 0 trước rồi mới thử 1 -> kết quả TỰ ĐỘNG đúng thứ tự từ điển.
 *
 * 2. Ý NGHĨA CÁC BIẾN:
 *    - i: vị trí ô đang điền (chạy từ 1 tới n).
 *    - f: giá trị thử điền vào ô i (0 hoặc 1).
 *    - Điều kiện dừng: gọi từ Try(1) thì điền xong ô n -> dừng ở i == n + 1.
 *
 * 3. MẸO DÙNG TRONG PHÒNG THI:
 *    - Khi nào dùng? Gặp đề: xâu nhị phân, xâu AB, xâu 68 (lộc phát), HAHAHA,
 *      hoặc bài "chọn / không chọn" mỗi phần tử trong mảng với N <= 20.
 *    - Đổi sang xâu AB: ở hàm inKetQua(), đổi `cout << a[i]` thành `cout << (a[i] == 0 ? 'A' : 'B')`.
 *    - Đổi điều kiện lọc (vd: đúng K bit 1, có đúng 1 đoạn K chữ A liên tiếp...):
 *      chỉ cần sửa đúng thân hàm check().
 *    - Cắt nhánh nhanh (tối ưu): nếu điều kiện cấm ngay tại bước i (vd: không có
 *      2 bit 1 kề nhau / 2 chữ 'H' kề nhau), chặn ngay trong vòng for bằng `continue;`
 *      để không phải đi hết nhánh rồi mới kiểm tra.
 *    - Bẫy hay mất điểm: quên `found = false;` trong `while (t--)`, hoặc để
 *      `cout << "\n"` nằm ngoài `if (check())` gây in thừa dòng trống.
 * ============================================================================
 */
#include <iostream>
using namespace std;

int n, k;
int a[25];      // a[1..n] lưu kết quả từng ô
bool found;     // cờ đánh dấu có ít nhất 1 nghiệm hợp lệ hay không

// [ĐỔI ĐIỀU KIỆN Ở ĐÂY] Ví dụ mẫu: kiểm tra xâu có đúng K bit 1 (giống DSA01008)
bool check() {
    int cnt1 = 0;
    for (int i = 1; i <= n; i++) {
        if (a[i] == 1) cnt1++;
    }
    return cnt1 == k;
}

// [ĐỔI ĐỊNH DẠNG IN Ở ĐÂY]
void inKetQua() {
    for (int i = 1; i <= n; i++) {
        cout << a[i]; // Xâu AB -> đổi thành: cout << (a[i] == 0 ? 'A' : 'B');
    }
    cout << "\n";
}

void Try(int i) {
    // Bước 1: Điều kiện dừng (đã điền xong cả n ô từ 1..n)
    if (i == n + 1) {
        if (check()) {
            found = true;
            inKetQua();
        }
        return; // Bắt buộc nằm NGOÀI `if (check())` để không bị đệ quy vô hạn!
    }

    // Bước 2: Tại ô i, thử lần lượt 0 rồi 1
    for (int f = 0; f <= 1; f++) {
        // [CẮT NHÁNH SỚM NẾU CẦN]
        // Vd cấm hai số 1 kề nhau: if (i > 1 && a[i - 1] == 1 && f == 1) continue;
        a[i] = f;       // Chọn giá trị f cho ô i
        Try(i + 1);     // Điền tiếp ô i + 1 (không cần hoàn trả vì a[i] sẽ bị ghi đè ở lượt sau)
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        cin >> n >> k;
        found = false; // Luôn reset cờ trước mỗi bộ test!
        Try(1);        // Bắt đầu điền từ ô số 1
        if (!found) cout << -1 << "\n";
    }
    return 0;
}
