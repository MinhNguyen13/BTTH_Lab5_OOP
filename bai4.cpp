#include<bits/stdc++.h>
using namespace std;


class NhanVien {
protected:
    string maNV, hoTen, sdt, email;
    int    tuoi;
    long   luongCB, luong;
public:
    static int tongSoNV;

    NhanVien() : maNV(""), hoTen(""), sdt(""), email(""),
                 tuoi(0), luongCB(0), luong(0) { tongSoNV++; }
    virtual ~NhanVien() { tongSoNV--; }

    // Getter
    string getter_maNV()   const { return maNV; }
    string getter_hoTen()  const { return hoTen; }
    long   getter_luong()  const { return luong; }

    // Pure virtual  mỗi loại NV tính lương riêng
    virtual long tinhLuong() = 0;

    // Nhập thông tin chung
    friend istream& operator>>(istream& is, NhanVien& nv) {
        cout << "Ma NV: ";       is >> nv.maNV;
        cout << "Ho Ten: ";      is.ignore(); getline(is, nv.hoTen);
        cout << "Tuoi: ";        is >> nv.tuoi;
        cout << "So DT: ";       is >> nv.sdt;
        cout << "Email: ";       is >> nv.email;
        cout << "Luong CB: ";    is >> nv.luongCB;
        return is;
    }

    // In thông tin chung dùng os thay cout để hỗ trợ virtual print
    virtual void print(ostream& os) const {
        os << "| " << left
           << setw(8)  << maNV
           << "| " << setw(20) << hoTen
           << "| " << setw(5)  << tuoi
           << "| " << setw(13) << sdt
           << "| " << setw(20) << email
           << "| " << setw(12) << luongCB
           << "| " << setw(12) << luong;
    }

    // operator<< gọi print() → đa hình hoạt động với pointer
    friend ostream& operator<<(ostream& os, const NhanVien& nv) {
        nv.print(os);
        return os;
    }
};
int NhanVien::tongSoNV = 0;


class LapTrinhVien : public NhanVien {
private:
    int soGioOT;
public:
    static int tongSo;

    LapTrinhVien() : NhanVien(), soGioOT(0) { tongSo++; }
    ~LapTrinhVien() { tongSo--; }

    long tinhLuong() override {
        luong = luongCB + soGioOT * 200000L;
        return luong;
    }


    friend istream& operator>>(istream& is, LapTrinhVien& nv) {
        is >> (NhanVien&)nv;
        cout << "So gio OT: "; is >> nv.soGioOT;
        return is;
    }


    void print(ostream& os) const override {
        NhanVien::print(os);
        os << "| " << setw(8) << soGioOT << "| [LTV]|";
    }
};
int LapTrinhVien::tongSo = 0;

class KiemChungVien : public NhanVien {
private:
    int soLoi;
public:
    static int tongSo;

    KiemChungVien() : NhanVien(), soLoi(0) { tongSo++; }
    ~KiemChungVien() { tongSo--; }

    long tinhLuong() override {
        luong = luongCB + soLoi * 50000L;
        return luong;
    }

    friend istream& operator>>(istream& is, KiemChungVien& nv) {
        is >> (NhanVien&)nv;
        cout << "So loi phat hien: "; is >> nv.soLoi;
        return is;
    }

    void print(ostream& os) const override {
        NhanVien::print(os);
        os << "| " << setw(8) << soLoi << "| [KCV]|";
    }
};
int KiemChungVien::tongSo = 0;


void printHeader() {
    cout << string(120, '-') << "\n";
    cout << "| " << left
         << setw(8)  << "Ma NV"
         << "| " << setw(20) << "Ho Ten"
         << "| " << setw(5)  << "Tuoi"
         << "| " << setw(13) << "So DT"
         << "| " << setw(20) << "Email"
         << "| " << setw(12) << "Luong CB"
         << "| " << setw(12) << "Luong"
         << "| " << setw(8)  << "OT/Loi"
         << "| Loai  |\n";
    cout << string(120, '-') << "\n";
}

