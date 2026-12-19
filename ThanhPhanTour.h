#pragma once

#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class GoiTour;

class LoiTour : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class ThanhPhanTour {
protected:
    std::string ten_;

public:
    explicit ThanhPhanTour(std::string ten) : ten_(std::move(ten)) {}
    virtual ~ThanhPhanTour() = default;  
    ThanhPhanTour(const ThanhPhanTour&) = delete;
    ThanhPhanTour& operator=(const ThanhPhanTour&) = delete;

    virtual long long   tinhGia() const = 0;   
    virtual int         thoiLuong() const = 0;  
    virtual std::string moTa() const = 0;       
    virtual std::string loai() const = 0;
    virtual void in(const std::string& tienTo, bool laCuoi, bool laGoc) const;
    void inCay() const { in("", true, true); }
    virtual bool chua(const ThanhPhanTour* x) const { return this == x; }
    virtual void thuThapGoi(std::vector<GoiTour*>&) {}

    const std::string& ten() const { return ten_; }
};

class DichVu : public ThanhPhanTour {
protected:
    long long gia_;  

public:
    DichVu(std::string ten, long long gia) : ThanhPhanTour(std::move(ten)), gia_(gia) {}
    long long tinhGia() const override { return gia_; }
};

class DichVuVanChuyen : public DichVu {
protected:
    int         gioDi_;
    std::string ghiChu_; 

public:
    DichVuVanChuyen(std::string ten, long long gia, int gioDi, std::string ghiChu)
        : DichVu(std::move(ten), gia), gioDi_(gioDi), ghiChu_(std::move(ghiChu)) {}
    int thoiLuong() const override { return gioDi_; }
};

class VeMayBay : public DichVuVanChuyen {
public:
    static constexpr int PHAN_TRAM_THUE_PHI = 8;  
    VeMayBay(std::string ten, long long gia, int gioBay, std::string hang)
        : DichVuVanChuyen(std::move(ten), gia, gioBay, std::move(hang)) {}
    long long   tinhGia() const override;  
    std::string moTa() const override;
    std::string loai() const override { return "Ve may bay"; }
};

class VeXe : public DichVuVanChuyen {
public:
    VeXe(std::string ten, long long gia, int gioDi, std::string loaiXe)
        : DichVuVanChuyen(std::move(ten), gia, gioDi, std::move(loaiXe)) {}
    std::string moTa() const override;
    std::string loai() const override { return "Ve xe"; }
};

class KhachSan : public DichVu {
    int soDem_;
    int sao_;

public:
    static constexpr int SAO_TINH_PHI = 4;        
    static constexpr int PHAN_TRAM_PHI_DV = 10;    
    KhachSan(std::string ten, long long giaDem, int soDem, int sao)
        : DichVu(std::move(ten), giaDem), soDem_(soDem), sao_(sao) {}
    long long   tinhGia() const override;  
    int         thoiLuong() const override { return soDem_ * 24; }
    std::string moTa() const override;
    std::string loai() const override { return "Khach san"; }
};

class VeThamQuan : public DichVu {
    int         gio_;
    std::string diaDiem_;

public:
    VeThamQuan(std::string ten, long long gia, int gio, std::string diaDiem)
        : DichVu(std::move(ten), gia), gio_(gio), diaDiem_(std::move(diaDiem)) {}
    int         thoiLuong() const override { return gio_; }
    std::string moTa() const override;
    std::string loai() const override { return "Ve tham quan"; }
};

class GoiTour : public ThanhPhanTour {
    std::vector<std::unique_ptr<ThanhPhanTour>> ds_;  

public:
    static constexpr int NGUONG_NHOM = 10;     
    static constexpr int PHAN_TRAM_GIAM = 5;   

    struct KetQuaGia {
        int       soKhach;
        long long giaMotKhach;
        long long tongGoc;
        int       phanTramGiam;
        long long tienGiam;
        long long phaiTra;
    };

    explicit GoiTour(std::string ten) : ThanhPhanTour(std::move(ten)) {}
    void   them(std::unique_ptr<ThanhPhanTour>& nguon);
    size_t soThanhPhan() const { return ds_.size(); }
    long long   tinhGia() const override;    
    int         thoiLuong() const override;  
    std::string moTa() const override;
    std::string loai() const override { return "Goi tour"; }
    void        in(const std::string& tienTo, bool laCuoi, bool laGoc) const override;
    bool        chua(const ThanhPhanTour* x) const override;
    void        thuThapGoi(std::vector<GoiTour*>& kq) override;
    KetQuaGia baoGia(int soKhach) const;
};
enum class LoaiThanhPhan { VeMayBay = 1, VeXe = 2, KhachSan = 3, VeThamQuan = 4 };

struct ThongSoDichVu {
    std::string ten;
    long long   gia;     
    int         soLieu;  
    int         soPhu;   
    std::string ghiChu;  

    ThongSoDichVu() : gia(0), soLieu(0), soPhu(0) {}
    ThongSoDichVu(std::string t, long long g, int sl, int sp, std::string gc)
        : ten(std::move(t)), gia(g), soLieu(sl), soPhu(sp), ghiChu(std::move(gc)) {}
};

class ThanhPhanFactory {
public:
    static std::unique_ptr<ThanhPhanTour> taoDichVu(LoaiThanhPhan loai, const ThongSoDichVu& ts);
    static std::unique_ptr<GoiTour>       taoGoi(const std::string& ten);
};
