#include<stdio.h>
#include<string.h>
#include<stdlib.h>

struct record{
	int studentID;
	char fullName[100];
	char Batch[10];
	char Membership[10];
	char registrationDate[11];
	char DOB[11];
	char Interest[7];
	
} s;
int count=0;
struct record *details=NULL;

void loadDatabase(const char*filename);
void saveDatabase(const char*filename);
void addStudent(struct record s,const char*filename);
void updateStudent(int studentID);
void deleteStudent(int studentID);


int main(){

	const char * filename="members.DAT";

	details=(struct record*)malloc(1*sizeof(struct record));
	int choice;
	printf("\n---Data---\n");
	loadDatabase(filename);
	printf("\n--------\n");
	int n;
	
	do{
	
	printf("Enter:\n");
	printf("1:Register a new student \n");
	printf("2:Update membership type or batch \n");
	printf("3:Delete a student registration \n");
	printf("4:View all registrations \n");
	printf("5:Generate batch-wise report\n");
	printf("6:Exit the program \n");
	scanf("%d",&choice);
	
	switch(choice){
		case 1:
			printf("---Register a new student---- \n");	
			printf("How many students you want to add student");
			scanf("%d",&n);
			for(int i=0;i<n;i++){
		printf("Enter student id: ");
		scanf("%d",&s.studentID);
		getchar();
		printf("Enter student name: ");

		fgets(s.fullName,100,stdin);
		printf("Enter batch: ");
		scanf("%s",s.Batch);
		printf("Enter Membership type: ");
		scanf("%s",s.Membership);
		printf("Enter registration date: ");
		getchar();

        fgets(s.registrationDate,11,stdin);
		printf("Enter date of birth: ");
		getchar();

		fgets(s.DOB,11,stdin);
		printf("Enter Interest: ");
		scanf("%s",s.Interest);
		

			
			
			addStudent(s,filename);
			saveDatabase(filename);}
			break;
		case 2: 
		    printf("----Update membership type or batch--- \n");
		    int idToUpdate;
		    printf("Enter the student ID to update: ");
		    scanf("%d", &idToUpdate);
		    updateStudent(idToUpdate);
		    break;
						
		case 3: 
		    printf("----Delete a student registration---- \n");
		    int idToDelete;
		    printf("Enter the student ID to delete: ");
		    scanf("%d", &idToDelete);
		    deleteStudent(idToDelete);
		    break;
		
		case 4:
			printf("----View all registrations---- \n");
			loadDatabase(filename);
			break;
		case 5:
			printf("---Generate batch-wise report---\n");
			char batchReport[10];
			printf("Which batch report you want(CS,AI,SE,Cybersecurity)");
			scanf("%s",batchReport);
			if(strcmp(batchReport,"CS")==0){

				printf("\n---Batch CS Students----\n");
				for(int i = 0; i < count; i++) {
					if(strcmp(details[i].Batch,"CS")==0){
					
				    printf("ID: %d\n", details[i].studentID);
				    printf("Name: %s\n", details[i].fullName);
				    printf("Batch: %s\n", details[i].Batch);
				    printf("Membership: %s\n", details[i].Membership);
				    printf("Registration Date: %s\n", details[i].registrationDate);
				    printf("DOB: %s\n", details[i].DOB);
				    printf("Interest: %s\n", details[i].Interest);
				    printf("-----------------------------\n");
				}}}
				
				else if(strcmp(batchReport,"AI")==0){
			
				printf("\n---Batch AI Students----\n");
				for(int i = 0; i < count; i++) {
					if(strcmp(details[i].Batch,"AI")==0){
					
				    printf("ID: %d\n", details[i].studentID);
				    printf("Name: %s\n", details[i].fullName);
				    printf("Batch: %s\n", details[i].Batch);
				    printf("Membership: %s\n", details[i].Membership);
				    printf("Registration Date: %s\n", details[i].registrationDate);
				    printf("DOB: %s\n", details[i].DOB);
				    printf("Interest: %s\n", details[i].Interest);
				    printf("-----------------------------\n");
				}}}
				
				else if(strcmp(batchReport,"CY")==0){
				
				printf("\n---Batch CY Students----\n");
				for(int i = 0; i < count; i++) {
					if(strcmp(details[i].Batch,"CY")==0){
					
				    printf("ID: %d\n", details[i].studentID);
				    printf("Name: %s\n", details[i].fullName);
				    printf("Batch: %s\n", details[i].Batch);
				    printf("Membership: %s\n", details[i].Membership);
				    printf("Registration Date: %s\n", details[i].registrationDate);
				    printf("DOB: %s\n", details[i].DOB);
				    printf("Interest: %s\n", details[i].Interest);
				    printf("-----------------------------\n");
				}}}


				else if(strcmp(batchReport,"SE")==0){
				
				printf("\n---Batch SE Students----\n");
				for(int i = 0; i < count; i++) {
					if(strcmp(details[i].Batch,"SE")==0){
					
				    printf("ID: %d\n", details[i].studentID);
				    printf("Name: %s\n", details[i].fullName);
				    printf("Batch: %s\n", details[i].Batch);
				    printf("Membership: %s\n", details[i].Membership);
				    printf("Registration Date: %s\n", details[i].registrationDate);
				    printf("DOB: %s\n", details[i].DOB);
				    printf("Interest: %s\n", details[i].Interest);
				    printf("-----------------------------\n");
				}}

				}













			
			break;
		case 6:
			printf("---Exit the program-- \n");
			break;
	}}
	while(choice!=6);
	
	
	
	
	
return 0;

}
void loadDatabase(const char *filename){
	count=0;
	FILE *fptr;
	struct record temp;
fptr=fopen(filename,"rb");
if(fptr==NULL){
	printf("Memory allocation failed");
return;}
while(fread(&temp,sizeof(struct record),1,fptr)==1){
	(count)++;
	details=realloc(details,(count)*sizeof(struct record));
	(details)[(count)-1]=temp;
}
for(int i = 0; i < count; i++) {
    printf("ID: %d\n", details[i].studentID);
    printf("Name: %s\n", details[i].fullName);
    printf("Batch: %s\n", details[i].Batch);
    printf("Membership: %s\n", details[i].Membership);
    printf("Registration Date: %s\n", details[i].registrationDate);
    printf("DOB: %s\n", details[i].DOB);
    printf("Interest: %s\n", details[i].Interest);
    printf("-----------------------------\n");
}


fclose(fptr);
}

