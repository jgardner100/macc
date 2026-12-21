#include <tc.h>

#include <sysmgr.h>
#include <lhapi.h>
#include <interfac.h>
#include <event.h>
#include <sysdefs.h>
#include <keytab.h>
#include <db.h>

#include <dos.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "mconst.h"
#include "macc.h"
#include "mdb.h"
#include "mesg.h"
#include "str.h"
#include "prof.h"
#include "ndb.h"
#include "journal.h"

PRIVATE DBBLOCK db_block;
PRIVATE int db_open;

PRIVATE LHAPIBLOCK LHAPIData;

PRIVATE char far *AppName = "Macc";

int far MainHandler( PLHWINDOW Wnd, WORD Message, WORD Data, WORD Extra);

extern void msg_init( PLHWINDOW parent, unsigned char far *PTable[]);

PRIVATE LHWINDOW MainCard;

PRIVATE void far do_quit(void);
PRIVATE void far do_new(void);
PRIVATE void far do_open(void);

PRIVATE LHFKEY MyFKeys[] = {
    {&PointerTable[STR_QUIT], (PLHFUNC)do_quit,     1,           0 },
    {&PointerTable[STR_NEW],  (PLHFUNC)do_new,      2,           0 },
    {&PointerTable[STR_SCAN], (PLHFUNC)do_open,     3+FKEY_LAST, 0 },
};

PRIVATE LHWINDOW dtm;
PRIVATE LHWINDOW tit_bar = {
		(PLHCLASS)TitleBar,
		30, 30, 30, 30,
		&PointerTable[STR_TITLE], (PLHDATA)NULL,
		0, DATETIME_BOTH,
		&MainCard, NO_FKEYS, (PLHMENU)&dtm, NO_HELP,
		0, 0, 0
};

PRIVATE LHWINDOW MainCard = {
	(PLHCLASS)Object,
	0, 0, 640, 190,
	&PointerTable[ STR_TITLE], (PLHDATA)NULL,
	0, 0,
	NULL, MyFKeys, NO_MENU, NO_HELP,
	0, 0, 0
};

PRIVATE void far do_new( void)
{
	char *str;

	str = prof_gets( "trandb", "dtran.gdb");
	do_newtdb( str);
}

PRIVATE void do_scan( void)
{
	int i;
	int far * APP_NEAR *viewpt;
	char record[MAX_REC];
	unsigned int sizrd;
	int err;
	int db_tran_idx;
	int max;
	char buf[MAX_NLEN];

	if( !db_open)
	{
		msg_disp( "do_scan()", "db not open");
		return;
	}

	db_tran_idx = DB_GetFieldIndex( &db_block, "TranId");
	if( db_tran_idx < 0)
	{
		msg_disp( "do_scan()", "can't find tranid");
		msg_disp( "do_scan{}", mdb_err( db_tran_idx));
	}

	viewpt = db_block.viewpt;

	for( max = 0, i = 0; i < db_block.viewptcount; i++)
	{
		err = DB_ReadRecord(
			&db_block,
			TYPE_DATA,
			(*viewpt)[i],
			record,
			sizeof( record),
			&sizrd
		);
		if( err < 0)
		{
			msg_disp( "do_scan()", "bad read");
			msg_disp( "do_scan()", mdb_err(err));

			return;
		}

		err = DB_GetField( &db_block,
				record,
				db_tran_idx,
				buf,
				sizeof(buf)
		);
		if( err < 0)
		{
			msg_disp( "do_scan()", "bad getfield");
			msg_disp( "do_scan()", mdb_err(err));

			return;
		}

		if( max < atoi( buf))
			max = atoi( buf);
	}

	msg_disp( "do_scan()", "scan complete");
	msg_disp( "do_scan()", int2str(max));
}

PRIVATE void far do_open( void)
{
	char *fname;
	int err;

	fname = prof_gets( "trandb", "dtran.gdb");

	err = DB_Open( &db_block, fname, 'D', NULL, NULL, NULL, NULL);
	if( err < 0)
	{
		msg_disp( "do_open()", "Can't open");
		msg_disp( "do_open()", fname);
		msg_disp( "do_open()", mdb_err(err));

		db_open = 0;

		return;
	}

	db_open = 1;

	mdb_load( &db_block);

	do_scan();
	return;
}

PRIVATE void do_close( void)
{
	if( db_open)
	{
		DB_Close( &db_block);
		db_open = 0;
	}
}

PRIVATE
void far
do_quit( void)
{
	EVENT event;

	do_close();

	event.norm.do_event = DO_FINI;
	m_action( &event);
}

PUBLIC
int
main( void)
{
	int done;
	EVENT event;
	int err;

	prof_init( "c:\\_dat\\macc.env");
	AppName = prof_gets( "name", "lost");
	prof_seti( "usage", prof_geti( "usage", 0) + 1);

	m_init_app( SYSTEM_MANAGER_VERSION);

	InitializeLHAPI( &LHAPIData);

	RegisterFont( FONT_NORMAL);
	SetMenuFont( FONT_NORMAL);
	SetDefaultFont( FONT_NORMAL);

	str_init();

	m_reg_app_name( AppName);

	SendMsg( &MainCard, CREATE, CREATE_FOCUS, 0);
	SendMsg( &tit_bar, CREATE, CREATE_NORMAL, 0);

	msg_init(&MainCard, PointerTable);

	DB_Init();

	jors_init();
	jors_show( &MainCard);

	db_open = 0;
	do_open();

	done = FALSE;
	while( done != TRUE)
	{
		event.norm.do_event = DO_EVENT;
		m_action( &event);

		switch( event.norm.kind)
		{
			case E_KEY:
				if( event.norm.data == 'q')
					do_quit();
				else
					SendFocusMsg(  KEYSTROKE,
						event.norm.data,
						event.norm.scan
					);
				break;
			case E_DEACT:
				if( db_open)
					DB_Deactivate( &db_block);
				DeactivateLHAPI();
				break;
			case E_ACTIV:
				ReactivateLHAPI( &LHAPIData);
				if( db_open)
				{
					err = DB_Reactivate( &db_block);
					if( err != DB_OK)
						msg_disp(
							"DB_Reactivate()",
							mdb_err( err)
						);
				}
				SyncLHAPIKeyState();
				break;
			case E_REFRESH:
				SendAllMsg( DRAW, DRAW_ALL, 0);
				break;
			case E_TERM:
				done = TRUE;
				break;
			case E_NONE:
				SendFocusMsg( NULLEVENT,
						event.norm.data,
						event.norm.scan
				);
				break;
		}
	}

	do_quit();

	return 0;
}