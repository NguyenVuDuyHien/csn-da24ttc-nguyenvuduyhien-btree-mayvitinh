# ĐỒ ÁN CƠ SỞ NGÀNH: Ứng dụng B-Cây để quản lý dữ liệu máy vi tính

---

## 1. Thông tin thực hiện & Liên lạc
- **Đơn vị:** Khoa Công nghệ thông tin – Trường Kỹ thuật và Công nghệ – Trường Đại học Trà Vinh
- **Sinh viên thực hiện:** Nguyễn Vu Duy Hiển
- **MSSV:** `110124062`
- **Lớp:** `DA24TTC`
- **Ngành:** Công nghệ thông tin
- **Giảng viên hướng dẫn:** TS. Lê Minh Tự
- **Điện thoại:** `0345959490`
- **Email sinh viên (TVU):** `110124062@st.tvu.edu.vn`
- **Email nhận góp ý:** `hientvok222@gmail.com`

---

## 2. Tính năng chính của sản phẩm

- **Cấu trúc B-Cây tự cân bằng (`T = 3`)**: Tổ chức dữ liệu bằng B-Cây bậc tối thiểu `T = 3` (tối đa `5` khóa và `6` nhánh con trên mỗi nút), đảm bảo độ phức tạp tìm kiếm, thêm và xóa ở mức $O(\log_m N)$ theo mô tả thiết kế.
- **Quản lý bản ghi máy vi tính (`MayViTinh`)**: Lưu trữ từng máy với các trường `MaSo` (khóa chính), `TenCPU` (chuỗi tối đa 50 ký tự), `DungLuongRAM` (GB) và `DungLuongOCung` (GB).
- **Thêm mới và tự động tách nút (`Insert`, `SplitChild`, `InsertNonFull`)**: Kiểm tra trùng `MaSo` trước khi chèn, giữ thứ tự khóa tăng dần và tách nút khi tràn.
- **Hiển thị danh sách có thứ tự (`Traverse`)**: Duyệt trung tố (In-order) toàn bộ cây và xuất bảng khung ASCII theo thứ tự `MaSo` tăng dần.
- **Tìm kiếm theo mã số (`Search`)**: Tra cứu đa nhánh từ gốc xuống lá và hiển thị chi tiết cấu hình nếu tồn tại.
- **Xóa và tái cân bằng cây (`DeleteKey`, `Fill`, `BorrowFromPrev`, `BorrowFromNext`, `Merge`)**: Hỗ trợ xóa ở nút lá hoặc nút trong (dùng `GetPred`/`GetSucc`), tự động mượn khóa từ nút anh em, gộp nút và hạ chiều cao gốc khi cần, đồng thời giải phóng bộ nhớ bằng `free()`.
- **Trích lọc dữ liệu**:
  - Lọc theo dung lượng RAM tối thiểu (`LocTheoRAM`: `DungLuongRAM >= MinRAM`).
  - Lọc theo từ khóa tên CPU (`LocTheoCPU`: khớp chuỗi con bằng `strstr`, có phân biệt chữ hoa/thường).
- **Thống kê hệ thống (`ThongKeDuLieu`)**: Tính tổng số máy, dung lượng RAM trung bình (GB) và xác định máy có dung lượng ổ cứng lớn nhất trong một lượt duyệt.
- **Giao diện CLI & dữ liệu mẫu (`TaoDuLieuMau`)**: Menu tương tác 8 lựa chọn (`0–7`) và tự động nạp sẵn 7 bản ghi mẫu (`105`, `102`, `110`, `101`, `108`, `115`, `104`) khi khởi chạy.

### Hạn chế hiện tại
- Dữ liệu chỉ nằm trên RAM trong phiên chạy, chưa lưu/đọc tệp tin bền vững.
- Chưa có chức năng cập nhật bản ghi và tìm kiếm CPU chưa hỗ trợ không phân biệt hoa/thường.


---

