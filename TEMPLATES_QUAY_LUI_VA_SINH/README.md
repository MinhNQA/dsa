# Bộ Template Quay Lui & Thuật Toán Sinh (C++ thuần cho DSA PTIT)

Tất cả template trong thư mục này đều viết bằng **C++ thuần (không macro)**, đánh dấu rõ vị trí `// [ĐỔI ĐIỀU KIỆN Ở ĐÂY]` để vào phòng thi chỉ cần thay đúng điều kiện/định dạng đề bài.

## Bảng tra cứu nhanh: Gặp đề nào dùng file nào?

| Dấu hiệu đề bài | File Template | Ghi chú sửa nhanh |
|---|---|---|
| Xâu nhị phân / Xâu AB / Chọn hoặc không chọn (`N <= 20`) | `01_quay_lui_nhi_phan.cpp` | Đổi điều kiện lọc trong `check()` hoặc cắt nhánh ở `for` |
| Tổ hợp chập `K` của `N`, chọn `K` phần tử không quan tâm thứ tự | `02_quay_lui_to_hop.cpp` | Đổi `f + 1` → `f` nếu được chọn lặp lại |
| Hoán vị `1..N`, xếp thứ tự có ràng buộc (`N <= 10`) | `03_quay_lui_hoan_vi.cpp` | Thêm điều kiện cắt nhánh trong `if (!used[f])` |
| Chỉnh hợp chập `K` của `N` (chọn `K` phần tử **có** xét thứ tự) | `04_quay_lui_chinh_hop.cpp` | Có cả bản không lặp (`used[]`) và có lặp |
| Dãy con tổng bằng `K`, phân tích số, chọn tập con có tổng | `05_quay_lui_tong_bang_K.cpp` | Luôn `sort` trước; đổi `f + 1` → `f` nếu cho lặp |
| Di chuyển trong mê cung / tìm đường trên ma trận 2D | `06_quay_lui_me_cung_ma_tran.cpp` | Nhớ kiểm tra `a[0][0] == 1 && a[n-1][n-1] == 1` |
| Đặt quân hậu / xếp bàn cờ không ăn nhau theo hàng, cột, chéo | `07_quay_lui_n_queens.cpp` | Đổi `cnt++` thành `ans = max(ans, sum)` cho bài tính điểm |
| Tìm số tờ tiền ít nhất / đường đi ngắn nhất (`N <= 15..30`) | `08_nhanh_can_toi_uu.cpp` | Bắt buộc cắt nhánh `if (cur >= best) return;` |
| Sinh kế tiếp, thứ tự tổ hợp/hoán vị, hoán vị thuần | `09_sinh_ke_tiep_va_next_permutation.cpp` | Nhanh nhất cho bài sinh thuần & đếm thứ tự |

## Checklist 5 lỗi hay bị WA / TLE ở PTIT
1. **Quên reset biến toàn cục** (`cnt`, `found`, `used`, `vis`, `best`) bên trong vòng `while (t--)`.
2. **Dùng nhầm `=` thay vì `==`** trong `if`.
3. **Quên `sort` mảng đầu vào** trước khi quay lui tập con → sai thứ tự từ điển hoặc cắt nhánh sai.
4. **Dư dấu cách cuối ngoặc `[1 2 3 ]`** hoặc quên in `-1` khi `!found`.
5. **Tràn `int`** với tổng lớn → đổi `sum`, `ans`, `best` sang `long long`.
