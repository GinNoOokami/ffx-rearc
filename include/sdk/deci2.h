#ifndef DECI2_H
#define DECI2_H

/*
 * EE-side DECI2 API (libkernel deci2.h): the dev kit's link to the host PC. Only what FFX is
 * shown to use: the packet header, which TK fills through devkit code above 32 MB. Layout and
 * names follow the SDK 2.7 header.
 */

typedef struct {
    unsigned short len;
    unsigned short rsvd;
    unsigned short proto;
    unsigned char src;
    unsigned char dest;
} sceDeci2Hdr;

#endif
