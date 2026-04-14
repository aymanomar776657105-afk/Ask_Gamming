#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;
int RandomNumber(int From, int To)
{
    return rand() % (To - From + 1) + From;
}
enum enLevelGame
{
    Easy = 1,
    Med = 2,
    Hard = 3,
    Mix = 4
};
enum enGames
{
    Add = 1,
    Sub = 2,
    Mul = 3,
    Div = 4,
    MixG = 5
};
struct stQustions
{
    int Number1 = 0;
    int Number2 = 0;
    char sing;
};
struct stanswer
{
    short Coract = 0;
    short Incorect = 0;
};
short NumberOfQ()
{
    short Q;
    cout << "How Many Qustions You Want ";
    cin >> Q;
    return Q;
}
enLevelGame WLevelOfGame()
{
    short L;
    cout << "Witch Level Of Game You Want To Play [1]-Easy [2]-Med [3]-Hard [4]-Mix  ";
    cin >> L;
    return (enLevelGame)L;
}
enGames WGameToPlay()
{
    short g;
    cout << "Choice [1]-Add  [2]-Sub  [3]-Mul  [4]-Div  [5]-Mix";
    cin >> g;
    return (enGames)g;
}
void LevelGame(enLevelGame Level, stQustions &Qustions)
{
    switch (Level)
    {
    case enLevelGame::Easy:
    {
        Qustions.Number1 = RandomNumber(1, 10);
        Qustions.Number2 = RandomNumber(1, 10);
    }
    break;

    case enLevelGame::Med:
    {
        Qustions.Number1 = RandomNumber(10, 50);
        Qustions.Number2 = RandomNumber(10, 50);
    }
    break;

    case enLevelGame::Hard:
    {
        Qustions.Number1 = RandomNumber(50, 100);
        Qustions.Number2 = RandomNumber(50, 100);
    }
    break;

    case enLevelGame::Mix:
    {
        Qustions.Number1 = RandomNumber(1, 100);
        Qustions.Number2 = RandomNumber(1, 100);
    }
    break;
    }
}
void SingOfGames(enGames Game, stQustions &Qsutions)
{
    switch (Game)
    {
    case enGames::Add:
        Qsutions.sing = '+';
        break;

    case enGames::Div:
        Qsutions.sing = '/';
        break;
    case enGames::Mul:
        Qsutions.sing = '*';
        break;
    case enGames::Sub:
        Qsutions.sing = '-';
        break;
    }
}
short TakeResult()
{
    short n;
    cin >> n;
    return n;
}
void CheekQ(stQustions &Q, int UserNumber, stanswer &counAnswer)
{
    int Result = 0;

    switch (Q.sing)
    {
    case '+':
        Result = Q.Number1 + Q.Number2;
        break;
    case '/':
        Result = Q.Number1 / Q.Number2;
        break;
    case '*':
        Result = Q.Number1 * Q.Number2;
        break;
    case '-':
        Result = Q.Number1 - Q.Number2;
        break;
    default:
        cout << "You are Not In The Switch";
        break;
    }
    if (UserNumber == Result)
    {
        counAnswer.Coract++;
        system("color 2f");
    }
    else
    {
        counAnswer.Incorect++;
        cout << "Roung Answer The Right One " << Result << endl;
        system("color 4f");
    }
}
void PrintRounds(int NumberRound, stQustions Q, int HQ, stanswer answer)
{
    cout << "Qustion Number[" << NumberRound << "/" << HQ << "]\n";
    cout << Q.Number1 << endl
         << Q.Number2 << Q.sing << endl;
    cout << "______________________________________\n";
}
void GameOver(stanswer A, enLevelGame levelGame, int Rounds)
{
    string level;
    switch (levelGame)
    {
    case enLevelGame::Easy:
        level = "Easy";
        break;
    case enLevelGame::Hard:
        level = "Hard";
        break;
    case enLevelGame::Med:
        level = "Med";
        break;
    default:
        level = "No Thing";
    }
    cout << "\n\n_____________Game Over ^_^_____________\n";
    if (A.Coract > A.Incorect)
            cout << " You Win ^_^ \n";
    cout << " The Level Of Qustion = " << level << endl;
    cout << " The Number Of Qustion is = " << Rounds << endl;
    cout << "You Answer " << A.Coract << " Qustion \n";
    cout << "You did not Answer " << A.Incorect << " Qustion \n\n";
}
void StartGame()
{
    char c;
    do
    {
        system("cls");
        system("color 0f");
        stQustions Q;
        stanswer answer;
        short Rounds = NumberOfQ();
        enLevelGame levelGame = WLevelOfGame();
        enGames game = WGameToPlay();
        for (int i = 1; i <= Rounds; i++)
        {
            LevelGame(levelGame, Q);
            SingOfGames(game, Q);
            PrintRounds(i, Q, Rounds, answer);
            int UserNumber = TakeResult();
            CheekQ(Q, UserNumber, answer);
        }
        GameOver(answer, levelGame, Rounds);
        cout << "Do You Want TO Play Again[Y]Yes  [N]NO\n";
        cin >> c;
    } while (c == 'Y' || c == 'y');
}
int main()
{
    srand((unsigned)time(NULL));
    StartGame();
}