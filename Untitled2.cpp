#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    char name[50];
    char phoneNumber[15];
    char email[50];
} Contact;

Contact contacts[MAX];
int count = 0;

void addContact() {
    if (count >= MAX) {
        printf("Danh ba da day!\n");
        return;
    }

    printf("\n--- Them lien he moi ---\n");

    getchar();

    printf("Nhap ten: ");
    fgets(contacts[count].name, 50, stdin);
    contacts[count].name[strcspn(contacts[count].name, "\n")] = '\0';

    printf("Nhap so dien thoai: ");
    fgets(contacts[count].phoneNumber, 15, stdin);
    contacts[count].phoneNumber[strcspn(contacts[count].phoneNumber, "\n")] = '\0';

    printf("Nhap email: ");
    fgets(contacts[count].email, 50, stdin);
    contacts[count].email[strcspn(contacts[count].email, "\n")] = '\0';

    count++;
    printf("Da them lien he thanh cong!\n");
}

void displayContacts() {
    if (count == 0) {
        printf("Danh ba rong!\n");
        return;
    }

    printf("\n--- Danh sach lien he ---\n");
    for (int i = 0; i < count; i++) {
        printf("Lien he %d:\n", i + 1);
        printf("  Ten: %s\n", contacts[i].name);
        printf("  SDT: %s\n", contacts[i].phoneNumber);
        printf("  Email: %s\n\n", contacts[i].email);
    }
}

void searchContact() {
    if (count == 0) {
        printf("Danh ba rong!\n");
        return;
    }

    char searchName[50];
    getchar();
    printf("Nhap ten can tim: ");
    fgets(searchName, 50, stdin);
    searchName[strcspn(searchName, "\n")] = '\0';

    printf("\n--- Ket qua tim kiem ---\n");
    int found = 0;

    for (int i = 0; i < count; i++) {
        if (strcmp(contacts[i].name, searchName) == 0) {
            printf("Ten: %s\n", contacts[i].name);
            printf("SDT: %s\n", contacts[i].phoneNumber);
            printf("Email: %s\n", contacts[i].email);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Khong tim thay lien he!\n");
    }
}

void deleteContact() {
    if (count == 0) {
        printf("Danh ba rong!\n");
        return;
    }

    char deleteName[50];
    getchar();
    printf("Nhap ten can xoa: ");
    fgets(deleteName, 50, stdin);
    deleteName[strcspn(deleteName, "\n")] = '\0';

    int found = -1;

    for (int i = 0; i < count; i++) {
        if (strcmp(contacts[i].name, deleteName) == 0) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Khong tim thay lien he de xoa!\n");
        return;
    }
    
    for (int i = found; i < count - 1; i++) {
        contacts[i] = contacts[i + 1];
    }

    count--;
    printf("Da xoa thanh cong!\n");
}

int main() {
    int choice;

    do {
        printf("\n======== MENU ========\n");
        printf("1. Them lien he\n");
        printf("2. Hien thi tat ca lien he\n");
        printf("3. Tim kiem theo ten\n");
        printf("4. Xoa lien he theo ten\n");
        printf("5. Thoat\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addContact();
                break;
            case 2:
                displayContacts();
                break;
            case 3:
                searchContact();
                break;
            case 4:
                deleteContact();
                break;
            case 5:
                printf("Thoat chuong trinh!\n");
                break;
            default:
                printf("Lua chon khong hop le!\n");
        }

    } while (choice != 5);

    return 0;
}

