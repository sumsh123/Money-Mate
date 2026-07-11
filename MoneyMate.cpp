
#include<stdio.h>
#include <stdlib.h>
#include <string.h>

struct transaction{
	char username[50]; int categoryID; float amount; char type;
	int month,year;
};
struct user{ char username[50]; int password;};
struct transaction t[1000];
struct user users[100];
float budgets[12];
int n=0; int ucount=0;
const char *categories[]={
 "Food","Travel","Bills","Grocery","Clothes","Health","School","Fun","Self","Rent","Medical","Other"};

void color() {
#ifdef _WIN32
system("color 06");
#endif
}

void choosecolor() {
#ifdef _WIN32
    char bg[2], fg[2];
	printf("0=Black 1=Blue 2=Green 3=Aqua 4=Red 5=Purple 6=Yellow 7=White\n");
    printf("Enter background color code (0-7): ");
    scanf("%1s", bg);

    printf("0=Black 1=Blue 2=Green 3=Aqua 4=Red 5=Purple 6=Yellow 7=White\n");
    printf("Enter text color code (0-7): ");
    scanf("%1s", fg);

    char cmd[10] = "color "; 
    strcat(cmd, bg);         
    strcat(cmd, fg);         

    system(cmd);
#endif
}



void saveusers(){ //array 2 file
	FILE *fp=fopen("users.txt","w");
	if (!fp) return;
	int i; for (i=0;i<ucount;i++){
		fprintf(fp,"%s %d\n", users[i].username,  users[i].password);}
	fclose(fp);
}
	
void loadusers(){ //file 2 array
	FILE *fp=fopen("users.txt","r");
	if (!fp) return;
	ucount=0;
	while(fscanf(fp,"%s %d", users[ucount].username,&users[ucount].password)==2){ucount++;}
	fclose(fp);
}

void savebudget(){
	FILE *fp=fopen("budgets.txt","w");
	if (!fp) return;
	int i; 
	for(i=0;i<12;i++){ fprintf(fp,"%f\n",budgets[i]); }
	fclose(fp);
}

void loadbudgets(){
	FILE *fp=fopen("budgets.txt","r");
    if(!fp) return;
    int i;
    for(i=0;i<12;i++)
        fscanf(fp,"%f",&budgets[i]);
    fclose(fp);
}

void savetransac(){
	FILE *fp=fopen("transac.txt","w");
	if (!fp) return;
	int i;
	for (i=0;i<n;i++){
		struct transaction *ptr=&t[i];
		fprintf(fp, "%s %c %d %.2f %d %d\n",ptr->username, ptr->type, ptr->categoryID, ptr->amount,ptr->month,ptr->year); } //saving inputs to t[i]
	fclose(fp);
}

void loadtransac(){
	FILE *fp=fopen("transac.txt", "r");
	if (!fp) return;
	n=0;
	while (fscanf(fp, "%s %c %d %f %d %d", t[n].username,&t[n].type, &t[n].categoryID, &t[n].amount, &t[n].month, &t[n].year)==6) 
	{n++;}
	fclose(fp);
}

int signup(){ 
	char username[50]; int pwd; 
	while(1) {
		printf("Enter new username (or 0 to cancel): "); 
		scanf("%s", username);
		if(strcmp(username,"0")==0) 
		return 0; 
		
		
		 
		int exists=0;
		int i; for (i=0;i<ucount;i++){
			if (strcmp(users[i].username, username)==0) {
				printf ("This username already exists! Try again.\n"); 
				exists=1; break;
			}
		}
		if(!exists) break;}
		
	printf("Set (numeric) password: "); 
	scanf("%d",&pwd);
	strcpy(users[ucount].username,  username);   users[ucount].password=pwd; 
	ucount++;
	saveusers();
	printf("Sign up successful. Please login now.\n"); 
	return 1;
}

int login(char *currentuser){ //currentuser stores username
	char username[50]; int pwd;
	printf("Enter username: "); scanf("%s",username);
    printf("Enter password: "); scanf("%d",&pwd);
    
    
	int i; for(i=0;i<ucount;i++){
        if(strcmp(users[i].username,username)==0 && users[i].password==pwd){
            strcpy(currentuser, username);
            printf("Login successful!\n");
            return 1;
        } }
    printf("The username or password is incorrect!\n"); 
	return 0; 
}

void addtransac(char *currentuser){ 
	char more='Y'; 
	while(more=='Y'||more=='y') {
		if (n>=1000){printf("Memory is full!\n"); return;}
		char type; float amount; int month,year,choice;
		
		printf("\nEnter I for income, E for expense: "); scanf(" %c",&type);
		if(type=='i') type='I'; else if(type=='e') type='E';
		if (type!='I' && type!='E') {printf("Invalid input, Try again!\n"); continue;}
		
		printf("Amount: "); scanf("%f",&amount);
		printf("Month (1-12): "); scanf("%d",&month);
		printf("Year: "); scanf("%d",&year);

		struct transaction *ptr=&t[n];
		strcpy(ptr->username,   currentuser);	ptr->type=type;  ptr->amount=amount;  ptr->month=month;  ptr->year=year;
		if (type=='E'){ 
			int i;
			for (i=0;i<12;i++){
				printf("%2d. %s (Budget: %.2f)\n", i+1, categories[i], budgets[i]);
			}
			printf("Select category: "); scanf("%d",&choice);
			if(choice<1 || choice>12) choice=12;
			
			ptr->categoryID = choice-1; //!!!!
			
			if (amount>budgets[ptr->categoryID]) printf("You have exceeded your budget for %s!\n", categories[ptr->categoryID]);
		}
		else ptr->categoryID= -1; //inc. 
		n++; savetransac();
		printf("Would you like to add another transaction? (Y/N): "); scanf(" %c",&more);}
}

