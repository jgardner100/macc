#define MDB_NUMREC 128		/* max number of recs */
#define MDB_MAXREC 128		/* max size of a record */

typedef struct {
	long chandler;
	int x;
	int y;
	int w;
	int h;
	int size;
	long style;
	int parent;
} CARDDEF;

extern char *mdb_err( int err);
extern char *mdb_namecon( char *txt);
extern FIELDDEF *mdb_findfield( char *name);
extern CARDDEF *mdb_findcard( char *name);
extern int mdb_maxfix( void);
