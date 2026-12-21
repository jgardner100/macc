#include <tc.h>

#include <sysmgr.h>
#include <lhapi.h>
#include <interfac.h>
#include <event.h>
#include <sysdefs.h>
#include <db.h>
#include <datetime.h>

#include <dos.h>
#include <stdlib.h>
#include <string.h>

#include "mconst.h"
#include "mesg.h"
#include "mdb.h"

PRIVATE FIELDDEF flds[ MAX_FIELD];
PRIVATE CARDDEF defs[ MAX_FIELD];

PUBLIC char *mdb_err( int err)
{
	int i;

	static struct {
		int value;
		char *string;
	} errs[] = {
		{ DB_OK,		"OK"			},
		{ DB_NOTFOUND,		"Not Found" 		},
		{ DB_READ,		"Cannot read disk" 	},
		{ DB_SEEK,		"Seek Failed" 		},
		{ DB_OPEN,		"Can't open file" 	},
		{ DB_MEMORY,		"Out of memory!!" 	},
		{ DB_WRITE,		"Can't write file" 	},
		{ DB_DELETED,		"Record is deleted" 	},
		{ DB_PROTECTED,		"Write Protected" 	},
		{ DB_SIGNATURE,		"Bad Signature" 	},
		{ DB_FILETYPE,		"Bad filetype" 		},
		{ DB_MAYBEINUSE,	"May be in use" 	},
		{ DB_PASSWORDFAILED,	"Password failed" 	},
		{ DB_RELEASE,		"Different release" 	},
	};

	for( i = 0; i < countof( errs); i++)
		if( errs[i].value == err)
			return errs[i].string;

	return "Unknown Error";
}

PUBLIC int mdb_maxfix(void)
{
	int i;
	int max;
	int end;
	int size;

	max = -1;
	for( i = 0; i < countof( flds); i++)
	{
		if( flds[i].fieldtype == DATE_FIELD)
			size = 3;
		else
			size = 2;

		end = flds[i].dataoffset + size;
		if( end > max)
			max = end;
	}

	return max;
}

PUBLIC char *mdb_namecon( char *txt)
{
	static char str[MAX_NAME];
	int x, i;

	for( x = 0, i = 0; i < countof(str) && txt[i] != '\0'; i++)
		switch( txt[i])
		{
			case '&':
				break;
			default:
				str[x++] = txt[i];
				break;
		}
	str[x] = '\0';

	return str;
}

PUBLIC FIELDDEF *mdb_findfield( char *name)
{
	int i;

	for( i = 0; i < countof( flds); i++)
		if( strcmp( mdb_namecon( flds[i].name), name) == 0)
			return &flds[i];

	return NULL;
}

PUBLIC CARDDEF *mdb_findcard( char *name)
{
	int i;

	for( i = 0; i < countof( flds); i++)
		if( strcmp( mdb_namecon( flds[i].name), name) == 0)
			return &defs[i];

	return NULL;
}

PUBLIC void mdb_load( DBBLOCK *db_block)
{
	int i, x;
	int err;
	int cnt;
	unsigned int sizrd;

	cnt = DB_CountRecords( db_block, TYPE_FIELDDEF);

	if( cnt > countof( flds))
		cnt = countof( flds);

	/*
	 * Read in the field defs.
	 */
	x = 0;
	for( i = 0; i < cnt; i++)
	{
		err = DB_ReadRecord(
			db_block,
			TYPE_FIELDDEF,
			i,
			&flds[x],
			sizeof( FIELDDEF),
			&sizrd
		);
		if( err < 0)
		{
			if( err != DB_DELETED)
			{
				msg_disp( "mdb_load()", "Can't load fielddef.");
				msg_disp( "mdb_load()", mdb_err( err));
				return;
			}
		}
		x++;

	}

	/*
	 * Get the Carddefs.
	 */
	err = DB_ReadRecord(
		db_block,
		TYPE_CARDDEF,
		0,
		&defs,
		sizeof( CARDDEF) * cnt,
		&sizrd
	);
	if( err < 0)
	{
		if( err != DB_DELETED)
		{
			msg_disp( "mdb_load()", "Can't load carddef.");
			msg_disp( "mdb_load()", mdb_err( err));
			return;
		}
	}

	DB_SetCurrentViewpt( db_block, 0);

	return;
}
