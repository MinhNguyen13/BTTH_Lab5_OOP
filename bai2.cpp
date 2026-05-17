#include <bits/stdc++.h>
using namespace std;

struct Date {
    int day, month, year;

    // Nhập định dạng dd/mm/yyyy
    friend istream& operator>>(istream& is, Date& date) {
        char c; // ký tự '/' ngăn cách
        is >> date.day >> c >> date.month >> c >> date.year;
        return is;
    }

    // Xuất định dạng dd/mm/yyyy
    friend ostream& operator<<(ostream& os, Date& date) {
        os << date.day << "/" << date.month << "/" << date.year;
        return os;
    }

    // So sánh 2 ngày — dùng để tìm ngày cũ/mới hơn
    friend bool operator<(const Date& d1, const Date& d2) {
        if (d1.year  != d2.year)  return d1.year  < d2.year;
        if (d1.month != d2.month) return d1.month < d2.month;
        return d1.day < d2.day;
    }

    // Chuyển sang string để dùng với setw() khi in bảng
    string toString() const {
        char buf[11];
        sprintf(buf, "%02d/%02d/%04d", day, month, year);
        return string(buf);
    }
};


class GiaoDich {
protected:
    string maGD;
    Date   ngayGD;
    int    donGia, dienTich;
    int    thanhTien;
public:
    // Constructor mặc định — khởi tạo giá trị rỗng/0
    GiaoDich() : maGD(""), ngayGD({1,1,1}),
                 donGia(0), dienTich(0), thanhTien(0) {}

    // Pure virtual — bắt buộc class con phải override
    // Mỗi loại giao dịch có cách tính tiền khác nhau
    virtual int tinhTien() = 0;

    // Virtual destructor — đảm bảo destructor con được gọi đúng
    virtual ~GiaoDich() {}

    // Getter — cho phép truy cập từ bên ngoài (main, dynamic_cast...)
    int  getter_thanhTien() const { return thanhTien; }
    Date getter_ngayGD()    const { return ngayGD; }

    // Nhập thông tin chung: mã, ngày, đơn giá, diện tích
    friend istream& operator>>(istream& is, GiaoDich& gd) {
        cout << "Ma Giao dich: ";   is >> gd.maGD;
        cout << "Ngay GD (dd/mm/yyyy): "; is >> gd.ngayGD;
        cout << "Don gia: ";        is >> gd.donGia;
        cout << "Dien tich: ";      is >> gd.dienTich;
        return is;
    }

    // In 1 dòng bảng — các class con sẽ in thêm cột riêng
    friend ostream& operator<<(ostream& os, const GiaoDich& gd) {
        os << "| " << left
           << setw(12) << gd.maGD
           << "| " << setw(13) << gd.ngayGD.toString()
           << "| " << setw(12) << gd.donGia
           << "| " << setw(10) << gd.dienTich
           << "| " << setw(15) << gd.thanhTien
           << "|";
        return os;
    }
};


class GiaoDichDat : public GiaoDich {
private:
    string loaiDat;
public:
    static int tongGD;  // Đếm tổng số giao dịch đất đang tồn tại

    GiaoDichDat() : GiaoDich(), loaiDat("") { tongGD++; }
    ~GiaoDichDat() { tongGD--; }

    int tinhTien() override {
        thanhTien = dienTich * donGia;
        if (loaiDat == "A")
            thanhTien = (int)(thanhTien * 1.5);
        return thanhTien;
    }

    // Nhập: gọi cha trước, rồi nhập thêm loại đất
    friend istream& operator>>(istream& is, GiaoDichDat& gd) {
        is >> (GiaoDich&)gd;
        cout << "Loai dat: "; is >> gd.loaiDat;
        cout << "----------------------------------------\n";
        return is;
    }
};
int GiaoDichDat::tongGD = 0;


class GiaoDichNha : public GiaoDich {
private:
    string loaiNha;
    string diaChi;
public:
    static int tongGD;

    GiaoDichNha() : GiaoDich(), loaiNha(""), diaChi("") { tongGD++; }
    ~GiaoDichNha() { tongGD--; }

    int tinhTien() override {
        thanhTien = donGia * dienTich;
        if (loaiNha == "thuong")
            thanhTien = (int)(thanhTien * 0.9);
        return thanhTien;
    }

    // Nhập: gọi cha → loại nhà → địa chỉ (getline vì có khoảng trắng)
    friend istream& operator>>(istream& is, GiaoDichNha& gd) {
        is >> (GiaoDich&)gd;
        cout << "Loai nha: ";  is >> gd.loaiNha;
        cout << "Dia chi: ";   is.ignore(); getline(is, gd.diaChi);
        cout << "----------------------------------------\n";
        return is;
    }
};
int GiaoDichNha::tongGD = 0;


class GiaoDichCanHo : public GiaoDich {
private:
    string maCan;
    int    viTriTang;
public:
    static int tongGD;

