#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
#define CLRSCR() printf("\e[1;1H\e[2J")

int printboard(int board[9][9])
{
    CLRSCR();
    int i, j;
    for (i = 0; i < 9; i++)
    {
        printf("%2d |", i+1);
        for (j = 0; j < 9; j++)
        {
            if (board[i][j] == 10)
            {
                printf(" - ");
            } 
            else
            {
                printf(" %d ", board[i][j]);
            }
        }
        printf("|\n");
    }
    printf("    ");
    for (i = 0; i < 9; i++)
    {
        printf("---");
    }
    printf("\n");
    printf("    ");
    for (i = 1; i < 10; i++)
    {
        printf("%2d ", i);
    }
    printf("\n");
    return 0;
}

int valid(int board[9][9], int value, int i, int j)
{
    int o;
    int k;
    int square;
    board[i][j] = 10;

    square = ((i+3)/3 + 3 * ((j+3)/3 - 1))-1;
    for (o = 0; o < 9; o++)
    {
        if (board[o][j] == value)
        {
            return 1; 
        }
    }
    for (k = 0; k < 9; k++)
    {
        if (board[i][k] == value)
        {
            return 1;
        }
    }
    for (o = 0+(3*(square%3)); o < 3+(3*(square%3)); o++) // x value of array 
    {
        for (k = 0+(3*(square/3)); k < 3+(3*(square/3)); k++) // y value of array
        {
            if (board[o][k] == value)
            {
                return 1;
            }
        }
    }
    return 0;
}

int checkwon(int board[9][9])
{
    int i, j;
    int k = 0;
    for (i=0; i<9; i++)
    {
        for (j=0; j<9; j++)
        {
            if (valid(board, board[i][j], i, j))
            {
                return 0;
            }
        }
    }
    return 1;
}

int checkfull(int board[9][9])
{
    int i, j;
    for (i = 0; i<9; i++)
    {
        for (j=0; j<9; j++)
        {
            if (board[i][j] == 10)
            {
                return 0;
            }
        }
    }
    return 1;
}

int notboardmatches(int board[9][9], int board2[9][9], int x, int y)
{
    if (board[x][y] == board2[x][y])
    {
        return 0;
    }   
    return 1;
}

int difficulty(int input)
{
    int characters;
    if (input == 1)
    {
        characters = 16;
    }
    if (input == 2)
    {
        characters = 22;
    }
    if (input == 3)
    {
        characters = 30;
    }
    if (input == 4)
    {
        characters = 38;
    }
    return characters;
}

int validmovecheck(int num, int x, int y)
{
    if (num > 0 && num < 10)
    {
        if (x > -1 && x < 9)
        {
            if (y > -1 && x < 9)
            {
                return 1;
            }
        }
    }
    return 0;
}

int main(void)
{
    int board[9][9];
    int gameboard[9][9];
    int resetboard[9][9];
    int tested[9] = {0};
    int completed[9] = {0};
    time_t t = time(NULL);
    srand(t);
    int i, j, num, val, taken, check, placedcheck, characters, randx, randy, input, x, y;
    int won = 0;
    int validmove = 0;
    int mistake = 0;
    char input2;
    for (i = 0; i<10; i++)
    {
        for (j = 0; j<10; j++)
        {
            board[i][j] = 10;
            gameboard[i][j] = 10;
        }
    }
    for (num = 1; num < 10; num++)
    {
        for (j = 0; j < 9; j++)
        {
            taken = 1;
            do
            {
                val = rand()%9;
                tested[val] = 1;
                if (board[val][j] == 10)
                {
                    taken = valid(board, num, val, j);
                    if (taken == 0)
                    {
                        completed[j] = val;
                    }
                }
                check = 0;
                for (i = 0; i<9; i++)
                {
                    if (tested[i] == 1)
                    {
                        check++;
                    }
                }
            } while (taken && check < 9);
            placedcheck = 0;
            for (i = 0; i<9; i++)
            {
                tested[i] = 0;
                if (completed[i] != 0)
                {
                    placedcheck++;
                }
            }
            if (check < 9 || placedcheck == 9)
            {
                board[val][j] = num;
                gameboard[val][j] = num;
            }
            else
            {
                j = -1;
                num = 0;
                for (i = 0; i<10; i++)
                {
                    for (j = 0; j<10; j++)
                    {
                        board[i][j] = 10;
                    }
                }
            }
            for (i = 0; i<9; i++)
            {
                completed[i] = 0;
            }
        }
    }
    printboard(board);
    printf("Choose your difficulty 1, 2, 3, or 4: ");
    scanf("%d", &input);
    characters = difficulty(input);
    for (i = 0; i<characters; i++)
    {
        randx = rand()%9;
        randy = rand()%9;
        if (board[randx][randy] == gameboard[randx][randy])
        {
            gameboard[randx][randy] = 10;
        }
        else
        {
            i--;
        }
    }
    for (i = 0; i<10; i++)
    {
        for (j = 0; j<10; j++)
        {
            board[i][j] = gameboard[i][j];
            resetboard[i][j] = gameboard[i][j];
        }
    }
    while(!won)
    {   
        if (input2 == 'b')
        {
            printboard(board);
        }
        else
        {
            printboard(gameboard);
        }
        if (mistake)
        {
            printf("There is a mistake somwhere, see if you can find it.\n");
        }
        do 
        {
            printf("Please select your move, either (p)lace, starting (b)oard, (r)eset, or (e)xit: ");
            scanf(" %c", &input2);
            if (input2 == 'p')
            {
                validmove = 1;
            }
            if (input2 == 'b')
            {
                validmove = 1;
            }
            if (input2 == 'e')
            {
                validmove = 1;
            }
            if (input2 == 'r')
            {
                validmove = 1;
            }
        } while (!validmove);
        validmove = 0;
        if (input2 == 'r')
        {
            for (i = 0; i<9; i++)
            {
                for (j = 0; j<9; j++)
                {
                    gameboard[i][j] = resetboard[i][j];
                }
            }
        }
        if (input2 == 'e')
        {
            return 0;
        }
        if (input2 == 'p')
        {
            do
            {
                printf("Where would you like to place your number, (number xvalue yvalue): ");
                scanf("%d", &input);
                scanf("%d", &x);
                x--;
                scanf("%d", &y);
                y--;
                validmove = (validmovecheck(input, x, y));
                if (gameboard[y][x] == board[y][x] && gameboard[y][x] != 10)
                {
                    printf("That is a starting tile, choose a new position.\n");
                    validmove = 0;
                }
            } while (!validmove);
            validmove = 0;
            gameboard[y][x] = input;
            if (checkfull(gameboard))
            {
                if (checkwon(gameboard))
                {
                    won = 1;
                    printboard(gameboard);
                    printf("Congratulations you solved sudoku!\n");
                }
                else
                {
                    mistake = 1;
                }
            }
        }
    }
    return 0;
}