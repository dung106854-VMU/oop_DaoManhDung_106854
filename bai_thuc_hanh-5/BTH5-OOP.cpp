#include <iostream>
#include <string>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <memory>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <utility>
using namespace std;

const int MAX_VEHICLES = 3;
const int MAX_LOTS = 10;

class phuong_tien {
protected:
    int ma_xe;
    string loai_xe;
    int gio_vao;
    int tg_do;
    double phi_do;

    double tinh_phi_theo_gia(double gia) {
        bool cao_diem = (gio_vao >= 6 && gio_vao <= 9) || (gio_vao >= 15 && gio_vao <= 18);
        double tong = 0;
        for (int h = 0; h < tg_do; ++h) {
            if (h < 2) tong += gia * (cao_diem ? 1.30 : 0.95);
            else       tong += gia * 0.90;
        }
        return tong;
    }

public:
    phuong_tien();
    phuong_tien(int ma, int gio, int tg);
    virtual ~phuong_tien();

    int lay_ma_xe() const;
    virtual string lay_loai_xe() const = 0;
    double lay_phi_do() const;
    virtual double tinh_phi() = 0;
    virtual void hien_thi() const = 0;
    virtual string toFileFormat() const = 0;
};

phuong_tien::phuong_tien() : ma_xe(0), gio_vao(0), tg_do(0), phi_do(0.0) {}

phuong_tien::phuong_tien(int ma, int gio, int tg)
    : ma_xe(ma), gio_vao(gio), tg_do(tg), phi_do(0.0) {
}
phuong_tien::~phuong_tien() {}

int phuong_tien::lay_ma_xe() const { return ma_xe; }
double phuong_tien::lay_phi_do() const { return phi_do; }

class Car final : public phuong_tien {
private:
    int so_cho;
public:
    Car(int ma, int gio, int tg, int sc) : phuong_tien(ma, gio, tg), so_cho(sc) {
        tinh_phi();
    }
    ~Car() override {}

    string lay_loai_xe() const override { return "Car"; }

    double tinh_phi() override {
        double gia = 6.0;
        bool cao_diem = (gio_vao >= 6 && gio_vao <= 9) || (gio_vao >= 15 && gio_vao <= 18);
        double tong = 0.0;
        for (int h = 0; h < tg_do; ++h) {
            if (h < 2) tong += gia * (cao_diem ? 1.30 : 0.95);
            else       tong += gia * 0.90;
        }
        phi_do = tong;
        return phi_do;
    }

    void hien_thi() const override {
        cout << "  ID: " << ma_xe << " | Car"
            << " | " << gio_vao << "h | " << tg_do << "h"
            << " | Phi: $" << fixed << setprecision(2) << lay_phi_do() << "\n";
    }

    string toFileFormat() const override {
        return "CAR " + to_string(ma_xe) + " " + to_string(gio_vao)
            + " " + to_string(tg_do) + " " + to_string(so_cho);
    }
};

class Motorcycle final : public phuong_tien {
private:
    int dung_tich;
public:
    Motorcycle(int ma, int gio, int tg, int dt) : phuong_tien(ma, gio, tg), dung_tich(dt) {
        tinh_phi();
    }
    ~Motorcycle() override {}

    string lay_loai_xe() const override { return "Motorcycle"; }

    double tinh_phi() override {
        double gia = 4.0;
        bool cao_diem = (gio_vao >= 6 && gio_vao <= 9) || (gio_vao >= 15 && gio_vao <= 18);
        double tong = 0.0;
        for (int h = 0; h < tg_do; ++h) {
            if (h < 2) tong += gia * (cao_diem ? 1.30 : 0.95);
            else       tong += gia * 0.90;
        }
        phi_do = tong;
        return phi_do;
    }

    void hien_thi() const override {
        cout << "  ID: " << ma_xe << " | Motorcycle"
            << " | " << gio_vao << "h | " << tg_do << "h"
            << " | Phi: $" << fixed << setprecision(2) << lay_phi_do() << "\n";
    }

    string toFileFormat() const override {
        return "MOTORCYCLE " + to_string(ma_xe) + " " + to_string(gio_vao)
            + " " + to_string(tg_do) + " " + to_string(dung_tich);
    }
};

