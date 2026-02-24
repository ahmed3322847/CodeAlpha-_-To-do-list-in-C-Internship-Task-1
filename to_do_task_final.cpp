#include <stdio.h>
#include <string.h>

void addtask()
{
    FILE *ptr = fopen("Tasklist.txt", "a"); // append
    if (ptr == NULL)
    {
        printf("FILE NOT OPENED\n");
        return;
    }

    int id;
    char ch[100], status[30];

    printf("Enter task id: ");
    scanf("%d", &id);
    printf("Enter task: ");
    scanf(" %[^\n]", ch);
    printf("Enter status: ");
    scanf(" %[^\n]", status);

    fprintf(ptr, "%d %s %s\n", id, ch, status);
    printf("Task added successfully.\n\n");
    fclose(ptr);
}

void edittask()
{
    FILE *ptr = fopen("Tasklist.txt", "r"); // read
    FILE *ptr1 = fopen("temp.txt", "w");    // write
    if (ptr == NULL || ptr1 == NULL)
    {
        printf("File error\n");
        return;
    }

    int id;
    int editid;
    int found = 0;
    char task[100];
    char newtask[100];
    char status[30];

    printf("Enter the task id to edit: ");
    scanf("%d", &editid);

    while (fscanf(ptr, "%d %s %s", &id, task, status) != EOF)
    {
        if (id == editid)
        {
            printf("Enter the new task: ");
            scanf(" %[^\n]", newtask);
            fprintf(ptr1, "%d %s %s\n", id, newtask, status);
            found = 1;
            printf("Task updated successfully.\n");
        }
        else
        {
            fprintf(ptr1, "%d %s %s\n", id, task, status);
        }
    }

    if (!found)
        printf("No such ID exists.\n");

    fclose(ptr);
    fclose(ptr1);

    if (found == 1)
    {
        remove("Tasklist.txt");
        rename("temp.txt", "Tasklist.txt");
    }
}

void completedtask()
{
    FILE *ptr;
    FILE *ptr1;
    int id, markid;
    char task[100], status[30];

    ptr = fopen("Tasklist.txt", "r");
    if (ptr == NULL)
    {
        printf("No file exists\n");
        return;
    }

    ptr1 = fopen("temp.txt", "w");
    if (ptr1 == NULL)
    {
        printf("Cannot open temp file\n");
        fclose(ptr);
        return;
    }
    printf("Enter the task id to mark: ");
    scanf("%d", &markid);

    while (fscanf(ptr, "%d %s %s", &id, task, status) != EOF) // EOF END OF FILE
    {
        if (id == markid)
        {
            printf("Current task: %s | Current status: %s\n", task, status);
            printf("Enter new status [completed/pending]: ");
            scanf(" %[^\n]", status);
            fprintf(ptr1, "%d %s %s\n", id, task, status);
            printf("Status updated successfully\n");
        }
        else
        {
            fprintf(ptr1, "%d %s %s\n", id, task, status); // EOF END OF FILE
        }
    }

    fclose(ptr);
    fclose(ptr1);
    remove("Tasklist.txt");
    rename("temp.txt", "Tasklist.txt");
}

void deletetask()
{
    FILE *ptr, *ptr1;
    char task[100], status[30];
    int id, deleteid;

    ptr = fopen("Tasklist.txt", "r");
    ptr1 = fopen("temp.txt", "w");
    if (ptr == NULL || ptr1 == NULL)
    {
        printf("File error\n");
        return;
    } // CHECK IF FILE IS NULL OR CONTAIN CONETENT
    printf("Enter the task id to delete: ");
    scanf("%d", &deleteid);

    while (fscanf(ptr, "%d %s %s", &id, task, status) != EOF) // EOF END OF FILE
    {
        if (id == deleteid)
        {
            printf("Task deleted successfully.\n");
            continue;
        }
        else
        {
            fprintf(ptr1, "%d %s %s\n", id, task, status);
        }
    }

    fclose(ptr);
    fclose(ptr1);
    remove("Tasklist.txt");
    rename("temp.txt", "Tasklist.txt");
}

void pending_completed_task()
{
    FILE *ptr;
    char task[100], status[30], statuscheck[30];
    int id;

    ptr = fopen("Tasklist.txt", "r");
    if (ptr == NULL)
    {
        printf("No file exists.\n");
        return;
    }
    printf("Enter the task status to display: ");
    scanf(" %[^\n]", statuscheck);

    while (fscanf(ptr, "%d %s %s", &id, task, status) != EOF) // EOF END OF FILE
    {
        if (strcmp(status, statuscheck) == 0)
            printf("ID: %d\nTask: %s\nStatus: %s\n\n", id, task, status);
    }

    fclose(ptr);
}

void totaltask()
{
    FILE *ptr;
    char task[100], status[30];
    int id, count = 0;

    ptr = fopen("Tasklist.txt", "r");
    if (ptr == NULL)
    {
        printf("No file exists.\n");
        return;
    }

    printf("Total tasks in file:\n\n");

    while (fscanf(ptr, "%d %s %s", &id, task, status) != EOF) // EOF :END OF FILE
    {
        printf("ID: %d\nTask: %s\nStatus: %s\n\n", id, task, status); // ID:       TASK:          STATUS:
        count++;
    }

    printf("Total number of tasks: %d\n\n", count);
    fclose(ptr);
}

int main()
{
    int n;
    while (1)
    {
        printf("\t<==========Task Action List==========> \n\n");
        printf("1- Add Task\n");
        printf("2- Mark Task Completed\n");
        printf("3- Edit Task\n");
        printf("4- Delete Task\n");
        printf("5- Show Pending/Completed\n");
        printf("6- Total Tasks\n");
        printf("7- Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &n);

        switch (n)
        {
        case 1:
            addtask();
            break;
        case 2:
            completedtask();
            break;
        case 3:
            edittask();
            break;

        case 4:
            totaltask(); // first show how many task are present in file : in case if we dont know id so it will show total task first
            deletetask();
            break;
        case 5:
            pending_completed_task();
            break;
        case 6:
            totaltask();
            break;
        case 7:
            return 0;
        default:
            printf("Invalid choice!\n");
            break;
        }
    }
    return 0;
}
