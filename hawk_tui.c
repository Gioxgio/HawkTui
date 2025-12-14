#include "hawk_tui.h"

struct hawk_tui {
    int fd;
    struct termios term, bkp_term;
    struct winsize ts;
};

void set_cursor(int row, int col) { printf("\x1b[%d;%dH", row, col); }
void clear_screen() { printf("\x1b[2J"); }

HawkTui ht_create(int fd) {
    HawkTui ht = malloc(sizeof(*ht));

    // init
    ht->fd = fd;
    tcgetattr(ht->fd, &ht->term);
    ht->bkp_term = ht->term;
    ioctl(fd, TIOCGWINSZ, &ht->ts);

    // setup
    cfmakeraw(&ht->term);
    tcsetattr(ht->fd, TCSANOW, &ht->term);
    clear_screen();

    return ht;
}

int ht_get_row(HawkTui ht) { return ht->ts.ws_row; }

void ht_destroy(HawkTui *ht) {
    tcsetattr((*ht)->fd, TCSANOW, &(*ht)->bkp_term);
    free(*ht);
}
