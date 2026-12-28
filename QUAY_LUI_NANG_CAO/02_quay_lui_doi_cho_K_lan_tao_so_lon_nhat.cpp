/*
 * ============================================================================
 * QUAY LUI NÂNG CAO 02: ĐỔI CHỖ TỐI ĐA K LẦN TẠO SỐ LỚN NHẤT (DSA02007)
 * ============================================================================
 *
 * 1. TÓM TẮT ĐỀ BÀI:
 *    Cho số nguyên lớn dạng xâu S (tối đa 7 chữ số) và số K. Thực hiện TỐI ĐA K
 *    lần đổi chỗ 2 chữ số bất kỳ để thu được số LỚN NHẤT có thể.
 *    Ví dụ: K = 4, S = "1234567" -> "7654321"
 *           K = 2, S = "129814999" -> "999814921" (nếu chỉ tham lam đổi với chữ số 9
 *           đầu tiên hoặc cuối cùng sẽ bị SAI! Phải thử đổi với MỌI vị trí đạt maxChar!)
 *
 * 2. CÁCH HOẠT ĐỘNG (Quay lui + Cắt nhánh tham lam thông minh):
 *    - Ta đi từng vị trí `idx` từ trái sang phải (`0 -> len - 1`), vì chữ số càng ở bên
 *      TRÁI càng quyết định độ lớn của số!
 *    - Tại vị trí `idx`:
 *        + Tìm chữ số lớn nhất `maxChar` trong đoạn từ `idx + 1` đến cuối xâu.
 *        + Nếu `maxChar <= s[idx]` -> vị trí `idx` đã lớn nhất rồi, KHÔNG tốn lượt đổi,
 *          đi thẳng sang `Try(idx + 1, k)`!
 *        + Nếu `maxChar > s[idx]` -> CHỈ thử `swap(s[idx], s[j])` với những vị trí `j` mà
 *          `s[j] == maxChar` (tốn 1 lượt: gọi `Try(idx + 1, k - 1)`), rồi `swap` hoàn trả!
 *    - Tại sao nhanh gấp hàng nghìn lần cách thử mọi cặp `(i, j)`?
 *      Vì tại mỗi vị trí `idx` thường chỉ có 1 hoặc 2 vị trí bằng `maxChar` -> cây đệ quy siêu nhỏ!
 *
 * 3. MẸO DÙNG TRONG PHÒNG THI:
 *    - Luôn cập nhật `best = max(best, s)` ngay khi vào đầu hàm (vì đề cho phép đổi TỐI ĐA K lần,
 *      nếu `s` đã lớn nhất trước khi dùng hết K lượt thì vẫn giữ nguyên kết quả tốt nhất!).
 *    - Chú ý trường hợp `K = 0` hoặc `idx == len` -> dừng ngay.
 *    - So sánh 2 số có CÙNG ĐỘ DÀI dưới dạng `string` bằng `max(best, s)` nhanh và chính xác 100%!
 * ============================================================================
 */
#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

string s, bestAns;

void Try(int idx, int kLeft) {
    if (s > bestAns) bestAns = s;              // Luôn cập nhật kỷ lục tốt nhất
    if (kLeft == 0 || idx == (int)s.size()) return;

    // Tìm chữ số lớn nhất ở bên phải idx
    char maxChar = s[idx];
    for (int j = idx + 1; j < (int)s.size(); j++) {
        if (s[j] > maxChar) maxChar = s[j];
    }

    if (maxChar == s[idx]) {
        // Không có chữ số nào bên phải lớn hơn -> không đổi chỗ, giữ nguyên kLeft, sang idx + 1
        Try(idx + 1, kLeft);
        return;
    }

    // Chỉ thử đổi chỗ với NHỮNG vị trí j đạt đúng giá trị maxChar (cắt nhánh tham lam!)
    for (int j = (int)s.size() - 1; j > idx; j--) {
        if (s[j] == maxChar) {
            swap(s[idx], s[j]);     // 1. Chọn: đổi chỗ
            Try(idx + 1, kLeft - 1);// 2. Đệ quy: sang vị trí kế tiếp, giảm 1 lượt
            swap(s[idx], s[j]);     // 3. Hoàn trả: đổi lại như cũ
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int k;
        cin >> k >> s;
        bestAns = s;
        Try(0, k);
        cout << bestAns << "\n";
    }
    return 0;
}
