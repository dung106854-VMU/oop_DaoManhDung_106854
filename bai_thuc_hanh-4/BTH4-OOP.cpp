    #include <iostream>
    #include <string>
    #include <iomanip>
    #include <cstdlib>
    #include <ctime>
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
	    virtual phuong_tien* clone() const = 0;
    };

    phuong_tien::phuong_tien() : ma_xe(0), gio_vao(0), tg_do(0), phi_do(0.0) {}

    phuong_tien::phuong_tien(int ma, int gio, int tg)
        : ma_xe(ma), gio_vao(gio), tg_do(tg) ,phi_do(0.0) {}
    phuong_tien::~phuong_tien() {}

    int phuong_tien::lay_ma_xe() const { return ma_xe; }
    double phuong_tien::lay_phi_do()const { return phi_do; }

    class Car final : public phuong_tien {
    public:
        Car(int ma, int gio, int tg) : phuong_tien ( ma, gio, tg) {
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

        phuong_tien* clone() const override {
            return new Car(ma_xe, gio_vao, tg_do);
        }
    };

    class Motorcycle final : public phuong_tien {
    public:
        Motorcycle(int ma, int gio, int tg) : phuong_tien (ma, gio, tg) {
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

        phuong_tien* clone() const override {
            return new Motorcycle(ma_xe, gio_vao, tg_do);
        }
    };

    class Bicycle final : public phuong_tien {
    public:
        Bicycle(int ma, int gio, int tg) : phuong_tien(ma, gio, tg) {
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

        phuong_tien* clone() const override {
            return new Bicycle(ma_xe, gio_vao, tg_do);
        }
    };
    class bai_xe {
    private:
        int ma_bai;
        char kich_thuoc;
        phuong_tien** ds_xe;
        int so_xe;
        int suc_chua()const;

    public:
        bai_xe();
        bai_xe(int ma, char kt);
	    bai_xe(const bai_xe& other);
	    bai_xe& operator=(const bai_xe& other);
        ~bai_xe();

        int lay_ma() const;
        bool them(phuong_tien* v);
        bool xoa(int ma_xe);
        bool chua(int ma_xe) const;
        void hien_thi() const;
        bool co_loai(string loai, int& dem, double& tong) const;
    };
    int bai_xe::suc_chua() const {
        if (kich_thuoc == 'S') return 1;
	    if (kich_thuoc == 'M') return 2;
	    return 3;
    }
    bai_xe::bai_xe() : ma_bai(0), kich_thuoc('S'), so_xe(0) {
	    int cap = suc_chua();
	    ds_xe = new phuong_tien * [cap];
        for(int i = 0; i < cap; i++)
		    ds_xe[i] = nullptr;
    }

    bai_xe::bai_xe(int ma, char kt) : ma_bai(ma), kich_thuoc(kt), so_xe(0) {
        if (kt == 'S' || kt == 'M' || kt == 'L') {
            kich_thuoc = kt;
        }
		    int cap = suc_chua();
		    ds_xe = new phuong_tien * [cap];
            for (int i = 0; i < cap; i++)
                ds_xe[i] = nullptr;
    }
    bai_xe::bai_xe(const bai_xe& other) : ma_bai(other.ma_bai), kich_thuoc(other.kich_thuoc), so_xe(other.so_xe) {
	    int cap = suc_chua();
	    ds_xe = new phuong_tien * [cap];
        for (int i = 0; i < cap; i++) {
            ds_xe[i] = (i < so_xe && other.ds_xe[i] != nullptr)
			    ? other.ds_xe[i]->clone()
			    : nullptr;
        }
    }
    bai_xe& bai_xe::operator=(const bai_xe& other) {
        if (this == &other) return *this;
        int cap_moi = other.suc_chua();
        phuong_tien** mang_moi = new phuong_tien * [cap_moi];
        for (int i = 0; i < cap_moi; i++) {
            mang_moi[i] = (i < other.so_xe && other.ds_xe[i] != nullptr)
                ? other.ds_xe[i]->clone()
                : nullptr;
        }

        for (int i = 0; i < so_xe; i++) {
            delete ds_xe[i];
        }
        delete[] ds_xe;
        ma_bai = other.ma_bai;
        kich_thuoc = other.kich_thuoc;
        so_xe = other.so_xe;
        ds_xe = mang_moi;
        return *this;
    }
    bai_xe::~bai_xe() {
        for (int i = 0; i < so_xe; i++) {
            delete ds_xe[i];
        }
        delete[] ds_xe;
        ds_xe = nullptr;
    }
    int bai_xe::lay_ma() const { return ma_bai; }

    bool bai_xe::them(phuong_tien* v) {
        int cap = suc_chua();
        if (v == nullptr || so_xe >= cap || so_xe >= MAX_VEHICLES) {
            return false;
        }
        ds_xe[so_xe] = v;
        so_xe++;
        return true;
    }

    bool bai_xe::xoa(int ma_xe) {
        for (int i = 0; i < so_xe; i++) {
            if (ds_xe[i]->lay_ma_xe() == ma_xe) {
			    delete ds_xe[i];
                for (int j = i; j < so_xe - 1; j++) {
                    ds_xe[j] = ds_xe[j + 1];
                }
			    ds_xe[so_xe - 1] = nullptr;
                so_xe--;
                return true;
            }
        }
        return false;
    }

    bool bai_xe::chua(int ma_xe) const {
        for (int i = 0; i < so_xe; i++) {
            if (ds_xe[i]->lay_ma_xe() == ma_xe) return true;
        }
        return false;
    }

    void bai_xe::hien_thi() const {
        int cap = suc_chua();
        cout << "Bai " << ma_bai << " [" << kich_thuoc << "] "
            << so_xe << "/" << cap << " xe\n";
        for (int i = 0; i < so_xe; i++) {
            ds_xe[i]->hien_thi();
        }
    }

    bool bai_xe::co_loai(string loai, int& dem, double& tong) const {
        dem = 0; tong = 0;
        for (int i = 0; i < so_xe; i++) {
            if (ds_xe[i]->lay_loai_xe() == loai) {
                ++dem;
                tong += ds_xe[i]->lay_phi_do();
            }
        }
        return dem > 0;
    }

    class SystemInterface {
    private:
        bai_xe ds_bai[MAX_LOTS];
        int so_bai;

    public:
        SystemInterface();
        void runMenu();
        bool trung_ma_bai(int ma) const;
        bool trung_ma_xe(int ma) const;
        int random_ma();
    };

    SystemInterface::SystemInterface() : so_bai(0) {}
    bool SystemInterface::trung_ma_bai(int ma) const {
        for (int i = 0; i < so_bai; i++) {
            if (ds_bai[i].lay_ma() == ma) return true;
        }
        return false;
    }
    bool SystemInterface::trung_ma_xe(int ma) const {
        for (int i = 0; i < so_bai; i++) {
            if (ds_bai[i].chua(ma)) return true;
        }
        return false;
    }
    int SystemInterface::random_ma() {
        return rand() % 9000 + 1000;
    }
    void SystemInterface::runMenu() {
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
            cout << "9. Thoat\n";
            while (true) {
                cout << "Chon: ";
                cin >> chon;
                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Chi duoc nhap so\n";
                }
                else {
                    cin.ignore(1000, '\n');
                    break;
                }
            }
            //các e chuy?n sang l?nh switch cho th?y
            switch (chon) {
            case 1: {
                int ma; char kt;
                if (so_bai >= MAX_LOTS) {
                    cout << "Da dat toi da so luong bai do\n";
                    break;
                }
                while (true) {
                    cout << "Ma bai: ";
                    cin >> ma;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "Chi nhap duoc so\n";
                    }
                    else {
                        cin.ignore(1000, '\n');
                        break;
                    }
                }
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
                ds_bai[so_bai] = bai_xe(ma, kt);
                so_bai++;
                cout << "Da tao bai " << ma << "\n";
                break;
            }
            case 2: {
                int ma, gio, tg; string loai;
                if (so_bai == 0) {
                    cout << "Chua co bai do nao!\n";
                    break;
                }
                while (true) {
                    cout << "Ma xe: ";
                    cin >> ma;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "Chi duoc nhap so\n";
                    }
                    else {
                        cin.ignore(1000, '\n');
                        break;
                    }
                }
                if (trung_ma_xe(ma)) {
                    do {
                        ma = random_ma();
                    } while (trung_ma_xe(ma));
                    cout << "Ma xe bi trung, tu dong tao ma moi: " << ma << "\n";
                }
                cout << "Loai (Car/Motorcycle/Bicycle): "; cin >> loai;
                while (true) {
                    cout << "Gio vao (0-23): ";
                    cin >> gio;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "Chi duoc nhap so\n";
                    }
                    else {
                        cin.ignore(1000, '\n');
                        break;
                    }
                }
                if (gio < 0 || gio > 23) {
                    cout << "Loi sai thoi gian khi xe di vao";
                    break;
                }
                while (true) {
                    cout << "Thoi luong (1-23): ";
                    cin >> tg;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "Chi duoc nhap so\n";
                    }
                    else {
                        cin.ignore(1000, '\n');
                        break;
                    }
                }
                if (tg < 1 || tg > 23) {
                    cout << "Loi sai thoi gian do xe";
                    break;
                }
                phuong_tien* v = nullptr;
                if (loai == "Car")             v = new Car(ma, gio, tg);
                else if (loai == "Motorcycle") v = new Motorcycle(ma, gio, tg);
                else                           v = new Bicycle(ma, gio, tg);

                bool ok = false;
                for (int i = 0; i < so_bai; i++) {
                    if (ds_bai[i].them(v)) {
                        ok = true;
                        break;
                    }
                }
                if (ok) {
                    cout << "Da them xe " << ma << " | Phi: $" << fixed << setprecision(2) << v->lay_phi_do() << "\n";
                }
                else {
                    cout << "Tat ca bai da day!\n";
                    delete v;
                }
                break;
            }
            case 3: {
                int ma;
                while (true) {
                    cout << "Ma bai can xoa: ";
                    cin >> ma;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "Chi duoc nhap so\n";
                    }
                    else {
                        cin.ignore(1000, '\n');
                        break;
                    }
                }
                int so_bai_cu = so_bai;
                for (int i = 0; i < so_bai; i++) {
                    if (ds_bai[i].lay_ma() == ma) {
                        for (int j = i; j < so_bai - 1; j++) {
                            ds_bai[j] = ds_bai[j + 1];
                        }
                        so_bai--;
                        cout << "Da xoa bai " << ma << "\n";
                        break;
                    }
                }
                break;
            }
            case 4: {
                int ma;
                while (true) {
                    cout << "Ma xe can lay ra: ";
                    cin >> ma;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "Chi duoc nhap so\n";
                    }
                    else {
                        cin.ignore(1000, '\n');
                        break;
                    }
                }
                bool ok = false;
                for (int i = 0; i < so_bai; i++) {
                    if (ds_bai[i].xoa(ma)) {
                        ok = true;
                        break;
                    }
                }
                cout << (ok ? "Da lay xe ra\n" : "Khong tim thay xe\n");
                break;
            }
            case 5: {
                for (int i = 0; i < so_bai; i++) {
                    ds_bai[i].hien_thi();
                }
                break;
            }
            case 6: {
                int ma;
                while (true) {
                    cout << "Ma bai: ";
                    cin >> ma;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "Chi duoc nhap so\n";
                    }
                    else {
                        cin.ignore(1000, '\n');
                        break;
                    }
                }
                bool tim_thay = false;
                for (int i = 0; i < so_bai; i++) {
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
                for (int i = 0; i < so_bai; i++) {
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
                    for (int i = 0; i < so_bai; i++) {
                        ds_bai[i].co_loai(loai_arr[t], d, s);
                        dem += d;
                        tong += s;
                    }
                    cout << loai_arr[t] << ": ";
                    if (dem == 0) cout << "khong co xe\n";
                    else cout << dem << " xe | TB: $" << fixed << setprecision(2) << tong / dem << "\n";
                }
                for (int i = 0; i < so_bai; i++) {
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
            case 9:
                cout << "Thoat chuong trinh.\n";
                return;
            default:
                cout << "Lua chon khong hop le! Vui long chon tu 1 den 9.\n";
            }
        }
    }

    int main() {
        srand(time(NULL));
        SystemInterface sys;
        sys.runMenu();
        return 0;
    }