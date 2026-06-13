#include "student.h"
void stud_save(void)
{
    FILE *fp = fopen(DB_FILE, "w");
    if (fp == NULL) {
        printf("Error: Cannot open %s for writing!\n", DB_FILE);
        return;
    }

    Student *cur = head;
    int count = 0;

    while (cur != NULL) {
        fprintf(fp, "%d\n",   cur->rollno);
        fprintf(fp, "%s\n",   cur->name);
        fprintf(fp, "%.2f\n", cur->percentage);
        cur = cur->next;
        count++;
    }
    fclose(fp);  
    printf("[Auto-Saved] %d record(s) updated in \"%s\"\n", count, DB_FILE);
/*
    FILE *fp1 = fopen(box, "w");
    if (fp == NULL){
	    printf("Error: Cannot open %s for writing...\n", box);
	    return;
    }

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

    fclose(fp1);
*/







}
void stud_load(void)
{
    FILE *fp = fopen(DB_FILE, "r");
    if (fp == NULL)
        return;  

    int   rollno;
    char  name[MAX_NAME];
    float percentage;
    int   count = 0;
    while (fscanf(fp, "%d\n", &rollno) == 1) {

        fgets(name, MAX_NAME, fp);
        name[strcspn(name, "\n")] = '\0';  

        fscanf(fp, "%f\n", &percentage);
        Student *newnode = (Student *)malloc(sizeof(Student));
        if (newnode == NULL) break;

        newnode->rollno     = rollno;
        strcpy(newnode->name, name);
        newnode->percentage = percentage;
        newnode->next       = NULL;
        if (head == NULL) {
            head = newnode;
        } else {
            Student *cur = head;
            while (cur->next != NULL)
                cur = cur->next;
            cur->next = newnode;
        }
        count++;
    }

    fclose(fp);
    if (count > 0)
        printf("Loaded %d record(s) from \"%s\"\n", count, DB_FILE);
}
void stud_exit(void)
{
    char choice;
    printf("\nEnter\n");
    printf("S/s\t:  Save and Exit\n");
    printf("E/e\t:  Exit Without Saving\n");
    printf("Enter Your Choice: ");
    scanf(" %c", &choice);
    choice = tolower((unsigned char)choice);

    if (choice == 's') {
        stud_save();           
        printf("Goodbye!\n");
        exit(0);               
    } else if (choice == 'e') {
        printf("Exiting. Goodbye!\n");
        exit(0);

    } else {
        printf("Invalid choice. Returning to menu.\n");
    }
}
void stud_sort(void)
{
    if (head == NULL || head->next == NULL) {
        printf("\nNeed at least 2 records to sort.\n");
        return;
    }

    char choice;
    printf("\nEnter\n");
    printf("N/n\t:  Sort with Name\n");
    printf("P/p\t:  Sort with Percentage\n");
    printf("Enter Your Choice: ");
    scanf(" %c", &choice);
    choice = tolower((unsigned char)choice);

    if (choice != 'n' && choice != 'p') {
        printf("Invalid choice.\n");
        return;
    }
    int swapped;
    Student *cur;

    do {
        swapped = 0;
        for (cur = head; cur->next != NULL; cur = cur->next) {

            int should_swap = 0;

            if (choice == 'n')
                should_swap = (strcasecmp(cur->name, cur->next->name) > 0);
            else
                should_swap = (cur->percentage > cur->next->percentage);

            if (should_swap) {
                
                int tmp_roll          = cur->rollno;
                cur->rollno           = cur->next->rollno;
                cur->next->rollno     = tmp_roll;

                float tmp_pct         = cur->percentage;
                cur->percentage       = cur->next->percentage;
                cur->next->percentage = tmp_pct;

                char tmp_name[MAX_NAME];
                memcpy(tmp_name,          cur->name,       MAX_NAME);
                memcpy(cur->name,         cur->next->name, MAX_NAME);
                memcpy(cur->next->name,   tmp_name,        MAX_NAME);

                swapped = 1;   
            }
        }
    } while (swapped);   

    printf("List sorted successfully.\n");
    stud_save();  
}
void stud_delete_all(void)
{
    if (head == NULL) {
        printf("\nList is already empty.\n");
        return;
    }

    char confirm;
    printf("Delete ALL records? (Y/N): ");
    scanf(" %c", &confirm);
    if (tolower((unsigned char)confirm) != 'y') {
        printf("Cancelled.\n");
        return;
    }

    Student *cur = head;
    while (cur != NULL) {
        Student *temp = cur->next;  
        free(cur);                  
        cur = temp;                  
    }
    head = NULL;   

    printf("All records deleted.\n");
    stud_save();   
}
void stud_reverse(void)
{
    if (head == NULL || head->next == NULL) {
        printf("\nNeed at least 2 records to reverse.\n");
        return;
    }
    Student *prev = NULL;
    Student *cur  = head;
    Student *next = NULL;

    while (cur != NULL) {
        next      = cur->next;   
        cur->next = prev;        
        prev      = cur;         
        cur       = next;        
    }

    head = prev;

    printf("List reversed successfully.\n");
    stud_save();   
}

