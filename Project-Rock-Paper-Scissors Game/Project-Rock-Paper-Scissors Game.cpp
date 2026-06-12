#include <iostream>
using namespace std;

enum enChoice { Stone = 1, Paper = 2, Scissors = 3 };
enum enWinner { Player1 = 1, Computer = 2, Draw = 3 };

struct stRoundInfo
{
	short RoundNumber = 0;
	enChoice PLayer1;
	enChoice Computer;
	enWinner Winner;
	string WinnerName = "";
};
struct stGameResults
{
	short GameRounds = 0;
	short Player1WinTimes = 0;
	short ComputerWinTimes = 0;
	short DrawTimes = 0;
	enWinner GameWinner;
	string WinnerName = "";
};
short RandomNumber(short From, short To)
{
	//Function to generate a random number 
	int randNum = rand() % (To - From + 1) + From;
	return randNum;
}
string WinnerName(enWinner Winner)
{
	string ArrayWinnerName[3] = { "Player1" , "Computer" , "No Winner" };
	return ArrayWinnerName[Winner - 1];
}
enWinner WhoWonTheRound(stRoundInfo RoundInfo)
{
	if (RoundInfo.PLayer1 == RoundInfo.Computer)
		return enWinner::Draw;
	switch (RoundInfo.PLayer1)
	{
	case enChoice::Stone:
		if (RoundInfo.Computer == enChoice::Paper)
			return enWinner::Computer;
		break;
	case enChoice::Paper:
		if (RoundInfo.Computer == enChoice::Scissors)
			return enWinner::Computer;
		break;
	case enChoice::Scissors:
		if (RoundInfo.Computer == enChoice::Stone)
			return enWinner::Computer;
		break;
	}
	return enWinner::Player1;
}
string ChoiceName(enChoice Choice)
{
	string ChoiceName[3] = { "Stone" , "Paper" , "Scissors" };
	return ChoiceName[Choice - 1];
}
void SetWinnerScreenColor(enWinner Winner)
{
	switch (Winner)
	{
	case enWinner::Player1:
		system("color 2F");
		break;
	case enWinner::Computer:
		system("color 4F");
		cout << "\a";
		break;
	case enWinner::Draw:
		system("color 6F");
		break;
	defualt:
		system("color 6F");
		break;
	}
}
string Tabs(short TabsNumber)
{
	string Tabs = "";
	for (short i = 1; i < TabsNumber; i++)
	{
		Tabs = Tabs + "\t";
		cout << Tabs;
	}
	return Tabs;
}
void PrintRoundResults(stRoundInfo RoundInfo)
{
	cout << " __________ Round [" << RoundInfo.RoundNumber << "] __________ " << endl;
	cout << " Player 1 Choice : " << ChoiceName(RoundInfo.PLayer1) << endl;
	cout << " Computer Choice : " << ChoiceName(RoundInfo.Computer) << endl;
	cout << " Round Winner    : " << WinnerName(RoundInfo.Winner) << endl;
	cout << " _______________________________ " << endl;
	SetWinnerScreenColor(RoundInfo.Winner);
}
enWinner WhoWinnerTheGame(short Player1Choice, short ComputerChoice)
{
	if (Player1Choice > ComputerChoice)
		return enWinner::Player1;
	else if (Player1Choice < ComputerChoice)
		return enWinner::Computer;
	else
		return enWinner::Draw;
}
stGameResults FillGameResults(short HowManyRounds, short Player1WinTimes, short ComputerWinTimes, short DrawTimes)
{
	stGameResults GameResults;

	GameResults.GameRounds = HowManyRounds;
	GameResults.Player1WinTimes = Player1WinTimes;
	GameResults.ComputerWinTimes = ComputerWinTimes;
	GameResults.DrawTimes = DrawTimes;
	GameResults.GameWinner = WhoWinnerTheGame(Player1WinTimes, ComputerWinTimes);
	GameResults.WinnerName = WinnerName(GameResults.GameWinner);
	return GameResults;
}
enChoice ñReadPlayer1Choice()
{
	short Choice = 1;
	do
	{
		cout << "\n Your Choice : [1] : Stone , [2] : Paper , [3] : Scissor ? " << endl;
		cin >> Choice;
	} while (Choice < 1 || Choice > 3);
	return (enChoice)Choice;
}
enChoice GetComputerChoice()
{
	return (enChoice)RandomNumber(1, 3);
}
stGameResults PlayGame(short HowManyRounds)
{
	stRoundInfo RoundInfo;
	short Player1WinTimes = 0, CoumputerWinTimes = 0, DrawTimes = 0;

	for (short GameRound = 1; GameRound <= HowManyRounds; GameRound++)
	{
		RoundInfo.RoundNumber = GameRound;
		RoundInfo.PLayer1 = ñReadPlayer1Choice();
		RoundInfo.Computer = GetComputerChoice();
		RoundInfo.Winner = WhoWonTheRound(RoundInfo);
		RoundInfo.WinnerName = WinnerName(RoundInfo.Winner);

		if (RoundInfo.Winner == enWinner::Player1)
			Player1WinTimes++;
		else if (RoundInfo.Winner == enWinner::Computer)
			CoumputerWinTimes++;
		else
			DrawTimes++;
		PrintRoundResults(RoundInfo);
	}
	return FillGameResults(HowManyRounds, Player1WinTimes, CoumputerWinTimes, DrawTimes);
}
void ShowGameOverScreen()
{
	cout << Tabs(2) << " __________________________________________________________________ " << endl;
	cout << Tabs(3) << " +++ G A M E  O V E R +++ " << endl;
	cout << Tabs(2) << " __________________________________________________________________ " << endl << endl;
}
void ShowFinalGameResults(stGameResults GameResults)
{
	cout << Tabs(2) << " _____________________[ G A M E R E S U L T S ]____________________ " << endl;
	cout << Tabs(2) << " Game Results       : " << GameResults.GameRounds << endl;
	cout << Tabs(2) << " Player 1 Won Times : " << GameResults.Player1WinTimes << endl;
	cout << Tabs(2) << " Computer Won Times : " << GameResults.ComputerWinTimes << endl;
	cout << Tabs(2) << " Draw Times         : " << GameResults.DrawTimes << endl;
	cout << Tabs(2) << " Final Winner       : " << GameResults.WinnerName << endl;
	cout << Tabs(2) << " __________________________________________________________________ " << endl;
	SetWinnerScreenColor(GameResults.GameWinner);
}
short ReadHowManyRounds()
{
	short GameRound = 1;
	do
	{
		cout << " How Many Rounds 1 to 10 ? " << endl;
		cin >> GameRound;
	} while (GameRound < 1 || GameRound > 10);
	return GameRound;
}
void ResetScreen()
{
	system("cls");
	system("color 0F");
}
void StarGame()
{
	char StarGame = 'Y';
	do
	{
		ResetScreen();
		stGameResults GameResults = PlayGame(ReadHowManyRounds());
		ShowGameOverScreen();
		ShowFinalGameResults(GameResults);
		cout << Tabs(2) << " Do You Want To Play Agiane ? Y/N " << endl;
		cin >> StarGame;
	} while (StarGame == 'Y' || StarGame == 'y');
}
int main()
{
	srand((unsigned)time(NULL));
	StarGame();
	return 0;
}