NHẬT KÝ SỬ DỤNG AI
## Lần 1: Tìm hiểu về hàm hủy ảo (Vitual Destructor)
- Công cụ AI sử dụng:ChatGPT.
- Câu hỏi: Tại sao cần sử dụng hàm hủy ảo?
- Nội dung AI hỗ trợ: Giải thích khái niệm hàm hủy ảo, cách hoạt động của từ khóa virtual trong hàm hủy và vai trò của hàm hủy ảo khi sử dụng tính kế thừa và con trỏ lớp cơ sở.
- Phần đã sử dụng:
+ Sử dụng kiến thức về hàm hủy ảo trong lớp cơ sở.
+ Hiểu được khi xóa một đối tượng lớp dẫn xuất thông qua con trỏ lớp cơ sở, hàm hủy của lớp dẫn xuất cần được gọi đúng cách.
+ Áp dụng khai báo virtual ~TenLop() trong lớp cơ sở để đảm bảo quá trình giải phóng tài nguyên đúng thứ tự.
- Phần đã sửa hoặc bác bỏ:
+ Không áp dụng hàm hủy ảo một cách tùy tiện cho mọi hàm thành viên.
+ Kiểm tra lại cách khai báo hàm hủy trong các lớp để phù hợp với cấu trúc chương trình.
+ Chỉ sử dụng hàm hủy ảo ở những lớp cơ sở có thể được kế thừa và xóa đối tượng thông qua con trỏ lớp cơ sở.
- Lý do:
+ Hàm hủy ảo giúp tránh tình trạng chỉ gọi hàm hủy của lớp cơ sở khi xóa đối tượng lớp dẫn xuất thông qua con trỏ lớp cơ sở.
+ Đảm bảo tài nguyên được giải phóng đầy đủ, hạn chế rò rỉ bộ nhớ và giúp chương trình hoạt động an toàn hơn.
## Lần 2: Tìm hiểu về lớp ngoại lệ LoiTour
- Công cụ: ChatGPT.
- Câu hỏi: Tại sao cần tạo lớp LoiTour khi đã có runtime_error?
- Nội dung AI hỗ trợ: Giải thích về ngoại lệ tự định nghĩa trong C++, cách xây dựng một lớp ngoại lệ riêng kế thừa từ lớp std::runtime_error và cách sử dụng throw, try, catch để xử lý lỗi.
- Phần đã sử dụng:
+ Sử dụng lớp LoiTour để biểu diễn các lỗi liên quan đến nghiệp vụ quản lý tour du lịch.
+ Cho lớp LoiTour kế thừa từ std::runtime_error.
+ Sử dụng hàm khởi tạo để truyền thông báo lỗi cho lớp cha.
+ Sử dụng hàm khởi tạo để truyền thông báo lỗi cho lớp cha.
+ Sử dụng throw để phát sinh ngoại lệ và catch để bắt, xử lý ngoại lệ.
- Ví dụ:
#include <iostream>
#include <stdexcept>
using namespace std;
class LoiTour : public runtime_error {
public:
    LoiTour(string thongbao)
        : runtime_error(thongbao) {}
};
- Phần đã sửa hoặc bác bỏ:
+ Không tạo lại toàn bộ cơ chế xử lý ngoại lệ vì C++ đã cung cấp lớp runtime_error.
+ Không sử dụng nhiều lớp ngoại lệ khác nhau nếu không thực sự cần thiết.
+ Điều chỉnh tên lớp và thông báo lỗi sao cho phù hợp với nội dung quản lý tour.
- Lý do:
+ runtime_error là lớp ngoại lệ có sẵn trong thư viện C++.
+ Việc tạo lớp LoiTour giúp phân biệt lỗi liên quan đến quản lý tour với các lỗi khác trong chương trình.
+ Giúp mã nguồn dễ đọc, dễ quản lý và thuận tiện khi xử lý ngoại lệ riêng cho từng nghiệp vụ.
## Lần 3:
- Công cụ: CLAUDE
- Vấn đề gặp phải: ngày lập hợp đồng in ra bị lệch so với ngày thật ở Việt Nam, hoặc phụ thuộc cài đặt múi giờ của máy
- Câu hỏi đã đưa cho AI: "Làm sao lấy ngày hiện tại theo giờ Việt Nam dạng dd/mm/yyyy mà không dùng localtime và strftime?"]
- AI đề xuất: Lấy số giây hệ thống bằng time(nullptr), cộng 7 giờ (7 * 3600) để ra giờ Việt Nam, chia 86400 để ra số ngày kể từ 1/1/1970, rồi đổi số ngày sang ngày/tháng/năm bằng thuật toán "civil from days". Hai chữ số ngày và tháng đượcghép bằng hàm phụ hai().
- Phần nhóm đã dùng:Hàm homNay() và hàm phụ hai() trong QuanLyTour.cpp.
- Phần nhóm đã sửa hoặc bác bỏ: Đặt múi giờ thành hằng LECH_GIO thay vìviết số trực tiếp; thêm chú thích tiếng Việt; không dùng strftime. 
- Lý do: Múi giờ cố định UTC+7 nên kết quả đúng giờ Việt Nam, không phụ thuộc cài đặt máy; không dùng thư viện ngày giờ để giữ mã tự viết như yêu cầu của nhóm.
- Giải thích thuật toán (để trả lời vấn đáp): Mốc đếm được dời sang 1/3 để ngày nhuận nằm cuối năm; lịch lặp lại sau mỗi 400 năm (146097 ngày); các phép trừ doe/1460, doe/36524, doe/146096 bù cho ngày nhuận; sau cùng đổi tháng về dạng thường và cộng thêm 1 năm nếu tháng là 1 hoặc 2.
- Ngoài ra trong quá trình thực hiện nhóm 9 còn sử dụng AI để chỉnh sửa một vài lỗi nhỏ để có thể chạy được chương trình như lỗi chính tả mà nhóm không thể phát hiện ra.





















