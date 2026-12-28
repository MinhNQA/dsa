/*
 * ============================================================================
 * QUAY LUI NÂNG CAO 03: TỪ ĐIỂN 8 HƯỚNG + CẮT NHÁNH TIỀN TỐ (DSA02014)
 * ============================================================================
 *
 * 1. TÓM TẮT ĐỀ BÀI:
 *    Cho tập từ điển gồm K từ và bảng chữ cái M x N (M, N <= 3..4). Từ một ô bất kỳ,
 *    ta có thể đi sang 8 ô xung quanh (ngang, dọc, chéo), mỗi ô đi qua tối đa 1 lần
 *    để ghép thành từ. Liệt kê tất cả các từ tìm được có trong từ điển (không có in -1).
 *
 * 2. CÁCH HOẠT ĐỘNG (Mê cung 8 hướng + Prefix Pruning):
 *    - Nếu chỉ loang 8 hướng mù quáng: bảng 4x4 có tới hàng triệu đường đi -> rất chậm!
 *    - KỸ THUẬT CẮT NHÁNH TIỀN TỐ (Prefix Pruning):
 *        + Trước khi chạy, lưu toàn bộ từ điển vào `dictSet`, đồng thời lưu MỌI TIỀN TỐ
 *          (phần đầu) của các từ đó vào `prefixSet` (vd từ `"GEEKS"` sinh ra các tiền tố:
 *          `"G"`, `"GE"`, `"GEE"`, `"GEEK"`, `"GEEKS"`).
 *        + Ngay khi ghép thêm ký tự tạo thành xâu `cur`:
 *          nếu `!prefixSet.count(cur)` -> CHẮC CHẮN không có từ nào trong từ điển bắt đầu
 *          bằng `cur` -> `return;` CẮT NHÁNH NGAY LẬP TỨC!
 *    - Xuất phát thử từ mọi ô `(i, j)` trên bảng: khóa `vis[i][j] = true` -> `Try` -> mở lại `false`.
 *
 * 3. MẸO DÙNG TRONG PHÒNG THI:
 *    - Khi gặp `dictSet.count(cur)` thì lưu `cur` vào kết quả NHƯNG **KHÔNG `return`**!
 *      (Vì có thể còn từ dài hơn có cùng phần đầu, ví dụ tìm thấy `"GO"` rồi vẫn có thể đi tiếp thành `"GOOD"`!)
 *    - Đọc kỹ đề xem có yêu cầu loại trùng từ trong output hay không:
 *      + Nếu đề PTIT `DSA02014` in theo thứ tự tìm thấy (có thể lặp nếu 1 từ xuất hiện ở 2 đường) -> dùng `vector<string>`.
 *      + Nếu đề yêu cầu không trùng & theo thứ tự từ điển -> đổi sang `set<string>`!
 * ============================================================================
 */
#include <cstring>
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>
using namespace std;

int kWords, rows, cols;
char grid[10][10];
bool vis[10][10];
unordered_set<string> dictSet;
unordered_set<string> prefixSet;
vector<string> foundWords;

// 8 hướng xung quanh (ngang, dọc, 4 góc chéo)
const int dx[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
const int dy[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

void Try(int x, int y, const string &cur) {
    // CẮT NHÁNH TIỀN TỐ: nếu cur không phải phần đầu của bất kỳ từ nào -> dừng ngay!
    if (!prefixSet.count(cur)) return;

    if (dictSet.count(cur)) {
        foundWords.push_back(cur);
        // CHÚ Ý: KHÔNG return ở đây, vì có thể kéo dài thành từ khác (vd "CAT" -> "CATS")
    }

    for (int d = 0; d < 8; d++) {
        int nx = x + dx[d];
        int ny = y + dy[d];
        if (nx >= 0 && nx < rows && ny >= 0 && ny < cols && !vis[nx][ny]) {
            vis[nx][ny] = true;                 // 1. Khóa ô mới
            Try(nx, ny, cur + grid[nx][ny]);    // 2. Đi tiếp
            vis[nx][ny] = false;                // 3. Hoàn trả
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        cin >> kWords >> rows >> cols;
        dictSet.clear();
        prefixSet.clear();
        foundWords.clear();

        for (int i = 0; i < kWords; i++) {
            string w;
            cin >> w;
            dictSet.insert(w);
            // Tạo sẵn mọi tiền tố của w để cắt nhánh cực nhanh
            for (size_t len = 1; len <= w.size(); len++) {
                prefixSet.insert(w.substr(0, len));
            }
        }

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) cin >> grid[i][j];
        }

        // Thử xuất phát từ từng ô (i, j) trên bảng
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                memset(vis, false, sizeof(vis));
                vis[i][j] = true;
                Try(i, j, string(1, grid[i][j]));
            }
        }

        if (foundWords.empty()) {
            cout << -1 << "\n";
        } else {
            for (size_t i = 0; i < foundWords.size(); i++) {
                if (i > 0) cout << " ";
                cout << foundWords[i];
            }
            cout << "\n";
        }
    }
    return 0;
}
