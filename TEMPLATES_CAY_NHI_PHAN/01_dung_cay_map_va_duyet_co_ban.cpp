/*
 * ============================================================================
 * TEMPLATE 01: DỰNG CÂY NHỊ PHÂN BẰNG MAP O(N) & 5 PHÉP DUYỆT CƠ BẢN
 * ============================================================================
 * Áp dụng trực tiếp: DSA11004 (Duyệt theo mức), DSA11006 (Duyệt xoắn ốc),
 *                    và làm nền cho toàn bộ các bài cây nhị phân có input `u v L/R`.
 *
 * 1. TẠI SAO PHẢI DỰNG CÂY BẰNG `unordered_map<int, Node*>` (THAY VÌ ĐỆ QUY TÌM CHA)?
 *    - Nếu mỗi lần đọc cạnh `(u, v, c)` lại đệ quy đi tìm node `u` trên cây -> mất O(N^2) -> TLE khi N = 10^4!
 *    - Dùng `mp[u]` lưu trực tiếp địa chỉ con trỏ của node có giá trị `u`:
 *        + Tìm cha `u` mất O(1).
 *        + Tạo node con `v`, nối vào `mp[u]->left` (nếu 'L') hoặc `mp[u]->right` (nếu 'R'),
 *          rồi lưu `mp[v] = child`.
 *    - Tổng thời gian dựng toàn bộ cây chỉ còn O(N) — chạy trong chớp mắt!
 *
 * 2. CÁCH HOẠT ĐỘNG CỦA 5 PHÉP DUYỆT:
 *    - Preorder  (NLR): Gốc -> Trái -> Phải  (In trước khi gọi đệ quy)
 *    - Inorder   (LNR): Trái -> Gốc -> Phải  (In ở giữa 2 lời gọi đệ quy)
 *    - Postorder (LRN): Trái -> Phải -> Gốc  (In sau khi gọi xong cả 2 con)
 *    - Level-order (BFS - DSA11004): Dùng 1 `queue<Node*>`: đẩy gốc vào, mỗi bước lấy đầu
 *      queue ra in rồi đẩy con trái, con phải vào cuối queue -> in theo từng tầng từ trên xuống!
 *    - Spiral / Xoắn ốc (2 `stack` - DSA11006):
 *        + `s1` duyệt tầng đi từ PHẢI -> TRÁI (đẩy con phải trước, con trái sau vào `s2`).
 *        + `s2` duyệt tầng đi từ TRÁI -> PHẢI (đẩy con trái trước, con phải sau vào `s1`).
 *        + Cứ đảo qua lại giữa `s1` và `s2` đến khi cả 2 rỗng!
 *
 * 3. MẸO DÙNG TRONG PHÒNG THI:
 *    - Đề PTIT luôn cho cạnh đầu tiên chứa gốc `u`, nhưng để an toàn 100% kể cả khi cạnh
 *      bị xáo trộn: chỉ cần thêm `unordered_map<int, bool> hasParent` -> gốc là đỉnh có `!hasParent[x]`.
 *    - Đọc kỹ thứ tự xoắn ốc của đề: DSA11006 tầng 0 (gốc), tầng 1 từ trái -> phải hay phải -> trái!
 *      (Ở DSA11006: tầng 0 gốc, tầng 1 từ trái sang phải, tầng 2 từ phải sang trái -> `s1` đẩy R trước L).
 * ============================================================================
 */
#include <iostream>
#include <queue>
#include <stack>
#include <unordered_map>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int x) : val(x), left(nullptr), right(nullptr) {}
};

// Dựng cây từ N cạnh (u, v, c) trong O(N) - AN TOÀN KHÔNG BAO GIỜ TLE!
Node* buildTree(int n) {
    unordered_map<int, Node*> mp;
    Node *root = nullptr;

    for (int i = 0; i < n; i++) {
        int u, v;
        char c;
        cin >> u >> v >> c;

        if (!mp.count(u)) {
            mp[u] = new Node(u);
            if (root == nullptr) root = mp[u]; // Cạnh đầu tiên chứa gốc
        }
        if (!mp.count(v)) {
            mp[v] = new Node(v);
        }

        if (c == 'L') mp[u]->left = mp[v];
        else          mp[u]->right = mp[v];
    }
    return root;
}

// 1. Duyệt Trước (NLR - Preorder)
void preorder(Node *root) {
    if (!root) return;
    cout << root->val << " ";
    preorder(root->left);
    preorder(root->right);
}

// 2. Duyệt Giữa (LNR - Inorder)
void inorder(Node *root) {
    if (!root) return;
    inorder(root->left);
    cout << root->val << " ";
    inorder(root->right);
}

// 3. Duyệt Sau (LRN - Postorder)
void postorder(Node *root) {
    if (!root) return;
    postorder(root->left);
    postorder(root->right);
    cout << root->val << " ";
}

// 4. Duyệt theo mức (BFS - DSA11004)
void levelOrder(Node *root) {
    if (!root) return;
    queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        Node *u = q.front();
        q.pop();
        cout << u->val << " ";
        if (u->left)  q.push(u->left);
        if (u->right) q.push(u->right);
    }
}

// 5. Duyệt xoắn ốc (2 stack - DSA11006)
// Tầng 0: gốc | Tầng 1: trái -> phải | Tầng 2: phải -> trái | ...
void spiralOrder(Node *root) {
    if (!root) return;
    stack<Node*> s1, s2;
    s1.push(root);

    while (!s1.empty() || !s2.empty()) {
        while (!s1.empty()) {
            Node *u = s1.top();
            s1.pop();
            cout << u->val << " ";
            // Đẩy phải trước, trái sau để khi pop từ s2 sẽ ra từ TRÁI -> PHẢI
            if (u->right) s2.push(u->right);
            if (u->left)  s2.push(u->left);
        }
        while (!s2.empty()) {
            Node *u = s2.top();
            s2.pop();
            cout << u->val << " ";
            // Đẩy trái trước, phải sau để khi pop từ s1 sẽ ra từ PHẢI -> TRÁI
            if (u->left)  s1.push(u->left);
            if (u->right) s1.push(u->right);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        Node *root = buildTree(n);

        // [ĐỔI PHÉP DUYỆT Ở ĐÂY]: preorder / inorder / postorder / levelOrder / spiralOrder
        levelOrder(root);
        cout << "\n";
    }
    return 0;
}
