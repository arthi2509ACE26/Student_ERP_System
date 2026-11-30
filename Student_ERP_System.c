#include <stdio.h>
#include <string.h>

#define MAX 100
#define FILE_NAME "students.dat"

struct Student
{
    int rollNo;
    char name[50];
    char department[30];
    float marks[3];
    int attended;
    int total;
};

struct Student students[MAX];
int count = 0;

// Clear input buffer
void clearInputBuffer()
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

// Read names and department with spaces
void readLine(char str[], int size)
{
    fgets(str, size, stdin);
    str[strcspn(str, "\n")] = '\0';
}

// Load records from file
void loadStudents()
{
    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL)
    {
        count = 0;
        return;
    }

    count = 0;

    while (count < MAX &&
           fread(&students[count],
                 sizeof(struct Student), 1, fp) == 1)
    {
        count++;
    }

    fclose(fp);
}

// Save all records to file
void saveStudents()
{
    FILE *fp = fopen(FILE_NAME, "wb");

    if (fp == NULL)
    {
        printf("File opening error!\n");
        return;
    }

    fwrite(students, sizeof(struct Student),
           count, fp);

    fclose(fp);
}

// Find student using roll number
int findStudent(int roll)
{
    int i;

    for (i = 0; i < count; i++)
    {
        if (students[i].rollNo == roll)
            return i;
    }

    return -1;
}

// Add student
void addStudent()
{
    int i;

    if (count >= MAX)
    {
        printf("Student limit reached!\n");
        return;
    }

    struct Student s;

    printf("\nEnter Roll Number: ");
    scanf("%d", &s.rollNo);
    clearInputBuffer();

    if (findStudent(s.rollNo) != -1)
    {
        printf("Roll number already exists!\n");
        return;
    }

    printf("Enter Student Name: ");
    readLine(s.name, sizeof(s.name));

    printf("Enter Department: ");
    readLine(s.department, sizeof(s.department));

    for (i = 0; i < 3; i++)
    {
        do
        {
            printf("Enter Marks in Subject %d (0-100): ", i + 1);
            scanf("%f", &s.marks[i]);

            if (s.marks[i] < 0 || s.marks[i] > 100)
                printf("Invalid marks! Try again.\n");

        } while (s.marks[i] < 0 || s.marks[i] > 100);
    }

    do
    {
        printf("Enter Total Classes: ");
        scanf("%d", &s.total);

        printf("Enter Attended Classes: ");
        scanf("%d", &s.attended);

        if (s.total < 0 || s.attended < 0 ||
            s.attended > s.total)
        {
            printf("Invalid attendance! Try again.\n");
        }

    } while (s.total < 0 || s.attended < 0 ||
             s.attended > s.total);

    students[count] = s;
    count++;

    saveStudents();

    printf("\nStudent Added Successfully!\n");
}

// Display all students
void viewStudents()
{
    int i, j;
    float percentage, attendance;

    if (count == 0)
    {
        printf("\nNo student records found!\n");
        return;
    }

    for (i = 0; i < count; i++)
    {
        printf("\n----------------------------\n");
        printf("Roll Number: %d\n", students[i].rollNo);
        printf("Name: %s\n", students[i].name);
        printf("Department: %s\n", students[i].department);

        float totalMarks = 0;

        for (j = 0; j < 3; j++)
        {
            printf("Subject %d Marks: %.2f\n",
                   j + 1, students[i].marks[j]);

            totalMarks += students[i].marks[j];
        }

        percentage = totalMarks / 3;

        printf("Average: %.2f%%\n", percentage);

        if (students[i].total > 0)
        {
            attendance =
                (float)students[i].attended /
                students[i].total * 100;

            printf("Attendance: %.2f%%\n", attendance);
        }
        else
        {
            printf("Attendance: Not recorded\n");
        }
    }
}

// Search student
void searchStudent()
{
    int roll, index;

    printf("\nEnter Roll Number to Search: ");
    scanf("%d", &roll);

    index = findStudent(roll);

    if (index == -1)
    {
        printf("Student Not Found!\n");
    }
    else
    {
        printf("\nStudent Found!\n");
        printf("Name: %s\n", students[index].name);
        printf("Department: %s\n",
               students[index].department);
        printf("Roll Number: %d\n",
               students[index].rollNo);
    }
}

// Update marks
void updateMarks()
{
    int roll, index, i;

    printf("\nEnter Roll Number: ");
    scanf("%d", &roll);

    index = findStudent(roll);

    if (index == -1)
    {
        printf("Student Not Found!\n");
        return;
    }

    for (i = 0; i < 3; i++)
    {
        do
        {
            printf("Enter New Marks for Subject %d: ", i + 1);
            scanf("%f", &students[index].marks[i]);

            if (students[index].marks[i] < 0 ||
                students[index].marks[i] > 100)
                printf("Marks must be between 0 and 100!\n");

        } while (students[index].marks[i] < 0 ||
                 students[index].marks[i] > 100);
    }

    saveStudents();

    printf("Marks Updated Successfully!\n");
}

// Update attendance
void updateAttendance()
{
    int roll, index;

    printf("\nEnter Roll Number: ");
    scanf("%d", &roll);

    index = findStudent(roll);

    if (index == -1)
    {
        printf("Student Not Found!\n");
        return;
    }

    do
    {
        printf("Enter Total Classes: ");
        scanf("%d", &students[index].total);

        printf("Enter Attended Classes: ");
        scanf("%d", &students[index].attended);

        if (students[index].total < 0 ||
            students[index].attended < 0 ||
            students[index].attended > students[index].total)
        {
            printf("Invalid attendance! Try again.\n");
        }

    } while (students[index].total < 0 ||
             students[index].attended < 0 ||
             students[index].attended > students[index].total);

    saveStudents();

    printf("Attendance Updated Successfully!\n");
}

// Main function
int main()
{
    int choice;

    loadStudents();

    while (1)
    {
        printf("\n================================\n");
        printf("       STUDENT ERP SYSTEM       \n");
        printf("================================\n");

        printf("1. Add Student\n");
        printf("2. View All Students\n");
        printf("3. Search Student\n");
        printf("4. Update Marks\n");
        printf("5. Update Attendance\n");
        printf("6. Exit\n");

        printf("\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                viewStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateMarks();
                break;

            case 5:
                updateAttendance();
                break;

            case 6:
                saveStudents();
                printf("Thank You for Using Student ERP!\n");
                return 0;

            default:
                printf("Invalid Choice! Try Again.\n");
        }
    }

    return 0;
}
