/*
 * ============================================================================
 * TEMPLATE 04: CÂY NHỊ PHÂN TÌM KIẾM (BST) - GIẢI TRỌN CỤM DSA11016..DSA11023
 * ============================================================================
 * 1 hàm `insertBST` duy nhất giải hết 8 bài PTIT:
 *   - DSA11016: Biến đổi cây nhị phân thường sang BST -> mẹo: lấy hết giá trị, `sort` tăng dần là xong Inorder!
 *   - DSA11017: Cho Preorder của BST -> in Postorder
 *   - DSA11018: Cho Level-order của BST -> in Preorder (chèn lần lượt theo Level-order cũng ra đúng BST!)
 *   - DSA11019: Cho Preorder của BST -> in Postorder (y hệt DSA11017)
 *   - DSA11020: Kiểm tra 1 dãy có phải Inorder của BST không -> chỉ cần kiểm tra dãy TĂNG NGHIÊM NGẶT!
 *   - DSA11021: In các node LÁ của BST (theo thứ tự tăng dần -> duyệt LNR hoặc NLR)
 *   - DSA11022: Đếm số node TRUNG GIAN (không phải lá) của BST
 *   - DSA11023: Tính ĐỘ SÂU của BST (số cạnh dài nhất từ gốc tới lá; cây 1 node độ sâu = 0)
 *
 * 1. CÁCH HOẠT ĐỘNG CỦA BST:
 *    - Luật vàng BST: Mọi node bên TRÁI < GỐC < Mọi node bên PHẢI.
 *    - Khi đề cho dãy Preorder hoặc Level-order của BST, ta chỉ cần chèn lần lượt
 *      từng số vào cây rỗng bằng `insertBST(root, x)` là khôi phục lại ĐÚNG 100% cây BST gốc!
 *    - Chú ý dấu `&` trong `Node* &root`: bắt buộc truyền tham chiếu để khi `root == nullptr`,
 *      lệnh `root = new Node(x)` gắn trực tiếp node mới vào con trỏ của cha!
 *
 * 2. MẸO DÙNG TRONG PHÒNG THI:
 *    - Gặp DSA11020 (Kiểm tra BST từ Inorder): ĐỪNG dựng cây! Chỉ cần kiểm tra `a[i] < a[i + 1]`
 *      với mọi `i` (nhớ dấu `<` nghiêm ngặt, bằng nhau là sai!).
 *    - Cẩn thận định nghĩa ĐỘ SÂU (DSA11023): PTIT quy ước độ sâu của gốc = 0 (đếm số CẠNH),
 *      nên `height(nullptr) = -1` (khi 1 node duy nhất -> `1 + max(-1, -1) = 0`).
 * ============================================================================
 */
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int x) : val(x), left(nullptr), right(nullptr) {}
};

// Chèn 1 giá trị vào BST (nhớ có dấu & ở Node* &root!)
void insertBST(Node* &root, int x) {
    if (!root) {
        root = new Node(x);
        return;
    }
    if (x < root->val) insertBST(root->left, x);
    else               insertBST(root->right, x);
}

// Duyệt sau (DSA11017, DSA11019)
void postorder(Node *root) {
    if (!root) return;
    postorder(root->left);
    postorder(root->right);
    cout << root->val << " ";
}

// Duyệt trước (DSA11018)
void preorder(Node *root) {
    if (!root) return;
    cout << root->val << " ";
    preorder(root->left);
    preorder(root->right);
}

// In các node LÁ của BST (DSA11021)
void printLeaves(Node *root) {
    if (!root) return;
    if (!root->left && !root->right) {
        cout << root->val << " ";
        return;
    }
    printLeaves(root->left);
    printLeaves(root->right);
}

// Đếm số node TRUNG GIAN (không phải lá - DSA11022)
int countInternalNodes(Node *root) {
    if (!root || (!root->left && !root->right)) return 0; // Rỗng hoặc là lá -> 0
    return 1 + countInternalNodes(root->left) + countInternalNodes(root->right);
}

// Tính ĐỘ SÂU của BST theo số cạnh (gốc có độ sâu 0 - DSA11023)
int depthBST(Node *root) {
    if (!root) return -1;
    return 1 + max(depthBST(root->left), depthBST(root->right));
}

// Kiểm tra dãy Inorder có phải BST hợp lệ không (DSA11020)
bool isValidInorderBST(const vector<int> &a) {
    for (size_t i = 1; i < a.size(); i++) {
        if (a[i] <= a[i - 1]) return false; // Phải tăng nghiêm ngặt!
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Demo chạy DSA11017 (Cho Preorder BST -> in Postorder):
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        Node *root = nullptr;
        for (int i = 0; i < n; i++) {
            int x;
            cin >> x;
            insertBST(root, x);
        }

        // [ĐỔI HÀM CẦN GỌI THEO ĐỀ BÀI]:
        // - DSA11017 / DSA11019: postorder(root);
        // - DSA11018:            preorder(root);
        // - DSA11021:            printLeaves(root);
        // - DSA11022:            cout << countInternalNodes(root);
        // - DSA11023:            cout << depthBST(root);
        postorder(root);
        cout << "\n";
    }
    return 0;
}
