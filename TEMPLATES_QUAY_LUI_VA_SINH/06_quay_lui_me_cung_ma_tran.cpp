/*
 * ============================================================================
 * TEMPLATE 06: QUAY LUI TRÊN MA TRẬN 2D (MÊ CUNG 2 HƯỚNG & 4 HƯỚNG)
 * ============================================================================
 *
 * 1. CÁCH HOẠT ĐỘNG:
 *    - Thay vì đứng ở chỉ số 1D `i`, ta đang đứng ở tọa độ 2D `(x, y)` trên ma trận
 *      (hàng `x`, cột `y`, đánh số từ 0 đến n - 1) và mang theo chuỗi `path` ghi các bước đã đi.
 *    - Từ ô `(x, y)`, ta thử đi sang các ô kề `(nx, ny) = (x + dx[k], y + dy[k])`.
 *    - Một ô `(nx, ny)` đi được khi thỏa ĐỦ 4 điều kiện:
 *        1. `0 <= nx < n` (không tràn hàng)
 *        2. `0 <= ny < n` (không tràn cột)
 *        3. `a[nx][ny] == 1` (là đường đi, không phải tường 0)
 *        4. `!vis[nx][ny]` (chưa đi qua trên đường hiện tại -> tránh đi vòng tròn vô hạn!)
 *    - Khi đi sang `(nx, ny)` vẫn dùng đúng QUY TẮC BỘ 3 của Hoán vị:
 *        1. Khóa ô mới:  `vis[nx][ny] = true;`
 *        2. Đệ quy:      `Try(nx, ny, path + dir[k]);`
 *        3. Hoàn trả:    `vis[nx][ny] = false;` (để các đường đi khác còn đi qua ô này!)
 *
 * 2. TẠI SAO THỨ TỰ HƯỚNG LÀ "DLRU" (Xuống - Trái - Phải - Lên)?
 *    - Theo bảng chữ cái: 'D' < 'L' < 'R' < 'U'.
 *    - Thử đúng thứ tự này thì các chuỗi đường đi lưu vào `ans` TỰ ĐỘNG tăng dần theo
 *      thứ tự từ điển mà KHÔNG cần `sort(ans.begin(), ans.end())`!
 *
 * 3. MẸO DÙNG TRONG PHÒNG THI:
 *    - Đề chỉ cho đi 2 hướng Xuống / Phải (DSA02003):
 *        Đổi `NUM_DIR = 2`, `dx = {1, 0}`, `dy = {0, 1}`, `dir = "DR"`.
 *    - Đề cho đi 8 hướng (DSA02014 - Từ điển):
 *        Dùng `NUM_DIR = 8`, `dx = {-1,-1,-1,0,0,1,1,1}`, `dy = {-1,0,1,-1,1,-1,0,1}`.
 *    - 2 CẠM BẪY WA KINH ĐIỂN CỦA PTIT:
 *        (1) Quên kiểm tra `a[0][0] == 1 && a[n - 1][n - 1] == 1` trước khi chạy!
 *            Nếu ô xuất phát là tường (0) thì phải in `-1`.
 *        (2) Quên đánh dấu `vis[0][0] = true;` trước khi gọi `Try(0, 0, "")` -> chuột có thể
 *            đi bước đầu rồi quay ngược về lại ô `(0, 0)`!
 * ============================================================================
 */
#include <cstring>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int n;
int a[20][20];
bool vis[20][20];   // vis[x][y] = true nếu ô (x, y) đang nằm trên đường đi hiện tại
vector<string> ans;

// 4 hướng theo đúng thứ tự từ điển: D (xuống), L (trái), R (phải), U (lên)
// [ĐỔI SANG 2 HƯỚNG D, R (DSA02003)]: NUM_DIR = 2; dx = {1, 0}; dy = {0, 1}; dir = "DR";
const int NUM_DIR = 4;
const int dx[4] = {1, 0, 0, -1};
const int dy[4] = {0, -1, 1, 0};
const string dir = "DLRU";

void Try(int x, int y, const string &path) {
    // Điều kiện dừng: đã chạm đích (n - 1, n - 1)
    if (x == n - 1 && y == n - 1) {
        ans.push_back(path);
        return;
    }

    for (int k = 0; k < NUM_DIR; k++) {
        int nx = x + dx[k];
        int ny = y + dy[k];
        if (nx >= 0 && nx < n && ny >= 0 && ny < n && a[nx][ny] == 1 && !vis[nx][ny]) {
            vis[nx][ny] = true;             // 1. CHỌN: đánh dấu ô (nx, ny) đã đi qua
            Try(nx, ny, path + dir[k]);     // 2. ĐỆ QUY: đi tiếp (path cũ vẫn giữ nguyên khi quay lui)
            vis[nx][ny] = false;            // 3. HOÀN TRẢ: mở khóa ô (nx, ny) cho nhánh khác
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        cin >> n;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) cin >> a[i][j];
        }

        ans.clear();
        memset(vis, false, sizeof(vis));

        // BẪY KINH ĐIỂN: kiểm tra cả ô đầu và ô cuối phải là 1, và khóa sẵn vis[0][0]!
        if (a[0][0] == 1 && a[n - 1][n - 1] == 1) {
            vis[0][0] = true;
            Try(0, 0, "");
        }

        if (ans.empty()) {
            cout << -1 << "\n";
        } else {
            for (size_t i = 0; i < ans.size(); i++) {
                if (i > 0) cout << " ";
                cout << ans[i];
            }
            cout << "\n";
        }
    }
    return 0;
}
