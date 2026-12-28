/*
 * ============================================================================
 * BỔ SUNG 02: XÂU NHỊ PHÂN ĐỐI XỨNG ĐỘ DÀI CHẴN <= N (CỰC HAY RA THI PTIT!)
 * ============================================================================
 *
 * 1. TÓM TẮT ĐỀ BÀI:
 *    Cho số chẵn N (2 <= N <= 30). Liệt kê tất cả các xâu nhị phân đối xứng
 *    có độ dài chẵn từ 2 đến N, theo thứ tự độ dài tăng dần, cùng độ dài theo
 *    thứ tự từ điển.
 *    Ví dụ Input: 1 test, N = 4 -> Output:
 *      00 11 0000 0110 1001 1111
 *
 * 2. CÁCH HOẠT ĐỘNG (Tại sao cách làm ngây thơ bị TLE?):
 *    - Nếu sinh đủ xâu dài N = 30 rồi mới kiểm tra đối xứng -> tốn 2^30 (~1 tỷ bước) -> TLE CHẮC!
 *    - Bí quyết đối xứng: 1 xâu đối xứng dài `len` hoàn toàn được quyết định bởi
 *      NỬA TRÁI dài `halfLen = len / 2`! Nửa phải chỉ là bản đảo ngược của nửa trái.
 *      Ví dụ: nửa trái là `"01"` -> đảo ngược là `"10"` -> ghép lại thành `"0110"`.
 *    - Khi N = 30, `halfLen` tối đa chỉ là 15 -> chỉ mất 2^15 = 32,768 bước (chạy < 0.01s!).
 *    - Duyệt `len = 2, 4, ..., N`: mỗi lần gọi `Try(0)` sinh nửa trái theo thứ tự '0' trước '1'
 *      -> kết quả TỰ ĐỘNG đúng cả thứ tự độ dài lẫn thứ tự từ điển!
 *
 * 3. MẸO DÙNG TRONG PHÒNG THI:
 *    - Đề đổi thành "xâu thuận nghịch độ dài LẺ (len = 1, 3, ..., N)":
 *      vẫn sinh nửa trái `cur` dài `len / 2`, rồi thử ký tự chính giữa là `'0'` và `'1'`:
 *      in `cur + '0' + rev` và `cur + '1' + rev`!
 *    - Đề đổi thành "số lộc phát đối xứng (chỉ gồm 6 và 8)" (dạng hay gặp ở PTIT):
 *      chỉ cần thay `'0'` -> `'6'` và `'1'` -> `'8'` ngay trong hàm `Try`!
 * ============================================================================
 */
#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

int halfLen; // Độ dài nửa trái (= len / 2)
string cur;  // Lưu nửa trái đang xây dựng

void Try(int i) {
    if (i == halfLen) {
        string rev = cur;
        reverse(rev.begin(), rev.end()); // Đảo nửa trái để tạo nửa phải
        cout << cur << rev << " ";
        return;
    }

    // Nhánh 1: thử '0' (đổi thành '6' nếu là bài số lộc phát 68)
    cur.push_back('0');
    Try(i + 1);
    cur.pop_back(); // Hoàn trả (xóa ký tự vừa thêm)

    // Nhánh 2: thử '1' (đổi thành '8' nếu là bài số lộc phát 68)
    cur.push_back('1');
    Try(i + 1);
    cur.pop_back();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        for (int len = 2; len <= n; len += 2) { // Lần lượt xét độ dài 2, 4, 6, ..., n
            halfLen = len / 2;
            cur.clear();
            Try(0);
        }
        cout << "\n";
    }
    return 0;
}
