#include <stdio.h>

void clrscr(void) {
    printf("\033[2J");
    printf("\033[H");
    fflush(stdout);
}    

int check_points_of_p1(int ball_x){
    if (ball_x == 78) return 1;
    else return 0;
}

int check_points_of_p2(int ball_x){
    if (ball_x == 1) return 1;
    else return 0;
}

void print_field(int ball_x, int ball_y, int board_p1, int board_p2, int width, int height){
    for (int i = 0; i < height; i++){
            for (int j = 0; j < width; j++){
                if(j == 0) printf("|");
                else if (i == 0 || i == height - 1) printf("-");
                else if ((j == 1 && (i == board_p1 || i == (board_p1 + 1) || i == (board_p1 - 1)))) printf("|");
                else if ((j == (width - 1) && (i == board_p2 || i == (board_p2 + 1) || i == (board_p2 - 1)))) printf("|");
                else if (j == ball_x && i == ball_y){
                    printf("o");
                }
                else printf(" ");
            }
            printf("|\n");
    }
}

int ball_move_x(int variant, int ball_x){
    if (variant == 0) {
        ball_x = ball_x + 1;
        return ball_x;
    }
    if (variant == 1) {
        ball_x = ball_x + 1;
        return ball_x;
    }
    if (variant == 2) {
        ball_x = ball_x - 1;
        return ball_x;
    }
    if (variant == 3) {
        ball_x = ball_x - 1;
        return ball_x;
    }
    else return ball_x;
}

int ball_move_y(int variant, int ball_y){
    if (variant == 0){
        ball_y = ball_y - 1;
        return ball_y;
    }
    else if (variant == 1){
        ball_y = ball_y + 1;
        return ball_y;
    }
    else if (variant == 2){
        ball_y = ball_y - 1;
        return ball_y;
    }
    else if (variant == 3){
        ball_y = ball_y + 1;
        return ball_y;
    }
    else return ball_y;
}

int ball_variety(int board_p1, int board_p2, int variety, int ball_x, int ball_y){
    if (variety == 4) variety = 3;
    if (ball_y == 1){
        if (variety == 2){
            variety = 3;
        }
        else{
            variety = 1;
        }
    }
    if (ball_y == 23){
        if (variety == 3){
            variety = 2;
        }
        else{
            variety = 0;
        }
    }
    if (ball_x == 2){
        if (board_p1 == ball_y || board_p1 + 1 == ball_y || board_p1 - 1 == ball_y){
            if (variety == 3){
                variety = 1;
            }
            else{
                variety = 0;
            }
        }
    }
    if (ball_x == 78){
        if (board_p2 == ball_y || board_p2 + 1 == ball_y || board_p2 - 1 == ball_y){
            if (variety == 0){
                variety = 2;
            }
            else{
                variety = 3;
            }
        }
    }
    return variety;
}

int move_p1(char var, int board_p1){
    if (var == 'a'){
        board_p1 = board_p1 - 1;
    }
    if (var == 'z'){
        board_p1 = board_p1 + 1;
    }
    return board_p1;
}

int move_p2(char var, int board_p2){
    if (var == 'k'){
        board_p2 = board_p2 - 1;
    }
    if (var == 'm'){
        board_p2 = board_p2 + 1;
    }
    return board_p2;
}

int main(void){
    int points_p1 = 0, points_p2 = 20;
    int board_p1 = 3, board_p2 = 3 ;
    int previous_move = 2;
    int ball_x = 40, ball_y = 12, variety = 4;
    
    
    while (1){
        
        ball_x = ball_move_x(variety, ball_x);
        ball_y = ball_move_y(variety, ball_y);
        
        if (check_points_of_p1(ball_x) == 1){
            points_p1 = points_p1 + 1;
            board_p1 = 12;
            board_p2 = 12;
            previous_move = 2;
            ball_x = 41;
            ball_y = 12;
            variety = 4;
        }
        
        if (check_points_of_p2(ball_x) == 1){
            points_p2 = points_p2 + 1;
            board_p1 = 12;
            board_p2 = 12;
            previous_move = 2;
            ball_x = 41;
            ball_y = 12;
            variety = 4;
        }
        
        if (points_p1 == 21 || points_p2 == 21){
            break;
        }
        
        printf("Очки первого игрока: %d || Очки второго игрока: %d\n", points_p1, points_p2);
        
        print_field(ball_x, ball_y, board_p1, board_p2, 80, 25);
        
        variety = ball_variety(board_p1, board_p2, variety, ball_x, ball_y);
        
        if (previous_move == 2){
            char var;
            if (board_p1 == 2){
                do {
                    scanf("%c", &var);
                } while (var != 'z' && var != ' ');
                board_p1 = move_p1(var, board_p1);
                previous_move = 1;
            }
            else if (board_p1 == 22){
                do {
                    scanf("%c", &var);
                } while (var != 'a' && var != ' ');
                board_p1 = move_p1(var, board_p1);
                previous_move = 1;
            }
            else {
                do {
                    scanf("%c", &var);
                } while (var != 'a' && var != 'z' && var != ' ');
                board_p1 = move_p1(var, board_p1);
                previous_move = 1;
            }
        }
        else{
            char var;
            if (board_p2 == 2){
                do {
                    scanf("%c", &var);
                } while (var != 'm' && var != ' ');
                board_p2 = move_p2(var, board_p2);
                previous_move = 2;
            }
            else if (board_p2 == 22){
                do {
                    scanf("%c", &var);
                } while (var != 'k' && var != ' ');
                board_p2 = move_p2(var, board_p2);
                previous_move = 2;
            }
            else {
                do {
                    scanf("%c", &var);
                } while (var != 'm' && var != 'k' && var != ' ');
                board_p2 = move_p2(var, board_p2);
                previous_move = 2;
            }
        }
        
        clrscr();
    }
    if (points_p1 == 21){
        printf("Игра окончена, победитель игрок №1\n");
    }
    else printf("Игра окончена, победитель игрок №2\n");
    
    return 0;
}
