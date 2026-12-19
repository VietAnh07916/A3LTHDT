#pragma once
#include <ostream>
#include <string>
#include <vector>

#include "ThanhPhanTour.h"

class KhachHang {
    std::string ten_;
    std::string sdt_;

public:
    KhachHang(std::string ten, std::string sdt) : ten_(std::move(ten)), sdt_(std::move(sdt)) {}
    const std::string& ten() const { return ten_; }
    const std::string& sdt() const { return sdt_; }
};

// nap chong toan tu xuat: in "Ten (SDT: ...)"
inline std::ostream& operator<<(std::ostream& os, const KhachHang& k) {
    return os << k.ten() << " (SDT: " << k.sdt() << ")";
}


class HopDongTour {
    static int demMa_;
    int                 ma_;
    KhachHang           khach_;
    std::string         tenTour_;
    int                 soGio_;
    GoiTour::KetQuaGia  gia_;
    std::string         ngayLap_;

public:
    HopDongTour(KhachHang khach, const GoiTour& goi, int soKhach);
    void in() const;
    long long phaiTra() const { return gia_.phaiTra; }
};

class QuanLyTour {
    std::vector<std::unique_ptr<ThanhPhanTour>> goc_; 
    std::vector<HopDongTour>                    hopDong_;
    bool                                        daNapMau_ = false;

public:
    const ThanhPhanTour& themGoc(std::unique_ptr<ThanhPhanTour> p);
    size_t               soGoc() const { return goc_.size(); }
    const ThanhPhanTour& goc(size_t i) const { return *goc_.at(i); }
    void                 inDanhSachGoc() const;
    void                 inTatCaCay() const;

    std::vector<GoiTour*> tatCaGoi(); 
    void                  themVaoGoi(size_t viTriGoc, GoiTour& dich);

    void lapHopDong(const KhachHang& khach, const GoiTour& goi, int soKhach);
    size_t soHopDong() const { return hopDong_.size(); }
    long long tongDoanhThu() const;

    void napDuLieuMau();
};
