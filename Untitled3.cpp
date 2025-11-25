#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    int ngay;
    int thang;
    int nam;
} Date;

typedef struct {
    char maSV[20];
    char hoTen[50];
    Date ngaySinh;
    char diaChi[100];
    char dienThoai[15];
} SinhVien;

SinhVien ds[MAX];
int n = 0;

void nhap1SV(SinhVien *sv) {
    getchar();

    printf("Ma sinh vien: ");
    fgets(sv->maSV, 20, stdin);
    sv->maSV[strcspn(sv->maSV, "\n")] = '\0';

    printf("Ho ten: ");
    fgets(sv->hoTen, 50, stdin);
    sv->hoTen[strcspn(sv->hoTen, "\n")] = '\0';

    printf("Ngay sinh (ngay thang nam): ");
    scanf("%d %d %d", &sv->ngaySinh.ngay, &sv->ngaySinh.thang, &sv->ngaySinh.nam);
    getchar();

    printf("Dia chi: ");
    fgets(sv->diaChi, 100, stdin);
    sv->diaChi[strcspn(sv->diaChi, "\n")] = '\0';

    printf("Dien thoai: ");
    fgets(sv->dienThoai, 15, stdin);
    sv->dienThoai[strcspn(sv->dienThoai, "\n")] = '\0';
}

void hien1SV(SinhVien sv) {
    printf("Ma SV: %s\n", sv.maSV);
    printf("Ho ten: %s\n", sv.hoTen);
    printf("Ngay sinh: %02d/%02d/%04d\n", sv.ngaySinh.ngay, sv.ngaySinh.thang, sv.ngaySinh.nam);
    printf("Dia chi: %s\n", sv.diaChi);
    printf("Dien thoai: %s\n\n", sv.dienThoai);
}

void nhapDS() {
    printf("Nhap so luong sinh vien: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("\n--- Nhap sinh vien %d ---\n", i + 1);
        nhap1SV(&ds[i]);
    }
}

void hienDS() {
    if (n == 0) {
        printf("Danh sach rong!\n");
        return;
    }

    printf("\n===== DANH SACH SINH VIEN =====\n");
    for (int i = 0; i < n; i++) {
        printf("Sinh vien %d:\n", i + 1);
        hien1SV(ds[i]);
    }
}

void themSV() {
    if (n >= MAX) {
        printf("Danh sach day!\n");
        return;
    }

    printf("\n--- Them sinh vien ---\n");
    nhap1SV(&ds[n]);
    n++;

    printf("Da them sinh vien thanh cong!\n");
}

int timTheoMa(char ma[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(ds[i].maSV, ma) == 0)
            return i;
    }
    return -1;
}

void xoaSV() {
    char ma[20];
    getchar();
    printf("Nhap ma sinh vien can xoa: ");
    fgets(ma, 20, stdin);
    ma[strcspn(ma, "\n")] = '\0';

    int idx = timTheoMa(ma);
    if (idx == -1) {
        printf("Khong tim thay sinh vien!\n");
        return;
    }

    for (int i = idx; i < n - 1; i++) {
        ds[i] = ds[i + 1];
    }
    n--;

    printf("Da xoa thanh cong!\n");
}

void capNhatSV() {
    char ma[20];
    getchar();
    printf("Nhap ma sinh vien can cap nhat: ");
    fgets(ma, 20, stdin);
    ma[strcspn(ma, "\n")] = '\0';

    int idx = timTheoMa(ma);
    if (idx == -1) {
        printf("Khong tim thay sinh vien!\n");
        return;
    }

    printf("\n--- Nhap thong tin moi ---\n");
    nhap1SV(&ds[idx]);

    printf("Da cap nhat thong tin!\n");
}

void sapXepTheoTen() {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (strcmp(ds[i].hoTen, ds[j].hoTen) > 0) {
                SinhVien temp = ds[i];
                ds[i] = ds[j];
                ds[j] = temp;
            }
        }
    }
    printf("Da sap xep theo ho ten!\n");
}

void timKiemMa() {
    char ma[20];
    getchar();
    printf("Nhap ma sinh vien can tim: ");
    fgets(ma, 20, stdin);
    ma[strcspn(ma, "\n")] = '\0';

    int idx = timTheoMa(ma);
    if (idx == -1)
        printf("Khong tim thay sinh vien!\n");
    else
        hien1SV(ds[idx]);
}

int main() {
    int choice;

    do {
        printf("\n========== MENU ==========\n");
        printf("1. Nhap thong tin sinh vien\n");
        printf("2. Hien thi thong tin sinh vien\n");
        printf("3. Them sinh vien vao cuoi danh sach\n");
        printf("4. Xoa sinh vien theo ma\n");
        printf("5. Cap nhat thong tin sinh vien\n");
        printf("6. Sap xep sinh vien theo ho ten (A-Z)\n");
        printf("7. Tim sinh vien theo ma\n");
        printf("8. Thoat\n");
        printf("Chon: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: nhapDS(); break;
            case 2: hienDS(); break;
            case 3: themSV(); break;
            case 4: xoaSV(); break;
            case 5: capNhatSV(); break;
            case 6: sapXepTheoTen(); break;
            case 7: timKiemMa(); break;
            case 8: printf("Thoat chuong trinh!\n"); break;
            default: printf("Lua chon khong hop le!\n");
        }

    } while (choice != 8);

    return 0;
}

