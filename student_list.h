#ifndef STUDENT_LIST_H
#define STUDENT_LIST_H

#define INITIAL_CAPACITY 2
#define FAILURE -1
#define SUCCESS 0

typedef struct Node {
    unsigned int id;
    int *grades;
    int grades_size;
    int grades_capacity;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
} StudentList;

StudentList* create_list();
void delete_list(StudentList* list);
void remove_student(StudentList* list, unsigned int id);
int add_grade(StudentList* list, unsigned int id, int grade);
double average(StudentList* list, unsigned int id);
void print_students(StudentList* list);
Node* finalize_grades(StudentList* list, unsigned int id);
Node* get_top_student(StudentList* list);

#endif



//c

include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name; // דינמי
    int birthYear;
} Author;

typedef struct {
    char title[50]; // קבוע
    Author *writer; // מצביע
    float price;
} Book;

typedef struct {
    char deptName[30];
    Book **books; // מערך מצביעים לספרים
    int count;    // כמות ספרים נוכחית
    int maxCapacity;
} Department;

// --- 

// 1. 
Author* createAuthor(const char* name, int year);
{
    Author * a = (Author*)malloc(sizeof(struct Author));
    new_name = (char*)malloc(strlen(name)+1);
    strcpy(new_name,name);
    a-> name = new_name;
    a->birthYear = year;
    return a;
}

// 2.
Book* createBook(const char* title, Author* auth, float price);
{
    Book * b1 = (Book*)malloc(sizeof(struct Book));
    b1 -> title = strcpy(p->title,title);
    b1 -> writer = auth;
    b1 -> price = price;
    return b1;
}

// 3. 
void freeBook(Book* b);
{
    free(b->writer->name);
    free(b->writer);
    free(b);
}
Book* findMostExpensive(Department *dept)
{
    if(dept == NULL || dept->count==0)
        return NULL;
    float max_price=dept->books[0]->price;
    Book* book = dept->books[0];
    for (int i =0; i< dept->count; i++)
    {
        if(dept->books[i]->price>max_price)
        {
            max_price=dept->books[i]->price;
            book=dept->books[i];
        }
    }
    return book;
}

void sortBooksByPrice(Department *dept)
{
    if(dept == NULL || dept->count<=0 )
        return;
    for (int i =0; i< dept->count; i++)
    {
        for (int j =0; j< dept->count-i-1; j++)
        {
            if(dept->books[j]->price>=dept->books[j+1]->price)
            {
                Book* temp = dept->books[j+1];
                dept->books[j+1]=dept->books[j];
                dept->books[j]=temp;
            }
        }
    }
}

void printDeptReport(Department *dept) 
{
    if (deot==NULL || dept->count==0)
        return;
    Book* temp;
    for (int i =0; i< dept->count; i++)
    {
        temp = dept->books[i];
        printf("price : %s\n",temp->title);
        printf("price : %s\n",temp->writer->name);
        printf("price : %f\n",temp->price);
    }
}

// --- קוד לבדיקה ---

int main() {
    // יצירת מחבר
    Author* auth1 = createAuthor("J.K. Rowling", 1965);
    
    // יצירת ספר
    Book* book1 = createBook("Harry Potter", auth1, 89.90);
    
    printf("Book: %s, Author: %s, Year: %d\n", 
            book1->title, book1->writer->name, book1->writer->birthYear);
    
    // שחרור הכל
    freeBook(book1);
    
    return 0;
}

//task2
typedef struct {
    char * title;

} Song;

typedef struct {
    Song* songs;
    int count;
    int capacity;
    
} Playlist;

void initPlaylist(Playlist *p, int initialCapacity)
{
    p-> capacity = initialCapacity;
    p-> songs = (Song*)malloc(initialCapacity* sizeof(Song));
    if(p-> songs == NULL)
    {
        perror();
        exit("EXIT_FAILRE");
    }
    p-> count = 0;
}
void addSong(Playlist *p, const char *title)
{
    char * name = (char*)malloc(strlen(title)+1);
    if( name == NULL)
    {
        perror("");
        exit(1);
    }
    strcpy(name,title);
    if(p->count < p->capacity)
        p->songs[p->count++].title = name;
    else
    {
        p->capacity = p->capacity *2;
        Songs* temp = (Song*)realloc(p->songs,p->capacity* sizeof(Song));
        if(temp == NULL)
        {
            perror("");
            free(p->songs);
            exit(1);
        }
        p->songs = temp;
        p->songs[p->count++].title = name;
    }
}
void freePlaylist(Playlist *p)
{
    for (int i=0; i<p->count; i++)
    {
        free(p->songs[i].title);
    }
    free(p->songs);
    
}