int main() {
    vector<NhanVien*> nv_lst;

    // ── a. Nhập danh sách ────────────────────────────────
    int nLTV;
    cout << "So lap trinh vien: "; cin >> nLTV;
    for (int i = 1; i <= nLTV; i++) {
        cout << "\n-- Lap trinh vien " << i << " --\n";
        LapTrinhVien* nv = new LapTrinhVien();
        cin >> *nv;
        nv->tinhLuong();
        nv_lst.push_back(nv);
    }

    int nKCV;
    cout << "\nSo kiem chung vien: "; cin >> nKCV;
    for (int i = 1; i <= nKCV; i++) {
        cout << "\n-- Kiem chung vien " << i << " --\n";
        KiemChungVien* nv = new KiemChungVien();
        cin >> *nv;
        nv->tinhLuong();
        nv_lst.push_back(nv);
    }

    // ── b. Xuất danh sách ────────────────────────────────
    cout << "\n=== DANH SACH NHAN VIEN ===\n";
    printHeader();
    for (auto nv : nv_lst)
        cout << *nv << "\n";

    // ── Tính lương trung bình ────────────────────────────
    long tongLuong = 0;
    for (auto nv : nv_lst)
        tongLuong += nv->getter_luong();
    double luongTB = (double)tongLuong / nv_lst.size();
    cout << "\nLuong trung binh: " << luongTB << "\n";

    // ── c. NV có lương thấp hơn trung bình ───────────────
    cout << "\n=== LUONG THAP HON TRUNG BINH ===\n";
    printHeader();
    for (auto nv : nv_lst)
        if (nv->getter_luong() < luongTB)
            cout << *nv << "\n";

    // ── d. NV lương cao nhất ─────────────────────────────
    // Dùng max_element với lambda so sánh getter_luong()
    cout << "\n=== NHAN VIEN LUONG CAO NHAT ===\n";
    auto maxNV = *max_element(nv_lst.begin(), nv_lst.end(),
        [](NhanVien* a, NhanVien* b){
            return a->getter_luong() < b->getter_luong();
        });
    printHeader();
    cout << *maxNV << "\n";

    // ── e. NV lương thấp nhất ────────────────────────────
    cout << "\n=== NHAN VIEN LUONG THAP NHAT ===\n";
    auto minNV = *min_element(nv_lst.begin(), nv_lst.end(),
        [](NhanVien* a, NhanVien* b){
            return a->getter_luong() < b->getter_luong();
        });
    printHeader();
    cout << *minNV << "\n";

    // ── f. Lập trình viên lương cao nhất ─────────────────
    // dynamic_cast lọc ra đúng LapTrinhVien từ vector cha
    cout << "\n=== LAP TRINH VIEN LUONG CAO NHAT ===\n";
    LapTrinhVien* maxLTV = nullptr;
    for (auto nv : nv_lst) {
        if (LapTrinhVien* ltv = dynamic_cast<LapTrinhVien*>(nv)) {
            if (!maxLTV || ltv->getter_luong() > maxLTV->getter_luong())
                maxLTV = ltv;
        }
    }
    if (maxLTV) { printHeader(); cout << *maxLTV << "\n"; }
    else cout << "Khong co lap trinh vien\n";

    // ── g. Kiểm chứng viên lương thấp nhất ───────────────
    cout << "\n=== KIEM CHUNG VIEN LUONG THAP NHAT ===\n";
    KiemChungVien* minKCV = nullptr;
    for (auto nv : nv_lst) {
        if (KiemChungVien* kcv = dynamic_cast<KiemChungVien*>(nv)) {
            if (!minKCV || kcv->getter_luong() < minKCV->getter_luong())
                minKCV = kcv;
        }
    }
    if (minKCV) { printHeader(); cout << *minKCV << "\n"; }
    else cout << "Khong co kiem chung vien\n";


    return 0;
}
