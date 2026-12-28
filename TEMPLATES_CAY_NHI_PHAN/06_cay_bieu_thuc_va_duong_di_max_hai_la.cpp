/*
 * ============================================================================
 * TEMPLATE 06: CÂY BIỂU THỨC (DSA11001, DSA11002) & ĐƯỜNG ĐI MAX 2 LÁ (DSA11015)
 * ============================================================================
 * Đây là 2 dạng cây nhị phân PHÂN LOẠI rất hay xuất hiện trong đề thi PTIT!
 *
 * PHẦN A: CÂY BIỂU THỨC TỪ BIỂU THỨC HẬU TỐ (DSA11001) & TÍNH GIÁ TRỊ (DSA11002)
 *   - Cách hoạt động (dùng `stack<ExprNode*>`):
 *       Duyệt từng ký tự/token trong biểu thức hậu tố từ trái sang phải:
 *       + Nếu là TOÁN HẠNG (chữ cái hoặc số): tạo node mới -> đẩy vào `stack`.
 *       + Nếu là TOÁN TỬ (`+`, `-`, `*`, `/`):
 *           * Pop đỉnh thứ 1 -> làm CON PHẢI (`r`)  [CHÚ Ý THỨ TỰ: lấy PHẢI trước TRÁI sau!]
 *           * Pop đỉnh thứ 2 -> làm CON TRÁI (`l`)
 *           * Tạo node toán tử nối `left = l`, `right = r` -> đẩy lại vào `stack`.
 *       + Cuối cùng đỉnh duy nhất còn lại trong `stack` chính là GỐC cây biểu thức!
 *   - Duyệt Inorder (LNR) trên cây biểu thức -> khôi phục biểu thức Trung tố (DSA11001).
 *   - Với DSA11002 (cho cây nhị phân đầy đủ dạng mảng chỉ số `0..n-1`, con của `i` là `2i+1` và `2i+2`):
 *     chỉ cần đệ quy `evalArrayTree(i)` tính giá trị nhánh trái và nhánh phải rồi áp dụng toán tử!
 *
 * PHẦN B: TỔNG ĐƯỜNG ĐI LỚN NHẤT GIỮA 2 NODE LÁ (DSA11015)
 *   - Cách hoạt động:
 *       Hàm `maxRootToLeaf(u)` trả về tổng đường đi lớn nhất TỪ `u` XUỐNG 1 LÁ bất kỳ trong cây con `u`.
 *       + Nếu `u` là LÁ -> trả về `u->val`.
 *       + Nếu `u` CHỈ CÓ CON TRÁI -> bắt buộc đi xuống trái: `return maxRootToLeaf(u->left) + u->val;`
 *       + Nếu `u` CHỈ CÓ CON PHẢI -> bắt buộc đi xuống phải: `return maxRootToLeaf(u->right) + u->val;`
 *       + Nếu `u` CÓ ĐỦ 2 CON -> lúc này `u` mới có thể làm "điểm ngoặt" nối 1 lá bên trái với 1 lá bên phải:
 *           * Cập nhật kỷ lục toàn cục: `bestLeafToLeaf = max(bestLeafToLeaf, leftMax + rightMax + u->val);`
 *           * Trả lên cho cha nhánh tốt hơn: `return max(leftMax, rightMax) + u->val;`
 *   - CẠM BẪY CHÍ MẠNG (Rất nhiều người WA vì chỗ này!):
 *       KHÔNG được đặt `if (!u) return 0;` rồi gộp chung trường hợp 1 con, vì nếu cây có số ÂM,
 *       node 1 con sẽ tưởng nhánh rỗng có tổng `0` và tự nhận `0 + u->val` là đường đi 2 lá (SAI!).
 * ============================================================================
 */
#include <algorithm>
#include <climits>
#include <iostream>
#include <stack>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

// ===================== PHẦN A: CÂY BIỂU THỨC =====================
struct ExprNode {
    string val;
    ExprNode *left, *right;
    ExprNode(const string &s) : val(s), left(nullptr), right(nullptr) {}
};

bool isOperator(const string &s) {
    return s == "+" || s == "-" || s == "*" || s == "/";
}

// DSA11001: Dựng cây biểu thức từ xâu hậu tố (mỗi ký tự 1 toán hạng/toán tử) -> in Trung tố
ExprNode* buildExprTreeFromPostfix(const string &postfix) {
    stack<ExprNode*> st;
    for (char ch : postfix) {
        string s(1, ch);
        ExprNode *node = new ExprNode(s);
        if (isOperator(s)) {
            node->right = st.top(); st.pop(); // Pop 1 -> CON PHẢI
            node->left  = st.top(); st.pop(); // Pop 2 -> CON TRÁI
        }
        st.push(node);
    }
    return st.empty() ? nullptr : st.top();
}

void printInfix(ExprNode *root) {
    if (!root) return;
    printInfix(root->left);
    cout << root->val;
    printInfix(root->right);
}

// DSA11002: Tính giá trị cây biểu thức cho dưới dạng mảng level-order (0-based)
long long evalArrayExprTree(int i, const vector<string> &nodes) {
    if (!isOperator(nodes[i])) return stoll(nodes[i]);
    long long L = evalArrayExprTree(2 * i + 1, nodes);
    long long R = evalArrayExprTree(2 * i + 2, nodes);
    if (nodes[i] == "+") return L + R;
    if (nodes[i] == "-") return L - R;
    if (nodes[i] == "*") return L * R;
    return L / R;
}

// ===================== PHẦN B: ĐƯỜNG ĐI MAX GIỮA 2 NODE LÁ (DSA11015) =====================
struct Node {
    int val;
    Node *left, *right;
    Node(int x) : val(x), left(nullptr), right(nullptr) {}
};

long long bestLeafToLeaf;

long long maxRootToLeaf(Node *u) {
    if (!u) return 0;
    if (!u->left && !u->right) return u->val;              // Node lá
    if (!u->left)  return maxRootToLeaf(u->right) + u->val; // Chỉ có con phải
    if (!u->right) return maxRootToLeaf(u->left)  + u->val; // Chỉ có con trái

    // Có đủ cả 2 con -> có thể nối 1 lá trái qua u sang 1 lá phải!
    long long L = maxRootToLeaf(u->left);
    long long R = maxRootToLeaf(u->right);
    bestLeafToLeaf = max(bestLeafToLeaf, L + R + u->val);
    return max(L, R) + u->val;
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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Demo chạy DSA11015 (Tổng đường đi lớn nhất giữa 2 lá):
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        Node *root = buildTree(n);
        bestLeafToLeaf = LLONG_MIN;
        maxRootToLeaf(root);
        cout << bestLeafToLeaf << "\n";
    }
    return 0;
}