class Bicycle final : public phuong_tien {
private:
    bool xe_dien;
public:
    Bicycle(int ma, int gio, int tg, bool xd) : phuong_tien(ma, gio, tg), xe_dien(xd) {
        tinh_phi();
    }
    ~Bicycle() override {}

    string lay_loai_xe() const override { return "Bicycle"; }

    double tinh_phi() override {
        double gia = 2.0;
        bool cao_diem = (gio_vao >= 6 && gio_vao <= 9) || (gio_vao >= 15 && gio_vao <= 18);
        double tong = 0.0;
        for (int h = 0; h < tg_do; ++h) {
            if (h < 2) tong += gia * (cao_diem ? 1.30 : 0.95);
            else       tong += gia * 0.90;
        }
        phi_do = tong;
        return phi_do;
    }

    void hien_thi() const override {
        cout << "  ID: " << ma_xe << " | Bicycle"
            << " | " << gio_vao << "h | " << tg_do << "h"
            << " | Phi: $" << fixed << setprecision(2) << lay_phi_do() << "\n";
    }

    string toFileFormat() const override {
        return "BICYCLE " + to_string(ma_xe) + " " + to_string(gio_vao)
            + " " + to_string(tg_do) + " " + (xe_dien ? "1" : "0");
    }
};

class bai_xe {
private:
    int ma_bai;
    char kich_thuoc;
    int capacity;
    vector<unique_ptr<phuong_tien>> ds_xe;
    int suc_chua() const;

public:
    bai_xe();
    bai_xe(int ma, char kt);

    int lay_ma() const;
    char lay_kich_thuoc() const;
    int lay_capacity() const;
    bool them(unique_ptr<phuong_tien> v);
    bool xoa(int ma_xe);
    bool chua(int ma_xe) const;
    void hien_thi() const;
    bool co_loai(string loai, int& dem, double& tong) const;
    const vector<unique_ptr<phuong_tien>>& lay_ds_xe() const;
};

int bai_xe::suc_chua() const {
    if (kich_thuoc == 'S') return 1;
    if (kich_thuoc == 'M') return 2;
    return 3;
}

bai_xe::bai_xe() : ma_bai(0), kich_thuoc('S'), capacity(1) {}

bai_xe::bai_xe(int ma, char kt) : ma_bai(ma), kich_thuoc(kt) {
    if (kt == 'S' || kt == 'M' || kt == 'L') {
        kich_thuoc = kt;
    }
    capacity = suc_chua();
}

int bai_xe::lay_ma() const { return ma_bai; }
char bai_xe::lay_kich_thuoc() const { return kich_thuoc; }
int bai_xe::lay_capacity() const { return capacity; }

bool bai_xe::them(unique_ptr<phuong_tien> v) {
    int cap = suc_chua();
    if (!v || (int)ds_xe.size() >= cap || (int)ds_xe.size() >= MAX_VEHICLES) {
        return false;
    }
    ds_xe.push_back(move(v));
    return true;
}

bool bai_xe::xoa(int ma_xe) {
    for (int i = 0; i < (int)ds_xe.size(); i++) {
        if (ds_xe[i]->lay_ma_xe() == ma_xe) {
            ds_xe.erase(ds_xe.begin() + i);
            return true;
        }
    }
    return false;
}

bool bai_xe::chua(int ma_xe) const {
    for (int i = 0; i < (int)ds_xe.size(); i++) {
        if (ds_xe[i]->lay_ma_xe() == ma_xe) return true;
    }
    return false;
}

void bai_xe::hien_thi() const {
    int cap = suc_chua();
    cout << "Bai " << ma_bai << " [" << kich_thuoc << "] "
        << ds_xe.size() << "/" << cap << " xe\n";
    for (int i = 0; i < (int)ds_xe.size(); i++) {
        ds_xe[i]->hien_thi();
    }
}

bool bai_xe::co_loai(string loai, int& dem, double& tong) const {
    dem = 0; tong = 0;
    for (int i = 0; i < (int)ds_xe.size(); i++) {
        if (ds_xe[i]->lay_loai_xe() == loai) {
            ++dem;
            tong += ds_xe[i]->lay_phi_do();
        }
    }
    return dem > 0;
}

