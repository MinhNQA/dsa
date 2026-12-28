# Bộ Template Quay Lui & Thuật Toán Sinh (Đầy Đủ 14 Dạng — C++ thuần cho DSA PTIT)

Tất cả template trong thư mục này đều viết bằng **C++ thuần (không macro)**, có **giải thích cách hoạt động + chạy tay ví dụ + đánh dấu `[ĐỔI ĐIỀU KIỆN Ở ĐÂY]`** để vào phòng thi chỉ cần mở tra cứu và thay đúng điều kiện/định dạng đề bài.

## Bảng tra cứu nhanh đầy đủ 14 dạng Sinh & Quay lui

| Dấu hiệu đề bài | File Template | Ghi chú sửa nhanh |
|---|---|---|
| Xâu nhị phân / Xâu AB / HAHAHA / Phát lộc (`N <= 20`) | `01_quay_lui_nhi_phan.cpp` | Đổi điều kiện lọc trong `check()` hoặc cắt nhánh ở `for` |
| Tổ hợp chập `K` của `N`, chọn `K` phần tử không xét thứ tự | `02_quay_lui_to_hop.cpp` | Đổi `f + 1` → `f` nếu được chọn lặp lại |
| Hoán vị `1..N`, xếp thứ tự có ràng buộc (`N <= 10`) | `03_quay_lui_hoan_vi.cpp` | Thêm điều kiện cắt nhánh trong `if (!used[f])` |
| Chỉnh hợp chập `K` của `N` (chọn `K` phần tử **có** xét thứ tự) | `04_quay_lui_chinh_hop.cpp` | Có cả bản không lặp (`used[]`) và có lặp |
| Dãy con tổng bằng `K` (trên mảng `b[]`) | `05_quay_lui_tong_bang_K.cpp` | Luôn `sort` trước; đổi `f + 1` → `f` nếu cho lặp |
| Di chuyển trong mê cung / tìm đường trên ma trận 2D | `06_quay_lui_me_cung_ma_tran.cpp` | Nhớ kiểm tra `a[0][0] == 1 && a[n-1][n-1] == 1` |
| Đặt quân hậu / xếp bàn cờ không ăn nhau theo hàng, cột, chéo | `07_quay_lui_n_queens.cpp` | Đổi `cntWays++` thành `maxScore = max(...)` cho bài tính điểm |
| Tìm số tờ tiền ít nhất (ATM) / đường đi ngắn nhất (TSP) | `08_nhanh_can_toi_uu.cpp` | Bắt buộc cắt nhánh `if (cur >= best) return;` |
| Thuật toán Sinh **kế tiếp** & mẹo `next_permutation` | `09_sinh_ke_tiep_va_next_permutation.cpp` | Nhanh nhất cho bài sinh thuần & đếm thứ tự (`DSA01001..006`) |
| **Mã Gray 1, 2, 3** (`DSA01012`, `DSA01013`, `DSA01017`) | `10_ma_gray_1_2_3.cpp` | Công thức XOR `O(N)`: `i ^ (i >> 1)` & đối xứng |
| Thuật toán Sinh **liền trước** (`DSA01018`, `DSA01020`) | `11_sinh_lien_truoc_nhi_phan_to_hop_hoan_vi.cpp` | Tự quay vòng cấu hình đầu → cuối (`prev_permutation`) |
| **Phân tích số `N`** thành tổng các số nguyên dương (`DSA01016`, `DSA02039`) | `12_phan_tich_so_quay_lui_va_sinh.cpp` | Đủ cả bản Quay lui duyệt ngược & Sinh kế tiếp |
| **Dãy con tăng dần** / tập con xâu / tổng lẻ (`DSA02024`, `CTDL_004`, `DSA02045`) | `13_day_con_tang_dan_va_tap_con_xau.cpp` | **KHÔNG `sort` mảng đầu vào** để giữ nguyên thứ tự gốc! |
| **Chia đều `K` đoạn liên tiếp** (`DSA02028`) & **Chọn số ma trận vuông** (`DSA02008`) | `14_chia_doan_lien_tiep_va_chon_ma_tran_hoan_vi.cpp` | Chú ý không `break` khi mảng có số âm / số `0` |

## Các thư mục liên quan trong repo
- `BO_SUNG_SINH_VA_QUAY_LUI/` — 8 biến thể hay ra thi thực tế (`DSA_P023`, hoán vị cố định `M`, xâu đối xứng độ dài chẵn, mảng có phần tử trùng, bản fix chuẩn `DSA02009`...).
- `QUAY_LUI_NANG_CAO/` — 7 dạng phân loại điểm 8–10 (TSP/Ký tự lặp, Đổi chỗ `K` lần, Từ điển 8 hướng, Biểu thức 23, Đồ thị Hamilton/Cạnh dài nhất, Số có `N` ước, Tô màu & Sudoku).
- `TEMPLATES_CAY_NHI_PHAN/` — 7 template trọn gói Cây nhị phân, BST, BST cân bằng & Cây đồ thị.

## Checklist 5 lỗi hay bị WA / TLE ở PTIT
1. **Quên reset biến toàn cục** (`cnt`, `found`, `used`, `vis`, `best`) bên trong vòng `while (t--)`.
2. **Dùng nhầm `=` thay vì `==`** trong `if`.
3. **Quên `sort` mảng đầu vào** trước khi quay lui tập con tổng = `K` (nhưng **KHÔNG `sort`** ở bài Dãy con tăng dần `DSA02024`!).
4. **Dư dấu cách cuối ngoặc `[1 2 3 ]`** hoặc quên in `-1` khi `!found`.
5. **Tràn `int`** với tổng lớn → đổi `sum`, `ans`, `best` sang `long long`.
