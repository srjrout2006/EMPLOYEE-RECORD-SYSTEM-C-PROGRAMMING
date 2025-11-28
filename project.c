// COMMENTED EMPLOYEE RECORD SYSTEM IN C
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Structure for storing employee details
struct Employee {
 int id;
 char name[50];
 float salary;
};
// Function declarations
void addEmployee();
void displayEmployees();
void searchEmployee();
void deleteEmployee();
void updateEmployee();
void printLine();
// Print formatting line
void printLine() {
 printf("------------------------------------------------------------\n");
}
// Main menu
int main() {
 int choice;
 while (1) {
 printLine();
 printf(" EMPLOYEE RECORD SYSTEM\n");
 printLine();
 printf("1. Add Employee\n");
 printf("2. Display All Employees\n");
 printf("3. Search Employee\n");
 printf("4. Delete Employee\n");
 printf("5. Update Employee\n");
 printf("6. Exit\n");
 printLine();
 printf("Enter choice: ");
 scanf("%d", &choice);
 switch (choice) {
 case 1: addEmployee(); break;
 case 2: displayEmployees(); break;
 case 3: searchEmployee(); break;
 case 4: deleteEmployee(); break;
 case 5: updateEmployee(); break;
 case 6: exit(0);
 default: printf("Invalid choice! Try again.\n");
 }
 }
}
// Add employee
void addEmployee() {
 FILE *fp = fopen("employee.dat", "ab");
 struct Employee emp;
 printf("\nEnter Employee ID: ");
 scanf("%d", &emp.id);
 printf("Enter Name: ");
 getchar();
 fgets(emp.name, 50, stdin);
 emp.name[strcspn(emp.name, "\n")] = 0;
 printf("Enter Salary: ");
 scanf("%f", &emp.salary);
 fwrite(&emp, sizeof(emp), 1, fp);
 fclose(fp);
 printf("Employee added successfully!\n");
}
// Display all employees
void displayEmployees() {
 FILE *fp = fopen("employee.dat", "rb");
 struct Employee emp;
 if (!fp) {
 printf("\nNo records found!\n");
 return;
 }
 printLine();
printf(" EMPLOYEE LIST\n");
 printLine();
 printf("%-10s %-25s %-10s\n", "ID", "Name", "Salary");
 printLine();
 while (fread(&emp, sizeof(emp), 1, fp)) {
 printf("%-10d %-25s %-10.2f\n", emp.id, emp.name, emp.salary);
 }
 printLine();
 fclose(fp);
}
// Search employee by ID
void searchEmployee() {
 FILE *fp = fopen("employee.dat", "rb");
 struct Employee emp;
 int id, found = 0;
 if (!fp) {
 printf("No records found!\n");
 return;
 }
 printf("\nEnter Employee ID to search: ");
 scanf("%d", &id);
 while (fread(&emp, sizeof(emp), 1, fp)) {
 if (emp.id == id) {
 printf("Record Found!\n");
 printf("ID: %d | Name: %s | Salary: %.2f\n",
 emp.id, emp.name, emp.salary);
 found = 1;
 break;
 }
 }
 if (!found)
 printf("Employee not found!\n");
 fclose(fp);
}
// Delete employee
void deleteEmployee() {
 FILE *fp = fopen("employee.dat", "rb");
 FILE *temp = fopen("temp.dat", "wb");
 struct Employee emp;
 int id, found = 0;
 if (!fp) {
 printf("No records found!\n");
 return;
 }
 printf("\nEnter Employee ID to delete: ");
 scanf("%d", &id);
 while (fread(&emp, sizeof(emp), 1, fp)) {
 if (emp.id != id) {
 fwrite(&emp, sizeof(emp), 1, temp);
 } else {
 found = 1;
 }
 }
 fclose(fp);
 fclose(temp);
 remove("employee.dat");
 rename("temp.dat", "employee.dat");
 if (found)
printf("Employee deleted successfully!\n");
 else
 printf("Employee not found!\n");
}
// Update employee
void updateEmployee() {
 FILE *fp = fopen("employee.dat", "rb+");
 struct Employee emp;
 int id, found = 0;
 if (!fp) {
 printf("No records found!\n");
 return;
 }
 printf("\nEnter Employee ID to update: ");
 scanf("%d", &id);
 while (fread(&emp, sizeof(emp), 1, fp)) {
 if (emp.id == id) {
 found = 1;
 printf("Enter new Name: ");
 getchar();
 fgets(emp.name, 50, stdin);
 emp.name[strcspn(emp.name, "\n")] = 0;
 printf("Enter new Salary: ");
 scanf("%f", &emp.salary);
 fseek(fp, -sizeof(emp), SEEK_CUR);
 fwrite(&emp, sizeof(emp), 1, fp);
 printf("Employee updated successfully!\n");
 break;
 }
 }
 if (!found)
 printf("Employee not found!\n");
 fclose(fp);
}