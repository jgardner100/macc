#include <tc.h>

#include <sysmgr.h>
#include <interfac.h>
#include <sysdefs.h>
#include <db.h>

#include <string.h>

#include "mdb.h"
#include "mesg.h"
#include "ndb.h"

PRIVATE FIELDDEF fields[] = {
	{ NUMBER_FIELD, 0, 0,  FIELDDEF_RELATIVE, 0, "Tran&Id"  },
	{ STRING_FIELD, 0, 2,  FIELDDEF_RELATIVE, 0, "&Entry"   },
	{ STRING_FIELD, 0, 6,  FIELDDEF_RELATIVE, 0, "&Debit"   },
	{ STRING_FIELD, 0, 4,  FIELDDEF_RELATIVE, 0, "&Credit"  },
	{ DATE_FIELD,   0, 8,  0,                 0, "Da&te"    },
	{ NUMBER_FIELD, 0, 11, FIELDDEF_RELATIVE, 0, "&Amount"  },
};

PRIVATE CARDDEF cards[] = {
	{ 1, 2,  13, 134, 15, 11, 121, -1},
	{ 1, 2,  33, 264, 15, 31, 1,   -1},
	{ 1, 2,  53, 274, 15, 31, 1,   -1},
	{ 1, 2,  73, 264, 15, 31, 1,   -1},
	{ 1, 2,  93, 174, 15, 19, 129, -1},
	{ 1, 2, 113, 134, 15, 11, 121, -1}
};

PRIVATE VIEWPTDEF views[] = {
	{ 0, 0, 2, 0, "All Database Items", { 0, 4, -1}, { 1, 1, 1},
		{ { 0, 7},
		  { 1, 26},
		  { 2, 7},
		  { 3, 7},
		  { 4, 10},
		  { 5, 7},
		  { -1, -1}
		}
	}
};

PRIVATE DBBLOCK db_block;

PUBLIC
void
do_newtdb( char *fname)
{
	int i;
	int err;
	int ind;

	err = DB_Create( &db_block,
			fname,
			'D',
			(int (far *)())NULL,
			0,
			(int (far *)())NULL
	);
	if( err < 0)
	{
		msg_disp( "do_newdb()", fname);
		msg_disp( "do_newdb()", mdb_err(err));
		return;
	}

	err = DB_WriteRecord( &db_block,
				TYPE_CATEGORY,
				0,
				"test",
				strlen("test")+1,
				NULL
		);
	if( err < 0)
	{
		msg_disp( "do_newdb()", "can't write category");
		msg_disp( "do_newdb()", mdb_err(err));
		DB_Close( &db_block);
		return;
	}

	for( i = 0; i < countof( fields); i++)
	{
		err = DB_AddRecord( &db_block,
					TYPE_FIELDDEF, 					&fields[i],
					sizeof( FIELDDEF),
					&ind
		);
		if( err < 0)
		{
			msg_disp( "do_newdb()", "can't add fielddef");
			msg_disp( "do_newdb()", mdb_err(err));
			DB_Close( &db_block);
			return;
		}
	}

	for( i = 0; i < countof( views); i++)
	{
		err = DB_AddRecord( &db_block,
					TYPE_VIEWPTDEF, 					&views[i],
					sizeof( VIEWPTDEF),
					&ind
		);
		if( err < 0)
		{
			msg_disp( "do_newdb()", "can't add viewptdef");
			msg_disp( "do_newdb()", mdb_err(err));
			DB_Close( &db_block);
			return;
		}
	}

	err = DB_WriteRecord( &db_block, 
				TYPE_CARDDEF,
				0,
				cards,
				sizeof( CARDDEF) * countof(cards),
				NULL
	);
	if( err < 0)
	{
		msg_disp( "do_newdb()", "can't write carddef");
		msg_disp( "do_newdb()", mdb_err(err));
	}

	DB_Close( &db_block);
}
