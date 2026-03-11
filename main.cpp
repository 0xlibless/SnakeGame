#include <ncurses.h>
#include <string>
#include <deque>


namespace game {
    int score = 0;
}

struct point{
    int x;
    int y;
};

class fruit {
public:    
    point position;
    fruit(int max_x, int max_y) {
        position.x = rand() % (max_x - 2) + 1;
        position.y = rand() % (max_y - 2) + 1;
    }
    void respawn(int max_x, int max_y) {
        position.x = rand() % (max_x - 2) + 1;
        position.y = rand() % (max_y - 2) + 1;
    }
    void draw() {
        mvprintw(position.y, position.x, "*");
    }
};

class snake {
private:
    std::deque<point> body;
    int dx, dy;
public:
    snake(int startx, int starty, int startlength) : dx(1), dy(0) {
        body.push_back({startx, starty});
        for (int i = 1; i < startlength; i++) {
            body.push_back({startx - i, starty});
        }
    }

    void draw();
    void addpoint();
    void setDirection(int newdx, int newdy);
    void move();
    void death(int max_x, int max_y);
    point getHead() { return body.front(); }
};

void snake::addpoint() {
    point tail = body.back();
    body.push_back(tail);
}

void snake::draw() {
    for (const auto& segment : body) {
        mvprintw(segment.y, segment.x, "O");
    }
}

void snake::setDirection(int newdx, int newdy) {
    if (newdx != -dx || newdy != -dy) {
        dx = newdx;
        dy = newdy;
    }
}

void snake::move() {
    point head = body.front();
    body.push_front({head.x + dx, head.y + dy});
    body.pop_back();
}

void snake::death(int max_x, int max_y) {
    point head = body.front();

    if (head.x <= 0 || head.x >= max_x - 1 || head.y <= 0 || head.y >= max_y - 1) {
        endwin();
        printf("Game Over Score: %d\n", game::score);
        exit(0);
    }

    for (size_t i = 1; i < body.size(); i++) {
        if (head.x == body[i].x && head.y == body[i].y) {
            endwin();
            printf("Game Over Score: %d\n", game::score);
            exit(0);
        }
    }
}

int main() {
    using namespace game;

    int ch;

    initscr();
    cbreak();
    keypad(stdscr, TRUE);
    noecho();
    curs_set(0);
    timeout(100);

    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);

    snake snake(max_x / 2, max_y / 2, 3);
    snake.addpoint();
    fruit currentFruit(max_x, max_y);
    
    do {
        ch = getch();

        if (ch == 'w' || ch == KEY_UP) {
            snake.setDirection(0, -1);
        } else if (ch == 's' || ch == KEY_DOWN) {
            snake.setDirection(0, 1);
        } else if (ch == 'a' || ch == KEY_LEFT) {
            snake.setDirection(-1, 0);
        } else if (ch == 'd' || ch == KEY_RIGHT) {
            snake.setDirection(1, 0);
        } else if (ch == KEY_BACKSPACE) {
            break;
        }

        snake.move();

        point head = snake.getHead();
        if (head.x == currentFruit.position.x && head.y == currentFruit.position.y) {
            snake.addpoint();
            score++;
            currentFruit.respawn(max_x, max_y);
        }

        erase();
        box(stdscr, 0, 0);
        mvprintw(0, 2, " Score: %d ", score);
        currentFruit.draw();
        snake.draw();
        snake.death(max_x, max_y);
        refresh();
    } while (true);

    endwin();
    return 0;
}