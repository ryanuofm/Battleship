#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;
const int SIZE = 5;
const int SHIPS = 3;
char playerBoard[SIZE][SIZE];
char computerBoard[SIZE][SIZE];
char attackBoard[SIZE][SIZE];
int playerHits = 0;
int computerHits = 0;
void computerAttack(int row, int col);
void displayWelcome()
{
    cout << "Welcome to Battleship!" << endl;
}
void initializeBoardPlayer()
{
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            playerBoard[i][j] = '~';
            computerBoard[i][j] = '~';
            attackBoard[i][j] = '~';
        }
    }
}
void displayBoardPlayer()
{
    cout << "\nYour Board:" << endl;
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
            cout << playerBoard[i][j] << " ";
        cout << endl;
    }
}
void displayAttackBoard()
{
    cout << "\nAttack Board:" << endl;
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
            cout << attackBoard[i][j] << " ";
        cout << endl;
    }
}
void displayBothBoards()
{
    displayBoardPlayer();
    displayAttackBoard();
}
int isValidPlacement(char board[][SIZE], int row, int col)
{
    if (row < 0 or row >= SIZE or col < 0 or col >= SIZE)
        return 0;
    if (board[row][col] != '~')
        return 0;
    return 1;
}
void addShip(char board[][SIZE], int row, int col)
{
    board[row][col] = 'S';
}
void placeHumanShips()
{
    int row, col;
    for (int i = 0; i < SHIPS; i++)
    {
        cout << "\nPlace ship " << i + 1 << endl;
        cout << "Row (1-5): ";
        cin >> row;
        cout << "Column (1-5): ";
        cin >> col;
        row--;
        col--;
        if (isValidPlacement(playerBoard, row, col))
            addShip(playerBoard, row, col);
        else
        {
            cout << "Invalid location!" << endl;
            i--;
        }
    }
}
void generateRandomPlacement(int &row, int &col)
{
    row = rand() % SIZE;
    col = rand() % SIZE;
}
void placeComputerShip()
{
    int row, col;
    for (int i = 0; i < SHIPS; i++)
    {
        generateRandomPlacement(row, col);
        while (!isValidPlacement(computerBoard, row, col))
            generateRandomPlacement(row, col);
        addShip(computerBoard, row, col);
    }
}
void getHumanAttack(int &row, int &col)
{
    cout << "\nAttack row (1-5): ";
    cin >> row;
    cout << "Attack column (1-5): ";
    cin >> col;
    row--;
    col--;
}
int isValidAttack(int row, int col)
{
    if (row < 0 or row >= SIZE or col < 0 or col >= SIZE)
        return 0;
    if (attackBoard[row][col] != '~')
        return 0;
    return 1;
}
int checkHit(char board[][SIZE], int row, int col)
{
    if (board[row][col] == 'S')
        return 1;
    return 0;
}
void processAttack(int row, int col)
{
    if (checkHit(computerBoard, row, col))
    {
        cout << "HIT!" << endl;
        computerBoard[row][col] = 'X';
        attackBoard[row][col] = 'X';
        playerHits++;
    }
    else
    {
        cout << "MISS!" << endl;
        attackBoard[row][col] = 'O';
    }
}
void computerAttack(int row, int col)
{
    if (checkHit(playerBoard, row, col))
    {
        cout << "Computer HIT!" << endl;
        playerBoard[row][col] = 'X';
        computerHits++;
    }
    else
    {
        cout << "Computer missed!" << endl;
        playerBoard[row][col] = 'O';
    }
}
void computerTurn()
{
    int row, col;
    generateRandomPlacement(row, col);
    while (playerBoard[row][col] == 'X' or playerBoard[row][col] == 'O')
        generateRandomPlacement(row, col);
    cout << "\nComputer attacks " << row + 1 << ", " << col + 1 << endl;
    computerAttack(row, col);
}
void checkShipSunk()
{
    cout << "\nYour hits: " << computerHits << endl;
    cout << "Computer hits: " << playerHits << endl;
}
int checkWinner()
{
    if (playerHits == SHIPS or computerHits == SHIPS)
        return 1;
    return 0;
}
void displayShipInformation()
{
    cout << "\nComputer Board:" << endl;
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
            cout << computerBoard[i][j] << " ";
        cout << endl;
    }
}
void displayWinner()
{
    if (playerHits == SHIPS)
        cout << "\nYOU WIN!" << endl;
    else
        cout << "\nCOMPUTER WINS!" << endl;
}
void initializeGame()
{
    initializeBoardPlayer();
    placeHumanShips();
    placeComputerShip();
}
void playGame()
{
    int row, col;
    while (!checkWinner())
    {
        displayBothBoards();
        getHumanAttack(row, col);
        while (!isValidAttack(row, col))
        {
            cout << "Invalid attack!" << endl;
            getHumanAttack(row, col);
        }
        processAttack(row, col);
        if (!checkWinner())
            computerTurn();
        checkShipSunk();
    }
    displayShipInformation();
    displayWinner();
}
int main()
{
    srand(time(0));
    displayWelcome();
    initializeGame();
    playGame();
    return 0;
}
