// Online C compiler to run C program online
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define NAME_LEN 50
#define DATA_FILE "students.txt"

typedef struct {
    int id;
    char name[NAME_LEN];
    float marks;
} Student;

Student students[MAX_STUDENTS];
int student_count = 0;

void trim_newline(char *s) {
    size_t n = strlen(s);
    if (n && s[n-1] == '\n') s[n-1] = '\0';
}

void load_students() {
    FILE *f = fopen(DATA_FILE, "r");
    if (!f) return; /* no file yet */
    student_count = 0;
    while (student_count < MAX_STUDENTS) {
        Student temp;
        char line[256];
        if (!fgets(line, sizeof(line), f)) break;
        trim_newline(line);
        if (strlen(line) == 0) continue;
        /* parse: id|name|marks */
        char *p1 = strchr(line, '|');
        char *p2 = p1 ? strchr(p1+1, '|') : NULL;
        if (!p1 || !p2) continue;
        *p1 = '\0'; *p2 = '\0';
        temp.id = atoi(line);
        strncpy(temp.name, p1+1, NAME_LEN-1);
        temp.name[NAME_LEN-1] = '\0';
        temp.marks = (float) atof(p2+1);
        students[student_count++] = temp;
    }
    fclose(f);
}

void save_students() {
    FILE *f = fopen(DATA_FILE, "w");
    if (!f) {
        printf("Failed to open file for writing.\n");
        return;
    }
    for (int i = 0; i < student_count; ++i) {
        fprintf(f, "%d|%s|%.2f\n", students[i].id, students[i].name, students[i].marks);
    }
    fclose(f);
}


int find_index_by_id(int id) {
    for (int i = 0; i < student_count; ++i) {
        if (students[i].id == id) return i;
    }
    return -1;
}


void add_student() {
    if (student_count >= MAX_STUDENTS) {
        printf("Storage full. Cannot add more students.\n");
        return;
    }
    Student s;
    printf("Enter ID (integer): ");
    if (scanf("%d", &s.id) != 1) { while (getchar()!='\n'); printf("Invalid input.\n"); return; }
    while (getchar() != '\n'); /* clear newline */

    if (find_index_by_id(s.id) != -1) {
        printf("A student with ID %d already exists.\n", s.id);
        return;
    }

    printf("Enter name: ");
    if (!fgets(s.name, NAME_LEN, stdin)) { printf("Input error.\n"); return; }
    trim_newline(s.name);

    printf("Enter marks (float): ");
    if (scanf("%f", &s.marks) != 1) { while (getchar()!='\n'); printf("Invalid marks.\n"); return; }
    while (getchar() != '\n');

    
    Student *p = &students[student_count];
    *p = s;
    student_count++;
    printf("Student added.\n");
}


void list_students() {
    if (student_count == 0) {
        printf("No students to display.\n");
        return;
    }
    printf("ID\tName\t\tMarks\n");
    printf("-----------------------------------\n");
    for (int i = 0; i < student_count; ++i) {
        Student *p = &students[i];
        printf("%d\t%-15s\t%.2f\n", p->id, p->name, p->marks);
    }
}


void search_student() {
    int id;
    printf("Enter ID to search: ");
    if (scanf("%d", &id) != 1) { while (getchar()!='\n'); printf("Invalid input.\n"); return; }
    while (getchar() != '\n');
    int idx = find_index_by_id(id);
    if (idx == -1) {
        printf("Student with ID %d not found.\n", id);
    } else {
        Student *p = &students[idx];
        printf("Found: ID=%d, Name=%s, Marks=%.2f\n", p->id, p->name, p->marks);
    }
}


void update_student() {
    int id;
    printf("Enter ID to update marks: ");
    if (scanf("%d", &id) != 1) { while (getchar()!='\n'); printf("Invalid input.\n"); return; }
    while (getchar() != '\n');
    int idx = find_index_by_id(id);
    if (idx == -1) {
        printf("Student with ID %d not found.\n", id);
        return;
    }
    float new_marks;
    printf("Enter new marks: ");
    if (scanf("%f", &new_marks) != 1) { while (getchar()!='\n'); printf("Invalid marks.\n"); return; }
    while (getchar() != '\n');
    Student *p = &students[idx];
    p->marks = new_marks;
    printf("Marks updated.\n");
}


void delete_student() {
    int id;
    printf("Enter ID to delete: ");
    if (scanf("%d", &id) != 1) { while (getchar()!='\n'); printf("Invalid input.\n"); return; }
    while (getchar() != '\n');
    int idx = find_index_by_id(id);
    if (idx == -1) {
        printf("Student with ID %d not found.\n", id);
        return;
    }
    
    students[idx] = students[student_count - 1];
    student_count--;
    printf("Deleted student with ID %d.\n", id);
}

void menu() {
    printf("\n--- Student Manager ---\n");
    printf("1. Add student\n");
    printf("2. List students\n");
    printf("3. Search student by ID\n");
    printf("4. Update marks by ID\n");
    printf("5. Delete student by ID\n");
    printf("6. Save to file\n");
    printf("7. Load from file\n");
    printf("0. Exit\n");
    printf("Choose an option: ");
}

int main() {
    load_students();
    int choice;
    while (1) {
        menu();
        if (scanf("%d", &choice) != 1) {
            while (getchar()!='\n');
            printf("Invalid input.\n");
            continue;
        }
        while (getchar() != '\n');
        switch (choice) {
            case 1: add_student(); break;
            case 2: list_students(); break;
            case 3: search_student(); break;
            case 4: update_student(); break;
            case 5: delete_student(); break;
            case 6: save_students(); printf("Saved to %s\n", DATA_FILE); break;
            case 7: load_students(); printf("Loaded from %s\n", DATA_FILE); break;
            case 0: save_students(); printf("Exiting. Data saved.\n"); exit(0);
            default: printf("Invalid option.\n");
        }
    }
    return 0;
}
