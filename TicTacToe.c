#include<stdio.h>
#include<stdlib.h>
#include<string.h>
void OX_game();
void display(char*);
int check_win(char*);
void play(int,char*);
int li_serch(char*);
int main(void)
{
    int choice=1;
    printf("\nOX Game is initiated");
    while(choice)
    {
        OX_game();
        printf("\nENter 0 to exit");
        scanf("%d",&choice);
    }  
        return 0;
}
void OX_game()
{
    char *arrptr,state[6]={'\0'};//here state is string arrptr is char * not string
    int victory=0,turn=0;
    arrptr=(char*)calloc(9,sizeof(char));//here,calloc,set,all,of,them,to,0,automatically.
    //arrptr=(char*)malloc(9*sizeof(char));
    //arrptr[0,1,2,3,4,5,6,7,8]=NULL;//set all null
    display(NULL);
    while(victory!=1)
    {
        turn++;
        play(turn,arrptr);
        display(arrptr);
        victory=check_win(arrptr);
    }
    printf("\nExited");
    if(arrptr[0]==0)
    {strcpy(state,"no_one");}
    else
    {state[0]=arrptr[0];state[1]='\0';}
    //sprintf(state,"%s",arrptr[0]=='\0'?"no_one":(char[]){arrptr[0],'\0'});Learn whatever this is
    //(arrptr[0]==0)?strcpy(state,"no_one"):(state[0]=(char)arrptr[0],state[1]='\0');
    //strcpy(state,arrptr[0]==0?'no_one':arrptr[0]);
    printf("\nGame complete %s won",state);//whoever,won,is,in,arrptr[0].if,arrptr[0]==0,print,no_one,won
    display(arrptr);
    free(arrptr);
}
void display(char* arrptr)
{
    if(arrptr==NULL)
    {
printf("Selection is as below");
printf("\n1|2|3");
printf("\n_____");
printf("\n4|5|6");
printf("\n_____");
printf("\n7|8|9");        
    }
    else
    {
        //display isue fix arrptr[0]==0?'_':arrptr[0] now when \0 it prints _ in place of nothing
        //no fix like that needed.
        //needed.
printf("\n\t|\t %c|\t%c| \t%c|",arrptr[0]==0?'_':arrptr[0],arrptr[1]==0?'_':arrptr[1],arrptr[2]==0?'_':arrptr[2]);
printf("\n\t|_________|______|_______|");
printf("\n\t|\t %c|\t%c| \t%c|",arrptr[3]==0?'_':arrptr[3],arrptr[4]==0?'_':arrptr[4],arrptr[5]==0?'_':arrptr[5]);
printf("\n\t|_________|______|_______|");
printf("\n\t|\t %c|\t%c| \t%c|",arrptr[6]==0?'_':arrptr[6],arrptr[7]==0?'_':arrptr[7],arrptr[8]==0?'_':arrptr[8]);
    }
}
int check_win(char* arrptr)
{
    int i=0,j=0,size=0,serch_value=0;
    char current;
    size=8;
    for(i=0;i<size;i+=3)//horizontalcheck
    {
        current=arrptr[i];
        j=i;
        while(current==arrptr[i]&&arrptr[i]!=0)//all_0_make_it_win_immiditealy.
        {
            j++;
            current=arrptr[j];
        }
        if(j==i+3)
        {printf("\nFirst loop");arrptr[0]=current;return 1;}
    }
    for(i=0;i<3;i++)//vertical check
    {
        //Not working for condition i=2
        current=arrptr[i];
        j=i;
        while(current==arrptr[i]&&arrptr[i]!=0)
        {
            j+=3;
            current=arrptr[j];
        }
        if(j==i+9)
        {printf("\nsecond loop");arrptr[0]=current;return 1;}
    }
    /*for(i;i;i)//diagional check
    {}*/
   //if(arrptr[4]!=0&&(arrptr[0]==arrptr[4]==arrptr[8]||arrptr[2]==arrptr[4]==arrptr[6]))
   //above is issue
   //ex.
   //for
   //arrptr[0]==arrptr[4]==arrptr[8]
   //arrptr[0]==arrptr[4] this is solved first 
   //it becomes 0 or 1 depending on true or false
   //consider 0
   //0==arrptr[8] happens afterwards causing errors.
   if(arrptr[4]!=0&&((arrptr[0]==arrptr[4]&&arrptr[4]==arrptr[8])||(arrptr[2]==arrptr[4]&&arrptr[4]==arrptr[6])))
   {printf("\nThird loop");arrptr[0]=arrptr[4];return 1;}//4,is,common,in,both,whatever,sign,won,is,in,4. 
   serch_value=li_serch(arrptr);//perform li serch to see if the game is complete or not
   return serch_value;
}
void play(int turn,char *arrptr)
{
    int mark;
    if(turn%2==0)//second Guys turn
    {
printf("\n2'nd Guys turn");
printf("\nEnter wheare to Mark");
scanf("%d",&mark);
if(arrptr[mark-1]!=0||mark>9||mark<1)//NUll replaced with 0.
{
printf("\n%d is occupied or does not exist",mark);
printf("\nInvalid Choice");
play(turn,arrptr);
}
else
{
arrptr[mark-1]='X';
printf("\nsucessfully ploted X at %d",mark);
}
    }
    else//First guys turn
    {
printf("\n1'st Guys turn");
printf("\nEnter wheare to Mark");
scanf("%d",&mark);
if(arrptr[mark-1]!=0||mark>9||mark<1)
{
printf("\n%d is occupied or does not exist",mark);
printf("\nInvalid Choice");
play(turn,arrptr);
}
else
{
arrptr[mark-1]='O';
printf("\nsucessfully ploted O at %d",mark);
}
    }
}
int li_serch(char *arrptr)
{
    int size=9,i=0;
    for(i=0;i<size;i++)
    {
        if(arrptr[i]==0)//game has space
        {
            printf("\nCheck%d",i+1);
            return 0;
        }
    }
    printf("\nSpace found to be full");
    arrptr[0]=0;//so we know why we exited see line 35
    //all blocks filled no space left to play
    return 1;
}