const vector<unique_ptr<phuong_tien>>& bai_xe::lay_ds_xe() const {
    return ds_xe;
}

class SystemInterface {
private:
    vector<bai_xe> ds_bai;

public:
    SystemInterface();
    void loadFromFile(const string& filename);
    void saveToFile(const string& filename) const;
    void runMenu();
    bool trung_ma_bai(int ma) const;
    bool trung_ma_xe(int ma) const;
    int random_ma();
};

SystemInterface::SystemInterface() {}

bool SystemInterface::trung_ma_bai(int ma) const {
    for (int i = 0; i < (int)ds_bai.size(); i++) {
        if (ds_bai[i].lay_ma() == ma) return true;
    }
    return false;
}

bool SystemInterface::trung_ma_xe(int ma) const {
    for (int i = 0; i < (int)ds_bai.size(); i++) {
        if (ds_bai[i].chua(ma)) return true;
    }
    return false;
}

int SystemInterface::random_ma() {
    return rand() % 9000 + 1000;
}

void SystemInterface::loadFromFile(const string& filename) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        throw runtime_error("Khong the mo tep " + filename + "!");
    }

    vector<bai_xe> ds_tam;
    string dong;
    while (getline(fin, dong)) {
        istringstream iss(dong);
        string tag;
        if (!(iss >> tag)) continue;

        if (tag == "PARKING_LOT") {
            int ma;
            char kt;
            if (!(iss >> ma >> kt)) {
                throw runtime_error("Sai dinh dang du lieu PARKING_LOT trong tep!");
            }
            ds_tam.push_back(bai_xe(ma, kt));
        }
        else if (tag == "CAR" || tag == "MOTORCYCLE" || tag == "BICYCLE") {
            if (ds_tam.empty()) {
                throw runtime_error("Du lieu xe khong co bai do trong tep!");
            }
            int ma, gio, tg;
            if (!(iss >> ma >> gio >> tg)) {
                throw runtime_error("Sai dinh dang du lieu xe trong tep!");
            }
            if (gio < 0 || gio > 23) {
                throw invalid_argument("Gio vao bai khong hop le!");
            }
            if (tag == "CAR") {
                int so_cho;
                if (!(iss >> so_cho)) {
                    throw runtime_error("Sai dinh dang du lieu CAR trong tep!");
                }
                ds_tam.back().them(make_unique<Car>(ma, gio, tg, so_cho));
            }
            else if (tag == "MOTORCYCLE") {
                int dung_tich;
                if (!(iss >> dung_tich)) {
                    throw runtime_error("Sai dinh dang du lieu MOTORCYCLE trong tep!");
                }
                ds_tam.back().them(make_unique<Motorcycle>(ma, gio, tg, dung_tich));
            }
            else {
                int dien;
                if (!(iss >> dien)) {
                    throw runtime_error("Sai dinh dang du lieu BICYCLE trong tep!");
                }
                ds_tam.back().them(make_unique<Bicycle>(ma, gio, tg, dien != 0));
            }
        }
        else {
            throw runtime_error("Dinh dang du lieu trong tep khong hop le!");
        }
    }

    ds_bai = move(ds_tam);
    fin.close();
}

void SystemInterface::saveToFile(const string& filename) const {
    ofstream fout(filename);
    if (!fout.is_open()) {
        throw runtime_error("Khong the mo tep " + filename + "!");
    }

    for (int i = 0; i < (int)ds_bai.size(); i++) {
        fout << "PARKING_LOT " << ds_bai[i].lay_ma() << " " << ds_bai[i].lay_kich_thuoc() << "\n";
        const auto& ds_xe = ds_bai[i].lay_ds_xe();
        for (int j = 0; j < (int)ds_xe.size(); j++) {
            fout << ds_xe[j]->toFileFormat() << "\n";
        }
    }

    fout.close();
}

