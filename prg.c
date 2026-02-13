#include<stdio.h>
struct student {
    int roll;
    char name[50];
    float marks;
};


struct student s[100];
int count = 0;

void saveToFile();
void loadFromFile();
void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
void deleteStudent();

void saveToFile() {
    FILE *fp;
    fp = fopen("students.dat", "wb");   // open file for writing

    fwrite(&count, sizeof(int), 1, fp);        // save count
    fwrite(s, sizeof(struct student), count, fp); // save array

    fclose(fp);   // close file
}

void loadFromFile() {
    FILE *fp;
    fp = fopen("students.dat", "rb");   // open file for reading

    if (fp == NULL) {
        return;   // file not found (first run)
    }

    fread(&count, sizeof(int), 1, fp);        // read count
    fread(s, sizeof(struct student), count, fp); // read array

    fclose(fp);
}

void addStudent() {
    printf("Enter Roll: ");
    scanf("%d", &s[count].roll);

    printf("Enter Name: ");
    scanf("%s", s[count].name);

    printf("Enter Marks: ");
    scanf("%f", &s[count].marks);

    count++;
    printf("Student added successfully!\n");
}

void displayStudents() {
    int i;
    if (count == 0) {
        printf("No records found!\n");
        return;
    }

    for (i = 0; i < count; i++) {
        printf("\nRoll: %d", s[i].roll);
        printf("\nName: %s", s[i].name);
        printf("\nMarks: %.2f\n", s[i].marks);
    }
}

void searchStudent() {
    int roll, i, found = 0;
    printf("Enter roll to search: ");
    scanf("%d", &roll);

    for (i = 0; i < count; i++) {
        if (s[i].roll == roll) {
            printf("Record Found!\n");
            printf("Name: %s\n", s[i].name);
            printf("Marks: %.2f\n", s[i].marks);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Student not found!\n");
}

void updateStudent() {
    int roll, i;
    printf("Enter roll to update: ");
    scanf("%d", &roll);

    for (i = 0; i < count; i++) {
        if (s[i].roll == roll) {
            printf("Enter new name: ");
            scanf("%s", s[i].name);
            printf("Enter new marks: ");
            scanf("%f", &s[i].marks);
            printf("Record updated!\n");
            return;
        }
    }
    printf("Student not found!\n");
}

void deleteStudent() {
    int roll, i, j;
    printf("Enter roll to delete: ");
    scanf("%d", &roll);

    for (i = 0; i < count; i++) {
        if (s[i].roll == roll) {
            for (j = i; j < count - 1; j++) {
                s[j] = s[j + 1];
            }
            count--;
            printf("Record deleted!\n");
            return;
        }
    }
    printf("Student not found!\n");
}


int main() {
    int choice;
    loadFromFile();
    while (1) {
        printf("\n--- Student Record Management System ---\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Save and Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                saveToFile();
                printf("Exiting program...\n");
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}