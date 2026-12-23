#pragma once//chỉ thị bảo vệ file header , đảm bảo file Nhaplieu.h chỉ đc trình biên dịch nạp đúng 1 lần duy nhất tránh khai báo lỗi trùng lặp 

#include <string>

namespace nhap {
//gom toàn bộ các hàm hỗ trợ nhập/xuất và định dạng dữ liệu vào 1 kgian tên là nhap
//ở các file khác muốn gọi hàm sẽ viết nhap::docSo()...
struct NgungNhap {};
//một struct rỗng dùng tín hiệu ngoại lệ khi ng dùng muốn hủy , ngừng nhập giữa chừng 
std::string docChuoi(const std::string& loiMoi);//hiển thị câu nhắc lời mời , rồi đọc 1 chuỗi kí tự hợp lệ                        
long long   docSo(const std::string& loiMoi, long long tu, long long den);//đọc số nguyền kiểu long long  
std::string docSoDienThoai(const std::string& loiMoi);//đọc và ktra số đt hợp lệ                
std::string dinhDangTien(long long v); //chuyển số tiền thành chuỗi có định dạng dễ đọc                                 
std::string soSangChuoi(long long v);//chuuyeenr số nguyên sang chuỗi                                     




}  
