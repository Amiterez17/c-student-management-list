#include <stdio.h>
#include <stdlib.h>
#include "student_list.h"


Node* add_new_student(unsigned int id, int grade);


StudentList* create_list()
{
    StudentList* new_list = (StudentList*)malloc(sizeof(StudentList));
    if (new_list == NULL)          //check if malloc succeed
    {
        perror("allocation error\n");
        exit(FAILURE);
    }
    new_list->head = NULL;         //initialize list head
    return new_list;
}

void delete_list(StudentList* list)
{
    if (list != NULL)
    {
        Node* curr = list->head;
        Node* temp;
        while (curr != NULL)      // free grades array and the node itself
        {
            temp = curr->next;
            free(curr->grades);
            free(curr);
            curr = temp;
        }
        free(list);       // free the StudentList* list
    }
}

int add_grade(StudentList* list, unsigned int id, int grade)
{
    Node* head;
    Node* new_head;
    StudentList* new_list;
    Node* curr;
    int* temp;
    Node* new_student;
    if (list == NULL)    //create list if empty and set first student as head
    {
        new_list = create_list();
        head = add_new_student(id, grade);
        new_list->head = head;
        return SUCCESS;
    }

    if (list->head == NULL)    // head NULL, set first student as head
    {
        head = add_new_student(id, grade);
        list->head = head;
        return SUCCESS;
    }

    if (list->head->id > id)
    {
        new_head = add_new_student(id, grade);
        new_head->next = list->head;
        head = new_head;
        list->head = new_head;
        return SUCCESS;
    }


    curr = list->head;
    while (curr != NULL)  
    {
        if (curr->id == id)   // search id student. if found, add grade, realloc if needed
        {
            if (curr->grades_size < curr->grades_capacity)
            {
      
                curr->grades[curr->grades_size] = grade;
                curr->grades_size++;
                return SUCCESS;
            }
            else
            {
                // full array, resize with realloc
                temp = (int*)realloc(curr->grades, 2 * curr->grades_capacity * sizeof(int));
                if (temp == NULL)
                {
                    perror("realloc failed\n");
                    exit(FAILURE);
                }
                // update fields
                curr->grades = temp;
                curr->grades_capacity *=2;
                curr->grades[curr->grades_size] = grade;
                curr->grades_size++;
                
                return SUCCESS;
            }
        }
        else 
        {
            if (curr->next == NULL || curr->next->id > id)  //student not found, create new node
            {
                new_student = add_new_student(id, grade);
                new_student->next = curr->next;
                curr->next = new_student;
                return SUCCESS;
            }
            else
                curr = curr->next;
        }
    }
    return FAILURE;
}

// helper function - create new student node and initialize fields
Node* add_new_student(unsigned int id, int grade)
{
    Node* new_student = (Node*)malloc(sizeof(Node));
    int* grades = (int*)malloc(INITIAL_CAPACITY * sizeof(int));
    
    if (NULL == new_student || grades == NULL)
    {
        perror("realloc failed\n");
        exit(FAILURE);
    }
    new_student->id = id;
    grades[0] = grade;
    new_student->grades = grades;
    new_student->grades_size = 1;
    new_student->grades_capacity = INITIAL_CAPACITY;
    new_student->next = NULL;
    return new_student;
}

double average(StudentList* list, unsigned int id)
{
    Node* curr;
    double sum = 0;
    if (list == NULL || list->head == NULL)  // if list doesn't exist or head is NULL, student not found
    {
        printf("student doesn't exist.\n");
        return FAILURE;
    }

    curr = list->head;
    while (curr != NULL && curr->id != id)  // exit loop if student found or end of list reached 
        curr = curr->next;

    if (curr == NULL)
    {
        printf("student doesn't exist.\n");
        return FAILURE;
    }
    else // calculate average 
    {
        for (int i = 0; i < curr->grades_size; i++)
            sum += curr->grades[i];

        return sum / (curr->grades_size);
    }
}

void remove_student(StudentList* list, unsigned int id) 
{
    Node* head;
    Node* temp;
    Node* curr;
    if (list == NULL || list->head == NULL)    // if list doesn't exist or head is NULL, student not found
    {
        printf("student doesn't exist.\n");
        return;
    }
     
    head = list->head;
    if (head->id == id)
    {
        temp = head->next;
        free(head->grades);
        free(head);
        list->head = temp;
        return;
    }
    
    curr = head;
    while (curr->next != NULL && curr->next->id != id)  // exit loop if student found or end of list reached
        curr = curr->next;
    
    if (curr->next != NULL)   // delete next node
    {
        temp = curr->next;
        curr->next = temp->next;
        free(temp->grades);
        free(temp);
    }
    else
        printf("student doesn't exist.\n");
}

void print_students(StudentList* list) 
{
    Node* temp;
    if (list == NULL || list->head == NULL)
        return;

    temp = list->head;
    while (temp)
    {
        printf("grades of student %d: ", temp->id);
        for (int i = 0; i < temp->grades_size; i++)
            printf("%d ", temp->grades[i]);
           
        printf("\n");
        temp = temp->next;
    }
}

Node* finalize_grades(StudentList* list, unsigned int id) 
{
    Node* ptr;
    int* temp;
    if (list == NULL || list->head == NULL)
    {
        printf("student doesn't exist.\n");
        return NULL;
    }

    ptr = list->head;
    while (ptr)
    {
        if (ptr->id == id)
        {
            temp = (int*)realloc(ptr->grades, ptr->grades_size * sizeof(int));  // update array size using realloc
            if (temp == NULL)
            {
                perror("realloc failed\n");
                exit(FAILURE);
            }
            ptr->grades = temp;
            ptr->grades_capacity = ptr->grades_size;  // update array capacity
            return ptr;
        }
        ptr = ptr->next;
    }
    printf("student doesn't exist.\n");
    return NULL;
}

Node* get_top_student(StudentList* list)
{
    Node* temp;
    Node* ptr;
    double max_avg = -1;
    double curr_avg = 0;
    if (list == NULL || list->head == NULL)
    {
        return NULL;
    }
    temp = list->head;
    ptr = NULL;   
    while (temp)
    {
        curr_avg = average(list, temp->id);
        if (curr_avg > max_avg)
        {
            max_avg = curr_avg;
            ptr = temp;
        }
        temp = temp->next;
    }
    return ptr;  // pointer to node with maximum average and minimum ID
}

