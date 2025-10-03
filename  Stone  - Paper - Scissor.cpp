
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

enum enGameChoice { Stone = 1, Paper = 2, Scissors = 3 };
enum enWinner { Player1 = 1, Computer = 2, Draw = 3 };

struct stRoundInfo
{
    short RoundNumber = 0;
    enGameChoice Player1Choice;
    enGameChoice ComputerChoice;
    enWinner Winner;
    string WinnerName;
};

short HowManyRounds() {
    short GameRounds;
    do {
        cout << " How Many Rounds 1 to 10 ?\n";
        cin >> GameRounds;
    } while (GameRounds < 1 || GameRounds > 10);
    return GameRounds;
}

struct stGameResults
{
    short GameRounds = 0;
    short Player1WinTimes = 0;
    short ComputerWinTimes = 0;
    short DrawTimes = 0;
    enWinner GameWinner;
    string WinnerName = "";
};

int RandomNumber(int From, int To)
{
    return rand() % (To - From + 1) + From;
}

enGameChoice GetComputerChoice()
{
    return (enGameChoice)RandomNumber(1, 3);
}

enGameChoice GetPlayer1Choice() {
    short Choice;
    do {
        cout << "\n Your Choice: [1]Stone , [2]Paper , [3]Scissors ? ";
        cin >> Choice;
    } while (Choice < 1 || Choice > 3);
    return (enGameChoice)Choice;
}

enWinner WhoWonTheRound(stRoundInfo RoundInfo)
{
    if (RoundInfo.Player1Choice == RoundInfo.ComputerChoice) {
        system("color E0");
        return enWinner::Draw;
    }

    switch (RoundInfo.Player1Choice)
    {
        case enGameChoice::Paper:
            if (RoundInfo.ComputerChoice == enGameChoice::Scissors) {
                system("color 40");
                return enWinner::Computer;
            }
            break;

        case enGameChoice::Scissors:
            if (RoundInfo.ComputerChoice == enGameChoice::Stone) {
                system("color 40");
                return enWinner::Computer;
            }
            break;

        case enGameChoice::Stone:
            if (RoundInfo.ComputerChoice == enGameChoice::Paper) {
                system("color 40");
                return enWinner::Computer;
            }
            break;
    }

    system("color 20");
    return enWinner::Player1;
}

enWinner WhoWonTheGame(short Player1WinTimes, short ComputerWinTimes)
{
    if (Player1WinTimes > ComputerWinTimes)  return enWinner::Player1;
    else if (Player1WinTimes < ComputerWinTimes) return enWinner::Computer;
    else
        return enWinner::Draw;
}

string ChoiceName(enGameChoice Choice) {
    const string arrGameChoice[3] = {"Stone", "Paper", "Scissors"};
    return arrGameChoice[Choice - 1];
}

string WinnerName(enWinner Winner) {
    const string arrGameWinner[3] = {"Player1", "Computer", "No Winner (Draw)"};
    return arrGameWinner[Winner - 1];
}

void PrintRoundResult(stRoundInfo RoundInfo)
{
    cout << "\n---------------- Round [" << RoundInfo.RoundNumber << "] ----------------\n\n";
    cout << "Player1 Choice : " << ChoiceName(RoundInfo.Player1Choice) << endl;
    cout << "Computer Choice: " << ChoiceName(RoundInfo.ComputerChoice) << endl;
    cout << "Round Winner   : [" << RoundInfo.WinnerName << "]\n";
    cout << "--------------------------------------------------\n" << endl;
}

stGameResults PlayGame(short HowManyRounds) {
    stRoundInfo RoundInfo;
    short Player1WinTimes = 0, ComputerWinTimes = 0, DrawTimes = 0;

    for (short GameRound = 1; GameRound <= HowManyRounds; GameRound++)
    {
        cout << "\n Round [" << GameRound << "]\n";
        RoundInfo.RoundNumber = GameRound;
        RoundInfo.ComputerChoice = GetComputerChoice();
        RoundInfo.Player1Choice = GetPlayer1Choice();
        RoundInfo.Winner = WhoWonTheRound(RoundInfo);
        RoundInfo.WinnerName = WinnerName(RoundInfo.Winner);

        if (RoundInfo.Winner == enWinner::Player1)
            Player1WinTimes++;
        else if (RoundInfo.Winner == enWinner::Computer)
            ComputerWinTimes++;
        else
            DrawTimes++;

        PrintRoundResult(RoundInfo);
    }

    enWinner FinalWinner = WhoWonTheGame(Player1WinTimes, ComputerWinTimes);

    return {
        HowManyRounds, Player1WinTimes, ComputerWinTimes, DrawTimes, FinalWinner, WinnerName(FinalWinner)
    };
}

void PrintFinalResults(stGameResults GameResults)
{
    cout << "\n============= Final Game Results =============\n";
    cout << "Game Rounds    : " << GameResults.GameRounds << endl;
    cout << "Player1 Wins   : " << GameResults.Player1WinTimes << endl;
    cout << "Computer Wins  : " << GameResults.ComputerWinTimes << endl;
    cout << "Draws          : " << GameResults.DrawTimes << endl;
    cout << "Final Winner   : [" << GameResults.WinnerName << "]\n";
    cout << "==============================================\n\n";
}

void StartGame()
{
    char PlayAgain = 'Y';
    do
    {
        system("cls");
        stGameResults GameResults = PlayGame(HowManyRounds());
        PrintFinalResults(GameResults);
        cout << "\nDo you want to play again? (Y/N): ";
        cin >> PlayAgain;
    } while (PlayAgain == 'Y' || PlayAgain == 'y');
}

int main()
{
    srand((unsigned)time(NULL));
    StartGame();
    return 0;
}
