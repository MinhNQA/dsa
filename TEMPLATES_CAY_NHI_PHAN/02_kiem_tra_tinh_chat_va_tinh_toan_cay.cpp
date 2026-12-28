/*
 * ============================================================================
 * TEMPLATE 02: KIỂM TRA TÍNH CHẤT & TÍNH TOÁN ĐỆ QUY TRÊN CÂY NHỊ PHÂN
 * ============================================================================
 * 1 file giải trọn gói 5 bài kinh điển PTIT:
 *   - DSA11008: Kiểm tra tất cả node lá có cùng mức hay không
 *   - DSA11011: Kiểm tra cây nhị phân ĐỦ (mỗi node có 0 hoặc 2 con)
 *   - DSA11010: Kiểm tra cây nhị phân HOÀN HẢO (ĐỦ + tất cả lá cùng mức)
 *   - DSA11012: Kiểm tra 2 cây nhị phân có BẰNG NHAU hay không
 *   - DSA11014: Tính TỔNG các node lá bên PHẢI
 *
 * 1. TƯ DUY ĐỆ QUY TRÊN CÂY (Chỉ cần nhớ 3 câu hỏi):
 *    (a) Điểm dừng là gì? Thường là `if (!root) return ...;` và kiểm tra node lá:
 *        `bool isLeaf(Node *u) { return u && !u->left && !u->right; }`
 *    (b) Tại node `root` hiện tại cần kiểm tra / cộng giá trị gì?
 *    (c) Kết hợp kết quả từ `root->left` và `root->right` như thế nào?
 *
 * 2. CÁCH PHÂN BIỆT NHANH CÂY ĐỦ vs CÂY HOÀN HẢO (Rất hay nhầm!):
 *    - Cây nhị phân ĐỦ (Full Binary Tree - DSA11011):
 *      Mọi node KHÔNG bao giờ có đúng 1 con (chỉ được 0 con hoặc đủ 2 con).
 *    - Cây nhị phân HOÀN HẢO (Perfect Binary Tree - DSA11010):
 *      = Cây nhị phân ĐỦ  **VÀ**  mọi node lá đều nằm trên CÙNG MỘT MỨC!
 *      (Công thức kiểm tra chéo: cây hoàn hảo cao `h` luôn có đúng `2^(h+1) - 1` node.)
 *
 * 3. MẸO DÙNG TRONG PHÒNG THI:
 *    - Bài tổng lá bên phải (DSA11014): CHÚ Ý kiểm tra `isLeaf(root->right)` ngay từ node cha!
 *      Nếu `root->right` là lá -> cộng `root->right->val`; ngược lại mới đệ quy tiếp xuống `root->right`.
 *      Và LUÔN phải đệ quy sang `root->left` (vì trong cây con trái vẫn có các node lá nằm bên phải!).
 *    - Dùng `long long` cho tổng lá (`DSA11014`) để tránh tràn số `int`.
 * ============================================================================
 */
#include <iostream>
#include <unordered_map>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int x) : val(x), left(nullptr), right(nullptr) {}
};

bool isLeaf(Node *u) {
    return u != nullptr && u->left == nullptr && u->right == nullptr;
}

Node* buildTree(int n) {
    unordered_map<int, Node*> mp;
    Node *root = nullptr;
    for (int i = 0; i < n; i++) {
        int u, v;
        char c;
        cin >> u >> v >> c;
        if (!mp.count(u)) {
            mp[u] = new Node(u);
            if (!root) root = mp[u];
        }
        if (!mp.count(v)) mp[v] = new Node(v);
        if (c == 'L') mp[u]->left = mp[v];
        else          mp[u]->right = mp[v];
    }
    return root;
}

// 1. Kiểm tra mọi lá cùng mức (DSA11008)
// leafLevel truyền tham chiếu, khởi tạo = -1 (chưa gặp lá nào)
bool sameLeafLevel(Node *root, int depth, int &leafLevel) {
    if (!root) return true;
    if (isLeaf(root)) {
        if (leafLevel == -1) {
            leafLevel = depth; // Ghi nhận mức của node lá ĐẦU TIÊN
            return true;
        }
        return depth == leafLevel; // Mọi lá sau phải trùng mức với lá đầu tiên
    }
    return sameLeafLevel(root->left, depth + 1, leafLevel) &&
           sameLeafLevel(root->right, depth + 1, leafLevel);
}

// 2. Kiểm tra cây nhị phân ĐỦ (DSA11011): mỗi node có 0 hoặc 2 con
bool isFullTree(Node *root) {
    if (!root) return true;
    if (isLeaf(root)) return true;
    if (root->left && root->right) {
        return isFullTree(root->left) && isFullTree(root->right);
    }
    return false; // Có đúng 1 con -> không phải cây đủ
}

// 3. Kiểm tra cây nhị phân HOÀN HẢO (DSA11010) = ĐỦ + Mọi lá cùng mức
bool isPerfectTree(Node *root) {
    int leafLevel = -1;
    return isFullTree(root) && sameLeafLevel(root, 0, leafLevel);
}

// 4. Kiểm tra 2 cây nhị phân có giống hệt nhau không (DSA11012)
bool isIdentical(Node *a, Node *b) {
    if (!a && !b) return true;
    if (!a || !b) return false;
    return (a->val == b->val) &&
           isIdentical(a->left, b->left) &&
           isIdentical(a->right, b->right);
}

// 5. Tính TỔNG các node lá bên PHẢI (DSA11014)
// (Đổi thành lá bên TRÁI -> đổi kiểm tra sang isLeaf(root->left))
long long sumRightLeaves(Node *root) {
    if (!root) return 0;
    long long res = 0;
    if (isLeaf(root->right)) {
        res += root->right->val; // Con phải chính là lá -> cộng ngay
    } else {
        res += sumRightLeaves(root->right); // Chưa phải lá -> đi tiếp nhánh phải
    }
    res += sumRightLeaves(root->left);      // Luôn phải tìm cả trong nhánh trái!
    return res;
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

        // [ĐỔI HÀM CẦN GỌI THEO ĐỀ BÀI]:
        // - DSA11008: int lv = -1; cout << (sameLeafLevel(root, 0, lv) ? 1 : 0) << "\n";
        // - DSA11010: cout << (isPerfectTree(root) ? "Yes" : "No") << "\n";
        // - DSA11011: cout << (isFullTree(root) ? 1 : 0) << "\n";
        // - DSA11014: cout << sumRightLeaves(root) << "\n";
        cout << sumRightLeaves(root) << "\n";
    }
    return 0;
}
