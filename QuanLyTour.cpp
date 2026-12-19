#include "QuanLyTour.h"

#include <ctime>

#include "NhapLieu.h"

using namespace std;
using nhap::dinhDangTien;

// hop dong tour 
int HopDongTour::demMa_ = 0;


static string hai(long long v) {
    string r;
    r += static_cast<char>('0' + v / 10);
    r += static_cast<char>('0' + v % 10);
    return r;
}

static string homNay() {
    const long long LECH_GIO = 7 * 3600;
    long long ngay = (static_cast<long long>(time(nullptr)) + LECH_GIO) / 86400; 
    long long z = ngay + 719468;
    long long era = z / 146097;
    long long doe = z - era * 146097;
    long long yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    long long nam = yoe + era * 400;
    long long doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    long long mp = (5 * doy + 2) / 153;
    long long d = doy - (153 * mp + 2) / 5 + 1;
    long long m = mp < 10 ? mp + 3 : mp - 9;
    if (m <= 2) ++nam;
    return hai(d) + "/" + hai(m) + "/" + nhap::soSangChuoi(nam);
}

HopDongTour::HopDongTour(KhachHang khach, const GoiTour& goi, int soKhach)
    : ma_(0), khach_(move(khach)), tenTour_(goi.ten()), soGio_(goi.thoiLuong()),
      gia_(goi.baoGia(soKhach)), 
      ngayLap_(homNay()) {
    ma_ = ++demMa_;  
}

void HopDongTour::in() const {
    cout << "\n=========== HOP DONG TOUR #" << ma_ << " ===========\n"
         << "Ngay lap      : " << ngayLap_ << '\n'
         << "Khach hang    : " << khach_ << '\n'
         << "Tour          : " << tenTour_ << '\n'
         << "Thoi luong    : " << soGio_ << " gio (~" << (soGio_ + 23) / 24 << " ngay)\n"
         << "So khach      : " << gia_.soKhach << '\n'
         << "Gia/khach     : " << dinhDangTien(gia_.giaMotKhach) << '\n'
         << "Tong goc      : " << dinhDangTien(gia_.tongGoc) << '\n'
         << "Giam nhom (" << gia_.phanTramGiam << "%): -" << dinhDangTien(gia_.tienGiam) << '\n'
         << "THANH TIEN    : " << dinhDangTien(gia_.phaiTra) << '\n'
         << "==========================================\n";
}

// quan li tour 
const ThanhPhanTour& QuanLyTour::themGoc(unique_ptr<ThanhPhanTour> p) {
    goc_.push_back(move(p));
    return *goc_.back();
}

void QuanLyTour::inDanhSachGoc() const {
    cout << "Cac thanh phan chua nam trong goi nao:\n";
    for (size_t i = 0; i < goc_.size(); ++i) cout << "  " << i + 1 << ". " << goc_[i]->moTa() << '\n';
}

void QuanLyTour::inTatCaCay() const {
    if (goc_.empty()) throw LoiTour("Chua co dich vu hay goi tour nao.");
    for (const auto& p : goc_) {
        p->inCay();
        cout << '\n';
    }
}

vector<GoiTour*> QuanLyTour::tatCaGoi() {
    vector<GoiTour*> kq;
    for (auto& p : goc_) p->thuThapGoi(kq);  
    return kq;
}

void QuanLyTour::themVaoGoi(size_t viTriGoc, GoiTour& dich) {
    if (viTriGoc >= goc_.size()) throw LoiTour("Vi tri thanh phan khong hop le.");
    dich.them(goc_[viTriGoc]);                      
    goc_.erase(goc_.begin() + static_cast<long>(viTriGoc));  
}

void QuanLyTour::lapHopDong(const KhachHang& khach, const GoiTour& goi, int soKhach) {
    hopDong_.emplace_back(khach, goi, soKhach);
    hopDong_.back().in();
}

long long QuanLyTour::tongDoanhThu() const {
    long long t = 0;
    for (const auto& h : hopDong_) t += h.phaiTra();
    return t;
}

void QuanLyTour::napDuLieuMau() {
    if (daNapMau_) throw LoiTour("Du lieu mau da duoc nap roi.");
    ThongSoDichVu ts;

    ts = {"Ha Noi - Da Nang (khu hoi)", 2400000, 4, 0, "Vietnam Airlines"};
    auto bay = ThanhPhanFactory::taoDichVu(LoaiThanhPhan::VeMayBay, ts);
    ts = {"Khach san Muong Thanh Da Nang", 900000, 3, 4, ""};
    auto ks = ThanhPhanFactory::taoDichVu(LoaiThanhPhan::KhachSan, ts);

    auto baNa = ThanhPhanFactory::taoGoi("Combo Ba Na");
    ts = {"Xe dua don Ba Na", 300000, 2, 0, "Xe 29 cho"};
    unique_ptr<ThanhPhanTour> p = ThanhPhanFactory::taoDichVu(LoaiThanhPhan::VeXe, ts);
    baNa->them(p);
    ts = {"Ve cap treo Ba Na Hills", 900000, 6, 0, "Ba Na Hills"};
    p = ThanhPhanFactory::taoDichVu(LoaiThanhPhan::VeThamQuan, ts);
    baNa->them(p);

    auto hoiAn = ThanhPhanFactory::taoGoi("Combo Hoi An");
    ts = {"Xe dua don Hoi An", 250000, 1, 0, "Xe 16 cho"};
    p = ThanhPhanFactory::taoDichVu(LoaiThanhPhan::VeXe, ts);
    hoiAn->them(p);
    ts = {"Ve pho co Hoi An", 150000, 4, 0, "Pho co Hoi An"};
    p = ThanhPhanFactory::taoDichVu(LoaiThanhPhan::VeThamQuan, ts);
    hoiAn->them(p);

    auto tour = ThanhPhanFactory::taoGoi("Tour Da Nang 4N3D");
    unique_ptr<ThanhPhanTour> q = move(bay);
    tour->them(q);
    q = move(ks);
    tour->them(q);
    q = move(baNa);
    tour->them(q);
    q = move(hoiAn);
    tour->them(q);

    themGoc(move(tour));
    daNapMau_ = true;
}
