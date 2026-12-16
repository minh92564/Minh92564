#include <iostream>
#include <string>
using namespace std;

class NhanVien {
private:
    string ten;
    string ma;
    double hsl;
    double pc;
public:
    NhanVien();
    virtual void nhap();
    virtual void in();
    virtual double tinhluong();
    virtual ~NhanVien();
};
NhanVien::NhanVien() {
    ten = "";
    ma = "";
    hsl = 0;
    pc = 0;
}
void NhanVien::nhap() {
    cout << "Nhap ten: ";
    getline(cin, ten);
    cout << "Nhap ma: ";
    getline(cin, ma);
    cout << "Nhap he so luong: ";
    cin >> hsl;
    cout << "Nhap phu cap: ";
    cin >> pc;
    cin.ignore(1000, '\n ');
}
double NhanVien::tinhluong() {
    return hsl * 2340 + pc;
}
void NhanVien::in() {
    cout << "Ten: " << ten << endl;
    cout << "Ma: " << ma << endl;
    cout << "He so luong: " << hsl << endl;
    cout << "Phu cap: " << pc << endl;
    cout << "Luong: " << tinhluong() << endl;
}
NhanVien::~NhanVien() {
}
class CanBo : public NhanVien {
private:
    string chucvu;
    double pcchucvu;
public:
    CanBo();
    void nhap();
    void in();
    double tinhluong();
};
CanBo::CanBo() {
    chucvu = "";
    pcchucvu = 0;
}
void CanBo::nhap() {
    NhanVien::nhap();
    cout << "Nhap chuc vu: ";
    getline(cin, chucvu);
    cout << "Nhap phu cap chuc vu: ";
    cin >> pcchucvu;
    cin.ignore(1000, '\n');
double CanBo::tinhluong() {
    return NhanVien::tinhluong() + pcchucvu;
}
void CanBo::in() {
    NhanVien::in();
    cout << "Chuc vu: " << chucvu << endl;
    cout << "Phu cap chuc vu: " << pcchucvu << endl;
    cout << "Luong can bo: " << tinhluong() << endl;
}
int main() {
    NhanVien *a[100];
    int n;
    cout << "Nhap so luong nhan su: ";
    cin >> n;
    cin.ignore(1000, '\n');
    for (int i = 0; i < n; i++) {
        int chon;
        cout << "\n1. Nhan vien";
        cout << "\n2. Can bo";
        cout << "\nChon: ";
        cin >> chon;
        cin.ignore(1000, '\n');
        if (chon == 1) {
            a[i] = new NhanVien;
        }
        else if (chon == 2) {
            a[i] = new CanBo;
        }
        else {
            cout << "Lua chon khong hop le!";
            i--;
            continue;
        }
        a[i]->nhap();
    }
    cout << "\n===== DANH SACH NHAN SU =====\n";
    for (int i = 0; i < n; i++) {
        cout << "\nNhan su thu " << i + 1 << endl;
        a[i]->in();
    }
    for (int i = 0; i < n; i++) {
        delete a[i];
    }
    return 0;
}

