/*
historical revision
*/
/************************************************************************************************************************************************************/
/*
*
Devicecode[]    = <changed following device family code>
app_rev[]       = <major version>.<minor version>.<patches>
buildDate[]     = <date to building: yymmdd>
PreReleaseTag[] = <testing version tag, if in pre-release period>
Devicecode.app_rev.buildDate.PreReleaseTag


---------------------------------------------------------------------------------------------------------------
Devicecode ||                       major                     |    minor   |   patch   || PreReleaseTag
---------------------------------------------------------------------------------------------------------------
 GD32E23xx ||        GD32E23x_Firmware_Library_V2.3.0         |      0     |     0     || release version
[GD32E23xx.1.0.0.250614]
<MAJOR>
- GD32E23x_Firmware_Library_V2.3.0
<MINOR>

<PATCH>

[GD32E23xx.1.1.0.250701]
<MAJOR>
- GD32E23x_Firmware_Library_V2.3.0
<MINOR>
- add RFID_reader_db9_communication_idd function.
<PATCH>

*/
/*

*/

#ifndef _RFID_READER_APP_CONFIG_
#define _RFID_READER_APP_CONFIG_

#define DEVICE_NAME "led qcvn06"
#define FW_REVISION "GD32E23xx.1.1.0.250701"

#endif
