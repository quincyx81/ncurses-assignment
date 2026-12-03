// sudo apt install g++ libncurses-dev
// g++ ball.cpp -o ball -lncurses && ./ball
#include <ncurses.h>

int ballX = 0;
int ballY = 0;
int speedX = 1;
int speedY = 1;

int main() {
    initscr();
    curs_set(0);
	timeout(50);    // set timeout for getch

    while (true) {
        int height;
        int width;
        getmaxyx(stdscr, height, width); // get screen size

        ballX = ballX + speedX;
        ballY = ballY + speedY;

        // hit the right wall? go left
        if (ballX >= width - 1) {
            speedX = -1;
        }
        // hit the left wall? go right
        if (ballX <= 0) {
            speedX = 1;
        }
        // hit the floor? go up
        if (ballY >= height - 1) {
            speedY = -1;
        }
        // hit the ceiling? go down
        if (ballY <= 0) {
            speedY = 1;
        }

        clear(); // clear previous window symbols
        mvprintw(ballY, ballX, "O");
        refresh();

        // press q to quit
        int key = getch();
        if (key == 'q') {
            break;
        }
    }

    endwin();       // give me my normal terminal back
    return 0;
}
