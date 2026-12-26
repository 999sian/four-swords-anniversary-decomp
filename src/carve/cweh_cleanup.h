#ifndef CWEH_CLEANUP_H
#define CWEH_CLEANUP_H

struct CwehCleanupCallback {
    int offset;
    unsigned int callback;
};

struct CwehCleanupRecord {
    unsigned int object;
    unsigned int reserved;
    unsigned int destroy;
};

#endif
