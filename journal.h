typedef struct {
	char entry[MAX_NAME];
} JOURNAL;

extern void jors_init( void);
extern void jors_show( LHWINDOW *parent);
extern void jors_add( void);
extern void jors_del( void);
extern void jors_apply( void);