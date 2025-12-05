#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STUD_FILE "students.txt"
#define CRE_FILE  "credentials.txt"

char currentUser[50];
char currentRole[20];

/* ---------------- Login ---------------- */

int login() {
    char u[50], p[50], r[20];
    char inUser[50], inPass[50];

    printf("USERNAME: ");
    scanf("%s", inUser);
    printf("PASSWORD: ");
    scanf("%s", inPass);

    FILE *fp = fopen(CRE_FILE, "r");
    if (!fp) return 0;

    while (fscanf(fp, "%s %s %s", u, p, r) == 3) {
        if (strcmp(inUser, u) == 0 && strcmp(inPass, p) == 0) {
            strcpy(currentUser, u);
            strcpy(currentRole, r);
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

/* ---------------- Student Grade ---------------- */

char getGrade(float m) {
    if (m >= 90) return 'A';
    if (m >= 80) return 'B';
    if (m >= 70) return 'C';
    if (m >= 60) return 'D';
    return 'F';
}

/* ---------------- Basic CRUD ---------------- */

void addStudent() {
    int roll;
    char name[50];
    float mark;

    printf("Roll : "); scanf("%d", &roll);
    printf("Name : "); scanf(" %[^\n]", name);
    printf("Mark : "); scanf("%f", &mark);

    FILE *fp = fopen(STUD_FILE, "a");
    fprintf(fp, "%d %s %.2f\n", roll, name, mark);
    fclose(fp);

    printf("Added!\n");
}

void listStudents() {
    FILE *fp = fopen(STUD_FILE, "r");
    if (!fp) return;

    int roll;
    char name[50];
    float mark;

    printf("Roll\tName\tMark\tGrade\n");
    while (fscanf(fp, "%d %s %f", &roll, name, &mark) == 3) {
        printf("%d\t%s\t%.2f\t%c\n", roll, name, mark, getGrade(mark));
    }
    fclose(fp);
}

void searchStudent() {
    int find;
    printf("Enter Roll: ");
    scanf("%d", &find);

    FILE *fp = fopen(STUD_FILE, "r");
    int roll; char name[50]; float mark;

    while (fscanf(fp, "%d %s %f", &roll, name, &mark) == 3) {
        if (roll == find) {
            printf("Found: %d %s %.2f Grade:%c\n", roll, name, mark, getGrade(mark));
            fclose(fp);
            return;
        }
    }
    printf("Not found\n");
    fclose(fp);
}

void deleteStudent() {
    int del;
    printf("Roll to delete: ");
    scanf("%d", &del);

    FILE *fp = fopen(STUD_FILE, "r");
    FILE *tmp = fopen("temp.txt", "w");

    int found = 0, roll; char name[50]; float mark;

    while (fscanf(fp, "%d %s %f", &roll, name, &mark) == 3) {
        if (roll != del) fprintf(tmp, "%d %s %.2f\n", roll, name, mark);
        else found = 1;
    }

    fclose(fp); fclose(tmp);

    remove(STUD_FILE);
    rename("temp.txt", STUD_FILE);

    if (found) printf("Deleted!\n");
    else printf("Roll not found.\n");
}

void editStudent() {
    int edit;
    printf("Roll to update: ");
    scanf("%d", &edit);

    FILE *fp = fopen(STUD_FILE, "r");
    FILE *tmp = fopen("temp.txt", "w");

    int roll; char name[50]; float mark; int found = 0;

    while (fscanf(fp, "%d %s %f", &roll, name, &mark) == 3) {
        if (roll == edit) {
            found = 1;
            printf("New Name: "); scanf(" %[^\n]", name);
            printf("New Mark: "); scanf("%f", &mark);
        }
        fprintf(tmp, "%d %s %.2f\n", roll, name, mark);
    }

    fclose(fp); fclose(tmp);
    remove(STUD_FILE);
    rename("temp.txt", STUD_FILE);

    if (found) printf("Updated!\n");
    else printf("Roll not found.\n");
}

/* --------------- New Features ---------------- */

void showToppers() {
    FILE *fp = fopen(STUD_FILE, "r");
    float max = -1;
    int roll; char name[50]; float mark;

    while (fscanf(fp, "%d %s %f", &roll, name, &mark) == 3)
        if (mark > max) max = mark;
    fclose(fp);

    fp = fopen(STUD_FILE, "r");
    printf("TOPPERS:\n");
    while (fscanf(fp, "%d %s %f", &roll, name, &mark) == 3)
        if (mark == max)
            printf("%d %s %.2f\n", roll, name, mark);
    fclose(fp);
}

void showFailed() {
    FILE *fp = fopen(STUD_FILE, "r");
    int roll; char name[50]; float mark;

    printf("FAILED STUDENTS:\n");
    while (fscanf(fp, "%d %s %f", &roll, name, &mark) == 3)
        if (mark < 40)
            printf("%d %s %.2f\n", roll, name, mark);

    fclose(fp);
}

/* ---------------- Menus ---------------- */

void adminMenu() {
    int c;
    while (1) {
        printf("\nADMIN MENU\n");
        printf("1.Add\n2.List\n3.Search\n4.Edit\n5.Delete\n6.Toppers\n7.Failed\n8.Logout\nChoice: ");
        scanf("%d", &c);

        if (c==1) addStudent();
        else if (c==2) listStudents();
        else if (c==3) searchStudent();
        else if (c==4) editStudent();
        else if (c==5) deleteStudent();
        else if (c==6) showToppers();
        else if (c==7) showFailed();
        else return;
    }
}

void studentMenu() {
    int roll = atoi(currentUser);
    FILE *fp = fopen(STUD_FILE, "r");

    int r; char name[50]; float mark;

    while (fscanf(fp, "%d %s %f", &r, name, &mark) == 3) {
        if (r == roll) {
            printf("\nYour Profile:\n");
            printf("Roll : %d\nName : %s\nMark : %.2f\nGrade: %c\nStatus: %s\n",
                r, name, mark, getGrade(mark), mark >= 40 ? "PASS" : "FAIL");
        }
    }
    fclose(fp);

    printf("\nPress Enter...");
    getchar(); getchar();
}

int main() {
    if (!login()) {
        printf("Invalid login!\n");
        return 0;
    }

    if (strcmp(currentRole,"admin")==0) adminMenu();
    else studentMenu();

    return 0;
}
