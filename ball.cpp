// sudo apt install g++ libncurses-dev
// g++ ball.cpp -o ball -lncurses && ./ball
#include <ncurses.h>

int ballX = 0;
int ballY = 0;
int speedX = 1;
int speedY = 1;
int color = 1;
int delay = 50;     // ms between frames, smaller = faster

// switch to the next color (1..6)
void changeColor() {
    color = color + 1;
    if (color > 6) {
        color = 1;
    }
}

// count the bounce and change color
void bounce() {
    changeColor();
}

int main() {
    initscr();
    noecho();       // don't print pressed keys
    curs_set(0);
    timeout(delay); // set timeout for getch

    start_color();  // turn on colors
    for (int i = 1; i <= 6; i++) {
        init_pair(i, i, COLOR_BLACK); // pair number, text color, background
    }

    while (true) {
        int height;
        int width;
        getmaxyx(stdscr, height, width); // get screen size

        ballX = ballX + speedX;
        ballY = ballY + speedY;

        // hit the right wall? go left
        if (ballX >= width - 1) {
            speedX = -1;
            bounce();
        }
        // hit the left wall? go right
        if (ballX <= 0) {
            speedX = 1;
            bounce();
        }
        // hit the floor? go up
        if (ballY >= height - 1) {
            speedY = -1;
            bounce();
        }
        // hit the ceiling? go down
        if (ballY <= 0) {
            speedY = 1;
            bounce();
        }

        erase(); // clear previous window symbols (less flicker than clear)
        attron(COLOR_PAIR(color));
        mvprintw(ballY, ballX, "O");
        attroff(COLOR_PAIR(color));
        refresh();

        int key = getch();
        // press c to change color
        if (key == 'c') {
            changeColor();
        }
        // press + to speed up
        if (key == '+' && delay > 10) {
            delay = delay - 10;
            timeout(delay);
        }
        // press - to slow down
        if (key == '-' && delay < 200) {
            delay = delay + 10;
            timeout(delay);
        }
        // press space to pause, any key to resume
        if (key == ' ') {
            timeout(-1);    // wait forever for a key
            getch();
            timeout(delay);
        }
        // press q to quit
        if (key == 'q') {
            break;
        }
    }

    endwin();       // give me my normal terminal back
    return 0;
}
