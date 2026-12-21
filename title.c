#include <tc.h>

#include <sysmgr.h>
#include <lhapi.h>
#include <interfac.h>
#include <event.h>
#include <sysdefs.h>
#include <settings.h>
#include <keytab.h>
#include <db.h>

#include <dos.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "title.h"

#define Y_OFF 8
#define Y_HGT 16

PRIVATE TITLEB titleb[1][2] = {
	{
		{ "Description", 200 },
		{ NULL,            0 }
	}
};

PUBLIC void title_draw( int num)
{
	int i;
	int left;

	SetRepRule( REP_FORCE);

	Rectangle( 0, Y_OFF, 640, Y_HGT + 2, 0, 1);

	left = 0;
	for( i = 0; titleb[num][i].title != NULL; i++)
	{
		Outline( left, Y_OFF, titleb[num][i].width, Y_HGT);
		DrawText( left + 3,
			Y_OFF + 3,
			titleb[num][i].title,
			DRAW_NORMAL,
			FONT_NORMAL
		);
		left += titleb[num][i].width;
	}

	ResetRepRule();
}