/*
 * ============================================================================
 * QUAY LUI NÂNG CAO 05: QUAY LUI TRÊN ĐỒ THỊ (ĐƯỜNG ĐI DÀI NHẤT & HAMILTON)
 * ============================================================================
 * 1 file phân biệt rõ 2 dạng Quay lui trên Đồ thị hay ra nhất ở PTIT:
 *   - Dạng A (DSA02019 - Đường đi dài nhất theo CẠNH):
 *       Cho đồ thị vô hướng N đỉnh, M cạnh (N, M <= 20). Tìm đường đi qua NHIỀU CẠNH NHẤT
 *       sao cho mỗi CẠNH đi qua tối đa 1 lần (đỉnh có thể đi qua nhiều lần!).
 *   - Dạng B (DSA09029 - Đường đi Hamilton theo ĐỈNH):
 *       Cho đồ thị vô hướng N đỉnh, M cạnh (N <= 10..15). Kiểm tra xem có đường đi qua
 *       TẤT CẢ N ĐỈNH, mỗi ĐỈNH đúng 1 lần hay không (in 1 / 0).
 *
 * 1. ĐIỂM KHÁC BIỆT CỐT LÕI (Rất hay nhầm lẫn!):
 *    - DFS thông thường: đánh dấu `vis[u] = true` rồi KHÔNG hoàn trả -> chỉ thăm mỗi đỉnh 1 lần.
 *    - Quay lui trên đồ thị: BẮT BUỘC có bước HOÀN TRẢ (`false`) sau khi đệ quy xong!
 *        + Bài **DSA02019** cấm đi lại CẠNH -> đánh dấu CẠNH 2 chiều:
 *            `visEdge[u][v] = visEdge[v][u] = true;` -> `Try` -> `visEdge[u][v] = visEdge[v][u] = false;`
 *        + Bài **DSA09029** cấm đi lại ĐỈNH -> đánh dấu ĐỈNH:
 *            `visNode[v] = true;` -> `Try(v, cnt + 1)` -> `visNode[v] = false;`
 *
 * 2. MẸO DÙNG TRONG PHÒNG THI:
 *    - Cả 2 bài đều KHÔNG cho trước đỉnh xuất phát -> phải thử xuất phát từ MỌI đỉnh `u = 0..n-1`
 *      (hoặc `1..n` tùy đề đánh số từ 0 hay 1! *CHÚ Ý*: DSA02019 đánh số đỉnh từ `0..n-1`,
 *      còn DSA09029 đánh số đỉnh từ `1..n`!).
 *    - Với bài Hamilton (chỉ cần YES/NO): thêm `if (hasHamilton) return;` ngay đầu hàm để dừng
 *      toàn bộ cây quay lui ngay khi tìm thấy 1 đường đi đầu tiên!
 * ============================================================================
 */
#include <algorithm>
#include <cstring>
#include <iostream>
#include <vector>
using namespace std;

int n, m;
vector<int> adj[25];

// ===================== DẠNG A: ĐƯỜNG ĐI DÀI NHẤT THEO CẠNH (DSA02019) =====================
bool visEdge[25][25];
int maxEdges;

void TryLongestEdgePath(int u, int edgeCnt) {
    maxEdges = max(maxEdges, edgeCnt);
    for (int v : adj[u]) {
        if (!visEdge[u][v]) {
            visEdge[u][v] = visEdge[v][u] = true;  // 1. Khóa cạnh (u, v) cả 2 chiều
            TryLongestEdgePath(v, edgeCnt + 1);    // 2. Đi tiếp sang đỉnh v
            visEdge[u][v] = visEdge[v][u] = false; // 3. Hoàn trả cạnh (u, v)
        }
    }
}

// ===================== DẠNG B: ĐƯỜNG ĐI HAMILTON THEO ĐỈNH (DSA09029) =====================
bool visNode[25];
bool hasHamilton;

void TryHamilton(int u, int visitedCnt) {
    if (hasHamilton) return;      // Dừng sớm ngay khi đã tìm thấy!
    if (visitedCnt == n) {        // Đã đi qua đủ cả N đỉnh
        hasHamilton = true;
        return;
    }
    for (int v : adj[u]) {
        if (!visNode[v]) {
            visNode[v] = true;             // 1. Khóa đỉnh v
            TryHamilton(v, visitedCnt + 1);// 2. Đi tiếp
            visNode[v] = false;            // 3. Hoàn trả đỉnh v
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Demo chạy DẠNG A (DSA02019 - Đường đi dài nhất, đỉnh đánh số 0..n-1):
    int t;
    cin >> t;
    while (t--) {
        cin >> n >> m;
        for (int i = 0; i <= n; i++) adj[i].clear();
        for (int i = 0; i < m; i++) {
            int u, v;
            cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        maxEdges = 0;
        for (int start = 0; start < n; start++) {
            memset(visEdge, false, sizeof(visEdge));
            TryLongestEdgePath(start, 0);
        }
        cout << maxEdges << "\n";
    }
    return 0;
}
