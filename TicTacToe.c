#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<windows.h>
#include<mmsystem.h>
#pragma comment(lib,"winmm.lib")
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
    char *arrptr,state[6]={'\0'};
    int victory=0,turn=0;
    arrptr=(char*)calloc(10,sizeof(char));
    display(NULL);
    while(victory!=1)
    {
        turn++;
        play(turn,arrptr);
        display(arrptr);
        victory=check_win(arrptr);
    }
    printf("\nExited");
    if(arrptr[9]==0)
    {strcpy(state,"no_one");}
    else
    {state[0]=arrptr[9];state[1]='\0';}
    printf("\nGame complete %s won",state);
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
    int i=0,j=0,serch_value=0;
    char current;
    for(i=0;i<9;i+=3)
    {
        current=arrptr[i];
        j=i;
        while(current==arrptr[i]&&arrptr[i]!=0)
        {
            j++;
            current=arrptr[j];
        }
        if(j==i+3)
        {printf("\nFirst loop");arrptr[9]=arrptr[i];PlaySound(TEXT("G:\\MEDIA\\songs\\WAV\\1765204909_yooooooooooo_VKMw2it8dQY_default.wav"),NULL,SND_FILENAME|SND_ASYNC);Sleep(3000);return 1;}
    }
    for(i=0;i<3;i++)
    {
        current=arrptr[i];
        j=i;
        while(current==arrptr[i]&&arrptr[i]!=0)
        {
            j+=3;
            current=arrptr[j];
        }
        if(j==i+9)
        {printf("\nsecond loop");arrptr[9]=arrptr[i];PlaySound(TEXT("G:\\MEDIA\\songs\\WAV\\1765204909_yooooooooooo_VKMw2it8dQY_default.wav"),NULL,SND_FILENAME|SND_ASYNC);Sleep(3000); 1;}
    }
   if(arrptr[4]!=0&&((arrptr[0]==arrptr[4]&&arrptr[4]==arrptr[8])||(arrptr[2]==arrptr[4]&&arrptr[4]==arrptr[6])))
   {printf("\nThird loop");arrptr[9]=arrptr[4];PlaySound(TEXT("G:\\MEDIA\\songs\\WAV\\1765204909_yooooooooooo_VKMw2it8dQY_default.wav"),NULL,SND_FILENAME|SND_ASYNC);Sleep(3000);return 1;}
   serch_value=li_serch(arrptr);
   return serch_value;
}
void play(int turn,char *arrptr)
{
    int mark;
    if(turn%2==0)
    {
printf("\n2'nd Guys turn");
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
arrptr[mark-1]='X';
printf("\nsucessfully ploted X at %d",mark);
}
    }
    else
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
    int i=0;
    for(i=0;i<9;i++)
    {
        if(arrptr[i]==0)
        {
            printf("\nCheck%d",i+1);
            return 0;
        }
    }
    printf("\nSpace found to be full");
    arrptr[9]=0;
    return 1;
}