void setbudgets() {
    printf("\n---Set Budgets for Each Category---\n");
    int i;
    for(i=0;i<12;i++){
        printf("%2d.%s(Current budget: %.2f) -> Enter new budget (0 to exit): ", i+1,categories[i],budgets[i]);
        float input;
		scanf("%f",&input);
		if(input==0){break;} //leave for
    budgets[i]=input; //saving input to budget[]
    } 
    savebudget();
    printf("Budgets updated successfully!\n");
}

void seedata(char *currentuser, int m,int y){
	float income=0, expense=0;
	int row=1;
	printf("\nS.No\tType\tCategory Amount\t\tDate\n");
    printf("- - - - - - - - - - - - - - - - - - - - - \n");
	int i;
	for (i=0;i<n;i++){ //loop thru transacs
		struct transaction *ptr=&t[i];
		if (strcmp(ptr->username , currentuser)!=0) continue; //transac not of current user so skip
		if (m>0 && (ptr->month!=m || ptr->year!=y)) continue;// X desired m or y so cont.
		
		printf("%d\t%c\t", row, ptr->type); //sno,type
		if (ptr->categoryID==-1) printf("Income\t"); 
	
		else printf("%s\t", categories[ptr->categoryID]); //expense so show category
		
		printf("%.2f\t%d/%d\n",ptr->amount,  ptr->month,  ptr->year);
		if(ptr->type=='I') income+=ptr->amount; else expense+=ptr->amount;
		row++;
	}
	printf("\nTotal income: %.2f\nTotal expense: %.2f\nBalance: %.2f\n", income, expense, income-expense);
}

void monthgraph( char *currentuser, int year){
	float monthly[12]={0}; float max=0;
	int i;
	for (i=0;i<n;i++){
		struct transaction *ptr=&t[i];
		
		if (strcmp(ptr->username , currentuser)  != 0) continue; //not match
		if (ptr->type=='E' &&  ptr->year==year) {monthly [ptr->month-1] += ptr->amount;}  //store expense amt
	
	for (i=0;i<12;i++) if (monthly[i]>max) max=monthly[i];
	
	printf("\nMonthly Expenses Graph:\n");
	for (i=0;i<12;i++){
		if (monthly[i]==0)   {printf("%2d: \n",i+1);  continue;}
		
		int bars= (monthly[i]/max)*20; //bc each graph relative to max, max is 20 >s
		
		printf("%2d:",i+1); 
		int j; for (j=0;j<bars;j++) printf(">");
		printf(" %.2f\n",monthly[i]);
	}
}}

void advice(char *currentuser){
	float income=0, expense=0;
	printf("\n\n---MoneyMate Tree---\n\n");
	int i;
	for (i=0;i<n;i++){
		struct transaction *ptr=&t[i];
		if(strcmp(ptr->username , currentuser) != 0) continue; //not same so skip
		if (ptr->type=='I') income+=ptr->amount;    else expense +=ptr->amount;
	}

	float savings=income-expense;
	if (income==0){printf("Income has not been entered yet.\n"); return;}
	if(expense>income*0.7) printf("You have spent more than 70%% of income!\n");
	if (savings>income*0.3){
		printf("You have saved more than 30%% of your income! MoneyMate is proud of you.\nYour savings are growing into a tree:\n");
		 printf("    *\n");
        printf("   ***\n");
        printf("  *****\n");
        printf(" *******\n");
        printf("   |||\n");
        printf("   |||\n");
	} else if(savings>income*0.1){
        printf("You have saved more than 10%% of your income! MoneyMate is proud of you.\nEvery coin you save is a seed:\n");
        printf("   *\n");
        printf("  ***\n");
        printf("  ***\n");
        printf("Your seed is starting to grow!\n");
    } else {
        printf("Your savings are low. MoneyMate is worried! Plant seeds carefully\n");
        printf("Spend less today to grow more tomorrow.\n");
    }
}

int main(){
	int option,m,y;
	color();
	loadusers(); loadtransac(); loadbudgets();

	char currentuser[50];
	int choice;
	printf("\n$ Welcome to MoneyMate! $\n1. Sign-up\n2. Login\nChoose: ");
	scanf("%d",&choice);
	if(choice==1){ signup(); }

	while(!login(currentuser)){}

	do { 
		printf("\n\n*********************************\n");
		printf("$     MoneyMate Budget Tracker  $\n");
		printf("*********************************\n");

		printf("1. Add a Transaction \n2. View All Records \n3. View Records By Month\n4. View Monthly Expenses Graph\n5. Seek Financial Advice\n6. Set Budgets\n7. Customise colors\n8. Exit\nEnter your choice: ");
		scanf("%d",&option);

		switch(option){
			case 1: addtransac(currentuser);break;
			case 2: seedata(currentuser,0,0);break;
			case 3: {
				printf("Enter month and year: ");
				scanf("%d %d",&m,&y);
				seedata(currentuser,m,y);
				break;
			}
			case 4:{
				printf("Enter year: "); 
				scanf("%d",&y);
				monthgraph(currentuser,y);
				break;
			}
			case 5: advice(currentuser);break;
			case 6: setbudgets(); break;
			case 7: choosecolor();break;  
			case 8: savetransac();printf("Your Data has been saved! MoneyMate says Bye!\n");break;
			
			default:printf("You picked an invalid option.\n");
		}
	}while(option!=8);
	return 0;
}

