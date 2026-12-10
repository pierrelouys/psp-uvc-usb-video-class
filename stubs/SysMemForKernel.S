	.set noreorder

#include "pspimport.s"

IMPORT_START	"SysMemForKernel",0x00010000
IMPORT_FUNC	"SysMemForKernel",0x6373995D,sceKernelGetModel
IMPORT_FUNC	"SysMemForKernel",0x9697CD32,sceKernelPartitionTotalFreeMemSize
IMPORT_FUNC	"SysMemForKernel",0xE6581468,sceKernelPartitionMaxFreeMemSize
