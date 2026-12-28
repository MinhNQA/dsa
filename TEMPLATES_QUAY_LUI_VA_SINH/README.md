# Bộ Template Quay Lui & Thuật Toán Sinh (Trọn Bộ 20 Dạng — C++ thuần cho DSA PTIT)

Tất cả template trong thư mục này đều viết bằng **C++ thuần (không macro)**, có **giải thích cách hoạt động + chạy tay ví dụ + đánh dấu `[ĐỔI ĐIỀU KIỆN Ở ĐÂY]`** để vào phòng thi chỉ cần mở tra cứu và thay đúng điều kiện/định dạng đề bài.

## Bảng tra cứu nhanh trọn bộ 20 dạng Sinh & Quay lui

| Dấu hiệu đề bài | File Template | Ghi chú sửa nhanh |
|---|---|---|
| Xâu nhị phân độ dài `N`, lọc số bit `1` (`DSA01008`) | `01_quay_lui_nhi_phan.cpp` | Đổi điều kiện lọc trong `check()` hoặc cắt nhánh ở `for` |
| Tổ hợp chập `K` của `N` (không lặp / có lặp) | `02_quay_lui_to_hop.cpp` | Đổi `f + 1` → `f` nếu được chọn lặp lại |
| Hoán vị `1..N`, xếp thứ tự có ràng buộc (`DSA02033`) | `03_quay_lui_hoan_vi.cpp` | Thêm điều kiện cắt nhánh trong `if (!used[f])` |
| Chỉnh hợp chập `K` của `N` (có xét thứ tự) | `04_quay_lui_chinh_hop.cpp` | Có cả bản không lặp (`used[]`) và có lặp |
| Dãy con tổng bằng `K` trên mảng `b[]` (`DSA02006`, `DSA02010`) | `05_quay_lui_tong_bang_K.cpp` | Luôn `sort` trước; đổi `f + 1` → `f` nếu cho lặp |
| Di chuyển trong mê cung / ma trận 2D (`DSA02003`, `DSA02004`) | `06_quay_lui_me_cung_ma_tran.cpp` | Nhớ kiểm tra `a[0][0] == 1 && a[n-1][n-1] == 1` |
| Đặt quân hậu N-Queens (`DSA02016`, `DSA02017`) | `07_quay_lui_n_queens.cpp` | Đổi `cntWays++` thành `maxScore = max(...)` cho bài tính điểm |
| Tìm số tờ tiền ít nhất (ATM) / TSP (`DSA02011`, `DSA02022`) | `08_nhanh_can_toi_uu.cpp` | Bắt buộc cắt nhánh `if (cur >= best) return;` |
| Thuật toán Sinh **kế tiếp** & mẹo `next_permutation` (`DSA01001..006`) | `09_sinh_ke_tiep_va_next_permutation.cpp` | Nhanh nhất cho bài sinh thuần & đếm thứ tự |
| **Mã Gray 1, 2, 3** (`DSA01012`, `DSA01013`, `DSA01017`) | `10_ma_gray_1_2_3.cpp` | Công thức XOR `O(N)`: `i ^ (i >> 1)` & đối xứng |
| Thuật toán Sinh **liền trước** (`DSA01018`, `DSA01020`) | `11_sinh_lien_truoc_nhi_phan_to_hop_hoan_vi.cpp` | Tự quay vòng cấu hình đầu → cuối (`prev_permutation`) |
| **Phân tích số `N`** thành tổng các số dương (`DSA01016`, `DSA02039`) | `12_phan_tich_so_quay_lui_va_sinh.cpp` | Đủ cả bản Quay lui duyệt ngược & Sinh kế tiếp |
| **Dãy con tăng dần** / tập con xâu / tổng lẻ (`DSA02024`, `CTDL_004`, `DSA02045`) | `13_day_con_tang_dan_va_tap_con_xau.cpp` | **KHÔNG `sort` mảng đầu vào** để giữ nguyên thứ tự gốc! |
| **Chia đều `K` đoạn liên tiếp** (`DSA02028`) & **Chọn số ma trận vuông** (`DSA02008`) | `14_chia_doan_lien_tiep_va_chon_ma_tran_hoan_vi.cpp` | Chú ý không `break` khi mảng có số âm / số `0` |
| **Hoán vị chữ cái & nguyên âm** (mẫu `D..I`, `DSA02031`, `DSA02005`) | `15_hoan_vi_chu_cai_va_nguyen_am.cpp` | Đủ 2 cách `next_permutation` + Quay lui, đổi hàm `check()` |
| **Xâu AB đặc biệt / HAHAHA / Phát lộc 68** (`DSA01009`, `DSA01019`, `DSA01026`) | `16_xau_nhi_phan_ab_68_rang_buoc_cum.cpp` | Đếm cụm đúng `K` ký tự & cấm xâu con (`"HH"`, `"88"`, `"6666"`) |
| **Tập quân sự / Tổ hợp tiếp theo** (`DSA01010`, `DSA01021`) | `17_tap_quan_su_va_to_hop_tiep_theo.cpp` | Đếm phần tử mới ở tổ hợp kế tiếp (biên cuối → in `K`) |
| **Tổ hợp đúng `K` phần tử tổng `= S`** (`DSA01014`, `DSA02013`, `DSA02038`) | `18_to_hop_K_phan_tu_tong_bang_S_va_nguyen_to.cpp` | Kết hợp độ dài cố định `K` + tổng `S` + cắt nhánh |
| **Đặt tên (tập từ lọc trùng) & Hoán vị chuỗi số** (`DSA01024`, `DSA01011`, `DSA02035`) | `19_to_hop_tren_tap_tu_dat_ten_va_hoan_vi_chuoi_so.cpp` | `set<string>` lọc trùng + `next_permutation` chuỗi số |
| **Ngày đặc biệt & Bội số 0-9** (`DSA02022`, `DSA01015`) | `20_ngay_dac_biet_va_boi_so_0_9.cpp` | Tổ hợp ngày/năm `0-2` & BFS `queue` tìm bội số nhỏ nhất |

## Các thư mục đồng hành trong repo
- `BO_SUNG_SINH_VA_QUAY_LUI/` — 8 biến thể hay ra thi thực tế (`DSA_P023`, hoán vị cố định `M`, xâu đối xứng độ dài chẵn, mảng có phần tử trùng, bản fix chuẩn `DSA02009`...).
- `QUAY_LUI_NANG_CAO/` — 7 dạng phân loại điểm 8–10 (TSP/Ký tự lặp, Đổi chỗ `K` lần, Từ điển 8 hướng, Biểu thức 23, Đồ thị Hamilton/Cạnh dài nhất, Số có `N` ước, Tô màu & Sudoku).
- `TEMPLATES_CAY_NHI_PHAN/` — 7 template trọn gói Cây nhị phân, BST, BST cân bằng & Cây đồ thị.

## Checklist 5 lỗi hay bị WA / TLE ở PTIT
1. **Quên reset biến toàn cục** (`cnt`, `found`, `used`, `vis`, `best`) bên trong vòng `while (t--)`.
2. **Dùng nhầm `=` thay vì `==`** trong `if`.
3. **Quên `sort` mảng đầu vào** trước khi quay lui tập con tổng = `K` (nhưng **KHÔNG `sort`** ở bài Dãy con tăng dần `DSA02024`!).
4. **Dư dấu cách cuối ngoặc `[1 2 3 ]`** hoặc quên in `-1` khi `!found`.
5. **Tràn `int`** với tổng lớn → đổi `sum`, `ans`, `best` sang `long long`.
