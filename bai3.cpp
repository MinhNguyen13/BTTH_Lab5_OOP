#include <bits/stdc++.h>
using namespace std;

class SinhVien {
protected:
    string maSV, hoTen, diaChi;
    int tongTinChi;
    float diemTB;
public:
    static int tongSV;

    SinhVien() : maSV(""), hoTen(""), diaChi(""), tongTinChi(0), diemTB(0) {
        tongSV++;
    }
    virtual ~SinhVien() { tongSV--; }

    string getter_maSV()  const { return maSV; }
    string getter_hoTen() const { return hoTen; }
    float  getter_diemTB() const { return diemTB; }

    virtual bool xetTotNghiep() const = 0;
    virtual void print(ostream& os) const {
        os << "| " << left
           << setw(10) << maSV
           << "| " << setw(20) << hoTen
           << "| " << setw(20) << diaChi
           << "| " << setw(10) << tongTinChi
           << "| " << setw(8)  << diemTB;
    }

    friend ostream& operator<<(ostream& os, const SinhVien& sv) {
        sv.print(os);
        return os;
    }

    friend istream& operator>>(istream& is, SinhVien& sv) {
        cout << "Ma SV: ";    is >> sv.maSV;
        cout << "Ho Ten: ";   is.ignore(); getline(is, sv.hoTen);
        cout << "Dia chi: ";  getline(is, sv.diaChi);
        cout << "Tong tin chi: "; is >> sv.tongTinChi;
        cout << "Diem TB: ";      is >> sv.diemTB;
        return is;
    }
};
int SinhVien::tongSV = 0;

// ── Cao Đẳng ────────────────────────────────────────────────────
class SinhVienCD : public SinhVien {
private:
    float diemTotNghiep;
public:
    static int tongSV_KhongDat;

    SinhVienCD() : SinhVien(), diemTotNghiep(0) {}

    bool xetTotNghiep() const override {
        return tongTinChi >= 120 && diemTB >= 5 && diemTotNghiep >= 5;
    }

    void print(ostream& os) const override {
        SinhVien::print(os);
        os << "| " << setw(10) << diemTotNghiep << "| [Cao Dang]|";
    }

    friend istream& operator>>(istream& is, SinhVienCD& sv) {
        is >> (SinhVien&)sv;
        cout << "Diem thi tot nghiep: "; is >> sv.diemTotNghiep;
        return is;
    }
};
int SinhVienCD::tongSV_KhongDat = 0;

// ── Đại Học ─────────────────────────────────────────────────────
class SinhVienDH : public SinhVien {
private:
    string tenLuanVan;
    float  diemLuanVan;
public:
    static int tongSV_KhongDat;

    SinhVienDH() : SinhVien(), tenLuanVan(""), diemLuanVan(0) {}

    bool xetTotNghiep() const override {
        return tongTinChi >= 170 && diemTB >= 5 && diemLuanVan >= 5;
    }

    void print(ostream& os) const override {
        SinhVien::print(os);
        os << "| " << setw(20) << tenLuanVan
           << "| " << setw(10) << diemLuanVan << "| [Dai Hoc]|";
    }

    friend istream& operator>>(istream& is, SinhVienDH& sv) {
        is >> (SinhVien&)sv;
        cout << "Ten luan van: "; is.ignore(); getline(is, sv.tenLuanVan);
        cout << "Diem luan van: "; is >> sv.diemLuanVan;
        return is;
    }
};
int SinhVienDH::tongSV_KhongDat = 0;

// ── Header bảng ─────────────────────────────────────────────────
void printHeader() {
    cout << string(105, '-') << "\n";
    cout << "| " << left
         << setw(10) << "Ma SV"
         << "| " << setw(20) << "Ho Ten"
         << "| " << setw(20) << "Dia Chi"
         << "| " << setw(10) << "Tin Chi"
         << "| " << setw(8)  << "Diem TB"
         << "| " << setw(20) << "Luan Van / Diem TN"
         << "| Loai      |\n";
    cout << string(105, '-') << "\n";
}

int main() {
    vector<SinhVien*> sv_lst;

    // ── a. Nhập danh sách ────────────────────────────────────────
    int nCD, nDH;
    cout << "So sinh vien Cao Dang: "; cin >> nCD;
    for (int i = 1; i <= nCD; i++) {
        cout << "\n-- Sinh vien Cao Dang " << i << " --\n";
        SinhVienCD* sv = new SinhVienCD();
        cin >> *sv;
        sv_lst.push_back(sv);
    }

    cout << "\nSo sinh vien Dai Hoc: "; cin >> nDH;
    for (int i = 1; i <= nDH; i++) {
        cout << "\n-- Sinh vien Dai Hoc " << i << " --\n";
        SinhVienDH* sv = new SinhVienDH();
        cin >> *sv;
        sv_lst.push_back(sv);
    }

    // ── b. Xuất danh sách ────────────────────────────────────────
    cout << "\n=== DANH SACH SINH VIEN ===\n";
    printHeader();
    for (auto sv : sv_lst)
        cout << *sv << "\n";

    // ── c. Đủ điều kiện tốt nghiệp ──────────────────────────────
    cout << "\n=== DU DIEU KIEN TOT NGHIEP ===\n";
    printHeader();
    for (auto sv : sv_lst)
        if (sv->xetTotNghiep())
            cout << *sv << "\n";

    // ── d. Không đủ điều kiện ────────────────────────────────────
    cout << "\n=== KHONG DU DIEU KIEN TOT NGHIEP ===\n";
    printHeader();
    for (auto sv : sv_lst)
        if (!sv->xetTotNghiep())
            cout << *sv << "\n";

    // ── e. SV Đại học có điểm TB cao nhất ───────────────────────
    cout << "\n=== SINH VIEN DAI HOC DIEM TB CAO NHAT ===\n";
    SinhVienDH* maxDH = nullptr;
    for (auto sv : sv_lst) {
        if (SinhVienDH* dh = dynamic_cast<SinhVienDH*>(sv)) {
            if (!maxDH || dh->getter_diemTB() > maxDH->getter_diemTB())
                maxDH = dh;
        }
    }
    if (maxDH) { printHeader(); cout << *maxDH << "\n"; }
    else cout << "Khong co sinh vien dai hoc\n";

    // ── f. SV Cao đẳng có điểm TB cao nhất ──────────────────────
    cout << "\n=== SINH VIEN CAO DANG DIEM TB CAO NHAT ===\n";
    SinhVienCD* maxCD = nullptr;
    for (auto sv : sv_lst) {
        if (SinhVienCD* cd = dynamic_cast<SinhVienCD*>(sv)) {
            if (!maxCD || cd->getter_diemTB() > maxCD->getter_diemTB())
                maxCD = cd;
        }
    }
    if (maxCD) { printHeader(); cout << *maxCD << "\n"; }
    else cout << "Khong co sinh vien cao dang\n";

    // ── g. Đếm không đủ điều kiện theo loại ─────────────────────
    cout << "\n=== SO SINH VIEN KHONG DU DIEU KIEN TOT NGHIEP ===\n";
    int demCD = 0, demDH = 0;
    for (auto sv : sv_lst) {
        if (!sv->xetTotNghiep()) {
            if (dynamic_cast<SinhVienCD*>(sv)) demCD++;
            if (dynamic_cast<SinhVienDH*>(sv)) demDH++;
        }
    }
    cout << "Cao Dang: " << demCD << " sinh vien\n";
    cout << "Dai Hoc:  " << demDH << " sinh vien\n";


    return 0;
}
