#ifndef STUDENT_H
#define STUDENT_H
#include <stdio.h>   
#include <stdlib.h>   
#include <string.h>   
#include <ctype.h>                                          
#define MAX_NAME  100
#define DB_FILE   "student.txt"   
typedef struct Student {
    int            rollno;
    char           name[MAX_NAME];
    float          percentage;
    struct Student *next;
} Student;
extern Student *head;
void stud_add(void);
void stud_del(void);
void stud_show(void);
void stud_mod(void);
void stud_save(void);
void stud_load(void);
void stud_exit(void);
void stud_sort(void);
void stud_delete_all(void);
void stud_reverse(void);
int      get_lowest_available_rollno(void);
Student *find_by_rollno(int rollno);

#endif 
