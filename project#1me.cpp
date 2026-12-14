#include<iostream>
#include<cstdlib>
#include<ctime>
#include <windows.h>
using namespace std;

enum enChoice{Stone=1,Paper=2,Scissor=3};
enum enScreenColor {Red=1,Yellow=2,Green=3};
enum enReturnGame{Yes=1,No=2};
enum enWinner{Computer=1,Player=2,Draw=3};
struct stChoice
{
    int Player;
    int Computer;
};

struct stCountWinner
{
    int ComputerCount=0;
    int PlayerCount=0;
    int DrowCount=0;
};



short ReadNumber(string Message)
{
    int Number;
    do
    {
        cout<<Message<<endl;
        cin>>Number;
    } while (Number<=0);
    return Number;
}//1.How many rounds the game will be
int RandomNumber(int From,int To)
{
    int RandNum=rand()%(To-From+1)+From;
    return RandNum;
}
 


enChoice ComputerChoice(){
   int Choice =RandomNumber(1,3);
    switch (Choice)
    {
    case 1:
       return(enChoice::Stone);
        
    case 2:
       return(enChoice::Paper);
         break;
    case 3:
      return(enChoice::Scissor);
    default:
      return(enChoice::Stone);
       
    }
}

enChoice PlayerChoice(){
    int Number;
    do
    {
         Number = ReadNumber("Enter Your Choice: [1]Stone,[2]Paper,[3]Scissor ");
    } while (Number<1||Number>3);
    
   
    switch (Number)
    {
    case 1:
       return(enChoice::Stone);
        
    case 2:
       return(enChoice::Paper);
         break;
    case 3:
      return(enChoice::Scissor);
       
    default:
      return(enChoice::Stone);
    }
}

stChoice ReadChoice()
{
   stChoice Choice;
   Choice.Computer=ComputerChoice();
   Choice.Player=PlayerChoice();
   return Choice;
    
}

enWinner ShowWinner(stChoice Choice){
    if (Choice.Computer==Choice.Player)
    {
     return enWinner::Draw;
    }
    else if( (Choice.Computer==Stone&&Choice.Player==Scissor)||(Choice.Computer==Scissor&&Choice.Player==Paper)||(Choice.Computer==Paper&&Choice.Player==Stone))
    {
    return enWinner::Computer;
    }
    else
    return  enWinner::Player;
}



string ChoiceName(int Choice)
{
    if(Choice==Stone)
    return "Stone";
    else if(Choice==Paper)
    return " Paper";
    else
    return "Scissor";
}


string RoundWinner(enWinner Winner)
{
    if(Winner==enWinner::Computer)
    return "[Computer]";

    else if (Winner==enWinner::Player)
    return "[Player]";

    else
    return "[Draw]";
    
}

void Screen(enWinner Winner){
   
    if (Winner==enWinner::Computer)
   system("Color 4F");
   else if(Winner==enWinner::Player)
   system("Color 2F");
   else
   system("Color 6F");
}


void ShowResultOfOneRound(int RoundNmber,stChoice Choice,enWinner Winner)
{
   
          cout<<"__________________Round [ "<<RoundNmber<<" ]__________________\n";
          cout<<" Player Choice :"<<ChoiceName(Choice.Player)<<endl;
          cout<<" Computer Choice :"<<ChoiceName(Choice.Computer)<<endl;;
          cout<<" Round Winner :"<<RoundWinner(Winner)<<endl;
          cout<<"________________________________________________\n";
   
}
    stCountWinner CountWinner(stCountWinner Counts,enWinner Winner)
    {
        
        if(Winner==enWinner::Computer)
        Counts.ComputerCount++;
        else if (Winner==enWinner::Player)
        Counts.PlayerCount++;
        else
        Counts.DrowCount++;

        return Counts;
    }

    void Rang(enWinner Winner)
    {
        if (Winner==enWinner::Computer)
        {
            Beep(523, 500);
        }
        
    }
    
    void StartGame(){
       
         short Answer=1;
        do
        {
            system("cls");   
     int RoundOfGame = ReadNumber("How many rounds the game will be");
      stCountWinner Counts;
     for (int i = 1; i <= RoundOfGame; i++)
     {
       
        cout<<" Round ["<<i<<" ] Begins :"<<endl;
        stChoice Choice =ReadChoice();
        enWinner Winner=ShowWinner(Choice);
        Counts=CountWinner(Counts,Winner);
        Screen(Winner);
        Rang(Winner);
        ShowResultOfOneRound(i,Choice,Winner);


     }
    cout<<"\n________________________________________________\n";
    cout<<"\n \t \tG a m e  O v e r   \t \t ";
    cout<<"\n________________________________________________\n";
    cout<<" Game Rounds        :"<<RoundOfGame<<endl;
    cout<<" Player Won times   :"<<Counts.PlayerCount<<endl;
    cout<<" Computer Won times : "<<Counts.ComputerCount<<endl;
    cout<<" Draw times         : "<<Counts.DrowCount<<endl;    
    cout<<" Finally Winner :"<<endl;
    cout<<"\n________________________________________________\n";

    cout<<" Do You Want To Play Again ,Enter [1] yes,[2] No\n";
 
    cin>>Answer;
   
    }
         while (Answer==enReturnGame::Yes);
     
   
    }




    int main(){
        srand((unsigned)time(NULL));
        StartGame();
    }
