#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

void SetColor(int ForgC) //Stack Overflow - changes color of text
 {
    WORD wColor;

      HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
      CONSOLE_SCREEN_BUFFER_INFO csbi;

                       //We use csbi for the wAttributes word.
     if(GetConsoleScreenBufferInfo(hStdOut, &csbi))
     {
                 //Mask out all but the background attribute, and add in the forgournd     color
          wColor = (csbi.wAttributes & 0xF0) + (ForgC & 0x0F);
          SetConsoleTextAttribute(hStdOut, wColor);
     }
     return;
 }
 /*
Name         | Value
             |
Black        |   0
Blue         |   1
Green        |   2
Cyan         |   3
Red          |   4
Magenta      |   5
Brown        |   6
Light Gray   |   7
Dark Gray    |   8
Light Blue   |   9
Light Green  |   10
Light Cyan   |   11
Light Red    |   12
Light Magenta|   13
Yellow       |   14
White        |   15
*/

void duplicate_board(int board[][9], int fake_board[][9])  //Creates a duplicate of the original board to test future outcomes
{
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            fake_board[i][j] = board[i][j];
        }
    }
}

int conditions_check(int board[][9], int pos1, int pos2, int pos3)  //The conditions required to win (3 in a row/column/diagonal, add up to 15, by the same player). Returns 1 if conditions are fulfilled, 0 otherwise.
{
    if ((board[1][pos1] == board[1][pos2]) && (board[1][pos2] == board[1][pos3]) && (board[0][pos1] + board[0][pos2] + board[0][pos3] == 15) && (board[0][pos1] != 0) && (board[0][pos2] != 0) && (board[0][pos3] != 0) && (board[1][pos1] != 0) && (board[1][pos2] != 0) && (board[1][pos3] != 0))
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

int check_board_state(int board[][9]) //Checks the board to see if there is a win. Returns 1 or 2 for a victory (depending on who won), 0 otherwise.
{
    if (conditions_check(board, 0, 1, 2))
    {
        return board[1][0];
    }
    else if (conditions_check(board, 3, 4, 5))
    {
        return board[1][3];
    }
    else if (conditions_check(board, 6, 7, 8))
    {
        return board[1][6];
    }
    else if (conditions_check(board, 0, 3, 6))
    {
        return board[1][0];
    }
    else if (conditions_check(board, 1, 4, 7))
    {
        return board[1][1];
    }
    else if (conditions_check(board, 2, 5, 8))
    {
        return board[1][2];
    }
    else if (conditions_check(board, 0, 4, 8))
    {
        return board[1][0];
    }
    else if (conditions_check(board, 2, 4, 6))
    {
        return board[1][2];
    }
    return 0;
}

void show_board(int board[][9]) //Prints the board on screen
{
    printf("\n\t\t");
    for (int i = 0; i < 9; i++)
    {
        if (i%3 == 0 && i != 0) //checks if 3 squares have already been printed to skip a line
        {
            printf("\n\t\t-----------\n\t\t");
        }
        if (i%3 == 2) //checks if this is the last box in the line to not include a '|' after it
        {
            if (board[0][i] == 0)
            {
                printf("   ");
            }
            else
            {
                if (board[1][i] == 1)
                {
                    SetColor(9); //Light Blue
                    printf(" %d ", board[0][i]);
                }
                else if (board[1][i] == 2)
                {
                    SetColor(12); //Light Red
                    printf(" %d ", board[0][i]);
                }
                else
                {
                    printf(" %d ", board[0][i]);
                }
                SetColor(15); //White (standard)
            }
        }
        else //the first 2 boxes of each line
        {
            if (board[0][i] == 0)
            {
                printf("   |");
            }
            else
            {
                if (board[1][i] == 1)
                {
                    SetColor(9); //Light Blue
                    printf(" %d ", board[0][i]);
                }
                else if (board[1][i] == 2)
                {
                    SetColor(12); //Light Red
                    printf(" %d ", board[0][i]);
                }
                else
                {
                    printf(" %d ", board[0][i]);
                }
                SetColor(15); //White (standard)
                printf("|");
            }
        }
    }
    printf("\n");
}

int check_used_number(int board[][9], int num_to_check) //returns 1 if the number has been used, 0 otherwise.
{
    for (int i = 0; i < 9; i++)
    {
        if (board[0][i] == num_to_check)
        {
            return 1;
        }
    }
    return 0;
}

void robot_move(int board[][9]) //the computer logic
{
    for (int placement = 1; placement <= 9; placement++) //loops through all the squares one by one
    {
        if (board[0][placement-1] == 0) //checks if the square is already filled
        {
            for (int number = 1; number <= 9; number++) //for every square that is empty, it loops through all the numbers from 1 to 9
            {
                if (!check_used_number(board, number)) //checks if the number has already been used
                {
                    int fake_board[2][9];
                    duplicate_board(board, fake_board);
                    fake_board[0][placement-1] = number;
                    fake_board[1][placement-1] = 2;
                    //creates a duplicate (fake) board of the original and enters a non-used number in the empty placement
                    if (check_board_state(fake_board) == 2) //checks whether that would win it the game (if so it plays it immediately)
                    {
                        board[0][placement-1] = number;
                        board[1][placement-1] = 2;
                        return;
                    }
                    fake_board[1][placement-1] = 1; //places the same number in the same placement, but for the player (on the duplicate board)
                    if (check_board_state(fake_board) == 1) //checks whether the player would win (if so it would stop the player by playing that number in that placement itself)
                    {
                        board[0][placement-1] = number;
                        board[1][placement-1] = 2;
                        return;
                    }
                }
            }
        }
    }
    int r_placement = rand()%9;
    while (board[0][r_placement] != 0)
    {
        r_placement = rand()%9;
    }
    int r_number = rand()%9 + 1;
    while (check_used_number(board, r_number))
    {
        r_number = rand()%9 + 1;
    }

    board[0][r_placement] = r_number;
    board[1][r_placement] = 2;
}

void make_move(int player_num, int board[][9]) //to put a number in a specific square for a player
{
    int placement_change = 1;
    int placement, example_board[2][9] = {{1,2,3,4,5,6,7,8,9},{0}}; //to show positions
    int number;
    while (placement_change)
    {
        printf("\nEnter placement based on the following (1-9): ");
        show_board(example_board);
        scanf("%d", &placement);
        while (placement < 1 || placement > 9) //input validification
        {
            printf("INVALID INPUT\nEnter placement: ");
            scanf("%d", &placement);
        }
        while (board[0][placement-1] != 0) //check if placement has been used already
        {
            printf("Placement used already!\nEnter a different placement: ");
            scanf("%d", &placement);
        }

        printf("\nEnter number: ");
        scanf("%d", &number);
        while (number < 1 || number > 9) //input validification
        {
            printf("INVALID INPUT\nEnter number: ");
            scanf("%d", &number);
        }
        placement_change = 0;
        int tried = 0;
        while (check_used_number(board, number)) //if the player inputs a number he already used, he is given the opportunity to switch his placement, the variable 'tried' is there to make sure this only happens once per placement
        {
            if (!tried)
            {
                printf("Number used already!\nWould you like to change placement? (1 for yes, 0 for no)\n\t");
                scanf("%d", &placement_change);
                while (placement_change != 0 && placement_change != 1)
                {
                    printf("INVALID INPUT\nWould you like to change placement? (1 for yes, 0 for no)\n\t");
                    scanf("%d", &placement_change);
                }
                tried = 1;
                if (placement_change == 1)
                {
                    break;
                }
            }

            printf("\nEnter another number: ");
            scanf("%d", &number);
        }
    }


    board[0][placement-1] = number;
    board[1][placement-1] = player_num;
}

void player_player(int board[][9]) //code that deals with player vs player
{
    char names[2][100]; //store player names
    printf("\nEnter player 1's name: ");
    scanf("%s", &names[0]);
    printf("Enter player 2's name: ");
    scanf("%s", &names[1]);

    int r = rand()%2; //see who begins (random)
    char temp[100];
    strcpy(temp, names[0]);
    strcpy(names[0], names[r]);
    strcpy(names[r], temp);
    //switch placement in the names array so that the first element is the one going first

    SetColor(9); //Light Blue
    printf("\n%s", names[0]);
    SetColor(15); //White (standard)
    printf(" will begin\n");

    int state = 0, player_in_turn;
    show_board(board);
    for (int round = 1; round <= 9; round++) //all 9 rounds
    {
        if (round%2 == 1) //checks whose turn it is
        {
            player_in_turn = 1;
            SetColor(9); //Light Blue
        }
        else
        {
            player_in_turn = 2;
            SetColor(12); //Light Red
        }

        printf("\n%s", names[player_in_turn-1]);
        SetColor(15); //White (standard)
        printf("'s Turn: \n");

        make_move(player_in_turn, board);
        show_board(board);
        state = check_board_state(board);
        if (state == 1)
        {
            SetColor(9); //Light Blue
            printf("\n%s", names[0]);
            SetColor(15); //White (standard)
            printf(" WINS!\n");
            break;
        }
        else if (state == 2)
        {
            SetColor(12); //Light Red
            printf("\n%s", names[1]);
            SetColor(15); //White (standard)
            printf(" WINS!\n");
            break;
        }
    }
    if (state == 0) //board is full with no win
    {
        SetColor(14); //Yellow
        printf("\nTIE!\n");
        SetColor(15); //White (standard)
    }


}

void player_computer(int board[][9]) //code that deals with player vs computer
{
    int state = 0;
    int r = rand()%2; //randomly picks who starts
    if (r == 0)
    {
        SetColor(9); //Light Blue
        printf("\nYou");
        SetColor(15); //White (standard)
        printf(" will begin!\n");
    }
    else
    {
        SetColor(12); //Light Red
        printf("\nThe Computer");
        SetColor(15); //White (standard)
        printf(" will begin!\n");
    }
    show_board(board);
    for (int round = 1; round <= 9; round++) //all 9 rounds
    {
        if (round%2 != r) //checks whose turn it is
        {
            SetColor(9); //Light Blue
            printf("\nYour");
            SetColor(15); //White (standard)
            printf(" turn:\n");
            make_move(1, board);
        }
        else
        {
            SetColor(12); //Light Red
            printf("\nThe Computer");
            SetColor(15); //White (standard)
            printf("'s turn...\n");
            robot_move(board);
        }
        show_board(board);
        state = check_board_state(board);
        if (state == 1)
        {
            SetColor(10); //Light Green
            printf("YOU WIN!\n");
            SetColor(15); //White (standard)
            break;
        }
        else if (state == 2)
        {
            SetColor(4); //Red
            printf("YOU LOSE!\n");
            SetColor(15); //White (standard)
            break;
        }
    }
    if (state == 0) //board is full and no win
    {
        SetColor(14); //Yellow
        printf("\nTIE!\n");
        SetColor(15); //White (standard)
    }
}

void initiate_game() //start a new instance of the game
{
    int board[2][9] = {{0},{0}}; //basically 2 boards, one that stores the numbers (1-9), another to store who put those numbers, combined into a 2D array.

    printf("\nChoose:\n\t1. Player vs Player\n\t2. Player vs Computer\n");
    int response;
    scanf("%d", &response);
    while (response != 1 && response != 2) //input validification
    {
        printf("INVALID INPUT\nChoose:\n\t1. Player vs Player\n\t2. Player vs Computer\n");
        scanf("%d", &response);
    }

    if (response == 1)
    {
        player_player(board);
    }
    else if (response == 2)
    {
        player_computer(board);
    }
}

int main() //loops to allow you to play as many games as you want per run
{
    srand(time(0)); //for randomness
    SetColor(15); //White (standard)
    printf("\nWould you like to play a game of '15 First'? (1 for yes, 0 for no)\n\t");
    int response;
    scanf("%d", &response);
    while (response != 0 && response != 1) //input validification
    {
        printf("INVALID INPUT\nWould you like to play a game of '15 First'? (1 for yes, 0 for no)\n\t");
        scanf("%d", &response);
    }

    while (response == 1) //otherwise exit
    {
        initiate_game();
        //game ended
        printf("\n\n\nWould you like to play another game of '15 First'? (1 for yes, 0 for no)\n\t");
        scanf("%d", &response);
        while (response != 0 && response != 1)
        {
            printf("INVALID INPUT\nWould you like to play another game of '15 First'? (1 for yes, 0 for no)\n\t");
            scanf("%d", &response);
        }

    }
    return 0;
}
