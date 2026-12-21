#include <tc.h>

#include <sysmgr.h>
#include <lhapi.h>
#include <interfac.h>

#include "mconst.h"
#include "journal.h"

PRIVATE JOURNAL jor_list[ MAX_JOURNAL];
PRIVATE unsigned int num_jor;


/* A ListBox to display the journal entries */

PRIVATE char near txt_dat[MAX_LINE][80];
PRIVATE char near * near txt_ptr[MAX_LINE];

PRIVATE int far LB_Handler( PLHWINDOW Wnd, WORD Message, WORD Data, WORD Extra);

PUBLIC LHWINDOW jor_box = {
	(PLHCLASS)LB_Handler,
	0, 26, 640, 161,
	NULL, (PLHDATA)txt_ptr,
	0, STYLE_NOBORDER,
	NULL, PARENT_FKEYS, PARENT_MENU, NO_HELP,
	0, 0, 0
};

PRIVATE int far LB_Handler( PLHWINDOW Wnd, WORD Message, WORD Data, WORD Extra)
{
	int far * near *viewpt;

	switch( Message)
	{
		case DRAW:
			title_draw( 0);
			break;
	}

	SubclassMsg( ListBox, Wnd, Message, Data, Extra);

	return FALSE;
}

PUBLIC void jors_init( void)
{
	num_jor = 0;
}

PUBLIC void jors_show( LHWINDOW *parent)
{
	jor_box.Parent = parent;
	SendMsg( &jor_box, CREATE, CREATE_FOCUS, 0);
}

PUBLIC void jors_add( void)
{
}

PUBLIC void jors_del( void)
{
}

PUBLIC void jors_apply( void)
{
}