#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 80
#define HEIGHT 20

// Function to clear the screen
void clearScreen() {
    printf("\033[2J\033[H");
}

// Function to move cursor to a specific position
void moveCursor(int x, int y) {
    printf("\033[%d;%dH", y, x);
}

// Function to draw the border
void drawBorder() {
    for (int i = 0; i < WIDTH; i++) {
        moveCursor(i, 0);
        printf("#");
        moveCursor(i, HEIGHT - 1);
        printf("#");
    }
    for (int i = 0; i < HEIGHT; i++) {
        moveCursor(0, i);
        printf("#");
        moveCursor(WIDTH - 1, i);
        printf("#");
    }
}

// Function to draw the object
void drawObject(int x, int y) {
    moveCursor(x, y);
    printf("O");
}

// Function to check for keyboard input (non-blocking)
int kbhit() {
    struct termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if (ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

int main() {
    int x = WIDTH / 2;
    int y = HEIGHT / 2;
    int dx = 1;  // Direction of movement (horizontal)
    int dy = 1;  // Direction of movement (vertical)
    char input;

    printf("Moving Object Demo\n");
    printf("Press 'q' to quit\n");
    printf("Press any key to start...\n");
    getchar();

    // Hide cursor
    printf("\033[?25l");

    while (1) {
        clearScreen();
        drawBorder();
        drawObject(x, y);
        
        // Move the object
        x += dx;
        y += dy;

        // Bounce off walls
        if (x <= 1 || x >= WIDTH - 2) {
            dx = -dx;
        }
        if (y <= 1 || y >= HEIGHT - 2) {
            dy = -dy;
        }

        // Check for quit command
        if (kbhit()) {
            input = getchar();
            if (input == 'q' || input == 'Q') {
                break;
            }
        }

        usleep(50000);  // Sleep for 50ms (adjust for speed)
    }

    // Show cursor again
    printf("\033[?25h");
    clearScreen();
    printf("Program ended.\n");

    return 0;
}
