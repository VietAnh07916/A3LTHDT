1. CÔNG CỤ SỬ DỤNG
- Ngôn ngữ lập trình: C++.
- Phần mềm lập trình: Embarcadero Dev-C++ 6.3.
- Trình biên dịch: TDM-GCC 9.2.0 64-bit (đi kèm Dev-C++ 6.3).
- Chuẩn: C++17.
- Công cụ quản lý mã nguồn: GitHub.

2. HƯỚNG DẪN BIÊN DỊCH VÀ CHẠY
1. Tải mã nguồn từ GitHub 
2. Mở Dev-C++ → File → New → Project → Console Application, chọn ngôn ngữ C++, đặt tên QLdulich và lưu project 
3. Xóa file main.cpp mẫu mà Dev-C++ tạo sẵn, rồi Project → Add to Project và thêm đủ 7 file: main.cpp, NhapLieu.cpp, NhapLieu.h, QuanLyTour.cpp, QuanLyTour.h, ThanhPhanTour.cpp, ThanhPhanTour.h. Cả 7 file phải nằm cùng thư mục với file project.
4. Project → Project Options → Parameters, ở ô C++ compiler nhập -std=c++17.
5. Chọn đúng trình biên dịch TDM-GCC 9.2.0 64-bit Release trên thanh công cụ.
6. Nhấn F12 (Rebuild All). Ô Compile Log phải ghi Errors: 0.
7. Nhấn F10 để chạy (hoặc F11 để biên dịch và chạy).
8. Kiểm tra kết quả: khi chương trình chạy, chọn 7 (nạp dữ liệu mẫu), rồi chọn 5, chọn gói số 1, nhập 10 khách. Kết quả phải trả là 68.039.000 VND.
