#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

// =========================
// CẤU TRÚC DỮ LIỆU SINH VIÊN
// =========================
typedef struct {
    char id[10];
    char name[50];
    char gender[10];
    int age;
    float gpa;
} Student;

Student list[MAX];
int n = 0; // số lượng sinh viên hiện có

// =========================
// KHAI BÁO HÀM
// =========================
void menu();
void inputStudent();
void displayStudents();
void editStudent();
void deleteStudent();
void searchStudent();
void sortStudents();
void saveToFile();
void loadFromFile();

// =========================
// HÀM CHÍNH
// =========================
int main() {
    int choice;
    loadFromFile(); // đọc dữ liệu từ file (nếu có)

    do {
        menu();
        printf("Nhap lua chon: ");
        scanf("%d", &choice);
        getchar(); // xoá ký tự '\n' còn lại

        switch (choice) {
            case 1: inputStudent(); break;
            case 2: displayStudents(); break;
            case 3: editStudent(); break;
            case 4: deleteStudent(); break;
            case 5: searchStudent(); break;
            case 6: sortStudents(); break;
            case 7: saveToFile(); break;
            case 0: 
                printf("Dang thoat chuong trinh...\n");
                saveToFile();
                break;
            default: printf("Lua chon khong hop le!\n");
        }
    } while (choice != 0);

    return 0;
}

// =========================
// HIỂN THỊ MENU
// =========================
void menu() {
    printf("\n========== QUAN LY SINH VIEN ==========\n");
    printf("1. Nhap danh sach sinh vien\n");
    printf("2. Hien thi danh sach\n");
    printf("3. Sua thong tin sinh vien\n");
    printf("4. Xoa sinh vien\n");
    printf("5. Tim kiem sinh vien\n");
    printf("6. Sap xep theo GPA giam dan\n");
    printf("7. Luu danh sach vao file\n");
    printf("0. Thoat chuong trinh\n");
    printf("=======================================\n");
}

// =========================
// NHẬP DANH SÁCH SINH VIÊN
// =========================
void inputStudent() {
    int m;
    printf("Nhap so luong sinh vien muon them: ");
    scanf("%d", &m);
    getchar();

    for (int i = 0; i < m; i++) {
        printf("\n--- Sinh vien thu %d ---\n", i + 1);
        printf("Ma sinh vien: "); fgets(list[n].id, sizeof(list[n].id), stdin);
        list[n].id[strcspn(list[n].id, "\n")] = 0;

        printf("Ho ten: "); fgets(list[n].name, sizeof(list[n].name), stdin);
        list[n].name[strcspn(list[n].name, "\n")] = 0;

        printf("Gioi tinh: "); fgets(list[n].gender, sizeof(list[n].gender), stdin);
        list[n].gender[strcspn(list[n].gender, "\n")] = 0;

        printf("Tuoi: "); scanf("%d", &list[n].age);
        printf("GPA: "); scanf("%f", &list[n].gpa);
        getchar();
        n++;
    }
    printf("\n✅ Da them %d sinh vien thanh cong!\n", m);
}

// =========================
// HIỂN THỊ DANH SÁCH
// =========================
void displayStudents() {
    if (n == 0) {
        printf("Danh sach rong!\n");
        return;
    }

    printf("\n%-10s %-25s %-10s %-5s %-5s\n", "MaSV", "HoTen", "GioiTinh", "Tuoi", "GPA");
    printf("---------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-10s %-25s %-10s %-5d %-5.2f\n", list[i].id, list[i].name, list[i].gender, list[i].age, list[i].gpa);
    }
}

// =========================
// SỬA THÔNG TIN SINH VIÊN
// =========================
void editStudent() {
    char id[10];
    printf("Nhap ma sinh vien can sua: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    for (int i = 0; i < n; i++) {
        if (strcmp(list[i].id, id) == 0) {
            printf("Nhap thong tin moi cho sinh vien %s:\n", id);
            printf("Ho ten moi: "); fgets(list[i].name, sizeof(list[i].name), stdin);
            list[i].name[strcspn(list[i].name, "\n")] = 0;
            printf("Gioi tinh moi: "); fgets(list[i].gender, sizeof(list[i].gender), stdin);
            list[i].gender[strcspn(list[i].gender, "\n")] = 0;
            printf("Tuoi moi: "); scanf("%d", &list[i].age);
            printf("GPA moi: "); scanf("%f", &list[i].gpa);
            getchar();
            printf("✅ Da cap nhat thong tin thanh cong!\n");
            return;
        }
    }
    printf("❌ Khong tim thay sinh vien co ma %s!\n", id);
}

// =========================
// XÓA SINH VIÊN
// =========================
void deleteStudent() {
    char id[10];
    printf("Nhap ma sinh vien can xoa: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    for (int i = 0; i < n; i++) {
        if (strcmp(list[i].id, id) == 0) {
            for (int j = i; j < n - 1; j++) {
                list[j] = list[j + 1];
            }
            n--;
            printf("✅ Da xoa sinh vien co ma %s!\n", id);
            return;
        }
    }
    printf("❌ Khong tim thay sinh vien!\n");
}

// =========================
// TÌM KIẾM SINH VIÊN
// =========================
void searchStudent() {
    char keyword[50];
    printf("Nhap ten sinh vien can tim: ");
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = 0;

    printf("\nKet qua tim kiem:\n");
    printf("%-10s %-25s %-10s %-5s %-5s\n", "MaSV", "HoTen", "GioiTinh", "Tuoi", "GPA");
    printf("---------------------------------------------------------------\n");
    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strstr(list[i].name, keyword)) {
            printf("%-10s %-25s %-10s %-5d %-5.2f\n", list[i].id, list[i].name, list[i].gender, list[i].age, list[i].gpa);
            found = 1;
        }
    }
    if (!found) printf("❌ Khong tim thay sinh vien nao!\n");
}

// =========================
// SẮP XẾP THEO GPA GIẢM DẦN
// =========================
void sortStudents() {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (list[i].gpa < list[j].gpa) {
                Student temp = list[i];
                list[i] = list[j];
                list[j] = temp;
            }
        }
    }
    printf("✅ Da sap xep sinh vien theo GPA giam dan!\n");
}

// =========================
// LƯU DỮ LIỆU VÀO FILE
// =========================
void saveToFile() {
    FILE *f = fopen("sinhvien.txt", "w");
    if (f == NULL) {
        printf("❌ Khong the mo file de ghi!\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        fprintf(f, "%s,%s,%s,%d,%.2f\n", list[i].id, list[i].name, list[i].gender, list[i].age, list[i].gpa);
    }

    fclose(f);
    printf("💾 Da luu danh sach vao file sinhvien.txt!\n");
}

// =========================
// ĐỌC DỮ LIỆU TỪ FILE
// =========================
void loadFromFile() {
    FILE *f = fopen("sinhvien.txt", "r");
    if (f == NULL) return; // nếu chưa có file thì bỏ qua

    while (fscanf(f, "%[^,],%[^,],%[^,],%d,%f\n",
                  list[n].id, list[n].name, list[n].gender, &list[n].age, &list[n].gpa) == 5) {
        n++;
    }
    fclose(f);
}
