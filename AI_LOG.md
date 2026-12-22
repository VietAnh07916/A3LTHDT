NHẬT KÝ SỬ DỤNG AI (ĐỀ TÀI 8 – QUẢN LÝ TOUR VÀ HỢP ĐỒNG TOUR DU LỊCH)
Công cụ AI sử dụng: Claude, Gemini và ChatGPT

1. Kiểm tra yêu cầu đề tài: Sau khi lên khung chức năng cho bài (tạo dịch vụ, tạo gói tour, thêm thành phần, in cây gói, tính giá theo số khách, lập hợp đồng), nhờ AI đối chiếu lại với đề bài để xem đã đủ ý chưa và còn thiếu trường hợp nào không. Tự chạy lại toàn bộ menu trên Dev-C++ để kiểm tra luồng hoạt động.

2. Hỗ trợ thiết kế cấu trúc lớp OOP: Trao đổi với AI cách tổ chức các lớp cơ sở, lớp con (vé máy bay, vé xe, khách sạn, vé tham quan) và cách áp dụng Factory/cây thành phần gói tour sao cho dễ quản lý và mở rộng. Sau đó tự viết lại phần khai báo header và triển khai các hàm trong nhóm.

3. Hỗ trợ xử lý logic và công thức khó: Nhờ AI gợi ý và kiểm tra lại công thức xử lý chống tràn số nguyên khi nhập liệu, cách tính/tách chuỗi định dạng tiền tệ (dấu chấm phân cách hàng nghìn) và xử lý các trường hợp biên như số âm hoặc số quá lớn. Sau đó tự code lại và test thử với các giá trị biên (0, số âm, số tiền lớn).

4. Kiểm tra code và sửa lỗi (debug): Khi chạy thử gặp lỗi ở phần nhập liệu và ép kiểu giữa long long với size_t, có đưa đoạn code lỗi cho AI rà soát giúp nguyên nhân và cách bắt lỗi khi người dùng nhập rỗng, nhập chữ vào ô số hoặc sai định dạng số điện thoại. Đã tự sửa lại trong code và chạy test lại các trường hợp nhập sai trên console.

5. Rà soát cấu trúc và kiểm thử dữ liệu mẫu: Nhờ AI góp ý cách tổ chức lại phần khởi tạo dữ liệu mẫu (Tour Đà Nẵng 4N3D) và kiểm tra cách xử lý ngoại lệ (dừng nhập, chọn khi chưa có gói tour) để chương trình không bị đứng hoặc thoát đột ngột khi demo. Sau đó tự chạy thử toàn bộ kịch bản từ lúc tạo dịch vụ đến lúc xuất hợp đồng.


