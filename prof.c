#include <tc.h>
#include <io.h>
#include <string.h>

#include <sysmgr.h>
#include <interfac.h>

#include "mconst.h"
#include "prof.h"

#define NULL 0

extern char *int2str( unsigned int i);

PRIVATE char filename[MAX_LINE];
PRIVATE char line[MAX_LINE];

PRIVATE struct {
	char *name;
	char value[MAX_NAME];
} values[] = {
	{ "name",   "macc"                    },
	{ "usage",  "0"                       },
	{ "trandb", "a:\\src\\nacc\\tran.gdb" },
};

PRIVATE void prof_add( char *name, char *value)
{
	int i;

	for( i = 0; i < countof( values); i++)
		if( strcmp( name, values[i].name) == 0)
		{
			strcpy( values[i].value, value);
			return;
		}
}

PRIVATE void prof_load(void)
{
	char *ptr;
	FCB fp;
	int ret;
	int n;

	ret = m_openro( &fp, filename, strlen( filename), 0, 0);
	if( ret != 0)
		return;

	ptr = line;
	while( (m_read( &fp, ptr, 1, &n) == 0) && (n > 0))
	{
		if( *ptr == '\n')
		{
			*(--ptr) = '\0';
			ptr = strtok( line, "=");
			prof_add( ptr, strtok( NULL, "="));
			ptr = line;
		}
		else
			ptr++;
	}

	m_close( &fp);

	return;
}

PUBLIC void prof_init( char *fname)
{
	strcpy( filename, fname);
}

PUBLIC void prof_sets( char *name, char *value)
{
	int i;
	FCB fp;
	int ret;

	prof_load();

	prof_add( name, value);

	ret = m_open( &fp, filename, strlen( filename), 0, 0);
	if( ret != 0)
		return;

	for( i = 0; i < countof(values); i++)
	{
		strcpy( line, values[i].name);
		strcat( line, "=");
		strcat( line, values[i].value);
		strcat( line, "\r\n");
		m_write( &fp, line, strlen( line));
	}

	m_close( &fp);
}

PUBLIC char *prof_gets( char *name, char *def)
{
	int i;

	prof_load();

	for( i = 0; i < countof( values); i++)
		if( strcmp( name, values[i].name) == 0)
			return values[i].value;

	return def;
}

PUBLIC int prof_geti( char *name, int def)
{
	int i;

	prof_load();

	for( i = 0; i < countof( values); i++)
		if( strcmp( name, values[i].name) == 0)
			return atoi( values[i].value);

	return def;
}

PUBLIC void prof_seti( char *name, int value)
{
	char *str;

	str = int2str( value);
	prof_sets( name, str);
}