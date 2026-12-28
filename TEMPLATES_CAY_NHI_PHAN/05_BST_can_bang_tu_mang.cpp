/*
 * ============================================================================
 * TEMPLATE 05: CÂY BST CÂN BẰNG TỪ MẢNG (GIẢI TRỌN CỤM DSA11024..DSA11027)
 * ============================================================================
 * Đề bài cụm PTIT này: Cho mảng N số nguyên, xây dựng cây BST cân bằng với
 * quy ước gốc của đoạn [l, r] sau khi sắp xếp tăng dần là phần tử giữa:
 *      `mid = (l + r) / 2`  (tương đương vị trí `(n - 1) / 2` với mảng 0-based).
 *
 * 1. CÁCH HOẠT ĐỘNG (KHÔNG CẦN VIẾT XOAY CÂY AVL!):
 *    - Bước 1: `sort(a.begin(), a.end());` (mảng tăng dần -> chính là dãy Inorder của BST!).
 *    - Bước 2: Chia đôi đoạn `[l, r]`:
 *        + Phần tử giữa `mid = (l + r) / 2` chính là GỐC của cây con hiện tại.
 *        + Nửa trái `[l, mid - 1]` tạo thành CÂY CON TRÁI (đều nhỏ hơn `a[mid]`).
 *        + Nửa phải `[mid + 1, r]` tạo thành CÂY CON PHẢI (đều lớn hơn `a[mid]`).
 *    - Vì luôn chia đôi đều 2 nửa -> hiệu chiều cao trái/phải luôn <= 1 (cây cân bằng tuyệt đối!).
 *
 * 2. CÁCH ÁP DỤNG CHO TỪNG BÀI PTIT (CHỈ 3-5 DÒNG!):
 *    - DSA11024 (Tìm gốc cây BST cân bằng):
 *        Sort tăng dần -> in thẳng `a[(n - 1) / 2]`! (Không cần đệ quy luôn!)
 *    - DSA11025 (Duyệt TRƯỚC - Preorder của BST cân bằng):
 *        In `a[mid]` TRƯỚC -> đệ quy trái `[l, mid - 1]` -> đệ quy phải `[mid + 1, r]`.
 *    - DSA11026 (Duyệt SAU - Postorder của BST cân bằng):
 *        Đệ quy trái `[l, mid - 1]` -> đệ quy phải `[mid + 1, r]` -> in `a[mid]` SAU CÙNG!
 *    - DSA11027 (Đếm số NODE LÁ của BST cân bằng):
 *        Khi `l == r` (đoạn chỉ còn đúng 1 phần tử) -> chắc chắn là NODE LÁ -> trả về `1`!
 *
 * 3. MẸO DÙNG TRONG PHÒNG THI:
 *    - Thử kiểm tra nhanh tay với mảng đã sort `[1, 2, 3, 4]` (chỉ số 0..3):
 *        + `mid = (0 + 3) / 2 = 1` -> gốc là `2`.
 *        + Trái `[0, 0]` -> lá `1`.
 *        + Phải `[2, 3]` -> `mid = 2` (gốc phải là `3`) -> phải `[3, 3]` là lá `4`.
 *      -> Preorder: `2 1 3 4` | Postorder: `1 4 3 2` | Số lá: `2` (là `1` và `4`).
 * ============================================================================
 */
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

vector<int> a;

// 1. DSA11025: Duyệt Trước (Preorder) không cần tạo struct Node!
void preorderBalanced(int l, int r) {
    if (l > r) return;
    int mid = (l + r) / 2;
    cout << a[mid] << " ";
    preorderBalanced(l, mid - 1);
    preorderBalanced(mid + 1, r);
}

// 2. DSA11026: Duyệt Sau (Postorder) không cần tạo struct Node!
void postorderBalanced(int l, int r) {
    if (l > r) return;
    int mid = (l + r) / 2;
    postorderBalanced(l, mid - 1);
    postorderBalanced(mid + 1, r);
    cout << a[mid] << " ";
}

// 3. DSA11027: Đếm số node LÁ của BST cân bằng
int countLeavesBalanced(int l, int r) {
    if (l > r) return 0;
    if (l == r) return 1; // Đoạn dài 1 -> không có con trái hay con phải -> là NODE LÁ!
    int mid = (l + r) / 2;
    return countLeavesBalanced(l, mid - 1) + countLeavesBalanced(mid + 1, r);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Demo chạy DSA11025 (Duyệt Trước BST cân bằng):
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        a.resize(n);
        for (int i = 0; i < n; i++) cin >> a[i];
        sort(a.begin(), a.end());

        // [ĐỔI DÒNG GỌI THEO BÀI]:
        // - DSA11024: cout << a[(n - 1) / 2];
        // - DSA11025: preorderBalanced(0, n - 1);
        // - DSA11026: postorderBalanced(0, n - 1);
        // - DSA11027: cout << countLeavesBalanced(0, n - 1);
        preorderBalanced(0, n - 1);
        cout << "\n";
    }
    return 0;
}
