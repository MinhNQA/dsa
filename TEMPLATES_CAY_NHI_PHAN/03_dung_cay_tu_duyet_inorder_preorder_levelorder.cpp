/*
 * ============================================================================
 * TEMPLATE 03: DỰNG / DUYỆT CÂY TỪ INORDER + PREORDER HOẶC LEVEL-ORDER
 * ============================================================================
 * Áp dụng trực tiếp:
 *   - DSA11003 (Duyệt cây 1): Cho Inorder + Preorder    -> in Postorder
 *   - DSA11005 (Duyệt cây 2): Cho Inorder + Level-order -> in Postorder
 *
 * 1. CÁCH HOẠT ĐỘNG CỦA DSA11003 (Inorder + Preorder -> Postorder):
 *    - Tính chất vàng:
 *        + Phần tử ĐẦU TIÊN của Preorder (`pre[preL]`) CHẮC CHẮN là GỐC của cây hiện tại!
 *        + Tìm vị trí `pos` của gốc đó trong dãy Inorder (`in[inL .. inR]`):
 *            * Toàn bộ bên TRÁI `pos` (`in[inL .. pos - 1]`) là CÂY CON TRÁI (gồm `leftSize = pos - inL` node).
 *            * Toàn bộ bên PHẢI `pos` (`in[pos + 1 .. inR]`) là CÂY CON PHẢI.
 *        + Trong Preorder, ngay sau gốc sẽ là `leftSize` phần tử của cây con trái, rồi tới cây con phải!
 *    - Muốn in Postorder (Trái -> Phải -> Gốc) mà KHÔNG CẦN TẠO NODE CÂY luôn:
 *        1. Đệ quy in cây con TRÁI.
 *        2. Đệ quy in cây con PHẢI.
 *        3. In GỐC (`rootVal`) ở cuối cùng!
 *
 * 2. CÁCH HOẠT ĐỘNG CỦA DSA11005 (Inorder + Level-order -> Postorder):
 *    - Phần tử đầu tiên của `level[]` CHẮC CHẮN là GỐC!
 *    - Tìm vị trí `pos` của gốc trong `in[inL .. inR]`, đánh dấu tập các phần tử bên trái `pos`.
 *    - Lọc `level[]` (giữ nguyên thứ tự!) thành 2 mảng con: `leftLevel` (những số thuộc nhánh trái)
 *      và `rightLevel` (những số thuộc nhánh phải) -> đệ quy Trái -> Phải -> in Gốc!
 *
 * 3. MẸO DÙNG TRONG PHÒNG THI:
 *    - Lưu vị trí của từng giá trị trong Inorder vào `unordered_map<int, int> inPos` để tra cứu
 *      `pos` trong O(1) -> cả bài DSA11003 chạy cực nhanh chỉ O(N)!
 *    - Nếu đề cho Inorder + Postorder -> in Preorder: phần tử CUỐI CÙNG của Postorder là gốc,
 *      in GỐC trước rồi đệ quy Trái -> Phải!
 * ============================================================================
 */
#include <iostream>
#include <unordered_map>
#include <unordered_set>
#include <vector>
using namespace std;

// ===================== BẢN 1: DSA11003 (Inorder + Preorder -> Postorder) =====================
vector<int> inArr, preArr;
unordered_map<int, int> inPos; // inPos[x] = vị trí của x trong mảng Inorder

void printPostFromInPre(int inL, int inR, int preL, int preR) {
    if (inL > inR || preL > preR) return;

    int rootVal = preArr[preL];          // Đầu Preorder luôn là gốc
    int pos = inPos[rootVal];            // Vị trí gốc trong Inorder
    int leftSize = pos - inL;            // Số lượng node của cây con trái

    // Postorder = Trái -> Phải -> Gốc
    printPostFromInPre(inL, pos - 1, preL + 1, preL + leftSize);
    printPostFromInPre(pos + 1, inR, preL + leftSize + 1, preR);
    cout << rootVal << " ";
}

// ===================== BẢN 2: DSA11005 (Inorder + Level-order -> Postorder) =====================
void printPostFromInLevel(int inL, int inR, const vector<int> &level) {
    if (inL > inR || level.empty()) return;

    int rootVal = level[0];              // Đầu Level-order luôn là gốc
    int pos = inPos[rootVal];

    // Tập hợp các phần tử thuộc cây con trái để tách mảng level làm 2 nửa
    unordered_set<int> leftSet;
    for (int i = inL; i < pos; i++) leftSet.insert(inArr[i]);

    vector<int> leftLevel, rightLevel;
    for (size_t i = 1; i < level.size(); i++) {
        if (leftSet.count(level[i])) leftLevel.push_back(level[i]);
        else                         rightLevel.push_back(level[i]);
    }

    // Postorder = Trái -> Phải -> Gốc
    printPostFromInLevel(inL, pos - 1, leftLevel);
    printPostFromInLevel(pos + 1, inR, rightLevel);
    cout << rootVal << " ";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Demo chạy DSA11003 (Inorder + Preorder -> Postorder):
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        inArr.resize(n);
        preArr.resize(n);
        inPos.clear();

        for (int i = 0; i < n; i++) {
            cin >> inArr[i];
            inPos[inArr[i]] = i;
        }
        for (int i = 0; i < n; i++) cin >> preArr[i];

        printPostFromInPre(0, n - 1, 0, n - 1);
        cout << "\n";
    }
    return 0;
}
