/*
 * ============================================================================
 * QUAY LUI NÂNG CAO 07: TÔ MÀU ĐỒ THỊ (DSA09028) & KHUNG SUDOKU 9x9
 * ============================================================================
 * Hai bài Quay lui Ràng buộc (Constraint Satisfaction) cực kinh điển:
 *
 * PHẦN A: TÔ MÀU ĐỒ THỊ BẰNG M MÀU (DSA09028)
 *   - Đề bài: Cho đồ thị vô hướng V đỉnh, E cạnh và M màu (1..M). Kiểm tra có thể tô màu
 *     V đỉnh sao cho không có 2 đỉnh kề nhau nào cùng màu hay không (YES / NO).
 *   - Cách hoạt động:
 *       + Đứng ở đỉnh `u` (từ `1` tới `V`), thử lần lượt từng màu `c = 1..M`.
 *       + Kiểm tra hợp lệ `canColor(u, c)`: duyệt mọi đỉnh kề `v` của `u`, nếu có đỉnh `v`
 *         đã tô màu `c` -> không hợp lệ -> bỏ qua.
 *       + Nếu hợp lệ: gán `color[u] = c;` -> gọi `TryColor(u + 1)` -> hoàn trả `color[u] = 0;`.
 *       + Chạm `u == V + 1` -> bật `ok = true` và thoát toàn bộ cây đệ quy!
 *
 * PHẦN B: KHUNG GIẢI SUDOKU 9x9 (Dùng 3 mảng đánh dấu O(1) giống hệt N-Queens!)
 *   - Thay vì quét hàng/cột/khối 3x3 mất vòng lặp mỗi lần thử, ta đánh dấu sẵn 3 mảng bool:
 *       1. `rowUsed[r][d]`: hàng `r` đã có chữ số `d` (1..9) chưa?
 *       2. `colUsed[c][d]`: cột  `c` đã có chữ số `d` (1..9) chưa?
 *       3. `boxUsed[(r/3)*3 + (c/3)][d]`: ô vuông 3x3 chứa `(r, c)` đã có chữ số `d` chưa?
 *   - Công thức nhớ nhanh chỉ số khối 3x3: **`box = (r / 3) * 3 + (c / 3)`** (ra 0..8).
 *   - Tại ô `(r, c)` đang trống (`0`), thử `d = 1..9` thỏa cả 3 mảng `false` -> bật cả 3 `true`
 *     -> gọi ô tiếp theo -> nếu không giải được thì tắt cả 3 về `false`!
 * ============================================================================
 */
#include <cstring>
#include <iostream>
#include <vector>
using namespace std;

// ===================== PHẦN A: TÔ MÀU ĐỒ THỊ (DSA09028) =====================
int V, E, M;
vector<int> adj[25];
int color[25];
bool canSolveColor;

bool canColor(int u, int c) {
    for (int v : adj[u]) {
        if (color[v] == c) return false; // Đỉnh kề đã mang màu c -> cấm!
    }
    return true;
}

void TryColor(int u) {
    if (canSolveColor) return; // Dừng sớm ngay khi tìm ra 1 cách tô hợp lệ
    if (u == V + 1) {
        canSolveColor = true;
        return;
    }
    for (int c = 1; c <= M; c++) {
        if (canColor(u, c)) {
            color[u] = c;      // 1. Chọn tô màu c cho đỉnh u
            TryColor(u + 1);   // 2. Tô tiếp đỉnh u + 1
            color[u] = 0;      // 3. Hoàn trả (xóa màu đỉnh u)
        }
    }
}

// ===================== PHẦN B: KHUNG SUDOKU 9x9 (THAM KHẢO / DÙNG NGAY) =====================
int board[9][9];
bool rowUsed[9][10], colUsed[9][10], boxUsed[9][10];

bool solveSudoku(int cell) {
    if (cell == 81) return true; // Đã điền xong cả 81 ô (0..80)
    int r = cell / 9, c = cell % 9;
    if (board[r][c] != 0) return solveSudoku(cell + 1); // Ô đã có sẵn số -> bỏ qua

    int b = (r / 3) * 3 + (c / 3); // Chỉ số khối 3x3 (0..8)
    for (int d = 1; d <= 9; d++) {
        if (!rowUsed[r][d] && !colUsed[c][d] && !boxUsed[b][d]) {
            board[r][c] = d;
            rowUsed[r][d] = colUsed[c][d] = boxUsed[b][d] = true;

            if (solveSudoku(cell + 1)) return true; // Giải xong -> trả true ngay!

            board[r][c] = 0;
            rowUsed[r][d] = colUsed[c][d] = boxUsed[b][d] = false;
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Demo chạy PHẦN A (DSA09028 - Tô màu đồ thị):
    int t;
    cin >> t;
    while (t--) {
        cin >> V >> E >> M;
        for (int i = 1; i <= V; i++) adj[i].clear();
        for (int i = 0; i < E; i++) {
            int u, v;
            cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        memset(color, 0, sizeof(color));
        canSolveColor = false;
        TryColor(1);
        cout << (canSolveColor ? "YES" : "NO") << "\n";
    }
    return 0;
}
