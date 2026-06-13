#include "student.h"
void stud_show(void)
{
    if (head == NULL) {
        printf("\nNo records found. List is empty.\n");
        return;
    }

    printf("\n");
    printf("\t+%-10s-%-30s-%-12s+\n",
           "----------","------------------------------","------------");
    printf("\t|%-10s|%-30s|%-12s|\n", " Roll No", "       Name", "Percentage");
    printf("\t|%-10s %-30s %-12s|\n",
           "----------","------------------------------","------------");

    Student *cur = head;   
    int count = 0;

    while (cur != NULL) {
        printf("\t|%-10d|%-30s|%-12.2f|\n",
               cur->rollno, cur->name, cur->percentage);
        cur = cur->next;  
        count++;
    printf("\t+%-10s-%-30s-%-12s+\n",
           "----------","------------------------------","------------");
    }
}
