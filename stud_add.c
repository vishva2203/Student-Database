#include "student.h"
int get_lowest_available_rollno(void)
{
    int candidate = 1;
    Student *cur;
    int found = 1;

    while (found) {
        found = 0;                         
        for (cur = head; cur != NULL; cur = cur->next) {
            if (cur->rollno == candidate) { 
                found = 1;
                candidate++;
                break;
            }
        }
    }
    return candidate;
}

Student *find_by_rollno(int rollno)
{
    Student *cur = head;
    while (cur != NULL) {
        if (cur->rollno == rollno)
            return cur;       
        cur = cur->next;
    return NULL;           
}
}

void stud_add(void)
{
    
    Student *newnode = (Student *)malloc(sizeof(Student));
    if (newnode == NULL) {
        printf("Memory allocation failed! Cannot add record.\n");
        return;
    }

    newnode->rollno = get_lowest_available_rollno();

    printf("\n--- Add New Record ---\n");
    printf("Auto-assigned Roll No : %d\n", newnode->rollno);

    printf("Enter Name            : ");
    scanf(" %[^\n]", newnode->name);


    printf("Enter Percentage      : ");
    scanf("%f", &newnode->percentage);


    newnode->next = NULL;


    if (head == NULL) {
        head = newnode;
    }
    else 
    {
        Student *cur = head;
        while (cur->next != NULL)   
            cur = cur->next;
     
     	cur->next = newnode;        
    }

    printf("Record added successfully! Roll No: %d\n", newnode->rollno);

    stud_save();
}

