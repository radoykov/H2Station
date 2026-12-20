#include "terminalInput.h"

#ifdef _WIN32
#include <conio.h>

bool terminal::hasInput() {
    return _kbhit() != 0;
}
#else
#include <sys/select.h>
#include <unistd.h>

bool terminal::hasInput() {
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    timeval noWait{0, 0};
    return select(STDIN_FILENO + 1, &fds, nullptr, nullptr, &noWait) > 0;
}
#endif
