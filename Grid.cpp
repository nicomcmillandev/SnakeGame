#include <vector>
#include <iostream>
#include <termios.h>
#include <unistd.h>
#include <stdio.h>
#include <random>
#include <chrono>
#include <thread>
#include <sys/ioctl.h>
using namespace std;

//This functions allows getch to only run if a key is pressed
bool kbhit() {
    static const int STDIN = 0;
    static bool initialized = false;

    if (! initialized) {
        // Use termios to turn off line buffering
        termios term;
        tcgetattr(STDIN, &term);
        term.c_lflag &= ~ICANON;
        tcsetattr(STDIN, TCSANOW, &term);
        setbuf(stdin, NULL);
        initialized = true;
    }

    int bytesWaiting;
    ioctl(STDIN, FIONREAD, &bytesWaiting);
    return bytesWaiting > 0;
}

// This function reads a single character without waiting for Enter
int getch() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}
//Creates custom data type with variables to represent snake movement
struct snake {
    int x;
    int y;
    string direction;
};
struct apple {
    int x;
    int y;
};
struct point {
    int x;
    int y;
};

//Creates the map for snake to move along(wall = 1, open space = 0, snake = 5, apple = 6)
int main() {
    vector<vector<int>> grid = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1}, 
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1}, 
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1}, 
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1}, 
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1}, 
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1}, 
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1}, 
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1}, 
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
};
//Intializes snake and directions it can move
    unsigned seed = chrono::system_clock::now().time_since_epoch().count();
    mt19937 engine(seed);
    uniform_int_distribution<int> dist(1, 8);
    snake snake1 = {1, 1, "east"};
    apple apple = {dist(engine), dist(engine)};
    vector<point> snakeBody;
    int dirX[4] = {0, 0, 1, -1};
    int dirY[4] = {1, -1, 0, 0};
    //Loops until snake hits a wall or itself
    while(true) {
        char movement;
        snakeBody.push_back({snake1.x, snake1.y});
        if(kbhit()) {
            movement = getch();
        }
        if(movement == 'w' && snake1.direction != "south") {
            snake1.direction = "north";
        } else if(movement == 'a' && snake1.direction != "east") {
            snake1.direction = "west";
        } else if(movement == 's' && snake1.direction != "north") {
            snake1.direction = "south";
        } else if(movement == 'd' && snake1.direction != "west") {
            snake1.direction = "east";
        }
        this_thread::sleep_for(chrono::milliseconds(1000));
        if(snake1.direction == "north") {
        snake1.y = snake1.y + dirY[1];
        }
        if(snake1.direction == "west") {
        snake1.x = snake1.x + dirX[3];
        }
        if(snake1.direction == "south") {
        snake1.y = snake1.y + dirY[0];
        }
        if(snake1.direction == "east") {
        snake1.x = snake1.x + dirX[2];
        }
        if(grid[snake1.y][snake1.x] != 1 && grid[snake1.y][snake1.x] != 5) {
            if(snake1.x == apple.x && snake1.y == apple.y) {
                apple.x = dist(engine);
                apple.y = dist(engine);
            } else {
                point tail = snakeBody.front();
                grid[tail.y][tail.x] = 0;
                snakeBody.erase(snakeBody.begin());
            }
            grid[snake1.y][snake1.x] = 5;
            grid[apple.y][apple.x] = 6;
        } else {
            cout << "You lose" << endl;
            break;
        }
        for(int r = 0; r < grid.size(); r++) {
            for(int c = 0; c < grid[r].size(); c++) {
                cout << grid[r][c];
                if(c != grid[r].size() - 1) {
                    cout << " ";
                }
            }
            cout << endl;
        }
    }
    return 0;
}