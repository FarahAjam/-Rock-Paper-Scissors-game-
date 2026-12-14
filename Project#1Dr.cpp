#include<iostream>
#include<cstdlib>
#include<string>
using namespace std;

enum enGameChoice { Stone=1, Paper =2,Scissor=3};
enum enWinner { Player1 =1,Computer=2,Draw=3};
struct stRoundInfo
{
    short RoundNumber=0;
    enGameChoice Player1Choice;
    enGameChoice ComputerChoice;
    enWinner Winner;
    string WinnerName;
};

struct stGameResults
{
    short GameRound=0;
    short Player1WinTimes=0;
    short ComputerWinTimes=0;
    short DrawTimes=0;
    enWinner GameWinner;
    string WinnerName="";
};
int RandomNumber(int From,int To)
{
    int RandNum=rand()%(To-From+1)+From;
    return RandNum;
}

string WinnerName(enWinner Winner)
{
    string arrWinnerName[3]={"Player1","Computer","No Winner"};
    return arrWinnerName[Winner-1];
}

enWinner WhoWonTheRound (stRoundInfo RoundInfo)
{

    if (RoundInfo.Player1Choice==RoundInfo.ComputerChoice)
    return enWinner::Draw;

    switch (RoundInfo.Player1Choice)
    {
    case enGameChoice::Stone:
     if (RoundInfo.ComputerChoice==enGameChoice::Paper)
     {
        return enWinner::Computer;
   
     }
        break;
     case enGameChoice::Paper:   
        if (RoundInfo.ComputerChoice==Scissor)
        {
           return enWinner::Computer;
        }
         break;
    case enGameChoice::Scissor:
        if (RoundInfo.ComputerChoice==Stone)
        {
            return enWinner::Computer;
        }
         break;
  
    }
     return enWinner::Player1;
}
enWinner WhoWonTheGame(short Player1WinTimes,short ComputerWinTimes)
{
    if (Player1WinTimes>ComputerWinTimes)
    {
        return enWinner::Player1;
    }
    else if (Player1WinTimes<ComputerWinTimes)
    {
        return enWinner::Computer;
    }
    else
        return enWinner::Draw;
}

stGameResults FillGameResults(int GameRound,short Player1WinTimes,short ComputerWinTimes,short DrawTimes){
stGameResults GameResults;
GameResults.GameRound=GameRound;
GameResults.Player1WinTimes=Player1WinTimes;
GameResults.DrawTimes=DrawTimes;
GameResults.GameWinner=WhoWonTheGame(Player1WinTimes,ComputerWinTimes);
GameResults.WinnerName=WinnerName(GameResults.GameWinner);
return GameResults;
}
string ChoiceName(enGameChoice Choice)
{
    string arrGameChoice[3]={"Stone","Paper","Scissor"};
    return arrGameChoice[Choice-1];
}

void SetWinnerScreenColour(enWinner Winner)
{
 switch (Winner)
 {
 case enWinner::Player1:
  system(" color 2F");
    break;
 case enWinner::Computer:
  system(" color 4F");
  cout<<"\a";
    break;
 
 default:
  system (" color 6F");
    break;
 }
}
void PrintRoundResult(stRoundInfo RoundInfo){
    cout<<" \n ____________Round [ "<<RoundInfo.RoundNumber<<" ]___________\n\n";
    cout<<"PLayer Choice   :"<<ChoiceName(RoundInfo.Player1Choice)<<endl;
    cout<<"Computer Choice :"<<ChoiceName(RoundInfo.ComputerChoice)<<endl;
    cout<<"Round Winner    : [ "<<RoundInfo.WinnerName<<" ]\n";
    cout<<" ________________________________\n "<<endl;
    SetWinnerScreenColour(RoundInfo.Winner);

}


enGameChoice ReadPlayerChoice()
 {
    short Choice=1;
    do
    {
        cout<<"\n Your Choice : [1]: Stone ,[2]:Paper ,[3]Scissor ?";
        cin>>Choice;
    } while (Choice<1||Choice>3);
    return (enGameChoice)Choice;
 }

enGameChoice GetComputerChoice()
{
    return(enGameChoice)RandomNumber(1,3);
}
stGameResults PlayGame(short HowManyRound)
{

    stRoundInfo RoundInfo;
    short PlayerWinTimes=0,ComputerWinTimes=0,DrawTimes=0;

    for (int GameRound = 1; GameRound <= HowManyRound; GameRound++)
    {
        cout<<"\n Round [ "<<GameRound<<" ] begins :\n";
        RoundInfo.RoundNumber=GameRound;
        RoundInfo.Player1Choice=ReadPlayerChoice();
        RoundInfo.ComputerChoice=GetComputerChoice();
        RoundInfo.Winner=WhoWonTheRound(RoundInfo);
        RoundInfo.WinnerName=WinnerName(RoundInfo.Winner);

        if (RoundInfo.Winner==enWinner::Computer)
            PlayerWinTimes++;
        else if(RoundInfo.Winner==enWinner::Player1)
            ComputerWinTimes++;
        else
            DrawTimes++;
        PrintRoundResult(RoundInfo);
    }
   return FillGameResults(HowManyRound,PlayerWinTimes,ComputerWinTimes,DrawTimes ); 
}

string Tabs (short NumberOfTabs)
{
    string t= "";
    for(int i=1;i< NumberOfTabs;i++)
{
    t=t+" \t";
    cout<<t;
}
return t;
}
void ShowGameOverScreen()
{
    cout<<Tabs(2)<<"__________________________________________\n\n";
    cout<<Tabs(2)<<"         +++ G a m e   O v e r +++\n";
    cout<<Tabs(2)<<"__________________________________________\n\n";
}

void ShowFinalGameResult(stGameResults GameResults)
{
    cout<<Tabs(2)<<" ________________[Game Result] ________________\n\n";
    cout<<Tabs(2)<<" Game Rounds       :"<<GameResults.GameRound<<endl;
    cout<<Tabs(2)<<" Player Won Times  :"<<GameResults.Player1WinTimes<<endl;
    cout<<Tabs(2)<<" Computer Won Times:"<<GameResults.ComputerWinTimes<<endl;
    cout<<Tabs(2)<<" Draw Times        :"<<GameResults.DrawTimes<<endl;
    cout<<Tabs(2)<<" Final Winner      :"<<GameResults.WinnerName<<endl;
    cout<<Tabs(2)<<"_______________________________________________\n\n";
    SetWinnerScreenColour(GameResults.GameWinner);
}

short ReadHowManyRounds(){
    int Number;
    do
    {
        cout<<" How Many Rounds 1 to 10 ? \n";
        cin>>Number;
    } while (Number<0);
    return Number;
}

void ResetScreen(){
system(" cls");
system (" color 0F");
}


void StartGame()
{
    char PlayAgain='Y';

    do
    {
        ResetScreen();
        stGameResults GameResults=PlayGame(ReadHowManyRounds());
        ShowGameOverScreen();
        ShowFinalGameResult(GameResults);

        cout<<endl<<Tabs(2)<<" Do you want to play again ? Y/N ";
        cin>>PlayAgain;

    } while (PlayAgain=='Y'||PlayAgain=='y');
    
}

int main()
{
    StartGame();
    return 0;
}


  