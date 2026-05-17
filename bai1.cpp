#include<bits/stdc++.h>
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

    // So sánh 2 ngày ngày nhỏ hơn = sinh trước = lớn tuổi hơn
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


class NhanVien {
protected:
    string hoTen;
    Date   ngaySinh;
    int    luong;
public:
    // Đếm tổng số nhân viên đang tồn tại
    // Tự động tăng/giảm qua constructor/destructor
    static int tongSoNV;

    NhanVien() : hoTen(""), ngaySinh({1,1,2000}), luong(0) { tongSoNV++; }

    virtual ~NhanVien() { tongSoNV--; }

    // Getter truy cập thuộc tính protected từ bên ngoài
    string getter_hoTen()    const { return hoTen; }
    Date   getter_ngaySinh() const { return ngaySinh; }
    int    getter_luong()    const { return luong; }

    // Pure virtual mỗi loại NV tính lương theo cách riêng
    virtual int tinhLuong() = 0;

    // In 1 dòng bảng — căn cột bằng setw
    friend ostream& operator<<(ostream& os, NhanVien& nv) {
        os << "| " << left
           << setw(20) << nv.hoTen
           << "| " << setw(13) << nv.ngaySinh.toString()
           << "| " << setw(12) << nv.luong
           << "|";
        return os;
    }
};
int NhanVien::tongSoNV = 0; // Định nghĩa static bên ngoài class


class NhanVienSX : public NhanVien {
private:
    int luongCanBan;
    int soSanPham;
public:
    int tinhLuong() override {
        luong = luongCanBan + soSanPham * 5000;
        return luong;
    }

    friend istream& operator>>(istream& is, NhanVienSX& nv) {
        cout << "Ho Ten: ";
        is.ignore(); getline(is, nv.hoTen);
        cout << "Ngay sinh (dd/mm/yyyy): "; is >> nv.ngaySinh;
        cout << "Luong can ban: ";           is >> nv.luongCanBan;
        cout << "So san pham: ";             is >> nv.soSanPham;
        return is;
    }
};


class NhanVienVP : public NhanVien {
private:
    int soNgayLam;
public:
    int tinhLuong() override {
        luong = soNgayLam * 100000;
        return luong;
    }

    // Nhập: tương tự NhanVienSX — getline cho họ tên
    friend istream& operator>>(istream& is, NhanVienVP& nv) {
        cout << "Ho Ten: ";
        is.ignore(); getline(is, nv.hoTen);
        cout << "Ngay sinh (dd/mm/yyyy): "; is >> nv.ngaySinh;
        cout << "So ngay lam viec: ";        is >> nv.soNgayLam;
        return is;
    }
};



void printHeader() {
    cout << "| " << left
         << setw(20) << "Ho Ten"    << "| "
         << setw(13) << "Ngay Sinh" << "| "
         << setw(12) << "Luong"     << "|\n";
    cout << string(52, '-') << "\n";
}


int main() {
    vector<NhanVien*> nv_lst; // Danh sách pointer — hỗ trợ đa hình

    // ── Nhập nhân viên văn phòng ────────────────────────
    int nVP;
    cout << "Nhap so nhan vien van phong: "; cin >> nVP;
    for (int i = 1; i <= nVP; i++) {
        cout << "\nNhan vien Van phong " << i << ":\n";
        NhanVienVP* nv = new NhanVienVP();
        cin >> *nv;
        nv->tinhLuong();  // tính và lưu lương vào thuộc tính luong
        nv_lst.push_back(nv);
    }

    // ── Nhập nhân viên sản xuất ─────────────────────────
    int nSX;
    cout << "\nNhap so nhan vien san xuat: "; cin >> nSX;
    for (int i = 1; i <= nSX; i++) {
        cout << "\nNhan vien San xuat " << i << ":\n";
        NhanVienSX* nv = new NhanVienSX();
        cin >> *nv;
        nv->tinhLuong();
        nv_lst.push_back(nv);
    }

    // ── In danh sách toàn bộ nhân viên ──────────────────
    cout << "\n=== DANH SACH NHAN VIEN ===\n";
    printHeader();
    for (auto nv : nv_lst)
        cout << *nv << "\n";

    // ── Tính tổng lương ─────────────────────────────────
    int sumSalary = 0;
    for (int i = 0; i < (int)nv_lst.size(); i++)
        sumSalary += nv_lst[i]->getter_luong();

    // ── Tìm lương thấp nhất và lớn tuổi nhất ────────────
    // Khởi tạo id = 0 (lấy phần tử đầu làm mốc so sánh)
    // Vòng lặp bắt đầu từ i=1 để so sánh với mốc
    int id_lowest = 0, id_oldest = 0;
    for (int i = 1; i < (int)nv_lst.size(); i++) {

        if (nv_lst[i]->getter_luong() < nv_lst[id_lowest]->getter_luong())
            id_lowest = i;

        if (nv_lst[i]->getter_ngaySinh() < nv_lst[id_oldest]->getter_ngaySinh())
            id_oldest = i;
    }

    // ── Xuất kết quả ────────────────────────────────────
    cout << "\nTong luong: " << sumSalary << "\n";

    cout << "\nNhan vien luong thap nhat:\n";
    printHeader();
    cout << *nv_lst[id_lowest] << "\n";

    cout << "\nNhan vien lon tuoi nhat:\n";
    printHeader();
    cout << *nv_lst[id_oldest] << "\n";



    return 0;
}
