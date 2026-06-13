#include "student.h"  
Student *head = NULL;  
static void print_menu(void)
{
    printf("\n\t*************************************");
    printf("\n\t|   **** STUDENT RECORD MENU ****   |\n");
    printf("\t|  A/a\t:  Add New Record           |\n");
    printf("\t|  D/d\t:  Delete A Record          |\n");
    printf("\t|  S/s\t:  Show the List            |\n");
    printf("\t|  M/m\t:  Modify A Record          |\n");
    printf("\t|  V/v\t:  Save                     |\n");
    printf("\t|  E/e\t:  Exit                     |\n");
    printf("\t|  T/t\t:  Sort the List            |\n");
    printf("\t|  L/l\t:  Delete All the Records   |\n");
    printf("\t|  R/r\t:  Reverse the List         |\n");
    printf("\t*************************************");
    printf("\nEnter Your Choice: ");
}
int main(void)
{
    char choice;

    printf("\n=== Student Record Management System ===\n");
    printf("Data file : %s\n", DB_FILE);
    printf("Auto-saves on every add / delete / modify\n");
    printf("=========================================\n");
    
    stud_load();    

    while (1) {
        print_menu();

        scanf(" %c", &choice);

        choice = tolower((unsigned char)choice);

        switch (choice) {
            case 'a': stud_add();        break;
            case 'd': stud_del();        break;
            case 's': stud_show();       break;
            case 'm': stud_mod();        break;
            case 'v': stud_save();       break;   /* manual save still works */
            case 'e': stud_exit();       break;   /* calls exit(0) internally */
            case 't': stud_sort();       break;
            case 'l': stud_delete_all(); break;
            case 'r': stud_reverse();    break;
            default:
                printf("Invalid choice! Please enter a valid option.\n");
        }
    }

    return 0;  
}
