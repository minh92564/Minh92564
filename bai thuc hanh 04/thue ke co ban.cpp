#include <iostream>
#include <string>
using namespace std;

class KH {
private:
    string hoten;
    int sdt;
    string diachi;
public:
    KH();
    KH(string ht, int sdt1, string dc);
    virtual void nhap();
    virtual void in();
    virtual ~KH();
};
KH::KH() {
}
KH::KH(string ht, int sdt1, string dc) {
    hoten = ht;
    sdt = sdt1;
    diachi = dc;
}
void KH::nhap() {
    cout << "Nhap ho ten KH: ";
    getline(cin, hoten);
    cout << "Nhap SDT: ";
    cin >> sdt;
    cin.ignore(1000, '\n');
    cout << "Nhap dia chi: ";
    getline(cin, diachi);
}
void KH::in() {
    cout << "Ho ten: " << hoten << endl;
    cout << "SDT: " << sdt << endl;
    cout << "Dia chi: " << diachi << endl;
}
KH::~KH() {
	hoten = "";
    sdt = 0;
    diachi = "";
}
class ChuCH : public KH {
private:
    string tencuahang;
    string MST;

public:
    ChuCH();
    ChuCH(string ht, int sdt1, string dc, string tenCH, string mst);
    void nhap();
    void in();
};
ChuCH::ChuCH() {
    tencuahang = "";
    MST = "";
}
ChuCH::ChuCH(string ht, int sdt1, string dc, string tenCH, string mst) : KH(ht, sdt1, dc) {
    tencuahang = tenCH;
    MST = mst;
}
void ChuCH::nhap() {
    KH::nhap();
    cout << "Nhap ten cua hang: ";
    getline(cin, tencuahang);
    cout << "Nhap ma so thue: ";
    getline(cin, MST);
}
void ChuCH::in() {
    KH::in();
    cout << "Ten cua hang: " << tencuahang << endl;
    cout << "Ma so thue: " << MST << endl;
}
int main() {
//	KH kh;
//	ChuCh ch;
//	kh.nhap();
//	kh.in();
//	ch.nhap();
//	ch.in();
    KH *a[100];
    //    a = new KH;   
//    a->nhap();    
//    a->in();
//    delete a;
//
//    a = new ChuCH;
//    a->nhap();
//    a->in();
//    delete a;
    int n;
    cout<<"SL: ";
	cin >> n;
	for(int i=0;i<n;i++){
		int chon;
		cout<<"Tao KH hay ChuCH";
		cout<<"\nChon 1 or 2 "<<endl;
		cin>> chon;
		cin.ignore(1000, '\n');
		if (chon == 1) {
            a[i] = new KH;
        }
        else if (chon == 2) {
            a[i] = new ChuCH;
        }
        else {
            cout << "Loi";
            i--;
            continue;
        }
        a[i]->nhap();
	}
	for (int i = 0; i < n; i++) {
        cout << "\n Doi tuong thu " << i + 1 << endl;
        a[i]->in();
    }
    for (int i = 0; i < n; i++) {
        delete a[i];
    }
    return 0;
}