void saveDatabase(const char*filename){

FILE *fptr;
fptr=fopen(filename,"wb");
if(fptr==NULL){
	printf("Memory allocation failed");
}
fwrite(details,sizeof(struct record),count,fptr);

fclose(fptr);
}

void addStudent(struct record s,const char*filename){


		for(int j=0;j<count;j++){
	
			if(details[j].studentID==s.studentID){
				printf("ID already exists\n");
				
				return;
			}}

	details=(struct record *)realloc(details,(count+1)*sizeof(struct record));
	details[count]=s;
	count++;
	
	
}
void updateStudent(int studentID) {
    if (count == 0) {
        printf("No records to update.\n");
        return;
    }

    int option;
    printf("What do you want to change? \n1 Batch\n2 Membership type: ");
    scanf("%d", &option);

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (details[i].studentID == studentID) {
            found = 1;
            if (option == 1) {
                printf("Enter new batch: ");
                scanf("%s", details[i].Batch);
            } else if (option == 2) {
                printf("Enter new membership type: ");
                scanf("%s", details[i].Membership);
            } else {
                printf("Invalid option.\n");
                return;
            }
            saveDatabase("members.DAT");
            printf("Record updated successfully.\n");
            return; 
        }
    }

    if (!found) {
        printf("Student ID not found.\n");
    }
}

void deleteStudent(int studentID) {
    if (count == 0) {
        printf("No records to delete.\n");
        return;
    }

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (details[i].studentID == studentID) {
            
            for (int j = i; j < count - 1; j++) {
                details[j] = details[j + 1];
            }
            count--;
            if (count == 0) {
                
                free(details);
                details = NULL;
            } else {
                details = realloc(details, count * sizeof(struct record));
            }
            saveDatabase("members.DAT");
            printf("Student deleted successfully.\n");
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Student ID not found.\n");
    }
}
