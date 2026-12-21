#define MEM_BLKS 20
#define STR_BLKS 11

extern void str_init( void);

extern unsigned char far *PointerTable[STR_BLKS + MEM_BLKS];

/* for mesg.c */
#define STR_BLANK  0
#define STR_MESGB  1
#define STR_ERROR  2

#define STR_MESG1  3
#define STR_MESG2  4
#define STR_MESG3  5
#define STR_MESG4  6

/*
 * rest
 */
#define STR_TITLE  7
#define STR_QUIT   8
#define STR_NEW    9
#define STR_SCAN  10