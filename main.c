#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>

#include "common.h"



// Function prototypes
void data_input(struct student *data, int num);
void data_show(struct student *data, int num);
void write_to_file(struct student *data, int num, const char *filename);
int read_from_file(struct student **data, const char *filename);
void append_to_file(struct student *data, int num, const char *filename);

int main()
{
    int choice;
    int num_students;
    struct student *students = NULL;
    int read_count = 0;
    char *filename = "students.bin";
    
    do {
        printf("\n========== Student Management System ==========\n");
        printf("1. Input new students (in memory)\n");
        printf("2. Display current students in memory\n");
        printf("3. Save students to file\n");
        printf("4. Read students from file\n");
        printf("5. Append students to file\n");
        printf("6. Exit\n");
        printf("============================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear newline from buffer
        
        switch(choice) {
            case 1: // Input new students
                printf("Enter number of students to input: ");
                scanf("%d", &num_students);
                getchar();
                
                // Free existing memory if any
                if (students != NULL) {
                    free(students);
                    students = NULL;
                }
                
                students = (struct student *)malloc(sizeof(struct student) * num_students);
                if (!students) {
                    printf("Memory allocation failed\n");
                    break;
                }
                
                data_input(students, num_students);
                printf("%d students added to memory.\n", num_students);
                break;
                
            case 2: // Display students in memory
                if (students == NULL) {
                    printf("No students in memory. Please input students first.\n");
                } else {
                    printf("\n=== Students in Memory ===\n");
                    data_show(students, num_students);
                }
                break;
                
            case 3: // Write to file
                if (students == NULL) {
                    printf("No students to save. Please input students first.\n");
                } else {
                    write_to_file(students, num_students, filename);
                }
                break;
                
            case 4: // Read from file
                // Free existing memory if any
                if (students != NULL) {
                    free(students);
                    students = NULL;
                }
                
                read_count = read_from_file(&students, filename);
                if (read_count > 0) {
                    num_students = read_count;
                    printf("\n=== Students Read from File ===\n");
                    data_show(students, num_students);
                }
                break;
                
            case 5: // Append to file
                if (students == NULL) {
                    printf("No students to append. Please input students first.\n");
                } else {
                    append_to_file(students, num_students, filename);
                }
                break;
                
            case 6: // Exit
                printf("Exiting program...\n");
                break;
                
            default:
                printf("Invalid choice. Please try again.\n");
        }
        
    } while (choice != 6);
    
    // Clean up
    if (students != NULL) {
        free(students);
    }
    
    return 0;
}

