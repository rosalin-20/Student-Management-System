#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DATA_FILE "students.dat"
#define TEMP_FILE "temp.dat"

typedef struct {
    int roll;
    char name[50];
    int age;
    float marks;
} Student;

static void clearInput(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

static int readInt(const char *prompt) {
    int value, result;
    printf("%s", prompt);
    result = scanf("%d", &value);
    clearInput();
    if (result != 1) {
        printf("Invalid input. Please enter a whole number.\n");
        return -1;
    }
    return value;
}

static float readFloat(const char *prompt) {
    float value;
    int result;
    printf("%s", prompt);
    result = scanf("%f", &value);
    clearInput();
    if (result != 1) {
        printf("Invalid input. Please enter a number.\n");
        return -1.0f;
    }
    return value;
}

static void readName(char name[], size_t size) {
    printf("Enter student name: ");
    if (fgets(name, (int)size, stdin) == NULL) {
        name[0] = '\0';
        return;
    }
    name[strcspn(name, "\n")] = '\0';
}

static int findStudent(int roll, Student *foundStudent) {
    FILE *file = fopen(DATA_FILE, "rb");
    Student student;

    if (file == NULL) return 0;

    while (fread(&student, sizeof(Student), 1, file) == 1) {
        if (student.roll == roll) {
            if (foundStudent != NULL) *foundStudent = student;
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    return 0;
}

static void addStudent(void) {
    Student student;
    FILE *file;

    printf("\n--- ADD STUDENT ---\n");
    student.roll = readInt("Roll number: ");
    if (student.roll <= 0) {
        printf("Roll number must be a positive integer.\n");
        return;
    }

    if (findStudent(student.roll, NULL)) {
        printf("That roll number already exists.\n");
        return;
    }

    readName(student.name, sizeof(student.name));
    if (student.name[0] == '\0') {
        printf("Name cannot be empty.\n");
        return;
    }

    student.age = readInt("Age: ");
    if (student.age < 1 || student.age > 120) {
        printf("Please enter an age between 1 and 120.\n");
        return;
    }

    student.marks = readFloat("Marks (0-100): ");
    if (student.marks < 0.0f || student.marks > 100.0f) {
        printf("Marks must be between 0 and 100.\n");
        return;
    }

    file = fopen(DATA_FILE, "ab");
    if (file == NULL) {
        printf("Could not open the data file.\n");
        return;
    }

    if (fwrite(&student, sizeof(Student), 1, file) != 1) {
        printf("Could not save the student record.\n");
        fclose(file);
        return;
    }

    fclose(file);
    printf("Student added successfully.\n");
}

static void displayStudents(void) {
    FILE *file = fopen(DATA_FILE, "rb");
    Student student;
    int count = 0;

    printf("\n--- ALL STUDENTS ---\n");
    if (file == NULL) {
        printf("No student records yet. Add a student first.\n");
        return;
    }

    printf("%-10s %-25s %-8s %-10s\n", "Roll No.", "Name", "Age", "Marks");
    printf("-----------------------------------------------------------\n");

    while (fread(&student, sizeof(Student), 1, file) == 1) {
        printf("%-10d %-25.25s %-8d %-10.2f\n",
               student.roll, student.name, student.age, student.marks);
        count++;
    }

    fclose(file);
    printf("\nTotal students: %d\n", count);
}

static void searchStudent(void) {
    int roll = readInt("\nEnter roll number to search: ");
    Student student;

    if (roll <= 0) {
        printf("Invalid roll number.\n");
        return;
    }

    if (findStudent(roll, &student)) {
        printf("\nStudent found!\n");
        printf("Roll number : %d\n", student.roll);
        printf("Name        : %s\n", student.name);
        printf("Age         : %d\n", student.age);
        printf("Marks       : %.2f\n", student.marks);
    } else {
        printf("No student found with roll number %d.\n", roll);
    }
}

static void updateStudent(void) {
    FILE *file = fopen(DATA_FILE, "rb+");
    Student student;
    int roll, found = 0;

    printf("\n--- UPDATE STUDENT ---\n");
    roll = readInt("Enter roll number to update: ");
    if (roll <= 0) {
        printf("Invalid roll number.\n");
        if (file != NULL) fclose(file);
        return;
    }

    if (file == NULL) {
        printf("No student records yet.\n");
        return;
    }

    while (fread(&student, sizeof(Student), 1, file) == 1) {
        if (student.roll == roll) {
            char newName[50];
            int newAge;
            float newMarks;

            printf("Current name: %s\n", student.name);
            readName(newName, sizeof(newName));
            newAge = readInt("New age: ");
            newMarks = readFloat("New marks (0-100): ");

            if (newName[0] == '\0' || newAge < 1 || newAge > 120 ||
                newMarks < 0.0f || newMarks > 100.0f) {
                printf("Invalid details. Record was not changed.\n");
                fclose(file);
                return;
            }

            strcpy(student.name, newName);
            student.age = newAge;
            student.marks = newMarks;

            if (fseek(file, -(long)sizeof(Student), SEEK_CUR) != 0 ||
                fwrite(&student, sizeof(Student), 1, file) != 1) {
                printf("Could not update the record.\n");
                fclose(file);
                return;
            }

            found = 1;
            break;
        }
    }

    fclose(file);
    printf(found ? "Student updated successfully.\n" : "Student not found.\n");
}

static void deleteStudent(void) {
    FILE *file = fopen(DATA_FILE, "rb");
    FILE *temp;
    Student student;
    int roll, found = 0;

    printf("\n--- DELETE STUDENT ---\n");
    roll = readInt("Enter roll number to delete: ");
    if (roll <= 0) {
        printf("Invalid roll number.\n");
        if (file != NULL) fclose(file);
        return;
    }

    if (file == NULL) {
        printf("No student records yet.\n");
        return;
    }

    temp = fopen(TEMP_FILE, "wb");
    if (temp == NULL) {
        printf("Could not create temporary file.\n");
        fclose(file);
        return;
    }

    while (fread(&student, sizeof(Student), 1, file) == 1) {
        if (student.roll == roll) {
            found = 1;
        } else if (fwrite(&student, sizeof(Student), 1, temp) != 1) {
            printf("Error writing temporary file.\n");
            fclose(file);
            fclose(temp);
            remove(TEMP_FILE);
            return;
        }
    }

    fclose(file);
    fclose(temp);

    if (!found) {
        remove(TEMP_FILE);
        printf("Student not found.\n");
        return;
    }

    if (remove(DATA_FILE) != 0 || rename(TEMP_FILE, DATA_FILE) != 0) {
        printf("Could not replace the student data file.\n");
        return;
    }

    printf("Student deleted successfully.\n");
}

int main(void) {
    int choice;

    while (1) {
        printf("\n====================================\n");
        printf("       STUDENT MANAGEMENT SYSTEM\n");
        printf("====================================\n");
        printf("1. Add student\n");
        printf("2. Display all students\n");
        printf("3. Search student\n");
        printf("4. Update student\n");
        printf("5. Delete student\n");
        printf("6. Exit\n");

        choice = readInt("\nEnter your choice: ");

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6:
                printf("\nThank you for using Student Management System!\n");
                return 0;
            default:
                printf("Please choose a number from 1 to 6.\n");
        }
    }
}
