#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    int ngay;
    int thang;
    int nam;
} Date;

typedef struct {
    char maDH[20];
    char tenKH[50];
    Date ngayDat;
    float tongTien;
    char trangThai[20];
} DonHang;

DonHang ds[MAX];
int n = 0;

void nhap1DonHang(DonHang *dh) {
    getchar();

    printf("Ma don hang: ");
    fgets(dh->maDH, 20, stdin);
    dh->maDH[strcspn(dh->maDH, "\n")] = '\0';

    printf("Ten khach hang: ");
    fgets(dh->tenKH, 50, stdin);
    dh->tenKH[strcspn(dh->tenKH, "\n")] = '\0';

    printf("Ngay dat (ngay thang nam): ");
    scanf("%d %d %d", &dh->ngayDat.ngay, &dh->ngayDat.thang, &dh->ngayDat.nam);

    printf("Tong tien: ");
    scanf("%f", &dh->tongTien);
    getchar();

    printf("Trang thai (Dang xu ly / Da giao / Huy): ");
    fgets(dh->trangThai, 20, stdin);
    dh->trangThai[strcspn(dh->trangThai, "\n")] = '\0';
}

void hien1DonHang(DonHang dh) {
    printf("Ma DH: %s\n", dh.maDH);
    printf("Ten KH: %s\n", dh.tenKH);
    printf("Ngay dat: %02d/%02d/%04d\n", dh.ngayDat.ngay, dh.ngayDat.thang, dh.ngayDat.nam);
    printf("Tong tien: %.2f\n", dh.tongTien);
    printf("Trang thai: %s\n\n", dh.trangThai);
}

void nhapDS() {
    printf("Nhap so luong don hang: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("\n--- Nhap don hang %d ---\n", i + 1);
        nhap1DonHang(&ds[i]);
    }
}

void hienDS() {
    if (n == 0) {
        printf("Danh sach rong!\n");
        return;
    }

    printf("\n===== DANH SACH DON HANG =====\n");
    for (int i = 0; i < n; i++) {
        hien1DonHang(ds[i]);
    }
}

int timTheoMa(char ma[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(ds[i].maDH, ma) == 0)
            return i;
    }
    return -1;
}

void capNhatTrangThai() {
    char ma[20];
    getchar();
    printf("Nhap ma don hang can cap nhat: ");
    fgets(ma, 20, stdin);
    ma[strcspn(ma, "\n")] = '\0';

    int idx = timTheoMa(ma);

    if (idx == -1) {
        printf("Khong tim thay don hang!\n");
        return;
    }

    printf("Nhap trang thai moi (Dang xu ly / Da giao / Huy): ");
    fgets(ds[idx].trangThai, 20, stdin);
    ds[idx].trangThai[strcspn(ds[idx].trangThai, "\n")] = '\0';

    printf("Da cap nhat thanh cong!\n");
}

void xoaDonHang() {
    char ma[20];
    getchar();
    printf("Nhap ma don hang can xoa: ");
    fgets(ma, 20, stdin);
    ma[strcspn(ma, "\n")] = '\0';

    int idx = timTheoMa(ma);
    if (idx == -1) {
        printf("Khong tim thay don hang!\n");
        return;
    }

    for (int i = idx; i < n - 1; i++) {
        ds[i] = ds[i + 1];
    }

    n--;
    printf("Da xoa don hang!\n");
}

void sapXepTheoTongTien() {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (ds[i].tongTien > ds[j].tongTien) {
                DonHang temp = ds[i];
                ds[i] = ds[j];
                ds[j] = temp;
            }
        }
    }

    printf("Da sap xep theo tong tien (tang dan)!\n");
}

void timKiem() {
    char ma[20];
    getchar();

    printf("Nhap ma don hang can tim: ");
    fgets(ma, 20, stdin);
    ma[strcspn(ma, "\n")] = '\0';

    int idx = timTheoMa(ma);

    if (idx == -1)
        printf("Khong tim thay don hang!\n");
    else
        hien1DonHang(ds[idx]);
}

int main() {
    int choice;

    do {
        printf("\n========== MENU ==========\n");
        printf("1. Nhap thong tin don hang\n");
        printf("2. Hien thi tat ca don hang\n");
        printf("3. Cap nhat trang thai don hang\n");
        printf("4. Xoa don hang theo ma\n");
        printf("5. Sap xep don hang theo tong tien\n");
        printf("6. Tim kiem don hang theo ma\n");
        printf("7. Thoat\n");
        printf("Chon: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: nhapDS(); break;
            case 2: hienDS(); break;
            case 3: capNhatTrangThai(); break;
            case 4: xoaDonHang(); break;
            case 5: sapXepTheoTongTien(); break;
            case 6: timKiem(); break;
            case 7: printf("Thoat chuong trinh!\n"); break;
            default: printf("Lua chon khong hop le!\n");
        }

    } while (choice != 7);

    return 0;
}

