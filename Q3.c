#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/wait.h>
#include<time.h>
#include<pthread.h>
#include<semaphore.h>
#include<fcntl.h>

int *turn; //Manages turns of process
bool *interested; //Check if a process wants to use the critical section
int num=0; //Variable number to manipulate
int total; //Total processes

void *Inc(void *ids)
{
	int id=*(int *)ids;
	int index=id-1; //Set array index
	interested[index]=true; //If it wants to use critical section
	turn[index]=id; //Put its id in turn
	for(int j=0;j<total;j++)
	{
		while(j!=index && interested[j] && turn[j]<=turn[index]); //Busy wait
	}
	num++;
	printf("Thread %d incrementing num to %d\n", id,num);
	interested[index]=false;
	return NULL;
}
void *Dec(void *ids)
{
	int id=*(int *)ids;
	int index=id-1; //Set array index
	interested[index]=true; //If it wants to use critical section
	turn[index]=id;//Put its id in turn
	for(int j=0;j<total;j++)
	{
		while(j!=index && interested[j] && turn[j]<=turn[index]); //Busy wait
	}
	num--;
	printf("Thread %d decrementing num to %d\n", id,num);
	interested[index]=false;
	return NULL;
}

int main(int argc,char *arr[])
{
	if(argc<3)
	{
		printf("Argument error\n");
	}
	int plus=atoi(arr[1]);
	int minus=atoi(arr[2]);
	total=plus+minus;
	turn=(int *)malloc(sizeof(int)*total);
	interested=(bool *)malloc(sizeof(bool)*total);
	pthread_t thread[total];
	int id[total];
	for(int i=0;i<plus;i++)
	{
		id[i]=i+1;
		pthread_create(&thread[i],NULL,Inc,&id[i]);
	}
	for(int i=plus;i<total;i++)
	{
		id[i]=i+1;
		pthread_create(&thread[i],NULL,Dec,&id[i]);
	}
	for(int i=0;i<total;i++)
	{
		pthread_join(thread[i],NULL);
	}
	free(turn);
	free(interested);
	printf("Final number: %d\n",num);
	return 0;
}
