#include <stdio.h>
#include <unistd.h>
#include <termios.h>
#include <ctype.h>

#define MAX_LEN 40
#define CTRL_W 23

int main() {
    struct termios old_t, new_t;
    tcgetattr(0, &old_t);
    new_t = old_t;
    new_t.c_lflag &= ~(ICANON | ECHO);
    new_t.c_cc[VMIN] = 1;
    new_t.c_cc[VTIME] = 0;
    tcsetattr(0, TCSANOW, &new_t);

    char line[MAX_LEN + 1];
    int len = 0;
    char c;

    while (read(0, &c, 1) > 0) {
        if (c == old_t.c_cc[VEOF] && len == 0) {
            break;
        } else if (c == old_t.c_cc[VERASE]) {
            if (len > 0) {
                write(1, "\b \b", 3);
                len--;
            }
        } else if (c == old_t.c_cc[VKILL]) {
            while (len > 0) {
                write(1, "\b \b", 3);
                len--;
            }
        } else if (c == CTRL_W) {
            while (len > 0 && line[len - 1] == ' ') {
                write(1, "\b \b", 3);
                len--;
            }
            while (len > 0 && line[len - 1] != ' ') {
                write(1, "\b \b", 3);
                len--;
            }
        } else if (c == '\n') {
            write(1, "\n", 1);
            len = 0;
        } else if (isprint(c)) {
            if (len == MAX_LEN) {
                if (c == ' ') {
                    write(1, "\n", 1);
                    len = 0;
                    continue;
                }

                int i = len - 1;
                while (i >= 0 && line[i] != ' ') {
                    i--;
                }

                if (i >= 0) {
                    int word_len = len - 1 - i;
                    for (int j = 0; j < word_len; j++) {
                        write(1, "\b \b", 3);
                    }
                    write(1, "\n", 1);
                    for (int j = 0; j < word_len; j++) {
                        line[j] = line[i + 1 + j];
                    }
                    len = word_len;
                    write(1, line, len);
                } else {
                    write(1, "\n", 1);
                    len = 0;
                }
            }

            line[len] = c;
            len++;
            write(1, &c, 1);
        } else {
            write(1, "\a", 1);
        }
    }

    tcsetattr(0, TCSANOW, &old_t);
    return 0;
}
