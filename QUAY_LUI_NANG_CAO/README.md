# Bộ Template Quay Lui Nâng Cao & Nhánh Cận (Phân loại điểm 8–10 PTIT)

Khi đã vững 4 khung cơ bản (Nhị phân, Tổ hợp, Hoán vị, Mê cung), các câu Quay lui nâng cao ở PTIT thực chất chỉ là **kết hợp 2 khung cơ bản** hoặc **thêm kỹ thuật cắt nhánh (Pruning)** để không bị TLE.

## Bảng tra cứu nhanh các dạng Quay lui nâng cao

| Dạng bài nâng cao | Bài PTIT tiêu biểu | Kỹ thuật cốt lõi | File Template |
|---|---|---|---|
| **Nhánh cận TSP** (tìm thứ tự có tổng chi phí nhỏ nhất) | `DSA02022` (Người du lịch), `DSA02025` (Ký tự lặp) | Tính sẵn ma trận chi phí + cắt nhánh bằng cận dưới `cmin` | `01_nhanh_can_nguoi_du_lich_TSP_va_ky_tu_lap.cpp` |
| **Quay lui hoán đổi tối đa K lần** | `DSA02007` (Đổi chỗ các chữ số) | Cắt nhánh tham lam: chỉ `swap` với chữ số lớn nhất ở bên phải | `02_quay_lui_doi_cho_K_lan_tao_so_lon_nhat.cpp` |
| **Quay lui 8 hướng trên bảng chữ** | `DSA02014` (Từ điển) | Loang 8 hướng có hoàn trả `vis[][]` + cắt nhánh theo tiền tố (`prefix`) | `03_quay_lui_tu_dien_8_huong_tren_bang_chu.cpp` |
| **Quay lui kép (Hoán vị + Điền dấu / Chữ số)** | `DSA02018` (Biểu thức 23), `DSA02026` (Phép toán `?`) | Kết hợp Hoán vị (`next_permutation`) + Chỉnh hợp có lặp | `04_quay_lui_bieu_thuc_toan_hoc_va_dien_dau.cpp` |
| **Quay lui trên Đồ thị (Cạnh vs Đỉnh)** | `DSA02019` (Đường đi dài nhất), `DSA09029` (Hamilton) | Đánh dấu **cạnh** `visEdge[u][v]` vs đánh dấu **đỉnh** `visNode[u]` | `05_quay_lui_do_thi_duong_di_dai_nhat_va_hamilton.cpp` |
| **Quay lui Số học (Số mũ nguyên tố)** | `DSA02020` (Số nhỏ nhất có `N` ước) | Đệ quy số mũ giảm dần của `2, 3, 5, 7...` + chống tràn `long long` | `06_quay_lui_so_hoc_so_nho_nhat_co_N_uoc.cpp` |
| **Quay lui Ràng buộc (CSP)** | `DSA09028` (Tô màu đồ thị), Sudoku 9×9 | Kiểm tra nhanh ràng buộc kề / 3 mảng `row, col, box` | `07_quay_lui_sudoku_va_to_mau_do_thi.cpp` |

## 6 Kỹ thuật cắt nhánh sống còn chống TLE
1. **Cắt theo kỷ lục `best` (Nhánh cận):** `if (curCost + lowerBound >= best) return;`
2. **Sắp xếp đầu vào trước khi thử:** Sort giảm dần với bài tìm Min số phần tử (ATM, Chia mảng) để sớm tìm ra `best` nhỏ!
3. **Cắt nhánh tham lam:** Như `DSA02007` chỉ swap với `maxChar` bên phải, không thử hết `O(N^2)` cặp.
4. **Cắt nhánh theo tiền tố (Prefix pruning):** Như `DSA02014` dừng ngay nếu xâu hiện tại không là phần đầu của bất kỳ từ nào trong từ điển.
5. **Chặn nhánh đối xứng / trùng lặp:** `if (f > start && a[f] == a[f - 1]) continue;`
6. **Dừng sớm ngay khi tìm thấy 1 nghiệm:** Với bài chỉ hỏi `YES / NO` (Hamilton, Tô màu, Biểu thức 23, Chia mảng), dùng cờ `if (found) return;` để thoát toàn bộ cây đệ quy ngay lập tức!
