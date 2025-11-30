#include<stdio.h>
#include<string.h>

typedef struct employee {
	int id;
	char name[50];
	char designation[50];
	int salary;
}emp;

void  dispemp(emp e[], int n){
	printf("\n---Employee Details---\n");
	for(int i=0; i<n; i++){
		printf("\nName: %s\t ID: %d\t Designation: %s\t Salary: %d\n",e[i].name, e[i].id, e[i].designation,e[i].salary);
	}
}

void findhisalary(emp e[], int n){
	int max =0;
	for(int i=1; i<n; i++){
		if(e[i].salary > e[max].salary){
			max = i;
		}
	}
	printf("Employee with the highest salary is:\n");
	printf("\nName: %s\t ID: %d\t Designation: %s\t Salary: %d\n\n\n",e[max].name, e[max].id, e[max].designation,e[max].salary);
}

void searchname(emp e[], int n){
	char name[50];
	int found[50];
	int count =0;
	printf("Enter the name of employee to serach.\n");
	scanf(" %[^\n]", name);
	
	for(int i=0; i<n; i++){
		if(strcmp(name, e[i].name)==0){
			found[count++]=i;
			
		}
	}
	if(count ==0){
		printf("No Employee with the name %s found!\n",name);
		return;
	}
	printf("\nThe details of employees with the entered name are:\n");
	for(int j=0; j<count; j++){
		int idx = found[j];
		printf("\nName: %s\t ID: %d\t Designation: %s\t Salary: %d\n\n\n",e[idx].name, e[idx].id, e[idx].designation,e[idx].salary);
	}
	
}

void searchid(emp e[], int n){
	int id;
	int found = -1;
	
	printf("Enter the id of employee to serach.\n");
	scanf("%d",&id);
	for(int i=0; i<n; i++){
		if(e[i].id == id ){
			found = i;
			break;
		}
	}
	if(found == -1){
		printf("No Employee with the ID %d found!\n",id);
		return;
	}
	
    printf("Employee with ID %d:\n", id);
    printf("Name: %s  Designation: %s  Salary: %d\n\n\n",e[found].name, e[found].designation, e[found].salary);
}

void addemp(emp e[], int *n){
	int i =*n;
	if(*n >= 100){
       printf("Cannot add more employees. Maximum reached.\n");
       return;
    }

	printf("Enter name :\n");
	scanf(" %[^\n]", e[i].name);
	
	printf("Enter ID:\n");
	scanf("%d",&e[i].id);
	printf("Enter designation:\n");
	scanf("%s",e[i].designation);
	printf("Enter salary:\n");
	scanf("%d",&e[i].salary);
	(*n)++;
	printf("Employee added succesfuly.\n");
}

int main(){
	int ch,n;
	emp e[100]; // maximum employees
	printf("Enter the number of employees.\n");
	scanf("%d",&n);
	

	
	for (int i = 0; i < n; i++) {
        printf("\nEnter details for employee %d:\n", i + 1);

        printf("Name: ");
        scanf(" %[^\n]", e[i].name);

        printf("ID: ");
        scanf("%d", &e[i].id);

        printf("Designation: ");
        scanf("%s", e[i].designation);

        printf("Salary: ");
        scanf("%d", &e[i].salary);
    }

	
do{
	printf("~~~ABC COMPANY MENU~~~\n");
	printf("Enter your choice\n");
	printf("1. To display employee details.\n");
	printf("2. To display detail of employee with highest salary.\n");
	printf("3. To search an employee by name.\n");
	printf("4. To search an employee by ID.\n");
	printf("5. To add employee details.\n");
	printf("6. To Exit.\n");
	scanf("%d",&ch);
	switch(ch){
		case 1:
			dispemp(e, n);
			break;
		case 2:
			findhisalary(e, n);
			break;
		case 3:
			searchname(e, n);
			break;
		case 4:
			searchid(e, n);
			break;
		case 5:
			addemp(e, &n);
			break;
		case 6:
			printf("Exiting...\n~~~Thank You~~~");
			break;
		default:
		    printf("Invalid Choice!");
			
	}
}while(ch != 6);
	
	return 0;
}

//BONUS CONDITION;

//void bonus(emp e[], int n, int threshold, float percent);
//insert a for loop and check the salary if it is less than threshold 
//apply bonus 