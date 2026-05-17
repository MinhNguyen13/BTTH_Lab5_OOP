#include<bits/stdc++.h>
using namespace std;



class KhachHang {
protected:
    string ten;
    int    soLuong;
    double donGia;
    double soTienPhaiTra;
public:
    KhachHang() : ten(""), soLuong(0), donGia(0), soTienPhaiTra(0) {}
    virtual ~KhachHang() {}

    string getter_ten()           const { return ten; }
    double getter_soTienPhaiTra() const { return soTienPhaiTra; }

    virtual double tinhTien() = 0;


    virtual void nhap() {
        cin.ignore();
        getline(cin, ten);
        cin>> soLuong >> donGia;
    }
};


//  LOẠI A — Khách hàng bình thường
class KhachHangA : public KhachHang {
public:
    double tinhTien() override {
        soTienPhaiTra = soLuong * donGia * 1.1;
        return soTienPhaiTra;
    }

    void nhap() override {
        KhachHang::nhap(); // ten, soLuong, donGia
    }
};


//  LOẠI B — Khách hàng thân thiết
class KhachHangB : public KhachHang {
private:
    int soNamThanThiet;
public:
    KhachHangB() : KhachHang(), soNamThanThiet(0) {}

    double tinhTien() override {
        double km = min(soNamThanThiet * 0.05, 0.5);
        soTienPhaiTra = soLuong * donGia * (1.0 - km) * 1.1;
        return soTienPhaiTra;
    }

    // Nhập thêm số năm thân thiết
    void nhap() override {
        KhachHang::nhap();
        cin >> soNamThanThiet;
    }
};

//  LOẠI C — Khách hàng đặc biệt
class KhachHangC : public KhachHang {
public:
    double tinhTien() override {
        soTienPhaiTra = soLuong * donGia * 0.5 * 1.1;
        return soTienPhaiTra;
    }

    void nhap() override {
        KhachHang::nhap();
    }
};

int main() {
    // Đọc file
    //freopen("XYZ.INP", "r", stdin);
    //freopen("XYZ.OUT", "w", stdout);

    // ── Đọc số lượng từng loại
    int x, y, z;
    cin >> x >> y >> z;

    vector<KhachHang*> kh_lst;

    // ── Đọc x khách hàng loại A
    for (int i = 0; i < x; i++) {
        KhachHangA* kh = new KhachHangA();
        kh->nhap();
        kh->tinhTien();
        kh_lst.push_back(kh);
    }

    // ── Đọc y khách hàng loại B
    for (int i = 0; i < y; i++) {
        KhachHangB* kh = new KhachHangB();
        kh->nhap();
        kh->tinhTien();
        kh_lst.push_back(kh);
    }

    // ── Đọc z khách hàng loại C
    for (int i = 0; i < z; i++) {
        KhachHangC* kh = new KhachHangC();
        kh->nhap();
        kh->tinhTien();
        kh_lst.push_back(kh);
    }

    cout << x << " " << y << " " << z << "\n";

    double tongTien = 0;
    for (auto kh : kh_lst) {
        cout << fixed << setprecision(2)
             << kh->getter_ten() << " "
             << kh->getter_soTienPhaiTra() << "\n";
        tongTien += kh->getter_soTienPhaiTra();
    }

    // Dòng cuối: tổng tiền công ty thu
    cout << fixed << setprecision(2) << tongTien << "\n";


    return 0;
}