void SystemInterface::runMenu() {
    try {
        loadFromFile("ParkingLotInfo.txt");
    }
    catch (const exception& e) {
        cout << "[LOI HE THONG]: " << e.what() << "\n";
    }

    int chon;
    while (true) {
        cout << "\n===== QUAN LY BAI DO XE =====\n";
        cout << "1. Tao bai do\n";
        cout << "2. Them xe\n";
        cout << "3. Xoa bai do\n";
        cout << "4. Lay xe ra\n";
        cout << "5. Hien thi tat ca bai do\n";
        cout << "6. Hien thi xe theo bai\n";
        cout << "7. Liet ke xe theo loai\n";
        cout << "8. Bao cao phi trung binh\n";
        cout << "9. Doc du lieu tu tep\n";
        cout << "10. Xuat du lieu ra tep & Thoat\n";
        try {
            cout << "Chon: ";
            cin >> chon;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                throw invalid_argument("Chi duoc nhap so");
            }
            cin.ignore(1000, '\n');

            //các e chuy?n sang l?nh switch cho th?y
            switch (chon) {
            case 1: {
                int ma; char kt;
                cout << "Ma bai: ";
                cin >> ma;
                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    throw invalid_argument("Chi nhap duoc so");
                }
                cin.ignore(1000, '\n');
                if (trung_ma_bai(ma)) {
                    do {
                        ma = random_ma();
                    } while (trung_ma_bai(ma));
                    cout << "Ma bai bi trung, tu dong tao ma moi: " << ma << "\n";
                }
                cout << "Kich thuoc (S/M/L): "; cin >> kt;
                if (kt != 'S' && kt != 'M' && kt != 'L') {
                    cout << "Loi ky tu";
                    break;
                }
                ds_bai.push_back(bai_xe(ma, kt));
                cout << "Da tao bai " << ma << "\n";
                break;
            }
            case 2: {
                int ma, gio, tg; string loai;
                if (ds_bai.empty()) {
                    cout << "Chua co bai do nao!\n";
                    break;
                }
                cout << "Ma xe: ";
                cin >> ma;
                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    throw invalid_argument("Chi duoc nhap so");
                }
                cin.ignore(1000, '\n');
                if (trung_ma_xe(ma)) {
                    do {
                        ma = random_ma();
                    } while (trung_ma_xe(ma));
                    cout << "Ma xe bi trung, tu dong tao ma moi: " << ma << "\n";
                }
                cout << "Loai (Car/Motorcycle/Bicycle): "; cin >> loai;
                cout << "Gio vao (0-23): ";
                cin >> gio;
                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    throw invalid_argument("Chi duoc nhap so");
                }
                cin.ignore(1000, '\n');
                if (gio < 0 || gio > 23) {
                    throw invalid_argument("Gio vao bai khong hop le!");
                }
                cout << "Thoi luong (1-23): ";
                cin >> tg;
                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    throw invalid_argument("Chi duoc nhap so");
                }
                cin.ignore(1000, '\n');
                if (tg < 1 || tg > 23) {
                    cout << "Loi sai thoi gian do xe";
                    break;
                }

                unique_ptr<phuong_tien> v;
                if (loai == "Car") {
                    int so_cho;
                    cout << "So cho ngoi: ";
                    cin >> so_cho;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        throw invalid_argument("Chi duoc nhap so");
                    }
                    cin.ignore(1000, '\n');
                    v = make_unique<Car>(ma, gio, tg, so_cho);
                }
                else if (loai == "Motorcycle") {
                    int dung_tich;
                    cout << "Dung tich xi-lanh (cc): ";
                    cin >> dung_tich;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        throw invalid_argument("Chi duoc nhap so");
                    }
                    cin.ignore(1000, '\n');
                    v = make_unique<Motorcycle>(ma, gio, tg, dung_tich);
                }
                else {
                    int dien;
                    cout << "Xe dap dien (1: Co, 0: Khong): ";
                    cin >> dien;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        throw invalid_argument("Chi duoc nhap so");
                    }
                    cin.ignore(1000, '\n');
                    v = make_unique<Bicycle>(ma, gio, tg, dien != 0);
                }

                double phi = v->lay_phi_do();
                bool ok = false;
                for (int i = 0; i < (int)ds_bai.size(); i++) {
                    if ((int)ds_bai[i].lay_ds_xe().size() < ds_bai[i].lay_capacity()) {
                        if (ds_bai[i].them(move(v))) {
                            ok = true;
                            break;
                        }
                    }
                }
                if (ok) {
                    cout << "Da them xe " << ma << " | Phi: $" << fixed << setprecision(2) << phi << "\n";
                }
                else {
                    cout << "Tat ca bai da day!\n";
                }
                break;
            }
            case 3: {
                int ma;
                cout << "Ma bai can xoa: ";
                cin >> ma;
                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    throw invalid_argument("Chi duoc nhap so");
                }
                cin.ignore(1000, '\n');
                int so_bai_cu = (int)ds_bai.size();
                for (int i = 0; i < (int)ds_bai.size(); i++) {
                    if (ds_bai[i].lay_ma() == ma) {
                        ds_bai.erase(ds_bai.begin() + i);
                        cout << "Da xoa bai " << ma << "\n";
                        break;
                    }
                }
                break;
            }
            case 4: {
                int ma;
                cout << "Ma xe can lay ra: ";
                cin >> ma;
                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    throw invalid_argument("Chi duoc nhap so");
                }
                cin.ignore(1000, '\n');
                bool ok = false;
                for (int i = 0; i < (int)ds_bai.size(); i++) {
                    if (ds_bai[i].xoa(ma)) {
                        ok = true;
                        break;
                    }
                }
                cout << (ok ? "Da lay xe ra\n" : "Khong tim thay xe\n");
                break;
            }
            case 5: {
                for (int i = 0; i < (int)ds_bai.size(); i++) {
                    ds_bai[i].hien_thi();
                }
                break;
            }
            case 6: {
                int ma;
                cout << "Ma bai: ";
                cin >> ma;
                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    throw invalid_argument("Chi duoc nhap so");
                }
                cin.ignore(1000, '\n');
                bool tim_thay = false;
                for (int i = 0; i < (int)ds_bai.size(); i++) {
                    if (ds_bai[i].lay_ma() == ma) {
                        ds_bai[i].hien_thi();
                        tim_thay = true;
                        break;
                    }
                }
                break;
            }
            case 7: {
                string loai;
                cout << "Loai xe: "; cin >> loai;
                int dem, tong_xe = 0; double tong;
                for (int i = 0; i < (int)ds_bai.size(); i++) {
                    if (ds_bai[i].co_loai(loai, dem, tong)) {
                        ds_bai[i].hien_thi();
                        tong_xe += dem;
                    }
                }
                break;
            }
            case 8: {
                string loai_arr[3] = { "Car", "Motorcycle", "Bicycle" };
                for (int t = 0; t < 3; t++) {
                    int dem = 0; double tong = 0;
                    int d; double s;
                    for (int i = 0; i < (int)ds_bai.size(); i++) {
                        ds_bai[i].co_loai(loai_arr[t], d, s);
                        dem += d;
                        tong += s;
                    }
                    cout << loai_arr[t] << ": ";
                    if (dem == 0) cout << "khong co xe\n";
                    else cout << dem << " xe | TB: $" << fixed << setprecision(2) << tong / dem << "\n";
                }
                for (int i = 0; i < (int)ds_bai.size(); i++) {
                    cout << "Bai " << ds_bai[i].lay_ma() << ":\n";
                    for (int t = 0; t < 3; ++t) {
                        int d = 0; double s = 0;
                        ds_bai[i].co_loai(loai_arr[t], d, s);
                        cout << "  " << loai_arr[t] << ": ";
                        if (d == 0) cout << "khong co xe\n";
                        else cout << d << " xe | TB: $" << fixed << setprecision(2) << s / d << "\n";
                    }
                }
                break;
            }
            case 9: {
                loadFromFile("ParkingLotInfo.txt");
                cout << "Da doc du lieu tu tep ParkingLotInfo.txt\n";
                break;
            }
            case 10: {
                saveToFile("ParkingLotInfo.txt");
                cout << "Da luu du lieu ra tep ParkingLotInfo.txt. Thoat chuong trinh.\n";
                return;
            }
            default:
                cout << "Lua chon khong hop le! Vui long chon tu 1 den 10.\n";
            }
        }
        catch (const exception& e) {
            cout << "[LOI HE THONG]: " << e.what() << "\n";
        }
    }
}

int main() {
    srand(time(NULL));
    SystemInterface sys;
    sys.runMenu();
    return 0;
}