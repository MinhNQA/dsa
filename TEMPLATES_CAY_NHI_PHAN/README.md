# Bộ Template Cây Nhị Phân, BST & Cây Tổng Quát (C++ thuần cho DSA PTIT)

Toàn bộ file trong thư mục này đều dùng **C++ thuần (không macro)**, tối ưu tránh TLE, và giải thích rõ **cách hoạt động + mẹo đổi nhanh trong phòng thi**.

## 1. Bảng nhận diện nhanh 4 kiểu Input Cây ở PTIT

| Kiểu đề bài / Input | File Template | Các bài PTIT áp dụng |
|---|---|---|
| Cho `N` cạnh dạng `u v L` / `u v R` -> yêu cầu duyệt cây | `01_dung_cay_map_va_duyet_co_ban.cpp` | `DSA11004`, `DSA11006` |
| Cho `N` cạnh `u v L/R` -> kiểm tra tính chất / tính tổng lá | `02_kiem_tra_tinh_chat_va_tinh_toan_cay.cpp` | `DSA11008`, `DSA11010`, `DSA11011`, `DSA11012`, `DSA11014` |
| Cho 2 dãy duyệt (Inorder + Preorder / Level-order) -> in Postorder | `03_dung_cay_tu_duyet_inorder_preorder_levelorder.cpp` | `DSA11003`, `DSA11005` |
| Cây nhị phân tìm kiếm (BST): cho mảng số -> chèn, duyệt, đếm lá/trung gian, độ sâu | `04_cay_nhi_phan_tim_kiem_BST.cpp` | `DSA11016` → `DSA11023` |
| Cây BST cân bằng (AVL): cho mảng số -> tìm gốc, duyệt trước/sau, đếm lá | `05_BST_can_bang_tu_mang.cpp` | `DSA11024` → `DSA11027` |
| Cây biểu thức hậu tố / Đường đi tổng lớn nhất giữa 2 lá | `06_cay_bieu_thuc_va_duong_di_max_hai_la.cpp` | `DSA11001`, `DSA11002`, `DSA11015` |
| Cây tổng quát: cho `N` đỉnh, `N-1` cạnh `u v` (KHÔNG có `L/R`) | `07_cay_tong_quat_do_thi_DFS_BFS.cpp` | `DSA11028`, `DSA11029`, `DSA11030`, `DSA09017` |

## 2. 5 Cạm bẫy TLE / WA chí mạng khi làm bài Cây ở PTIT
1. **Dựng cây `u v L/R` bằng đệ quy tìm cha (`O(N^2)` → TLE!):** Nhiều lời giải cũ trong repo duyệt cả cây để tìm cha `u` cho mỗi cạnh. **Bắt buộc dựng cây bằng `unordered_map<int, Node*>` (`O(N)`)** như trong Template 01!
2. **Định nghĩa gốc cây:** Trong input `u v c`, cạnh đầu tiên có `u` chính là gốc (hoặc an toàn nhất: gốc là đỉnh không xuất hiện ở vị trí con `v`).
3. **Quên dùng `long long`:** Các bài tính tổng lá (`DSA11014`), tổng đường đi (`DSA11015`), hay tính giá trị cây biểu thức (`DSA11002`) rất dễ tràn `int`.
4. **Cạm bẫy `DSA11015` (Tổng đường đi lớn nhất giữa 2 lá):** Khi một node chỉ có **1 con** (chỉ trái hoặc chỉ phải), KHÔNG được cộng nhánh rỗng bằng `0` vì có thể làm sai khi giá trị node bị **âm**!
5. **Cây BST cân bằng (`DSA11024..11027`):** KHÔNG cần code phép xoay cây AVL! Chỉ cần `sort` mảng rồi chọn `mid = (l + r) / 2` làm gốc và đệ quy chia đôi 2 nửa trái/phải.
