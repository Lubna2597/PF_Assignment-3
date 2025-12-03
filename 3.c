#include<stdio.h>
#include<string.h>
	typedef struct records{
		int id;
		char name[15];
		char designation[15];
		float salary;
	}e;
void displayEmployees(e arr[],int n){

for(int  i=0;i<n;i++){
	printf("\n===Employee %d===\n",i);
	printf("Employee id: %d\n",arr[i].id);
	printf("Employee name: %s\n",arr[i].name);
	printf("Employee designation: %s\n",arr[i].designation);
	printf("Employee salary: %f\n",arr[i].salary);
	
}
}

void findHighestSalary(e arr[],int n){
	float highest=arr[0].salary;
	int index=0;
	for(int i=1;i<n;i++){
		if(arr[i].salary>highest){
			highest=arr[i].salary;	
			index=i;
		}
	}
	printf("\n===Employee with highest Salary===\n");
	printf("Employee id: %d\n",arr[index].id);
	printf("Employee name: %s\n",arr[index].name);
	printf("Employee designation: %s\n",arr[index].designation);
	printf("Employee salary: %f\n",arr[index].salary);
}

void searchEmployee(e arr[],int n){
	int choice;
	int idFind;
	int index;
	char nameFind[15];
	printf("Choose 0 if you want to search by id and 1 if by name");
	scanf("%d",&choice);
	if(choice==0){
		printf("Enter id: ");
		scanf("%d",&idFind);
		for(int i=0;i<n;i++){
			if(arr[i].id==idFind){
				index=i;
				break;
			}

		}
	}
	else if(choice==1){
		printf("Enter name: ");
		scanf("%s",nameFind);
		for(int i=0;i<n;i++){
			if(strcmp(arr[i].name,nameFind)==0){
				index=i;
				break;
			}

		}
	}

	
	printf("\n===Employee You searched for===\n");
	printf("Employee id: %d\n",arr[index].id);
	printf("Employee name: %s\n",arr[index].name);
	printf("Employee designation: %s\n",arr[index].designation);
	printf("Employee salary: %f\n",arr[index].salary);
	
	
}
void salaryBonus(e arr[],int n){
	for(int i=0;i<n;i++){
		if(arr[i].salary<50000){
			arr[i].salary=arr[i].salary*1.1;
		}
	}
}





int main(){

	int n;
	printf("Enter number of employees of which you want to enter data: ");
	scanf("%d",&n);
	e arr[n];
	for(int i=0;i<n;i++){
		printf("Enter Employee id: ");
		scanf("%d",&arr[i].id);
		printf("Enter Employee name: ");
		scanf("%s",arr[i].name);
		printf("Enter Employee designation: ");
		scanf("%s",arr[i].designation);
		printf("Enter Employee salary: ");
		scanf("%f",&arr[i].salary);
		
	}
displayEmployees(arr,n);
findHighestSalary(arr,n);
searchEmployee(arr,n);	
salaryBonus(arr,n);
displayEmployees(arr,n);
}