//task3
typedef struct {
    char * name;
    float price;
    int* serialNumbers;
    int serialCount;
} Item;

typedef struct {
    Item* items;
    int count;
    int capacity;
} Warehouse;

void initWarehouse(Warehouse *w, int capacity)
{
    if(w == NULL)
    {
        perror("");
        exit(1);
    }
    w->capacity = capacity;
    w->count = 0;
    w-> items = (Item*) malloc(capacity * sizeof(Item));
    if(w->items == NULL)
    {
        perror("");
        exit(1);
    }
}
void addItem(Warehouse *w, const char *name, float price)
{
    if(w->count == w->capacity)
    {
        int capacity = w->capacity*2;
        Item* temp = (Item*)realloc(w-> items, capacity * sizeof(Item));
        if(temp == NULL)
        {
            perror("");
            free(w->items);
            exit(1);
        }
        w->items = temp;
    }
    w->capacity = capacity;
    char * new_name = (char*)malloc(strlen(name)+1);
    if( new_name == NULL)
    {
        perror("");
        exit(1);
    }
    strcpy(new_name,name);
    w->items[w->count].name = new_name;
    w->items[w->count].price = price;
    w->count ++;
}
void addSerialToItem(Item *item, int serial)
{
    item->serialCount+=1;
    int* temp = (int*)realloc(item->serialNumbers, item->serialCount * sizeof(int));
    if(temp == NULL)
    {
        perror("");
        free(item->serialNumbers);
        exit(1);
    }
    item->serialNumbers = temp;
    item->serialNumbers[item->serialCount] = serial;
}
void freeWarehouse(Warehouse *w)
{
    for(int i = 0; i< w->count; i++)
    {
        free(w->items[i].name)
        free(w->items[i].serialNumbers)
    }
    free(w->items);
    //לא צריך לשחרר את w, מי שהקצה ישחרר
}

//c++
class Task{
    public:
        char * description;
        Task(char * name)
        {
            description = new char[strlen(name)+1];
            strcpy(description,name);
        }

        Task(const Task& other) 
        {
            description = new char[strlen(other.description) + 1];
            strcpy(description, other.description);
        }   

        Task& operator=(const Task& other) 
        {
            if (this != &other) 
            {
                delete[] description; 
                description = new char[strlen(other.description) + 1];
                strcpy(description, other.description);
            }
            return *this;
        }   
        virtual void perform() = 0
        virtual ~Task()
        {
            delete[] description;
        }
}

class PrintTask: public Task
{
    public:
    PrintTask ( char * description) : Task(description){}
      
    void perform()
    {
        cout << description << enl;
    }
};
class CalculatedTask: public Task
{
    public:
    int value;
    CalculatedTask (int val, char * description) : Task(description), value(val) {}

    void perform(){
        cout << "description : " << description << "value_squard : " << value*value << endl
    }
};




template <typename T>
class SmartQueue{

    public:
        int capacity;
        int size;
        T ** data;

    SmartQueue(int capacity){
        capacity = capacity;
        size = 0;
        data = new T*[capacity];
    }


    T ** data;
    void add(T* item)
    {
        if (item == NULL )
            return;
        if (size==capacity)
        {
            capacity*=2;
            T** new_data = new T*[capacity];
            for (int i=0; i<size; i++)
            {
                new_data[i]=data[i];
            }
            delete[] data;
            data = new_data;
        }
        data[size++]=item;
    }
    void executeAll()
    {
        for (int i=0; i<size; i++)
        {
            data[i]->perform();
        }
    }
    ~SmartQueue()
    {
        for (int i=0; i<size; i++)
        {
            delete data[i];
        }
        delete[] data;
    }
}

