#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 10000
#define MAX_NAME 100
#define MAX_DEPT 50

typedef struct {
    long long id;
    char name[MAX_NAME];
    char department[MAX_DEPT];
} Student;

Student students[MAX_STUDENTS];
int total = 0;  

int findPosition(long long id) {
    int low = 0, high = total - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (students[mid].id == id) return -1;  
        if (students[mid].id < id) low = mid + 1;
        else high = mid - 1;
    }
    return low;  
}

int searchStudent(long long id) {
    int low = 0, high = total - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (students[mid].id == id) return mid;
        if (students[mid].id < id) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

void addStudent(long long id, char* name, char* dept) {
    if (total >= MAX_STUDENTS) {
        printf("Database full!\n");
        return;
    }
    if (searchStudent(id) != -1) {
        printf("Student ID already exists!\n");
        return;
    }
    
    int pos = findPosition(id);
   
    for (int i = total; i > pos; i--) {
        students[i] = students[i-1];
    }
    
    students[pos].id = id;
    strcpy(students[pos].name, name);
    strcpy(students[pos].department, dept);
    total++;
    printf("Student added successfully.\n");
}

void deleteStudent(long long id) {
    int pos = searchStudent(id);
    if (pos == -1) {
        printf("Student not found!\n");
        return;
    }

    for (int i = pos; i < total-1; i++) {
        students[i] = students[i+1];
    }
    total--;
    printf("Student deleted successfully.\n");
}

void displayAll() {
    if (total == 0) {
        printf("No students in database.\n");
        return;
    }
    printf("\n=== All Students (Sorted by ID) ===\n");
    printf("%-12s %-25s %-20s\n", "Student ID", "Name", "Department");
    printf("------------------------------------------------------\n");
    for (int i = 0; i < total; i++) {
        printf("%-12lld %-25s %-20s\n", students[i].id, students[i].name, students[i].department);
    }
    printf("------------------------------------------------------\n");
    printf("Total students: %d\n\n", total);
}

int main() {
    int choice;
    long long id;
    char name[MAX_NAME], dept[MAX_DEPT];
    
    printf("=== Simple Student Database System ===\n");
    
    do {
        printf("\nMenu:\n");
        printf("1. Add Student\n");
        printf("2. Search Student\n");
        printf("3. Delete Student\n");
        printf("4. Display All Students\n");
        printf("0. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                printf("Enter Student ID: ");
                scanf("%lld", &id);
                printf("Enter Name: ");
                getchar(); // clear newline
                fgets(name, MAX_NAME, stdin);
                name[strcspn(name, "\n")] = 0;
                printf("Enter Department: ");
                fgets(dept, MAX_DEPT, stdin);
                dept[strcspn(dept, "\n")] = 0;
                addStudent(id, name, dept);
                break;
                
            case 2:
                printf("Enter Student ID to search: ");
                scanf("%lld", &id);
                {
                    int pos = searchStudent(id);
                    if (pos == -1) printf("Student not found.\n");
                    else {
                        printf("\n--- Student Found ---\n");
                        printf("ID         : %lld\n", students[pos].id);
                        printf("Name       : %s\n", students[pos].name);
                        printf("Department : %s\n", students[pos].department);
                    }
                }
                break;
                
            case 3:
                printf("Enter Student ID to delete: ");
                scanf("%lld", &id);
                deleteStudent(id);
                break;
                
            case 4:
                displayAll();
                break;
                
            case 0:
                printf("Thank you!\n");
                break;
                
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 0);
    
    return 0;
}