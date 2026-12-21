#include <tc.h>

#include <sysmgr.h>
#include <interfac.h>

#include "str.h"

PUBLIC unsigned char far *PointerTable[STR_BLKS + MEM_BLKS] = {
	(unsigned char far *)" ",
	(unsigned char far *)" ",
	(unsigned char far *)"Error",

	(unsigned char far *)" ",
	(unsigned char far *)" ",
	(unsigned char far *)" ",
	(unsigned char far *)" ",

	(unsigned char far *)"Macc v2.0",
	(unsigned char far *)"Quit",
	(unsigned char far *)"New",
	(unsigned char far *)"Scan",
};

PUBLIC
void
str_init( void)
{
	m_reg_far( PointerTable,
			countof( PointerTable),
			countof( PointerTable) - MEM_BLKS
	);

}