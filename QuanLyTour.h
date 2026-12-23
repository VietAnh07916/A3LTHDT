#pragma once
#include <ostream>
#include <string>
#include <vector>

#include "ThanhPhanTour.h"

using namespace std;

class KhachHang {
    string ten_;
    string sdt_;

public:
    KhachHang(string ten, string sdt) : ten_(move(ten)), sdt_(move(sdt)) {}
    const string& ten() const { return ten_; }
    const string& sdt() const { return sdt_; }
};

// nap chong toan tu xuat: in "Ten (SDT: ...)"
inline ostream& operator<<(ostream& os, const KhachHang& k) {
    return os << k.ten() << " (SDT: " << k.sdt() << ")";
}


class HopDongTour {
    static int demMa_;
    int                 ma_;
    KhachHang           khach_;
    string         tenTour_;
    int                 soGio_;
    GoiTour::KetQuaGia  gia_;
    string         ngayLap_;

public:
    HopDongTour(KhachHang khach, const GoiTour& goi, int soKhach);
    void in() const;
    long long phaiTra() const { return gia_.phaiTra; }
};

class QuanLyTour {
    vector<unique_ptr<ThanhPhanTour>> goc_; 
    vector<HopDongTour>                    hopDong_;
    bool                                        daNapMau_ = false;

public:
    const ThanhPhanTour& themGoc(unique_ptr<ThanhPhanTour> p);
    size_t               soGoc() const { return goc_.size(); }
    const ThanhPhanTour& goc(size_t i) const { return *goc_.at(i); }
    void                 inDanhSachGoc() const;
    void                 inTatCaCay() const;

    vector<GoiTour*> tatCaGoi(); 
    void                  themVaoGoi(size_t viTriGoc, GoiTour& dich);

    void lapHopDong(const KhachHang& khach, const GoiTour& goi, int soKhach);
    size_t soHopDong() const { return hopDong_.size(); }
    long long tongDoanhThu() const;

    void napDuLieuMau();
};
