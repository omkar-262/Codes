#include<stdio.h>
#include<stdlib.h>

#define MAX 5

int stack[MAX];
int top = -1 ;

void push () {
int packageID;
if(top == MAX-1)
{
printf("Stack is Overflow. \n");
} else {
printf("Write packageID");
scanf("%d", &packageID);
top++ ;
stack[top]=packageID ;
printf("Package %d pushed to Stack.\n " , packageID);
}
}

void pop () {
if(top == -1)
{
printf("Stack is Underflow");
} else {
printf("Package %d popped from stack.\n " ,stack[top]);
top-- ;
}
}


void display () {
if (top == -1)
{
printf("Stack is Empty.\n");
} else {
printf("Current Package Stack (Top to Bottom): \n");
}
for(int i=top; i>=0; i--)
{
printf("| Package %4d |\n",stack[i]);
}
}

int main () {
int mainChoice, subChoice; 

do {
printf("\n=== Post Office Parcel Handling System ===\n");
printf("1. Push Package\n");
printf("2. Pop Package\n");
printf("3. Display Stack\n");
printf("4. Exit\n");
printf("Choose handling model: ");
scanf("%d", &mainChoice);

switch(mainChoice) {
case 1:
push();
break;
case 2:
pop();
break;
case 3:
display();
break;
case 4:
printf("Exiting the program.\n");
exit(0);
default:
printf("Invalid choice. Please try again.\n");
}
} while(1);

return 0;
}