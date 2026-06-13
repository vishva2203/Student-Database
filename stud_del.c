#include "student.h"
static int delete_node_by_rollno(int rollno)
{
    Student *cur  = head;
    Student *prev = NULL;   
    while (cur != NULL) {
        if (cur->rollno == rollno) {

            if (prev == NULL)                
                head = cur->next;
            else
               
                prev->next = cur->next;

            free(cur);   
            return 1;    
        }
        prev = cur;
        cur  = cur->next;
    }
    return 0;   
}

void stud_del(void)
{
    if (head == NULL) {
        printf("\nNo records to delete. List is empty.\n");
        return;
    }
    char choice;
    printf("\nEnter\n");
    printf("R/r\t:  Enter Rollno to Delete\n");
    printf("N/n\t:  Enter Name to Delete\n");
    printf("Enter Your Choice: ");
    scanf(" %c", &choice);
    choice = tolower((unsigned char)choice);

    if (choice == 'r') {
        int rollno;
        printf("Enter Roll No to delete: ");
        scanf("%d", &rollno);

        if (delete_node_by_rollno(rollno)) {
            printf("Record with Roll No %d deleted.\n", rollno);
            stud_save();   
        } else {
            printf("Roll No %d not found.\n", rollno);
        }

    
    } else if (choice == 'n') {
        char name[MAX_NAME];
        printf("Enter Name to delete: ");
        scanf(" %[^\n]", name);

        Student *cur;
        int count = 0;
        for (cur = head; cur != NULL; cur = cur->next)
            if (strcasecmp(cur->name, name) == 0)
                count++;

        if (count == 0) {
            printf("No record found with name \"%s\".\n", name);
            return;
        }

        if (count > 1) {
 
            printf("\nMultiple records found with name \"%s\":\n", name);
            printf("%-10s %-30s %-10s\n", "Roll No", "Name", "Percentage");
            printf("%-10s %-30s %-10s\n", "-------", "----", "----------");
            for (cur = head; cur != NULL; cur = cur->next)
                if (strcasecmp(cur->name, name) == 0)
                    printf("%-10d %-30s %-10.2f\n",
                           cur->rollno, cur->name, cur->percentage);

            int rollno;
            printf("Enter Roll No to delete: ");
            scanf("%d", &rollno);

            if (delete_node_by_rollno(rollno)) {
                printf("Record Roll No %d deleted.\n", rollno);
                stud_save();   
            } else {
                printf("Roll No %d not found.\n", rollno);
            }

        } else {

            for (cur = head; cur != NULL; cur = cur->next) {
                if (strcasecmp(cur->name, name) == 0) {
                    int rno = cur->rollno;
                    delete_node_by_rollno(rno);
                    printf("Record \"%s\" (Roll No %d) deleted.\n", name, rno);
                    stud_save();   
                    break;
                }
            }
        }
    } else {
        printf("Invalid choice.\n");
    }
}

