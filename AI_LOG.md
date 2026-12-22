NHẬT KÝ SỬ DỤNG AI
- Lần 1: Tìm hiểu về hàm hủy ảo (Vitual Destructor)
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
Lần 2: Tìm hiểu về lớp ngoại lệ LoiTour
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
- Lần 3: Tìm hiểu về hàm moven (ten)
+ Công cụ: ChatGPT.
+ Câu hỏi: Tại sao cần sử dụng move (ten) trong C++
- Nội dung AI hỗ trợ: Giải thích cơ chế di chuyển dữ liệu (Move Semantics), cách hoạt động của std::move() và sự khác nhau giữa sao chép dữ liệu (Copy) với di chuyển dữ liệu (Move).
- Phần đã sử dụng:
+ Sử dụng kiến thức về std::move() trong lập trình C++.
+ Hiểu được std::move() giúp chuyển một biểu thức sang dạng có thể được di chuyển (rvalue).
+ Áp dụng std::move(ten) khi truyền dữ liệu vào hàm khởi tạo hoặc khi chuyển dữ liệu giữa các đối tượng.
+ Sử dụng cơ chế di chuyển để hạn chế việc sao chép dữ liệu không cần thiết, đặc biệt đối với các đối tượng quản lý tài nguyên như std::string.
- Ví dụ:
#include <iostream>
#include <string>
#include <utility>
using namespace std;

int main() {
    string ten = "Ha Noi";
    string tenMoi = move(ten);

    cout << "Ten moi: " << tenMoi;
    return 0;
}
- Phần đã sửa hoặc bác bỏ:
+ Không sử dụng std::move() khi không cần thiết.
+ Không hiểu std::move() là thao tác tự di chuyển dữ liệu ngay lập tức; nó chủ yếu cho phép sử dụng cơ chế move của đối tượng khi phù hợp.
+ Kiểm tra lại đối tượng sau khi di chuyển và không phụ thuộc vào giá trị cũ của đối tượng đó.
- Lý do:
+ Giúp giảm các thao tác sao chép dữ liệu không cần thiết.
+ Có thể cải thiện hiệu suất chương trình khi làm việc với các đối tượng có dữ liệu lớn.
+ Giúp nhóm hiểu rõ hơn về quản lý bộ nhớ và cơ chế di chuyển dữ liệu trong C++.



















