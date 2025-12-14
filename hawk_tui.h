#ifndef HAWK_TUI
#define HAWK_TUI

#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>

typedef struct hawk_tui * HawkTui;

void set_cursor(int, int);
void clear_screen();

HawkTui ht_create(int);
int ht_get_row(HawkTui);
void ht_destroy(HawkTui *);

#endif
