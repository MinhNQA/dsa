/*
 * ============================================================================
 * TEMPLATE 05: QUAY LUI DÃY CON TỔNG BẰNG K / PHÂN TÍCH SỐ (RA THI NHIỀU NHẤT!)
 * ============================================================================
 *
 * 1. CÁCH HOẠT ĐỘNG:
 *    - Bản chất là Template 02 (Tổ hợp dùng `start`) gắn thêm tham số `sum` (tổng hiện tại).
 *    - Tại sao truyền `sum` vào tham số hàm?
 *      Vì khi gọi `Try(f + 1, i + 1, sum + b[f])`, hàm con nhận tổng mới là `sum + b[f]`,
 *      còn khi quay lui về hàm cha, biến `sum` của cha VẪN NGUYÊN VẸN không cần trừ ngược!
 *    - Tại sao dùng `i` để in (`z < i`) mà KHÔNG in tới `n`?
 *      Vì dãy con có tổng bằng K có độ dài thay đổi (có thể 2 số, 3 số, 4 số...).
 *      Khi bắt đầu từ `i = 0`, mỗi lần chọn 1 số ta tăng `i + 1`, nên lúc `sum == K`
 *      các số đã chọn nằm gọn trong `a[0], a[1], ..., a[i - 1]` (đúng `i` số).
 *
 * 2. CÁCH HOẠT ĐỘNG CỦA CẮT NHÁNH `if (sum + b[f] > K) break;`:
 *    - Vì mảng b[] đã được `sort(b, b + n)` tăng dần, nếu cộng thêm b[f] đã vượt K
 *      thì mọi phần tử đứng sau (b[f+1], b[f+2]...) còn lớn hơn nữa -> `break` thoát vòng for ngay!
 *
 * 3. MẸO DÙNG TRONG PHÒNG THI (1 template giải được cả chục bài PTIT):
 *    - DSA02006 (mỗi số dùng 1 lần):            giữ nguyên `Try(f + 1, i + 1, sum + b[f])`.
 *    - DSA02010 / DSA02032 (được chọn lặp lại): đổi `f + 1` -> `f` (`Try(f, i + 1, sum + b[f])`).
 *    - Mảng b[] có các phần tử TRÙNG NHAU:      bật dòng `if (f > start && b[f] == b[f - 1]) continue;`.
 *    - Đề có số ÂM trong mảng b[]:              KHÔNG được `break` khi `sum + b[f] > K` (vì cộng số âm
 *      phía sau có thể giảm tổng về lại K!) -> bỏ dòng `if (sum + b[f] > K) break;`.
 *    - Đề yêu cầu tìm dãy con tổng LẺ / NGUYÊN TỐ (DSA02036, DSA02037):
 *      bỏ điều kiện dừng `if (sum == K)`, cứ mỗi lần `i > 0` kiểm tra `sum` có lẻ/nguyên tố thì lưu lại.
 * ============================================================================
 */
#include <algorithm>
#include <iostream>
using namespace std;

int n;
long long K;      // Dùng long long phòng tổng lớn tràn int
long long b[105]; // Mảng đầu vào (0-based: b[0..n-1])
long long a[105]; // Mảng lưu dãy con đang chọn (0-based: a[0..i-1])
bool found;

void inKetQua(int len) {
    cout << "[";
    for (int z = 0; z < len; z++) {
        if (z > 0) cout << " "; // Không thừa dấu cách trước dấu ']'
        cout << a[z];
    }
    cout << "] ";
}

void Try(int start, int i, long long sum) {
    // Điều kiện dừng: tổng đạt đúng K
    if (sum == K) {
        found = true;
        inKetQua(i); // Chỉ in đúng i phần tử đã chọn (a[0..i-1])
        return;
    }

    for (int f = start; f < n; f++) {
        // [BẬT DÒNG DƯỚI NẾU MẢNG b CÓ PHẦN TỬ GIỐNG NHAU VÀ KHÔNG MUỐN IN TRÙNG]
        // if (f > start && b[f] == b[f - 1]) continue;

        // Cắt nhánh sớm (chỉ hợp lệ khi mọi b[f] >= 0 và đã sort tăng dần):
        if (sum + b[f] > K) break;

        a[i] = b[f];                    // Lưu GIÁ TRỊ b[f] (không phải chỉ số f!)
        Try(f + 1, i + 1, sum + b[f]);  // [ĐỔI f + 1 -> f NẾU ĐƯỢC CHỌN LẶP LẠI]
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
        sort(b, b + n); // Bắt buộc sort trước để đúng thứ tự từ điển và cắt nhánh được

        found = false;
        Try(0, 0, 0);   // start = 0, ô a[0], tổng ban đầu = 0
        if (!found) cout << -1;
        cout << "\n";
    }
    return 0;
}
