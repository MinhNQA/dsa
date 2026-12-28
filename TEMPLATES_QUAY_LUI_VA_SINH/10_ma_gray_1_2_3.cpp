/*
 * ============================================================================
 * TEMPLATE 10: MÃ GRAY 1, 2, 3 (DSA01012, DSA01013, DSA01017)
 * ============================================================================
 * Bỏ hẳn cách sort đệ quy dài dòng O(N * 2^N * log) trong repo cũ!
 * Toàn bộ 3 bài Mã Gray PTIT chỉ cần nhớ ĐÚNG 1 PHÉP TOÁN: **XOR (`^`)**
 * (2 bit giống nhau -> '0', 2 bit khác nhau -> '1')!
 *
 * 1. MÃ GRAY LÀ GÌ?
 *    Là bảng gồm 2^N xâu nhị phân độ dài N sao cho 2 xâu liên tiếp chỉ KHÁC NHAU
 *    ĐÚNG 1 BIT (vd N = 2: 00, 01, 11, 10 | N = 3: 000, 001, 011, 010, 110, 111, 101, 100).
 *
 * 2. CÁCH HOẠT ĐỘNG CỦA CẢ 3 BÀI PTIT:
 *    (A) DSA01012 - MÃ GRAY 1 (Sinh tất cả 2^N mã Gray độ dài N):
 *        - Cách 1 (Công thức bit siêu tốc 1 dòng):
 *            Với i chạy từ `0` đến `(1 << n) - 1`: số Gray thứ i chính là `g = i ^ (i >> 1)`!
 *            Sau đó in `n` bit của `g` từ bit `n - 1` xuống bit `0`.
 *        - Cách 2 (Quy tắc phản chiếu / đối xứng, rất dễ hiểu):
 *            Từ bảng Gray bậc k - 1 (lưu trong `vector<string> G`):
 *            + Nhân đôi bằng cách thêm bản đảo ngược của G vào cuối.
 *            + Nửa đầu gắn `'0'` vào trước, nửa sau gắn `'1'` vào trước!
 *            (Ví dụ: [0, 1] -> đối xứng [0, 1, 1, 0] -> gắn 0/1 -> [00, 01, 11, 10]).
 *
 *    (B) DSA01017 - MÃ GRAY 3 (Đổi NHỊ PHÂN `b` -> MÃ GRAY `g`, chỉ O(N)!):
 *        - Bit đầu tiên GIỮ NGUYÊN: `g[0] = b[0]`.
 *        - Từ bit thứ 2 trở đi (`i = 1..n-1`): lấy 2 bit kề nhau của NHỊ PHÂN XOR lại:
 *            `g[i] = (b[i - 1] == b[i] ? '0' : '1')`
 *        - Ví dụ: `b = "01001"` -> `g[0]='0'`, `0^1=1`, `1^0=1`, `0^0=0`, `0^1=1` -> `"01101"`.
 *
 *    (C) DSA01013 - MÃ GRAY 2 (Đổi MÃ GRAY `g` -> NHỊ PHÂN `b`, chỉ O(N)!):
 *        - Bit đầu tiên GIỮ NGUYÊN: `b[0] = g[0]`.
 *        - Từ bit thứ 2 trở đi (`i = 1..n-1`): lấy bit NHỊ PHÂN VỪA TÍNH `b[i - 1]` XOR với `g[i]`:
 *            `b[i] = (b[i - 1] == g[i] ? '0' : '1')`
 *        - Ví dụ: `g = "01101"` -> `b[0]='0'`, `0^1=1`, `1^1=0`, `0^0=0`, `0^1=1` -> `"01001"`.
 *
 * 3. MẸO NHỚ KHÔNG BAO GIỜ NHẦM GRAY 2 VÀ GRAY 3:
 *    - Cả 2 đều: **giữ nguyên bit đầu**, sau đó XOR với bit liền trước!
 *    - Khác duy nhất 1 chữ:
 *        + Nhị phân -> Gray (`DSA01017`): `g[i] = b[i - 1] XOR b[i]` (XOR 2 bit của ĐẦU VÀO).
 *        + Gray -> Nhị phân (`DSA01013`): `b[i] = b[i - 1] XOR g[i]` (XOR bit KẾT QUẢ trước với bit đầu vào).
 * ============================================================================
 */
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// 1. DSA01012 - Mã Gray 1: Sinh toàn bộ 2^n mã Gray bằng công thức bit g = i ^ (i >> 1)
void genGrayBitwise(int n) {
    int total = 1 << n; // 2^n
    for (int i = 0; i < total; i++) {
        int g = i ^ (i >> 1);
        for (int bit = n - 1; bit >= 0; bit--) {
            cout << ((g >> bit) & 1);
        }
        if (i + 1 < total) cout << " ";
    }
    cout << "\n";
}

// Cách 2 cho DSA01012 (Phản chiếu đối xứng - cực dễ nhớ nếu quên phép dịch bit)
vector<string> genGrayMirror(int n) {
    vector<string> res = {"0", "1"};
    for (int len = 2; len <= n; len++) {
        int curSize = (int)res.size();
        // Nối bản đảo ngược vào cuối
        for (int i = curSize - 1; i >= 0; i--) {
            res.push_back("1" + res[i]);
        }
        // Gắn '0' vào đầu nửa cũ
        for (int i = 0; i < curSize; i++) {
            res[i] = "0" + res[i];
        }
    }
    return res;
}

// 2. DSA01017 - Mã Gray 3: Đổi Nhị phân -> Mã Gray trong O(N)
string binaryToGray(const string &b) {
    string g = b;
    for (size_t i = 1; i < b.size(); i++) {
        g[i] = (b[i - 1] == b[i]) ? '0' : '1';
    }
    return g;
}

// 3. DSA01013 - Mã Gray 2: Đổi Mã Gray -> Nhị phân trong O(N)
string grayToBinary(const string &g) {
    string b = g;
    for (size_t i = 1; i < g.size(); i++) {
        b[i] = (b[i - 1] == g[i]) ? '0' : '1';
    }
    return b;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Demo chạy DSA01012 (Mã Gray 1):
    // [ĐỔI SANG DSA01013]: string g; cin >> g; cout << grayToBinary(g) << "\n";
    // [ĐỔI SANG DSA01017]: string b; cin >> b; cout << binaryToGray(b) << "\n";
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        genGrayBitwise(n);
    }
    return 0;
}
