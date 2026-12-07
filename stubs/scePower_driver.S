	.set noreorder

#include "pspimport.s"

IMPORT_START	"scePower_driver",0x00090000
IMPORT_FUNC	"scePower_driver",0x737486F2,scePowerSetClockFrequency
IMPORT_FUNC	"scePower_driver",0xFDB5BFE9,scePowerGetCpuClockFrequencyInt
IMPORT_FUNC	"scePower_driver",0xBD681969,scePowerGetBusClockFrequencyInt
