/*
 * ============================================================================
 * TEMPLATE 13: DÃY CON TĂNG DẦN & TẬP CON XÂU / TỔNG LẺ / NGUYÊN TỐ
 *              (DSA02024, CTDL_004, DSA02045, DSA02036, DSA02037)
 * ============================================================================
 *
 * 1. ĐIỂM KHÁC BIỆT SỐNG CÒN SO VỚI TEMPLATE 05 (DÃY CON TỔNG = K):
 *    - Ở bài `DSA02024` (Dãy con tăng dần độ dài >= 2) và `CTDL_004` (Dãy con tăng dần bậc K):
 *      **TUYỆT ĐỐI KHÔNG ĐƯỢC `sort` MẢNG ĐẦU VÀO `b[]`!**
 *      Vì "dãy con" bắt buộc phải GIỮ NGUYÊN THỨ TỰ CHỈ SỐ BAN ĐẦU trong mảng đề cho!
 *    - Cách hoạt động của `TryIncreasing(int start)`:
 *        + Duyệt `f` từ `start` đến `n - 1`.
 *        + Chỉ chọn `b[f]` nếu `cur.empty()` HOẶC `b[f] > cur.back()` (tăng nghiêm ngặt!).
 *        + Khi `cur.size() >= 2`: chuyển `cur` thành chuỗi (vd `"2 5 8"`) rồi đẩy vào `vector<string> ans`.
 *        + KHÔNG `return;` khi `cur.size() >= 2` (vì còn có thể nối thêm số lớn hơn ở phía sau!).
 *        + Cuối cùng mới `sort(ans.begin(), ans.end())` để in theo THỨ TỰ TỪ ĐIỂN DẠNG XÂU!
 *          (Cạm bẫy PTIT `DSA02024`: đề yêu cầu thứ tự từ điển dạng XÂU, tức `"10 20"` đứng TRƯỚC `"2 5"`!).
 *
 * 2. ÁP DỤNG NHANH CHO CẢ CỤM 5 BÀI PTIT:
 *    - DSA02024 (Dãy con tăng dần >= 2 phần tử): dùng nguyên `TryIncreasing(0)`.
 *    - CTDL_004 (Đếm số dãy con tăng dần đúng K phần tử): thêm `if ((int)cur.size() == K) { cnt++; return; }`.
 *    - DSA02045 (Liệt kê mọi tập con khác rỗng của xâu S): bỏ điều kiện `b[f] > cur.back()`,
 *      cứ mỗi bước đẩy xâu `curStr` vào `ans`, cuối cùng `sort(ans)`!
 *    - DSA02036 / DSA02037 (Dãy con có tổng LẺ / tổng NGUYÊN TỐ, in giảm dần từng phần tử):
 *      Sort mảng đầu vào GIẢM DẦN (`greater<int>()`), sinh mọi tập con (giữ nguyên thứ tự giảm dần),
 *      chỉ lưu tập con có `sum % 2 != 0` (hoặc `isPrime(sum)`), rồi `sort(ans)` theo thứ tự từ điển vector!
 * ============================================================================
 */
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int n;
int b[30];
vector<int> cur;
vector<string> ans;

// 1. DSA02024: Dãy con tăng dần có ít nhất 2 phần tử (giữ nguyên thứ tự gốc của b[])
void TryIncreasing(int start) {
    for (int f = start; f < n; f++) {
        if (cur.empty() || b[f] > cur.back()) {
            cur.push_back(b[f]);

            if (cur.size() >= 2) {
                string line;
                for (size_t i = 0; i < cur.size(); i++) {
                    if (i > 0) line += " ";
                    line += to_string(cur[i]);
                }
                ans.push_back(line);
                // CHÚ Ý: KHÔNG return ở đây để còn ghép tiếp dãy dài hơn (3, 4, ... số)!
            }

            TryIncreasing(f + 1);
            cur.pop_back(); // Hoàn trả
        }
    }
}

// 2. DSA02045: Liệt kê tất cả tập con khác rỗng của xâu S theo thứ tự từ điển
void TrySubseqString(const string &s, int start, string &curStr, vector<string> &out) {
    for (int f = start; f < (int)s.size(); f++) {
        curStr.push_back(s[f]);
        out.push_back(curStr);
        TrySubseqString(s, f + 1, curStr, out);
        curStr.pop_back();
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Demo chạy DSA02024 (Dãy con tăng dần - input 1 test duy nhất):
    if (cin >> n) {
        for (int i = 0; i < n; i++) cin >> b[i]; // KHÔNG sort(b, b + n)!
        cur.clear();
        ans.clear();
        TryIncreasing(0);

        sort(ans.begin(), ans.end()); // Sắp xếp kết quả theo thứ tự từ điển XÂU theo đề DSA02024
        for (const string &s : ans) cout << s << "\n";
    }
    return 0;
}
