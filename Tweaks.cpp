#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;
const int SIZE = 5;
const int SHIPS = 3;
const int SHIP_LENGTH = 3;

int targetRows[SIZE * SIZE];
int targetCols[SIZE * SIZE];
int targetCount = 0;

char playerBoard[SIZE][SIZE];
char computerBoard[SIZE][SIZE];
char attackBoard[SIZE][SIZE];

int playerHits = 0;
int computerHits = 0;


struct shipPlacement {
    char (*board)[SIZE];
    int row;
    int col;
    char direction;
};


void computerAttack(int row, int col);
void displayscoreTracker (bool playerWon, bool computerWon);
void displayBoardPlayer();
void displayWelcome()
{
    cout << "Welcome to Battleship!" << endl;
}

void displayscoreTracker (bool playerWon, bool computerWon)
{
    string line;
    int playerScore = 0;
    int computerScore = 0;

    ifstream inFile("./scoreTracker.txt");
    if (inFile.is_open())
    {
        getline(inFile, line);
        inFile >> playerScore;
        inFile >> computerScore;
        inFile.close();
    }
    else
    {
        cout << "Error opening file!" << endl;
        return;
    }

    if (playerWon)
    {
        playerScore++;
    }
    if (computerWon)
    {
        computerScore++;
    }

    cout << "The total scores all time of Battleship are below!" << endl;
    cout << "Player Score: " << playerScore << endl;
    cout << "Computer Score: " << computerScore << endl;

    ofstream outFile;
    outFile.open("./scoreTracker.txt");
    if (outFile.is_open())
    {
        outFile << line << endl;
        outFile << playerScore << endl;
        outFile << computerScore << endl;
        outFile.close();
    }
    else
    {
        cout << "Error opening file!" << endl;
    }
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
    displayBoardPlayer();
}

void displayBoardPlayer()
{
    cout << "\nYour Board:" << endl;
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
            cout << setw(2) << right << playerBoard[i][j] << " ";
        cout << endl;
    }
}

void displayAttackBoard()
{
    cout << "\nAttack Board:" << endl;
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
            cout << setw(2) << right << attackBoard[i][j] << " ";
        cout << endl;
    }
}

void displayBothBoards()
{
    displayBoardPlayer();
    displayAttackBoard();
}

int isValidPlacement(shipPlacement placement)
{
    for (int i = 0; i < SHIP_LENGTH; i++)
    {
        int newRow = placement.row;
        int newCol = placement.col;

        if (placement.direction == 'h')
            newCol += i;
        else if (placement.direction == 'v')
            newRow += i;

        if (newRow < 0 or newRow >= SIZE ||
            newCol < 0 or newCol >= SIZE)
            return 0;
        if (placement.board[newRow][newCol] != '~')
            return 0;
    }
    return 1;
}

void addShip(shipPlacement placement)
{
    for (int i = 0; i < SHIP_LENGTH; i++) {
        if (placement.direction == 'h') {
            placement.board[placement.row][placement.col + i] = 'S';
        }
        else if (placement.direction == 'v') {
            placement.board[placement.row + i][placement.col] = 'S';
        }

        }
}

void placeHumanShips()
{
    int row, col;
    char direction;
    for (int i = 0; i < SHIPS; i++)
    {
        cout << "\nPlace ship " << i + 1 << endl;
        cout << "Row (1-5): ";
        cin >> row;
        while (cin.fail()||row < 0 or row > SIZE) {
            cin.clear();
            cin.ignore(100, '\n');
            cout<<"Input error! Try again!"<<endl;
            cin>>row;
        }
        cout << "Column (1-5): ";
        cin >> col;
        while (cin.fail() ||col<1||col>SIZE) {
            cin.clear();
            cin.ignore(100, '\n');
            cout<<"Input error! Try again!"<<endl;
            cin>>col;
        }
        cout << "Horizontal or vertical? (h/v): ";
        cin >> direction;
        while (cin.fail()||direction!='h'&&direction!='v') {
            cin.clear();
            cin.ignore(100, '\n');
            cout<<"Input error! Try again! Horizontal or vertical? (h/v): "<<endl;
            cin>>direction;
        }
        }
        row--;
        col--;
        shipPlacement placement = {playerBoard, row, col, direction};
        if (isValidPlacement(placement))
            addShip(placement);

        displayBoardPlayer();

}

void generateRandomPlacement(int &row, int &col)
{
    row = rand() % SIZE;
    col = rand() % SIZE;
}

void placeComputerShip()
{
    int row, col;
    char direction;
    for (int i = 0; i < SHIPS; i++)
    {
        generateRandomPlacement(row, col);

        if (rand() % 2 == 0) {
            direction = 'h';
        }
        else {
            direction = 'v';
        }
        shipPlacement placement = {computerBoard, row, col, direction};
        while (!isValidPlacement(placement)) {
            generateRandomPlacement(row, col);
            if (rand() % 2 == 0) {
                direction = 'h';
            }
            else {
                direction = 'v';
            }
            placement = {computerBoard, row, col, direction};
        }
        addShip(placement);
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

void addTarget(int row, int col) {
    if (row >= 0 and row < SIZE and col >= 0 and col < SIZE) {
        if (playerBoard[row][col] != 'X' and playerBoard[row][col] != 'O') {
            targetRows[targetCount] = row;
            targetCols[targetCount] = col;
            targetCount++;
        }
    }
}

void computerAttack(int row, int col)
{
    if (checkHit(playerBoard, row, col))
    {
        cout << "Computer HIT!" << endl;
        playerBoard[row][col] = 'X';
        computerHits++;

        addTarget(row - 1, col);
        addTarget(row + 1, col);
        addTarget(row, col - 1);
        addTarget(row, col + 1);
    }
    else
    {
        cout << "Computer missed!" << endl;
        playerBoard[row][col] = 'O';
    }
}

void chooseComputerAttack(int &row, int &col) {
    while (targetCount > 0) {
        targetCount--;

        row = targetRows[targetCount];
        col = targetCols[targetCount];

        if (playerBoard[row][col] != 'X' and playerBoard[row][col] != 'O') {
            return;
        }
    }
    generateRandomPlacement(row, col);

    while (playerBoard[row][col] == 'X' or playerBoard[row][col] == 'O') {
        generateRandomPlacement(row, col);
    }
}

void computerTurn()
{
    int row, col;
    chooseComputerAttack(row, col);

    cout << "\nComputer attacks " << row + 1 << ", " << col + 1 << endl;
    computerAttack(row, col);
}

void checkShipSunk()
{
    cout << "\nYour hits: " << playerHits << endl;
    cout << "Computer hits: " << computerHits << endl;
}

int checkWinner()
{
    if (playerHits == SHIPS * SHIP_LENGTH or computerHits == SHIPS * SHIP_LENGTH)
        return 1;
    return 0;
}

void displayShipInformation()
{
    cout << "\nComputer Board:" << endl;
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
            cout << setw(2) << computerBoard[i][j] << " ";
        cout << endl;
    }
}
void displayWinner()
{
    if (playerHits == SHIPS * SHIP_LENGTH) {
        cout << "\nYOU WIN!" << endl;
        displayscoreTracker(true, false);
    }
    else {
        cout << "\nCOMPUTER WINS!" << endl;
        displayscoreTracker(false, true);
    }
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
    displayscoreTracker(false, false);
    initializeGame();
    playGame();
    return 0;
}