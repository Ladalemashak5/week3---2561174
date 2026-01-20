#include <stdio.h>
#include <string.h>

#define STUDENTS 10
#define SUBJECTS 5

struct Student
{
    int roll;
    char name[30];
    int marks[SUBJECTS];
    int total;
    float average;
};

struct Student s[STUDENTS];
int count = 0;

// Function Declarations
void addStudent();
void displayResult();
void topThree();
void subjectToppers();

int main()
{
    int choice;

    do
    {
        printf("\n------ Student Result Menu ------\n");
        printf("1. Add Student Details\n");
        printf("2. Display Result Table\n");
        printf("3. Display Top 3 Rank Students\n");
        printf("4. Display Subject Toppers\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            addStudent();
            break;
        case 2:
            displayResult();
            break;
        case 3:
            topThree();
            break;
        case 4:
            subjectToppers();
            break;
        case 5:
            printf("Exiting Program...\n");
            break;
        default:
            printf("Invalid Choice!\n");
        }
    } while (choice != 5);

    return 0;
}

// Add Student
void addStudent()
{
    int i;

    if (count >= STUDENTS)
    {
        printf("Student limit reached!\n");
        return;
    }

    printf("\nEnter Roll No: ");
    scanf("%d", &s[count].roll);

    printf("Enter Name: ");
    scanf("%s", s[count].name);

    s[count].total = 0;

    for (i = 0; i < SUBJECTS; i++)
    {
        printf("Enter marks of Subject %d: ", i + 1);
        scanf("%d", &s[count].marks[i]);
        s[count].total += s[count].marks[i];
    }

    s[count].average = s[count].total / (float)SUBJECTS;
    count++;

    printf("Student Added Successfully!\n");
}

// Display Result Table
void displayResult()
{
    int i;

    if (count == 0)
    {
        printf("No records found!\n");
        return;
    }

    printf("\nRoll\tName\tTotal\tAverage\n");
    printf("--------------------------------\n");

    for (i = 0; i < count; i++)
    {
        printf("%d\t%s\t%d\t%.2f\n",
               s[i].roll, s[i].name, s[i].total, s[i].average);
    }
}

// Top 3 Rank Students
void topThree()
{
    int i, j;
    struct Student temp;

    if (count < 3)
    {
        printf("At least 3 students required!\n");
        return;
    }

    // Sort by average (Descending)
    for (i = 0; i < count - 1; i++)
    {
        for (j = i + 1; j < count; j++)
        {
            if (s[i].average < s[j].average)
            {
                temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }
    }

    printf("\nTop 3 Rank Students:\n");
    for (i = 0; i < 3; i++)
    {
        printf("Rank %d: %s (Average: %.2f)\n",
               i + 1, s[i].name, s[i].average);
    }
}

// Subject Toppers
void subjectToppers()
{
    int i, j, max;
    char topper[30];

    if (count == 0)
    {
        printf("No records found!\n");
        return;
    }

    printf("\nSubject Toppers:\n");

    for (j = 0; j < SUBJECTS; j++)
    {
        max = s[0].marks[j];
        strcpy(topper, s[0].name);

        for (i = 1; i < count; i++)
        {
            if (s[i].marks[j] > max)
            {
                max = s[i].marks[j];
                strcpy(topper, s[i].name);
            }
        }

        printf("Subject %d: %s (%d marks)\n", j + 1, topper, max);
    }
}