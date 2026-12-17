/*
 * version.c
 *
 *  Created on: Aug 23, 2012
 *      Author: sgrunza
 */

#define SYSTEM "CAN DIO x4"
#define REVISION "00.05"

char  gVersion[]     = REVISION;
char  gVersionInfo[] = "from " __DATE__ " at " __TIME__ ".";
char  gVersionString[] = SYSTEM " " REVISION " from " __DATE__ " at " __TIME__ ".\n\r";

/*
void  cmd_version( xComPortHandle console_port, char * msg )
{
   vSerialPutString( console_port, "Version ", 0 );
   vSerialPutString( console_port, gVersion, 0 );
   vSerialPutString( console_port, "  ", 0 );
   vSerialPutString( console_port, gVersionInfo, 0 );
   vSerialPutString( console_port, "\r\n", 0 );
   return;
}
*/