class Employee{

    protected:
        char* name;
        double base_salary;
    public:
        Employee(const char* n, double salary)
        {
            name = new char[strlen(n)+1];
            strcpy(name,n);
            base_salary = salary;
        }

        Employee(const Employee& other)
        {
            base_salary = other.base_salary;
            if(other.name!=NULL)
            {
                name = new char[strlen(other.name)+1];
                strcpy(name,other.name);
            }
            else
                name = NULL;
        }
    
        const Employee& operator=(const Employee& other)
        {
            if(this != &other)
            {
                delete [] name;
                base_salary = other.base_salary;
                if(other.name!=NULL)
                {
                    name = new char[strlen(other.name)+1];
                    strcpy(name,other.name);
                }
                else
                    name = NULL;
            }
            return *this;
        }
        
        virtual double calculateSalary() const = 0;
        virtual void printInfo() const
        {
            cout << "name: " << name << "base salary: " << base_salary <<endl;
        }

        virtual ~ Employee{
            delete[] name;
        }
};
class Developer : public Employee{

    protected:
        int* projects;
        int numProjects;
    
    public:

        Developer(char* name, double salary, int num_of_Projects) : Employee(name, salary), numProjects(num_of_Projects)
        {
            projects = new int[numProjects]();
        }
        virtual double calculateSalary() const override
        {
            double total_salary = base_salary + (500*num_of_Projects);
            return total_salary;
        }
        virtual void printInfo() const override
        {
            Employee::printInfo();
            cout << "num_projects: " << num_projects << endl;
            for(int i =0 ; i<num_projects ; i++)
            {
                cout << "pro number: " << projects[i] << " ";
            }
        }
        virtual ~Developer()
        {
            delete [] projects;
        }
};
class Manager : public Employee{

    private:
        double bonus;
    
    public:

        Manager(char* name, double salary, double bonuss) : Employee(name, salary), bonus(bonuss) {}
        
        virtual double calculateSalary() const override
        {
            double total_salary = base_salary + bonus;
            return total_salary;
        }
        virtual void printInfo() const override
        {
            Employee::printInfo();
            cout << "bonus: " << bonus << endl;
        }
};

int main() {
    
    Employee** arr = new Employee*[3] // מצביע למערך של מצביעים בגודל 3
    Developer* d1 = new Developer("AMIT",500.5,10);
    Manager* m2 = new Manager("noa",200.334,50);
    Developer* d3 = new Developer("AMIT22",330.5,45);
    arr[0]=d1;
    arr[1]=m2;
    arr[2]=d3;
    for (int i=0; i<3; i++)
    {
        arr[i]->printInfo();
    }
    for (int i=0; i<3; i++)
    {
        delete arr[i];
    }
    delete[] arr;


    return 0;
}

typedef struct {
    char* name;         
    int id;
} Student;

typedef struct {
    char* courseName;   
    Student* students;   
    int studentCount;
} Course;

typedef struct {
    char* facultyName;   
    Course** courses;    
    int courseCount;
} Faculty;

Student* createStudent(const char* name, int id)
{
    char * new_name = (char*)malloc(strlen(name)+1);
    //check
    strcpy(new_name,name);
    Student* s = (Student*)malloc(sizeof(Student));
    //check
    s->name = new_name;
    s->id = id;
    return s;
}
int addStudentToCourse(Course* course, Student student);
{
    if(course == NULL)
    {
        perror("error");
        exit(1);
    }
    course->studentCount++;
    Student* new_students = (Student*)realloc(course->students,course->studentCount*sizeof(Student));
    if(new_students==NULL)
    {
        perror("error");
        free(course->students);
        exit(1);
    }
    course->students = new_students;
    char * name_to_array = (char*)malloc(strlen(student.name)+1);
    strcpy(name_to_array,student.name);

    course->students[course->studentCount-1].name = name_to_array;
    course->students[course->studentCount-1].id = student.id;

}
void freeCourse(Course* course);
{
    delete [] course->courseName;
    for(int i = 0; i<course->studentCount; i++)
    {
        delete [] course->students[i].name;
    }
    delete [] course->students;
}