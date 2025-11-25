#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    char name[50];
    int age;
    float grade;
} Student;

Student students[MAX];
int count = 0;

void inputStudent() {
    if (count >= MAX) {
        printf("Danh sach da day!\n");
        return;
    }

    printf("\n--- Nhap thong tin hoc sinh ---\n");

    printf("Nhap ten: ");
    getchar();
    fgets(students[count].name, 50, stdin);
    students[count].name[strcspn(students[count].name, "\n")] = '\0';

    printf("Nhap tuoi: ");
    scanf("%d", &students[count].age);

    printf("Nhap diem: ");
    scanf("%f", &students[count].grade);

    count++;
    printf("Da them hoc sinh thanh cong!\n");
}

void displayStudents() {
    if (count == 0) {
        printf("Danh sach rong!\n");
        return;
    }

    printf("\n--- Danh sach hoc sinh ---\n");
    for (int i = 0; i < count; i++) {
        printf("Hoc sinh %d:\n", i + 1);
        printf("  Ten: %s\n", students[i].name);
        printf("  Tuoi: %d\n", students[i].age);
        printf("  Diem: %.2f\n", students[i].grade);
    }
}

void calculateAverage() {
    if (count == 0) {
        printf("Chua co du lieu!\n");
        return;
    }

    float sum = 0;
    for (int i = 0; i < count; i++) {
        sum += students[i].grade;
    }

    printf("Diem trung binh cua %d hoc sinh: %.2f\n", count, sum / count);
}

int main() {
    int choice;

    do {
        printf("\n======== MENU ========\n");
        printf("1. Nhap thong tin hoc sinh\n");
        printf("2. Hien thi danh sach hoc sinh\n");
        printf("3. Tinh diem trung binh\n");
        printf("4. Thoat\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                inputStudent();
                break;
            case 2:
                displayStudents();
                break;
            case 3:
                calculateAverage();
                break;
            case 4:
                printf("Thoat chuong trinh!\n");
                break;
            default:
                printf("Lua chon khong hop le!\n");
        }

    } while (choice != 4);

    return 0;
}

