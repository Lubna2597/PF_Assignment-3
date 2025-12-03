#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>

	typedef struct book{
		int id;
		int score;
		time_t lastAccessed;
	}b ; 
	
	void add(b *shelf,int n,int *size){

		b temp;
		printf("Enter book id: ");
		scanf("%d",&temp.id);
		printf("Enter book popularity score: ");
		scanf("%d",&temp.score);
		temp.lastAccessed=time(NULL);
	int found =0;	
	for(int i=0;i<*size;i++){
		if(shelf[i].id==temp.id){
		shelf[i].score=temp.score;	
		shelf[i].lastAccessed=temp.lastAccessed;
		found=1;
		break;
		
	}}
	if(!found){
		shelf[*size]=temp;
		(*size)++;
	}

		
		
	}
	void access(b*shelf,int *size){
		b temp;
		printf("Enter book id: ");
		scanf("%d",&temp.id);
		int found=0;
		int index;
		for(int i=0;i<*size;i++){
			if(temp.id==shelf[i].id){
				found=1;
				index=i;
				break;
				
			}

		}
		if(found){
			printf("%d\n",shelf[index].score);
			shelf[index].lastAccessed=time(NULL);
		}
		else{
			printf("-1\n");
		}
		
	}
	int main(){
		b*shelf;

		int size=0;

		int n,Q;

		char choice[8];
		printf("Enter the capacity of books: \n");
		scanf("%d",&n);
		printf("Enter how many types you want to perform operation: \n");
		scanf("%d",&Q);
		shelf=malloc(n*sizeof(b));
		for(int i=0;i<Q;i++){
			printf("access or add: ");
			scanf("%s",choice);
			if(strcasecmp(choice,"add")==0){
				if(size>=n){
					int position =0;
					time_t small=shelf[0].lastAccessed;
					for(int i=1;i<size;i++){
						if(shelf[i].lastAccessed<small){
							small=shelf[i].lastAccessed;
							position=i;
									}
					}

							for(int j=position;j<size-1;j++){
								shelf[j]=shelf[j+1];

								
							}
							size--;
							add(shelf,n,&size);
							
				

				}
				else{
			
				add(shelf,n,&size);
				
			
			}
			}
			else if(strcasecmp(choice,"access")==0){
				access(shelf,&size);
			}
			else{
				printf("Invalid");
			}
		}
		
return 0;}