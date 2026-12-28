/*
 * ============================================================================
 * TEMPLATE 15: HOÁN VỊ CHỮ CÁI / XÂU KÝ TỰ CÓ RÀNG BUỘC NGUYÊN ÂM - PHỤ ÂM
 *              (Mẫu đề D..I không có 2 nguyên âm kề nhau, DSA02031, DSA02005)
 * ============================================================================
 *
 * 1. CÁCH HOẠT ĐỘNG:
 *    - Bản chất là Hoán vị (Template 03 / Template 09) nhưng chạy trên KÝ TỰ (`char`)
 *      thay vì số `1..n`.
 *    - 5 nguyên âm tiếng Anh trong các đề PTIT: `A, E, I, O, U` (hàm `isVowel(c)`).
 *    - Có 2 cách làm, tùy bài mà chọn:
 *        + CÁCH 1 (`next_permutation` - KHUYÊN DÙNG khi độ dài <= 10):
 *            Tạo xâu `s` tăng dần (vd `'D'..'I'` -> `"DEFGHI"`, hoặc `sort(s)` nếu nhập xâu bất kỳ),
 *            chạy `do { if (check(s)) cout << s << "\n"; } while (next_permutation(...));`
 *            Ưu điểm: siêu ngắn (~10 dòng), tự động bỏ trùng nếu xâu đầu vào có chữ lặp!
 *        + CÁCH 2 (Quay lui cắt nhánh `Try(i)`):
 *            Chặn ngay trong vòng `for` khi thấy 2 nguyên âm kề nhau -> không cần đi hết nhánh!
 *
 * 2. CÁC BIẾN THỂ RÀNG BUỘC HAY RA THI (CHỈ ĐỔI ĐÚNG HÀM `check()`):
 *    - Biến thể 1 (Mẫu đề D..I): KHÔNG có 2 nguyên âm đứng cạnh nhau:
 *        `if (isVowel(s[i - 1]) && isVowel(s[i])) return false;`
 *    - Biến thể 2 (DSA02031 - Ghép chữ cái): KHÔNG có nguyên âm nào bị KẸP GIỮA 2 phụ âm:
 *        `if (isVowel(s[i]) && !isVowel(s[i - 1]) && !isVowel(s[i + 1])) return false;`
 *    - Biến thể 3: Hai nguyên âm BẮT BUỘC đứng cạnh nhau:
 *        duyệt `i = 1..len-1`, chỉ cần tồn tại 1 chỗ `isVowel(s[i - 1]) && isVowel(s[i])` -> `true`.
 *    - Biến thể 4 (DSA02005 - Hoán vị xâu thuần): bỏ `check()`, in thẳng mọi hoán vị!
 * ============================================================================
 */
#include <algorithm>
#include <cstring>
#include <iostream>
#include <string>
using namespace std;

bool isVowel(char c) {
    return c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U';
}

// [ĐỔI ĐIỀU KIỆN Ở ĐÂY] Kiểm tra không có 2 nguyên âm đứng cạnh nhau
bool checkNoAdjacentVowels(const string &s) {
    for (int i = 1; i < (int)s.size(); i++) {
        if (isVowel(s[i - 1]) && isVowel(s[i])) return false;
    }
    return true;
}

// Biến thể DSA02031: Không có nguyên âm nằm giữa 2 phụ âm
bool checkDSA02031(const string &s) {
    for (int i = 1; i + 1 < (int)s.size(); i++) {
        if (isVowel(s[i]) && !isVowel(s[i - 1]) && !isVowel(s[i + 1])) return false;
    }
    return true;
}

// ===================== CÁCH 1: next_permutation (NGẮN NHẤT) =====================
void solveNextPerm(char c1, char c2) {
    string s;
    for (char c = c1; c <= c2; c++) s.push_back(c);
    do {
        if (checkNoAdjacentVowels(s)) { // [ĐỔI SANG checkDSA02031(s) NẾU LÀ BÀI DSA02031]
            cout << s << "\n";
        }
    } while (next_permutation(s.begin(), s.end()));
}

// ===================== CÁCH 2: QUAY LUI CẮT NHÁNH =====================
char startCh, endCh;
int lenStr;
char curA[30];
bool usedCh[26];

void Try(int i) {
    if (i == lenStr) {
        for (int k = 0; k < lenStr; k++) cout << curA[k];
        cout << "\n";
        return;
    }
    for (char ch = startCh; ch <= endCh; ch++) {
        if (!usedCh[ch - 'A']) {
            // Cắt nhánh ngay nếu ký tự trước và ký tự đang chọn đều là nguyên âm
            if (i > 0 && isVowel(curA[i - 1]) && isVowel(ch)) continue;

            usedCh[ch - 'A'] = true;
            curA[i] = ch;
            Try(i + 1);
            usedCh[ch - 'A'] = false;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Demo: nhập 2 ký tự c1 c2 (ví dụ: D I) -> in mọi hoán vị không có 2 nguyên âm kề nhau
    char c1, c2;
    if (cin >> c1 >> c2) {
        solveNextPerm(c1, c2);
    }
    return 0;
}