## 3. Công nghệ sử dụng
- **Ngôn ngữ lập trình**: C (đặt tên tệp mã nguồn `BC.cpp`).
- **Thư viện chuẩn sử dụng**: `<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<stdbool.h>`.
- **Cấu trúc dữ liệu & thuật toán**: B-Cây tự cân bằng bậc tối thiểu `T = 3` (tối đa `5` khóa, `6` nhánh con/nút), duyệt trung tố (In-order), tách/mượn/gộp nút, tìm kiếm chuỗi con bằng `strstr()`.
- **Quản lý bộ nhớ**: Cấp phát và giải phóng động bằng `malloc()` / `free()`, con trỏ cấu trúc `struct BTreeNode*`.
- **Giao diện & môi trường**: Giao diện dòng lệnh (CLI) trên Windows (thực nghiệm qua `BC.exe` tại `D:\Doancosonganh\`).
---

## 4. Cấu trúc thư mục dự án (Chuẩn Đồ án CNTT – TVU)
```text
csn-da24ttc-nguyenvuduyhien-btree-mayvitinh/
├── README.md
├── progress-report/
│   └── BaoCaoTienDo.doc
├── thesis/
│   ├── doc/
│   │   └── BaoCao-NguyenVuDuyHien-110124062.docx
│   ├── pdf/
│   │   └── BaoCao-NguyenVuDuyHien-110124062.pdf
│   ├── html/
│   ├── abs/
│   │   ├── Poster.pdf
│   │   └── Slide_BaoCao_BTree_QuanLyMayViTinh.pptx
│   └── refs/
│       └── Decuong.NguyenVuDuyHien.docx
├── scr/
│   └── BC.cpp
│   └── BC.exe
└── setup/
    
```


---

## 5. Tóm tắt kết quả thực nghiệm
- **Dữ liệu khởi tạo**: Nạp tự động 7 bản ghi máy vi tính (`105`, `102`, `110`, `101`, `108`, `115`, `104`) vào B-Cây bậc tối thiểu `T = 3`, khi duyệt trung tố hiển thị đúng thứ tự tăng dần (`101` → `115`).
- **Kiểm thử chức năng & biên**: Đạt `7/7` kịch bản kiểm thử (`KT-01` đến `KT-07`), bao gồm tách nút khi thêm, chặn trùng mã số, tìm kiếm có/không tồn tại, xóa ở nút trong/lá kèm mượn hoặc gộp nút, trích lọc theo RAM/CPU và thống kê hệ thống.
- **Số liệu thống kê mẫu (7 bản ghi)**: Tổng `7` máy, dung lượng RAM trung bình `22.86 GB`, máy có dung lượng ổ cứng lớn nhất `4096 GB` (mã `115`).

| Mã KT | Kịch bản chính | Kết quả thực tế | Đánh giá |
| :--- | :--- | :--- | :--- |
| KT-01 | Thêm bản ghi & tách nút (`112`, `120`) | Đẩy khóa trung vị lên nút cha, giữ thứ tự tăng dần | Đạt |
| KT-02 | Kiểm tra trùng mã (`112`) | Báo lỗi trùng mã số, không chèn thêm | Đạt |
| KT-03 | Tìm kiếm (`108`, `999`) | Trả về đúng bản ghi `108`, báo không thấy `999` | Đạt |
| KT-04 | Xóa ở nút trong (`105`) | Thay thế bằng khóa tiền nhiệm `104`, giữ cân bằng | Đạt |
| KT-05 | Xóa gây thiếu khóa (`101`, `102`) | Kích hoạt mượn/gộp nút và `free(sibling)` an toàn | Đạt |
| KT-06 | Trích lọc RAM & CPU | Lọc đúng theo ngưỡng RAM và từ khóa có phân biệt hoa/thường | Đạt |
| KT-07 | Thống kê hệ thống | Khớp `7` máy, RAM TB `22.86 GB`, ổ cứng lớn nhất `4096 GB` | Đạt |[cite: 1]
