#include <tc.h>

#include <sysmgr.h>
#include <lhapi.h>
#include <interfac.h>
#include <event.h>
#include <sysdefs.h>
#include <keytab.h>

#include <dos.h>
#include <stdlib.h>
#include <string.h>

#include "mconst.h"
#include "mesg.h"
#include "str.h"

PRIVATE UCHAR far * near *g_PTable;
PRIVATE UCHAR far * near *g_ptr[5];
PRIVATE UCHAR g_data[4][MAX_LINE];
PRIVATE int g_disp;

extern int far MesgHandler( PLHWINDOW Wnd, WORD Message, WORD Data, WORD Extra);

PRIVATE LHWINDOW MsgCard = {
	(PLHCLASS)MesgHandler,
	170, 40, 320, 100,
	NULL, (PLHDATA)g_ptr,
	1, MSG_CENTER_LINES|STYLE_SAVEUNDER,
	NULL, NO_FKEYS, NO_MENU, NO_HELP
};

PUBLIC char *int2str( unsigned int i)
{
	static char buf[MAX_NLEN];
	int pos;

	if( i == 0)
		return "0";

	pos = sizeof( buf) - 1;
	buf[pos--] = '\0';
	while( i > 0)
	{
		if( pos < 0)
		{
			return "overflw";
		}
		buf[pos--] = ((i % 10L) + '0');
		i = i / 10;
	}

	return &buf[pos+1];
}

PUBLIC void msg_init( LHWINDOW *parent, UCHAR far *PTable[])
{
	PTable[STR_BLANK] = " ";

	PTable[ STR_MESG1] = g_data[0];
	strcpy( g_data[0], "testing");
	PTable[ STR_MESG2] = g_data[1];
	PTable[ STR_MESG3] = g_data[2];
	PTable[ STR_MESG4] = g_data[3];

	MsgCard.Title = &PTable[ STR_ERROR];
	g_ptr[0] = &PTable[ STR_BLANK];

	g_ptr[1] = &PTable[ STR_MESG1];
	g_ptr[2] = &PTable[ STR_MESG2];
	g_ptr[3] = &PTable[ STR_MESG3];
	g_ptr[4] = &PTable[ STR_MESG4];

	g_PTable = PTable;
	g_disp = 0;

	MsgCard.Parent = parent;
}

PRIVATE int far MesgHandler( PLHWINDOW Wnd, WORD Message, WORD Data, WORD Extra)
{
	switch( Message)
	{
		case CREATE:
			g_disp = 0;
			break;
		case KEYSTROKE:
			if( (Data >= 'a' && Data <= 'z') ||
				Data == ESCKEY
			)
				SendMsg( &MsgCard, DESTROY, 0, 0);
			return TRUE;
		case DESTROY:
			g_disp = 0;
			break;
	}


	SubclassMsg( MessageBox, Wnd, Message, Data, Extra);

	return FALSE;
}

PUBLIC void msg_clear( void)
{
	MsgCard.LogicalSize = 1;
	SendMsg( &MsgCard, DRAW, DRAW_ALL, 0 );
	g_disp = 0;
}

PUBLIC void msg_disp( char far *hdr, char far *mesg)
{
	if( g_disp >= 4)
		return;


	strcpy( g_data[g_disp], mesg);


	MsgCard.LogicalSize = 2 + g_disp;

	g_PTable[ STR_ERROR] = (UCHAR far *)hdr;

	if( g_disp == 0)
		SendMsg( &MsgCard, CREATE, CREATE_FOCUS, 0 );
	else
		SendMsg( &MsgCard, DRAW, DRAW_ALL, 0 );

	g_disp++;
}
