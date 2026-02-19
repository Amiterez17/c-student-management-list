#include <stdio.h>
#include <string.h>
#include "student_list.h"

int main() {
    StudentList* list = create_list();
    if (!list) {
        perror("Failed to create student list");
        return 1;
    }

    char command[100];
    printf("Enter command (ADD_GRADE <id> <grade>, REMOVE <id>, FINALIZE <id>, AVERAGE <id>, PRINT, TOP, EXIT):\n");
    while (1) {
        if (!fgets(command, sizeof(command), stdin)) {
            break;
        }

        if (strncmp(command, "ADD_GRADE", 9) == 0) {
            unsigned int id;
            int grade;
            if (sscanf(command + 9, "%u %d", &id, &grade) == 2) {
                if (add_grade(list, id, grade) != SUCCESS) {
                    fprintf(stderr, "Failed to add grade\n");
                }
            } else {
                fprintf(stderr, "Invalid ADD_GRADE syntax\n");
            }

        } else if (strncmp(command, "REMOVE", 6) == 0) {
            unsigned int id;
            if (sscanf(command + 6, "%u", &id) == 1) {
                remove_student(list, id);
            } else {
                fprintf(stderr, "Invalid REMOVE syntax\n");
            }

        } else if (strncmp(command, "FINALIZE", 8) == 0) {
            unsigned int id;
            if (sscanf(command + 8, "%u", &id) == 1) {
                Node* student = finalize_grades(list, id);
                if (!student) {
                    fprintf(stderr, "Failed to finalize grades for %u\n", id);
                } else {
                    printf("grades number = %d, grades array size = %zu\n", student->grades_size, (size_t)student->grades_capacity);
                }
            } else {
                fprintf(stderr, "Invalid FINALIZE syntax\n");
            }
        } else if (strncmp(command, "AVERAGE", 7) == 0) {
            unsigned int id;
            if (sscanf(command + 7, "%u", &id) == 1) {
                double avg = average(list, id);
                if (avg < 0) {
                    fprintf(stderr, "Student not found or has no grades\n");
                } else {
                    printf("Average grade for student %u: %.2f\n", id, avg);
                }
            } else {
                fprintf(stderr, "Invalid AVERAGE syntax\n");
            }

        } else if (strncmp(command, "PRINT", 5) == 0) {
            print_students(list);
        } else if (strncmp(command, "TOP", 3) == 0) {
            Node* top = get_top_student(list);
            if (!top) {
                printf("There are no students in the list.\n");
                } else {
                    double top_average = average(list, top->id);
                    printf("Top student is ID %u with average %.2f\n", top->id, top_average);
                }
        } else if (strncmp(command, "EXIT", 4) == 0) {
            break;

        } else {
            fprintf(stderr, "Unknown command\n");
        }
    }

    delete_list(list);
    return 0;
}