    GiaoDichCanHo() : GiaoDich(), maCan(""), viTriTang(0) { tongGD++; }
    ~GiaoDichCanHo() { tongGD--; }

    int tinhTien() override {
        thanhTien = donGia * dienTich;
        if (viTriTang == 1)
            thanhTien *= 2;
        else if (viTriTang >= 15)
            thanhTien = (int)(thanhTien * 1.2);
        return thanhTien;
    }

    // Nhập: gọi cha → mã căn (getline) → vị trí tầng
    friend istream& operator>>(istream& is, GiaoDichCanHo& gd) {
        is >> (GiaoDich&)gd;
        cout << "Ma can: ";     is.ignore(); getline(is, gd.maCan);
        cout << "Vi tri tang: "; is >> gd.viTriTang;
        cout << "----------------------------------------\n";
        return is;
    }
};
int GiaoDichCanHo::tongGD = 0;

int main() {
    vector<GiaoDich*> gd_lst; // Danh sách chứa pointer đến mọi loại GD

    // ── Nhập giao dịch Đất ──────────────────────────────
    int nDat;
    cout << "So luong giao dich Dat: "; cin >> nDat;
    for (int i = 1; i <= nDat; i++) {
        cout << "\nGiao dich Dat " << i << ":\n";
        GiaoDichDat* gd = new GiaoDichDat();
        cin >> *gd;
        gd->tinhTien();     // tính và lưu thành tiền vào thanhTien
        gd_lst.push_back(gd);
    }

    // ── Nhập giao dịch Nhà ──────────────────────────────
    int nNha;
    cout << "\nSo luong giao dich Nha: "; cin >> nNha;
    for (int i = 1; i <= nNha; i++) {
        cout << "\nGiao dich Nha " << i << ":\n";
        GiaoDichNha* gd = new GiaoDichNha();
        cin >> *gd;
        gd->tinhTien();
        gd_lst.push_back(gd);
    }

    // ── Nhập giao dịch Căn hộ ───────────────────────────
    int nCanHo;
    cout << "\nSo luong giao dich Can ho: "; cin >> nCanHo;
    for (int i = 1; i <= nCanHo; i++) {
        cout << "\nGiao dich Can ho " << i << ":\n";
        GiaoDichCanHo* gd = new GiaoDichCanHo();
        cin >> *gd;
        gd->tinhTien();
        gd_lst.push_back(gd);
    }

    // ── 1. Tổng số lượng từng loại ──────────────────────
    // tongGD là static — tự động tăng/giảm theo constructor/destructor
    cout << "\n=== TONG SO LUONG TUNG LOAI ===\n";
    cout << "Giao dich Dat:    " << GiaoDichDat::tongGD   << "\n";
    cout << "Giao dich Nha:    " << GiaoDichNha::tongGD   << "\n";
    cout << "Giao dich Can ho: " << GiaoDichCanHo::tongGD << "\n";

    // ── 2. Trung bình thành tiền Căn hộ ─────────────────
    // Dùng dynamic_cast để lọc ra đúng GiaoDichCanHo từ vector cha
    cout << "\n=== TRUNG BINH THANH TIEN CAN HO ===\n";
    long long tongCanHo = 0;
    int demCanHo = 0;
    for (auto gd : gd_lst) {
        if (GiaoDichCanHo* ch = dynamic_cast<GiaoDichCanHo*>(gd)) {
            tongCanHo += ch->getter_thanhTien();
            demCanHo++;
        }
    }
    if (demCanHo > 0)
        cout << "Trung binh: " << tongCanHo / demCanHo << "\n";
    else
        cout << "Khong co giao dich can ho\n";

    // ── 3. Nhà phố có trị giá cao nhất ──────────────────
    // Duyệt qua list, dynamic_cast lọc GiaoDichNha, so sánh thanhTien
    cout << "\n=== NHA PHO CO TRI GIA CAO NHAT ===\n";
    GiaoDichNha* maxNha = nullptr;
    for (auto gd : gd_lst) {
        if (GiaoDichNha* nha = dynamic_cast<GiaoDichNha*>(gd)) {
            if (!maxNha || nha->getter_thanhTien() > maxNha->getter_thanhTien())
                maxNha = nha;
        }
    }
    if (maxNha) cout << *maxNha << "\n";
    else        cout << "Khong co giao dich nha pho\n";

    // ── 4. Giao dịch tháng 12/2024 ──────────────────────
    // getter_ngayGD() trả về Date → kiểm tra month và year
    cout << "\n=== GIAO DICH THANG 12/2024 ===\n";
    bool found = false;
    for (auto gd : gd_lst) {
        Date ng = gd->getter_ngayGD();
        if (ng.month == 12 && ng.year == 2024) {
            cout << *gd << "\n";
            found = true;
        }
    }
    if (!found) cout << "Khong co giao dich nao\n";

    return 0;
}
