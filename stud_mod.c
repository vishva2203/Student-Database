#include "student.h"
void stud_mod(void)
{
    if (head == NULL) {
        printf("\nNo records to modify. List is empty.\n");
        return;
    }
    char choice;
    printf("\nEnter which record to search for modification\n");
    printf("R/r\t:  To search Rollno\n");
    printf("N/n\t:  To search Name\n");
    printf("Enter Your Choice: ");
    scanf(" %c", &choice);
    choice = tolower((unsigned char)choice);

    Student *target = NULL;
    if (choice == 'r') {
        int rollno;
        printf("Enter Roll No: ");
        scanf("%d", &rollno);

        target = find_by_rollno(rollno);   
        if (target == NULL) {
            printf("Roll No %d not found.\n", rollno);
            return;
        }
        printf("Found -> Roll No: %d | Name: %s | Percentage: %.2f\n",
               target->rollno, target->name, target->percentage);
    } else if (choice == 'n') {
        char name[MAX_NAME];
        printf("Enter Name to search: ");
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
        printf("\nRecords with name \"%s\":\n", name);
        printf("%-10s %-30s %-12s\n", "Roll No", "Name", "Percentage");
        printf("%-10s %-30s %-12s\n", "-------", "----", "----------");
        for (cur = head; cur != NULL; cur = cur->next)
            if (strcasecmp(cur->name, name) == 0)
                printf("%-10d %-30s %-12.2f\n",
                       cur->rollno, cur->name, cur->percentage);
        int rollno;
        printf("Enter Roll No to modify: ");
        scanf("%d", &rollno);

        target = find_by_rollno(rollno);
        if (target == NULL) {
            printf("Roll No %d not found.\n", rollno);
            return;
        }

    } else {
        printf("Invalid choice.\n");
        return;
    }
    char field;
    printf("\nEnter which field to modify\n");
    printf("N/n\t:  Name\n");
    printf("P/p\t:  Percentage\n");
    printf("Enter Your Choice: ");
    scanf(" %c", &field);
    field = tolower((unsigned char)field);

    if (field == 'n') {
        printf("Enter new Name: ");
        scanf(" %[^\n]", target->name);     
        printf("Name updated successfully.\n");
        stud_save();   

    } else if (field == 'p') {
        printf("Enter new Percentage: ");
        scanf("%f", &target->percentage);   
        printf("Percentage updated successfully.\n");
        stud_save();   

    } else {
        printf("Invalid choice.\n");
    }
}

