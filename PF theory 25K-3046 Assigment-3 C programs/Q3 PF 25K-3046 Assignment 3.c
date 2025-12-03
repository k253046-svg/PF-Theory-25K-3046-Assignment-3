#include <stdio.h>
#include <string.h>

struct Employee {
    int id;
    char name[50];
    char designation[50];
    double salary;
};

void displayEmployees(struct Employee emp[], int n)
{
    int i;
    printf("\nID\tName\t\tDesignation\tSalary\n");
    for (i = 0; i < n; i++)
    {
        printf("%d\t%s\t\t%s\t%.2lf\n", emp[i].id, emp[i].name, emp[i].designation, emp[i].salary);
    }
}
void findHighestSalary(struct Employee emp[], int n)
{
    int i, index = 0;
    for (i = 1; i < n; i++)
    {
        if (emp[i].salary > emp[index].salary)
            index = i;
    }
    printf("\nEmployee with highest salary:\n");
    printf("ID: %d\nName: %s\nDesignation: %s\nSalary: %.2lf\n", emp[index].id, emp[index].name, emp[index].designation, emp[index].salary);
}

void searchEmployee(struct Employee emp[], int n)
{
    int choice, i;
    printf("\nSearch by: 1. ID  2. Name\n");
    scanf("%d", &choice);
    if (choice == 1)
    {
        int searchId, found = 0;
        printf("Enter ID to search: ");
        scanf("%d", &searchId);
        for (i = 0; i < n; i++)
        {
            if (emp[i].id == searchId)
            {
                printf("Employee Found:\nID: %d\nName: %s\nDesignation: %s\nSalary: %.2lf\n", emp[i].id, emp[i].name, emp[i].designation, emp[i].salary);
                found = 1;
                break;
            }
        }
        if (!found)
            printf("Employee with ID %d not found.\n", searchId);
    }
    else if (choice == 2)
    {
        char searchName[50];
        int found = 0;
        printf("Enter Name to search: ");
        scanf(" %[^\n]s", searchName);
        for (i = 0; i < n; i++)
        {
            if (strcmp(emp[i].name, searchName) == 0)
            {
                printf("Employee Found:\nID: %d\nName: %s\nDesignation: %s\nSalary: %.2lf\n", emp[i].id, emp[i].name, emp[i].designation, emp[i].salary);
                found = 1;
                break;
            }
        }
        if (!found)
            printf("Employee with Name '%s' not found.\n", searchName);
    }
    else
        printf("Invalid choice.\n");
}

void applyBonus(struct Employee emp[], int n, double threshold)
{
    int i;
    for (i = 0; i < n; i++)
    {
        if (emp[i].salary < threshold)
            emp[i].salary *= 1.10;
    }
}

int main()
{
    int n, i;
    printf("Enter number of employees: ");
    scanf("%d", &n);
    struct Employee emp[n];

    for (i = 0; i < n; i++)
    {
        printf("\nEnter ID: ");
        scanf("%d", &emp[i].id);
        printf("Enter Name: ");
        scanf(" %[^\n]s", emp[i].name);
        printf("Enter Designation: ");
        scanf(" %[^\n]s", emp[i].designation);
        printf("Enter Salary: ");
        scanf("%lf", &emp[i].salary);
    }

    printf("\n--- Employee Records ---\n");
    displayEmployees(emp, n);
    
    findHighestSalary(emp, n);
    searchEmployee(emp, n);
    applyBonus(emp, n, 50000);
    printf("\n--- Employee Records After Bonus ---\n");
    displayEmployees(emp, n);
    return 0;
}

