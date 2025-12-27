#include <iostream>
#include <vector>
#include <string>

using namespace std;

class DoiTuong {
public:
    virtual void nhap() = 0;
    virtual void hienThi() = 0;
    virtual string getMa() = 0;
    virtual string getLoai() = 0;
    virtual ~DoiTuong() {}
};

class LopHoc : public DoiTuong {
private:
    string maLop, tenLop, chuyenNganh, phanLoai;

public:
    void nhap() {
        cout << "Nhap ma lop: "; cin >> maLop;
        cout << "Nhap ten lop: "; cin.ignore(); getline(cin, tenLop);
        cout << "Nhap chuyen nganh: "; getline(cin, chuyenNganh);
        cout << "Phan loai lop (CNTT/Ngoai ngu): "; getline(cin, phanLoai);
    }

    void hienThi() {
        cout << "[LOP] Ma: " << maLop 
             << "\t| Ten: " << tenLop 
             << "\t| Nganh: " << chuyenNganh 
             << "\t| Loai: " << phanLoai << endl;
    }

    string getMa() { return maLop; }
    string getLoai() { return "LopHoc"; }
};

class SinhVien : public DoiTuong {
private:
    string maSV, tenSV, ngaySinh, email, sdt;

public:
    void nhap() {
        cout << "Nhap ma sinh vien: "; cin >> maSV;
        cout << "Nhap ten sinh vien: "; cin.ignore(); getline(cin, tenSV);
        cout << "Nhap ngay sinh (dd/mm/yyyy): "; getline(cin, ngaySinh);
        cout << "Nhap email: "; getline(cin, email);
        cout << "Nhap so dien thoai: "; getline(cin, sdt);
    }

    void hienThi() {
        cout << "[SV ] Ma: " << maSV 
             << "\t| Ten: " << tenSV 
             << "\t| NS: " << ngaySinh 
             << "\t| Email: " << email << endl;
    }

    string getMa() { return maSV; }
    string getLoai() { return "SinhVien"; }
};



class QuanLyRikkei {
private:
    vector<DoiTuong*> danhSach;

public:
    void themMoi(DoiTuong* dt) {
        dt->nhap();
        danhSach.push_back(dt);
        cout << "=> Them moi thanh cong!\n";
    }

    void hienThiDanhSach(string loai) {
        bool timThay = false;
        cout << "\n--- DANH SACH " << (loai == "SinhVien" ? "SINH VIEN" : "LOP HOC") << " ---\n";
        for (size_t i = 0; i < danhSach.size(); ++i) {
            if (danhSach[i]->getLoai() == loai) {
                danhSach[i]->hienThi();
                timThay = true;
            }
        }
        if (!timThay) cout << "(!) Danh sach trong.\n";
    }

    void xoaTheoMa(string loai) {
        string ma;
        cout << "Nhap ma can xoa: "; cin >> ma;
        for (size_t i = 0; i < danhSach.size(); ++i) {
            if (danhSach[i]->getLoai() == loai && danhSach[i]->getMa() == ma) {
                delete danhSach[i];
                danhSach.erase(danhSach.begin() + i);
                cout << "=> Da xoa thanh cong!\n";
                return;
            }
        }
        cout << "(!) Khong tim thay ma.\n";
    }

    void capNhatTheoMa(string loai) {
        string ma;
        cout << "Nhap ma can cap nhat: "; cin >> ma;
        for (size_t i = 0; i < danhSach.size(); ++i) {
            if (danhSach[i]->getLoai() == loai && danhSach[i]->getMa() == ma) {
                cout << "Nhap thong tin moi:\n";
                danhSach[i]->nhap();
                cout << "=> Cap nhat thanh cong!\n";
                return;
            }
        }
        cout << "(!) Khong tim thay ma.\n";
    }

    ~QuanLyRikkei() {
        for (size_t i = 0; i < danhSach.size(); ++i) delete danhSach[i];
    }
};

int main() {
    QuanLyRikkei quanLy;
    int luaChon, sub;

    do {
        cout << "\n========== HE THONG RIKKEI EDU ==========\n";
        cout << "1. Quan ly Lop hoc\n";
        cout << "2. Quan ly Sinh vien\n";
        cout << "0. Thoat\n";
        cout << "Chon: "; cin >> luaChon;

        if (luaChon == 1 || luaChon == 2) {
            string loaiHienTai = (luaChon == 1) ? "LopHoc" : "SinhVien";
            do {
                string tieuDe = (luaChon == 1) ? "LOP HOC" : "SINH VIEN";
                cout << "\n--- QUAN LY " << tieuDe << " ---\n";
                cout << "1. Hien thi danh sach\n2. Them moi\n3. Xoa\n4. Cap nhat\n0. Quay lai\nChon: ";
                cin >> sub;
                switch (sub) {
                    case 1: quanLy.hienThiDanhSach(loaiHienTai); break;
                    case 2: 
                        if (luaChon == 1) quanLy.themMoi(new LopHoc());
                        else quanLy.themMoi(new SinhVien());
                        break;
                    case 3: quanLy.xoaTheoMa(loaiHienTai); break;
                    case 4: quanLy.capNhatTheoMa(loaiHienTai); break;
                }
            } while (sub != 0);
        }
    } while (luaChon != 0);

    return 0;
}
