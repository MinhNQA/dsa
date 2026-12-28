/*
 * ============================================================================
 * TEMPLATE 07: CÂY TỔNG QUÁT DẠNG ĐỒ THỊ (N ĐỈNH, N - 1 CẠNH KHÔNG CÓ L/R)
 * ============================================================================
 * Áp dụng trực tiếp cho cụm bài PTIT cực dễ ăn điểm:
 *   - DSA11028: Độ cao của cây (gốc 1, cho N-1 cạnh u v)
 *   - DSA11029: Đường đi từ gốc 1 tới tất cả các node lá (in theo thứ tự tăng dần của lá)
 *   - DSA11030: Khoảng cách giữa 2 node u và v bất kỳ (Q truy vấn)
 *   - DSA09017: Kiểm tra đồ thị có phải là CÂY hay không
 *
 * 1. CÁCH NHẬN DIỆN & CÁCH HOẠT ĐỘNG:
 *    - Khác cây nhị phân (`u v L/R`), cây tổng quát mỗi cha có thể có RẤT NHIỀU CON
 *      -> KHÔNG dùng `struct Node { left, right }`, mà dùng danh sách kề `vector<int> adj[MAXN]`
 *      như đồ thị!
 *    - Do trên cây giữa 2 đỉnh bất kỳ CHỈ CÓ DUY NHẤT 1 ĐƯỜNG ĐI ĐƠN:
 *        + Độ cao cây (DSA11028): DFS/BFS từ gốc `1`, giữ `maxDepth` -> xong trong O(N)!
 *        + Đường đi tới mọi lá (DSA11029): khi DFS/BFS từ gốc `1`, lưu mảng cha `parent[v] = u`.
 *          Đỉnh `x != 1` là LÁ khi không có con nào (`adj[x].size() == 1` nếu lưu vô hướng,
 *          hoặc `adj[x].empty()` nếu lưu có hướng từ cha -> con). Truy ngược từ lá theo `parent[]` về 1!
 *        + Khoảng cách giữa 2 đỉnh u, v (DSA11030): trên cây, đường đi ngắn nhất từ u -> v chính là
 *          BFS (hoặc DFS) xuất phát trực tiếp từ `u` tới khi gặp `v` -> `dist[v]` là đáp án!
 *        + Kiểm tra đồ thị có phải CÂY (DSA09017): 1 đồ thị vô hướng N đỉnh là CÂY khi và chỉ khi
 *          có ĐÚNG `N - 1` cạnh VÀ LIÊN THÔNG (DFS từ đỉnh 1 thăm đủ cả N đỉnh!).
 *
 * 2. MẸO DÙNG TRONG PHÒNG THI:
 *    - N lên tới 10^5 (DSA11028, DSA11029): dùng **BFS (queue)** an toàn hơn DFS đệ quy sâu
 *      (tránh tràn stack khi cây bị suy biến thành 1 đường thẳng dài 10^5 node!).
 *    - Luôn nhớ `adj[i].clear()` cho `i = 1..n` ở đầu mỗi bộ test `while (t--)`.
 * ============================================================================
 */
#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

const int MAXN = 100005;
vector<int> adj[MAXN];
int distArr[MAXN];
int parentArr[MAXN];

// 1. DSA11028: Tính độ cao cây gốc 1 bằng BFS (không bao giờ tràn stack với N = 10^5!)
int treeHeightBFS(int n, int root = 1) {
    fill(distArr, distArr + n + 1, -1);
    queue<int> q;
    distArr[root] = 0;
    q.push(root);

    int maxH = 0;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        maxH = max(maxH, distArr[u]);
        for (int v : adj[u]) {
            if (distArr[v] == -1) {
                distArr[v] = distArr[u] + 1;
                q.push(v);
            }
        }
    }
    return maxH;
}

// 2. DSA11029: Liệt kê đường đi từ gốc 1 tới mọi node lá (in theo thứ tự tăng dần số hiệu lá)
void printPathsToLeaves(int n, int root = 1) {
    fill(parentArr, parentArr + n + 1, -1);
    vector<bool> vis(n + 1, false);
    vector<int> leaves;

    queue<int> q;
    vis[root] = true;
    q.push(root);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        bool hasChild = false;
        for (int v : adj[u]) {
            if (!vis[v]) {
                vis[v] = true;
                parentArr[v] = u;
                hasChild = true;
                q.push(v);
            }
        }
        if (!hasChild && u != root) leaves.push_back(u);
    }

    sort(leaves.begin(), leaves.end());
    for (int leaf : leaves) {
        vector<int> path;
        for (int cur = leaf; cur != -1; cur = parentArr[cur]) path.push_back(cur);
        reverse(path.begin(), path.end());
        for (size_t i = 0; i < path.size(); i++) {
            if (i > 0) cout << " ";
            cout << path[i];
        }
        cout << "\n";
    }
}

// 3. DSA11030: Khoảng cách giữa 2 đỉnh u, v trên cây bằng BFS từ u (nhanh cho N <= 1000, Q <= 1000)
int distanceUV(int n, int u, int v) {
    if (u == v) return 0;
    fill(distArr, distArr + n + 1, -1);
    queue<int> q;
    distArr[u] = 0;
    q.push(u);
    while (!q.empty()) {
        int cur = q.front();
        q.pop();
        for (int nxt : adj[cur]) {
            if (distArr[nxt] == -1) {
                distArr[nxt] = distArr[cur] + 1;
                if (nxt == v) return distArr[nxt];
                q.push(nxt);
            }
        }
    }
    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Demo chạy DSA11028 (Độ cao của cây gốc 1):
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        for (int i = 1; i <= n; i++) adj[i].clear();
        for (int i = 0; i < n - 1; i++) {
            int u, v;
            cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u); // Lưu vô hướng để an toàn cho cả DSA11028, 11029, 11030
        }

        // [ĐỔI DÒNG GỌI THEO ĐỀ BÀI]:
        // - DSA11028: cout << treeHeightBFS(n, 1) << "\n";
        // - DSA11029: printPathsToLeaves(n, 1);
        // - DSA11030: int q; cin >> q; while (q--) { int u, v; cin >> u >> v; cout << distanceUV(n, u, v) << "\n"; }
        cout << treeHeightBFS(n, 1) << "\n";
    }
    return 0;
}
