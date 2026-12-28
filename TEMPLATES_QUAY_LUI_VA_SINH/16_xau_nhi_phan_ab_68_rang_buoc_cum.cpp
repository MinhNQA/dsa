/*
 * ============================================================================
 * TEMPLATE 16: XÂU AB / HAHAHA / PHÁT LỘC 68 - RÀNG BUỘC CỤM LIÊN TIẾP
 *              (DSA01009, DSA01019, DSA01026, DSA01007)
 * ============================================================================
 *
 * 1. TÓM TẮT 3 BÀI KINH ĐIỂN TRONG CỤM NÀY:
 *    - DSA01009 (Xâu AB đặc biệt): Xâu dài N chỉ gồm 'A', 'B' sao cho có DUY NHẤT 1 dãy
 *      gồm ĐÚNG K chữ 'A' liên tiếp (không được có cụm nào dài > K, và chỉ có đúng 1 cụm dài == K!).
 *    - DSA01019 (HAHAHA): Xâu dài N gồm 'H', 'A' sao cho bắt đầu bằng 'H', kết thúc bằng 'A',
 *      và KHÔNG có 2 chữ 'H' đứng cạnh nhau (chú ý thứ tự từ điển: 'A' < 'H'!).
 *    - DSA01026 (Phát lộc): Xâu dài N >= 6 gồm '6', '8' sao cho:
 *        + Bắt đầu bằng '8', kết thúc bằng '6'.
 *        + KHÔNG có 2 số '8' đứng cạnh nhau (`"88"`).
 *        + KHÔNG có quá 3 số '6' đứng cạnh nhau (tức cấm `"6666"`).
 *
 * 2. CÁCH HOẠT ĐỘNG (Mẹo đếm cụm liên tiếp siêu chuẩn, không bị bẫy):
 *    - Để kiểm tra `DSA01009` ("duy nhất 1 cụm đúng K chữ 'A' liên tiếp"):
 *        Duyệt từ trái sang phải, dùng biến `run` đếm độ dài đoạn `'A'` hiện tại:
 *        + Nếu gặp `'A'`: tăng `run++`.
 *        + Nếu gặp `'B'` (hoặc hết xâu): kết thúc 1 cụm `'A'`!
 *            * Nếu `run > k`  -> sai ngay (`return false;` — vì cụm K+1 cũng chứa 2 cụm K con!).
 *            * Nếu `run == k` -> tăng `exactK++`.
 *            * Reset `run = 0`.
 *        + Cuối cùng trả về `exactK == 1`!
 *    - Để kiểm tra cấm xâu con (`"HH"`, `"88"`, `"6666"`): dùng thẳng `s.find("6666") == string::npos`!
 *
 * 3. MẸO THỨ TỰ TỪ ĐIỂN (RẤT HAY MẤT ĐIỂM!):
 *    - Luôn thử ký tự CÓ MÃ ASCII NHỎ HƠN TRƯỚC trong hàm `Try`:
 *        + Xâu AB:     thử `'A'` trước `'B'`
 *        + HAHAHA:     thử `'A'` trước `'H'`  (vì `'A' < 'H'`!)
 *        + Phát lộc:   thử `'6'` trước `'8'`  (vì `'6' < '8'`!)
 * ============================================================================
 */
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int n, k;
string cur;
vector<string> ans;

// 1. Kiểm tra DSA01009: Có DUY NHẤT 1 cụm gồm ĐÚNG K chữ 'A' liên tiếp
bool checkDSA01009(const string &s) {
    int run = 0, exactK = 0;
    for (int i = 0; i <= (int)s.size(); i++) {
        if (i < (int)s.size() && s[i] == 'A') {
            run++;
        } else {
            if (run > k) return false;   // Có cụm dài hơn K -> vi phạm!
            if (run == k) exactK++;
            run = 0;
        }
    }
    return exactK == 1;
}

// 2. Kiểm tra DSA01019 (HAHAHA): đầu 'H', cuối 'A', cấm "HH"
bool checkHAHAHA(const string &s) {
    if (s.front() != 'H' || s.back() != 'A') return false;
    return s.find("HH") == string::npos;
}

// 3. Kiểm tra DSA01026 (Phát lộc): đầu '8', cuối '6', cấm "88" và "6666"
bool checkPhatLoc(const string &s) {
    if (s.front() != '8' || s.back() != '6') return false;
    if (s.find("88") != string::npos) return false;
    if (s.find("6666") != string::npos) return false;
    return true;
}

void Try(int i, char c0, char c1) {
    if (i == n) {
        // [ĐỔI HÀM CHECK Ở ĐÂY]: checkDSA01009 / checkHAHAHA / checkPhatLoc
        if (checkDSA01009(cur)) ans.push_back(cur);
        return;
    }
    cur.push_back(c0); // Luôn thử ký tự nhỏ hơn trước để tự đúng thứ tự từ điển
    Try(i + 1, c0, c1);
    cur.pop_back();

    cur.push_back(c1);
    Try(i + 1, c0, c1);
    cur.pop_back();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Demo chạy DSA01009 (Xâu AB đặc biệt: nhập N K):
    // [ĐỔI SANG DSA01019]: Try(0, 'A', 'H') với checkHAHAHA
    // [ĐỔI SANG DSA01026]: Try(0, '6', '8') với checkPhatLoc
    if (cin >> n >> k) {
        cur.clear();
        ans.clear();
        Try(0, 'A', 'B');
        cout << ans.size() << "\n";
        for (const string &s : ans) cout << s << "\n";
    }
    return 0;
}
