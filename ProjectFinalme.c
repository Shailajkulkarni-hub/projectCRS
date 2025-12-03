#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 70
#define MAX_COURSES 5
#define DATA_FILE "system_data.bin"

#define FACULTY_PASSWORD "prof123"
#define ADMIN_PASSWORD  "admin123"

typedef struct {
    char course_name[50];
    int course_id;
} Course;

typedef struct {
    int student_id;
    char name[50];
    int grades[MAX_COURSES];
    int attendance[MAX_COURSES];
    int enrolled[MAX_COURSES];
} Student;

typedef struct {
    Student students[MAX_STUDENTS];
    Course courses[MAX_COURSES];
    int num_courses;
} SystemData;

void save_data(SystemData *d) {
    FILE *f = fopen(DATA_FILE, "wb");
    if (!f) return;
    fwrite(d, sizeof(SystemData), 1, f);
    fclose(f);
}

void load_data(SystemData *d) {
    FILE *f = fopen(DATA_FILE, "rb");
    if (!f) {
        d->num_courses = 5;
        strcpy(d->courses[0].course_name, "Engg M1");
        strcpy(d->courses[1].course_name, "AC");
        strcpy(d->courses[2].course_name, "PLB");
        strcpy(d->courses[3].course_name, "BXT");
        strcpy(d->courses[4].course_name, "GM");
        for (int i = 0; i < 5; i++) d->courses[i].course_id = i+1;

        for (int i = 0; i < MAX_STUDENTS; i++) {
            d->students[i].student_id = i+1;
            sprintf(d->students[i].name, "Student %02d", i+1);
            for (int j = 0; j < MAX_COURSES; j++) {
                d->students[i].grades[j] = 0;
                d->students[i].attendance[j] = 0;
                d->students[i].enrolled[j] = 1;
            }
        }
        save_data(d);
        return;
    }
    fread(d, sizeof(SystemData), 1, f);
    fclose(f);
}

Student* get_student(SystemData *d) {
    int id;
    printf("Enter Student ID (1-%d): ", MAX_STUDENTS);
    scanf("%d", &id);
    if (id < 1 || id > MAX_STUDENTS) return NULL;
    return &d->students[id-1];
}

void student_menu(SystemData *d) {
    Student *s = get_student(d);
    if (!s) return;

    int choice;
    do {
        printf("\n--- Student Menu (%s) ---\n", s->name);
        printf("1. View Grades\n2. View Attendance\n3. View Courses\n4. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            for (int i = 0; i < d->num_courses; i++)
                printf("%s: %d\n", d->courses[i].course_name, s->grades[i]);

        } else if (choice == 2) {
            for (int i = 0; i < d->num_courses; i++)
                printf("%s: %d%%\n", d->courses[i].course_name, s->attendance[i]);

        } else if (choice == 3) {
            for (int i = 0; i < d->num_courses; i++)
                printf("%s - %s\n", d->courses[i].course_name, s->enrolled[i] ? "Enrolled" : "Not");

        }
    } while (choice != 4);
}

void edit_marks(SystemData *d) {
    Student *s = get_student(d);
    if (!s) return;

    for (int i = 0; i < d->num_courses; i++)
        printf("%d. %s\n", i+1, d->courses[i].course_name);

    int c, m;
    printf("Select subject: ");
    scanf("%d", &c);
    printf("Enter new marks (0-100): ");
    scanf("%d", &m);

    s->grades[c-1] = m;
    printf("Marks updated.\n");

    save_data(d); // AUTO-SAVE
}

void edit_attendance(SystemData *d) {
    Student *s = get_student(d);
    if (!s) return;

    for (int i = 0; i < d->num_courses; i++)
        printf("%d. %s\n", i+1, d->courses[i].course_name);

    int c, a;
    printf("Select subject: ");
    scanf("%d", &c);
    printf("Enter new attendance (0-100): ");
    scanf("%d", &a);

    s->attendance[c-1] = a;
    printf("Attendance updated.\n");

    save_data(d); // AUTO-SAVE
}

void mark_attendance_whole_class(SystemData *d) {
    printf("\n--- Mark Attendance For Whole Class ---\n");

    for (int i = 0; i < d->num_courses; i++)
        printf("%d. %s\n", i+1, d->courses[i].course_name);

    int c, a;
    printf("Select subject: ");
    scanf("%d", &c);
    printf("Enter attendance % (0-100): ");
    scanf("%d", &a);

    for (int i = 0; i < MAX_STUDENTS; i++)
        d->students[i].attendance[c-1] = a;

    printf("Attendance updated for all 70 students.\n");

    save_data(d); // AUTO-SAVE
}

void faculty_menu(SystemData *d) {
    char pass[50];
    printf("Enter faculty password: ");
    scanf("%s", pass);
    if (strcmp(pass, FACULTY_PASSWORD)) {
        printf("Wrong password!\n");
        return;
    }

    int choice;
    do {
        printf("\n--- Faculty Menu ---\n");
        printf("1. Edit Marks\n2. Edit Attendance\n3. Mark Attendance (Whole Class)\n4. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) edit_marks(d);
        if (choice == 2) edit_attendance(d);
        if (choice == 3) mark_attendance_whole_class(d);

    } while (choice != 4);
}

void admin_menu(SystemData *d) {
    char pass[50];
    printf("Enter admin password: ");
    scanf("%s", pass);
    if (strcmp(pass, ADMIN_PASSWORD)) {
        printf("Wrong password!\n");
        return;
    }

    int id, c;
    printf("\n--- Admin View ---\n");
    Student *s = get_student(d);
    if (!s) return;

    for (int i = 0; i < d->num_courses; i++)
        printf("%d. %s\n", i+1, d->courses[i].course_name);

    printf("Select subject: ");
    scanf("%d", &c);

    printf("\nStudent: %s\nGrade: %d\nAttendance: %d%%\n",
           s->name, s->grades[c-1], s->attendance[c-1]);
}

int main() {
    SystemData data;
    load_data(&data);

    int choice;
    do {
        printf("\n--- Registration System ---\n");
        printf("1. Student\n2. Faculty\n3. Admin\n4. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) student_menu(&data);
        if (choice == 2) faculty_menu(&data);
        if (choice == 3) admin_menu(&data);

    } while (choice != 4);

    save_data(&data);
    return 0;
}

