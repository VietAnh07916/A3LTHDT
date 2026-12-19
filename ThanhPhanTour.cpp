#include "ThanhPhanTour.h"

#include "NhapLieu.h"

using namespace std;
using nhap::dinhDangTien;
using nhap::soSangChuoi;

void ThanhPhanTour::in(const string& tienTo, bool laCuoi, bool laGoc) const {
    if (!laGoc) cout << tienTo << (laCuoi ? "`-- " : "|-- ");
    cout << moTa() << '\n';
}

long long VeMayBay::tinhGia() const { return gia_ + gia_ * PHAN_TRAM_THUE_PHI / 100; }

string VeMayBay::moTa() const {
    return "[Ve may bay] " + ten_ + " | " + ghiChu_ + " | " + soSangChuoi(gioDi_) + " gio bay | " +
           dinhDangTien(tinhGia()) + " (da gom thue phi " + soSangChuoi(PHAN_TRAM_THUE_PHI) + "%)";
}

string VeXe::moTa() const {
    return "[Ve xe] " + ten_ + " | " + ghiChu_ + " | " + soSangChuoi(gioDi_) + " gio | " +
           dinhDangTien(tinhGia());
}

long long KhachSan::tinhGia() const {
    long long tong = gia_ * soDem_;
    if (sao_ >= SAO_TINH_PHI) tong += tong * PHAN_TRAM_PHI_DV / 100;
    return tong;
}

string KhachSan::moTa() const {
    return "[Khach san] " + ten_ + " | " + soSangChuoi(sao_) + " sao | " + soSangChuoi(soDem_) +
           " dem x " + dinhDangTien(gia_) + " | " + dinhDangTien(tinhGia());
}

string VeThamQuan::moTa() const {
    return "[Ve tham quan] " + ten_ + " | " + diaDiem_ + " | " + soSangChuoi(gio_) + " gio | " +
           dinhDangTien(tinhGia());
}

void GoiTour::them(unique_ptr<ThanhPhanTour>& nguon) {
    if (!nguon) throw LoiTour("Thanh phan can them khong ton tai.");
    if (nguon->chua(this))
        throw LoiTour("Khong the them \"" + nguon->ten() + "\" vao \"" + ten_ +
                      "\": se tao vong lap (goi chua chinh no).");
    ds_.push_back(move(nguon));
}

long long GoiTour::tinhGia() const {
    long long tong = 0;
    for (const auto& p : ds_) tong += p->tinhGia();  
    return tong;
}

int GoiTour::thoiLuong() const {
    int tong = 0;
    for (const auto& p : ds_) tong += p->thoiLuong();
    return tong;
}

string GoiTour::moTa() const {
    int gio = thoiLuong();
    int ngay = (gio + 23) / 24;
    return "[Goi tour] " + ten_ + " | " + soSangChuoi(ds_.size()) + " thanh phan | " + soSangChuoi(gio) +
           " gio (~" + soSangChuoi(ngay) + " ngay) | " + dinhDangTien(tinhGia()) + "/khach";
}

void GoiTour::in(const string& tienTo, bool laCuoi, bool laGoc) const {
    ThanhPhanTour::in(tienTo, laCuoi, laGoc);
    string tienToCon = laGoc ? "" : tienTo + (laCuoi ? "    " : "|   ");
    if (ds_.empty()) cout << tienToCon << "`-- (chua co thanh phan)\n";
    for (size_t i = 0; i < ds_.size(); ++i) ds_[i]->in(tienToCon, i + 1 == ds_.size(), false);
}

bool GoiTour::chua(const ThanhPhanTour* x) const {
    if (this == x) return true;
    for (const auto& p : ds_)
        if (p->chua(x)) return true;
    return false;
}

void GoiTour::thuThapGoi(vector<GoiTour*>& kq) {
    kq.push_back(this);
    for (auto& p : ds_) p->thuThapGoi(kq);
}

GoiTour::KetQuaGia GoiTour::baoGia(int soKhach) const {
    if (soKhach <= 0) throw LoiTour("So khach phai lon hon 0.");
    if (ds_.empty()) throw LoiTour("Goi \"" + ten_ + "\" chua co thanh phan nao nen khong the tinh gia.");
    KetQuaGia kq;
    kq.soKhach = soKhach;
    kq.giaMotKhach = tinhGia();
    kq.tongGoc = kq.giaMotKhach * soKhach;
    kq.phanTramGiam = (soKhach >= NGUONG_NHOM) ? PHAN_TRAM_GIAM : 0;
    kq.tienGiam = kq.tongGoc * kq.phanTramGiam / 100;
    kq.phaiTra = kq.tongGoc - kq.tienGiam;
    return kq;
}

unique_ptr<ThanhPhanTour> ThanhPhanFactory::taoDichVu(LoaiThanhPhan loai, const ThongSoDichVu& ts) {
    switch (loai) {
        case LoaiThanhPhan::VeMayBay:
            return unique_ptr<VeMayBay>(new VeMayBay(ts.ten, ts.gia, ts.soLieu, ts.ghiChu));
        case LoaiThanhPhan::VeXe:
            return unique_ptr<VeXe>(new VeXe(ts.ten, ts.gia, ts.soLieu, ts.ghiChu));
        case LoaiThanhPhan::KhachSan:
            return unique_ptr<KhachSan>(new KhachSan(ts.ten, ts.gia, ts.soLieu, ts.soPhu));
        case LoaiThanhPhan::VeThamQuan:
            return unique_ptr<VeThamQuan>(new VeThamQuan(ts.ten, ts.gia, ts.soLieu, ts.ghiChu));
    }
    throw LoiTour("Loai dich vu khong hop le.");
}

unique_ptr<GoiTour> ThanhPhanFactory::taoGoi(const string& ten) { return unique_ptr<GoiTour>(new GoiTour(ten)); }
