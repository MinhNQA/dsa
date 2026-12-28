/*
 * ============================================================================
 * BỔ SUNG 05: CHIA MẢNG THÀNH K TẬP CON CÓ TỔNG BẰNG NHAU (FIX CHUẨN DSA02009)
 * ============================================================================
 *
 * 1. TÓM TẮT ĐỀ BÀI:
 *    Cho mảng a gồm N số nguyên dương (1 <= K <= N <= 20). Kiểm tra xem có thể
 *    chia toàn bộ N phần tử thành đúng K tập con rời nhau (không cần liên tiếp)
 *    sao cho tổng mỗi tập con đều bằng nhau hay không (in 1 nếu được, 0 nếu không).
 *    *Lưu ý*: File `DSA02009` cũ trong repo bị lỗi hard-code `summ / 3` thay vì `summ / k`!
 *
 * 2. CÁCH HOẠT ĐỘNG (Tư duy ghép lần lượt từng "chiếc xô"):
 *    - Điều kiện cần đầu tiên: tổng toàn mảng `total` phải chia hết cho `k`.
 *      Mỗi tập con phải có tổng đúng bằng `target = total / k`. Nếu số lớn nhất `> target` -> 0 ngay!
 *    - Thay vì thử chia tất cả cùng lúc, ta ghép XONG từng tập con một (`groupDone = 0, 1, ..., k - 1`):
 *        + Dùng `start` để chọn các phần tử chưa dùng (`!used[f]`) bỏ vào nhóm hiện tại cho tới khi `curSum == target`.
 *        + Hễ đầy 1 nhóm (`curSum == target`), ta tăng `groupDone + 1`, reset `curSum = 0`, và bắt đầu
 *          chọn nhóm mới từ đầu mảng (`start = 0`).
 *        + Chỉ cần ghép xong `k - 1` nhóm là THẮNG NGAY (`groupDone == k - 1`), vì các số còn lại
 *          chắc chắn có tổng đúng bằng `target`!
 *
 * 3. 3 KỸ THUẬT CẮT NHÁNH CHỐNG TLE (Rất đáng nhớ!):
 *    - Cắt 1: `sort` mảng a GIẢM DẦN -> đặt các số to trước, nếu không nhét được thì quay lui sớm!
 *    - Cắt 2: `if (f > start && a[f] == a[f - 1] && !used[f - 1]) continue;` -> 2 số bằng nhau,
 *      số trước vừa thử thất bại thì số sau chắc chắn cũng thất bại -> bỏ qua!
 *    - Cắt 3: `if (curSum == 0) return false;` -> đang mở 1 nhóm RỖNG, số lớn nhất chưa dùng bắt buộc
 *      phải nằm ở một nhóm nào đó; nếu đặt nó vào nhóm rỗng mà không ghép nổi -> vô nghiệm luôn!
 *
 * 4. MẸO DÙNG TRONG PHÒNG THI:
 *    - Phân biệt kỹ 2 đề hay nhầm nhau:
 *        + `DSA02009` (Chia mảng): các phần tử trong mỗi tập KHÔNG cần liên tiếp -> dùng bài này!
 *        + `DSA02028` (Chia đều):  cắt thành K đoạn LIÊN TIẾP -> chỉ cần cộng dồn liên tiếp từ trái sang phải.
 * ============================================================================
 */
#include <algorithm>
#include <cstring>
#include <iostream>
using namespace std;

int n, k;
int a[25];
bool used[25];
int target;

bool Try(int start, int groupDone, int curSum) {
    if (groupDone == k - 1) return true; // Đủ k - 1 nhóm -> nhóm cuối tự động bằng target
    if (curSum == target) {
        return Try(0, groupDone + 1, 0); // Đầy nhóm hiện tại -> mở nhóm mới từ đầu mảng
    }

    for (int f = start; f < n; f++) {
        if (used[f]) continue;
        if (curSum + a[f] > target) continue;
        // Cắt nhánh 2: bỏ qua số giống số liền trước vừa bị từ chối ở cùng tầng
        if (f > start && a[f] == a[f - 1] && !used[f - 1]) continue;

        used[f] = true;
        if (Try(f + 1, groupDone, curSum + a[f])) return true;
        used[f] = false;

        // Cắt nhánh 3: phần tử đầu tiên của nhóm rỗng mà không ghép được -> thất bại toàn nhánh
        if (curSum == 0) return false;
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        cin >> n >> k;
        int total = 0;
        for (int i = 0; i < n; i++) {
            cin >> a[i];
            total += a[i];
        }

        if (k <= 0 || total % k != 0) {
            cout << 0 << "\n";
            continue;
        }

        target = total / k;
        sort(a, a + n, greater<int>()); // Cắt nhánh 1: sort giảm dần
        if (a[0] > target) {            // Số lớn nhất đã vượt target -> không thể chia
            cout << 0 << "\n";
            continue;
        }

        memset(used, false, sizeof(used));
        cout << (Try(0, 0, 0) ? 1 : 0) << "\n";
    }
    return 0;
}
