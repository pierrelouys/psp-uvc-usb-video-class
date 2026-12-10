#include <pspsdk.h>
#include "LOWIO.h"

/*
 * Imports from library: sceSysEventForKernel
 */
extern void sceSysEventForKernel_CD9E4BB5 (int arg1);
extern void sceSysEventForKernel_D7D3FDCD (int arg1);

/*
 * Imports from library: KDebugForKernel
 */
extern void KDebugForKernel_84F370BC (int arg1, int arg2);
extern int KDebugForKernel_E892D9A1 ();

/*
 * Imports from library: InterruptManagerForKernel
 */
extern int InterruptManagerForKernel_092968F4 ();
extern void InterruptManagerForKernel_0C5F7AE3 (int arg1, int arg2, int arg3, int arg4);
extern void InterruptManagerForKernel_3B84732D (int arg1);
extern void InterruptManagerForKernel_4D6E7305 (int arg1);
extern void InterruptManagerForKernel_58DD8978 (int arg1, int arg2, int arg3, int arg4, int arg5);
extern void InterruptManagerForKernel_5F10D406 (int arg1);
extern void InterruptManagerForKernel_D61E6961 (int arg1, int arg2);
extern void InterruptManagerForKernel_D774BA45 (int arg1);
extern void InterruptManagerForKernel_F987B1F0 (int arg1);
extern void InterruptManagerForKernel_FB8E22EC (int arg1, int arg2);
extern int InterruptManagerForKernel_FE28C6D9 ();
extern void InterruptManagerForKernel_FFA8B183 (int arg1, int arg2, int arg3, int arg4);

/*
 * Imports from library: SysclibForKernel
 */
extern void SysclibForKernel_10F3BB61 (int arg1, int arg2, int arg3);
extern int SysclibForKernel_81D0D1F7 (int arg1, int arg2, int arg3);
extern void SysclibForKernel_AB7592FF (int arg1, int arg2, int arg3);

/*
 * Imports from library: ThreadManForKernel
 */
extern void ThreadManForKernel_1FB15A32 (int arg1, int arg2);
extern void ThreadManForKernel_28B6489C (int arg1);
extern int ThreadManForKernel_30FD48F0 (int arg1, int arg2, int arg3, int arg4);
extern int ThreadManForKernel_369ED59D ();
extern void ThreadManForKernel_3F53E640 (int arg1, int arg2);
extern int ThreadManForKernel_402FCF22 (int arg1, int arg2, int arg3, int arg4, int arg5);
extern int ThreadManForKernel_4E3A1105 (int arg1, int arg2, int arg3);
extern int ThreadManForKernel_55C20A00 (int arg1, int arg2, int arg3, int arg4);
extern int ThreadManForKernel_58B1F937 (int arg1, int arg2);
extern int ThreadManForKernel_6B30100F (int arg1, int arg2);
extern void ThreadManForKernel_812346E4 (int arg1, int arg2);
extern int ThreadManForKernel_B011B11F (int arg1, int arg2, int arg3);
extern int ThreadManForKernel_B7D098C6 (int arg1, int arg2, int arg3, int arg4);
extern void ThreadManForKernel_CEADEB47 (int arg1);
extern int ThreadManForKernel_D6DA4BA1 (int arg1, int arg2, int arg3, int arg4, int arg5);
extern void ThreadManForKernel_EF9E4C70 (int arg1);
extern void ThreadManForKernel_F8170FBE (int arg1);

/*
 * Imports from library: DmacManForKernel
 */
extern void DmacManForKernel_32757C57 (int arg1);

/*
 * Imports from library: UtilsForKernel
 */
extern void UtilsForKernel_79D1C3FA ();

/**
 * Subroutine at address 0x00000000
 */
void sceSysreg_driver_47C971B2 ()
{
  sub_001B8 (0x00000001, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x0000000C
 */
void sceSysreg_driver_655C9CFC ()
{
  sub_001B8 (0x00000002, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x00000018
 */
void sceSysreg_driver_457FEBA9 ()
{
  sub_001B8 (0x00000004, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x00000024
 */
void sceSysreg_driver_48F1C4AD ()
{
  sub_001B8 (0x00000004, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000030
 */
void sceSysreg_driver_66899952 ()
{
  sub_001B8 (0x00000008, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x0000003C
 */
void sceSysreg_driver_AEB8DBD1 ()
{
  sub_001B8 (0x00000008, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000048
 */
void sceSysreg_driver_1A27B224 ()
{
  sub_001B8 (0x00000010, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x00000054
 */
void sceSysreg_driver_B73D3619 ()
{
  sub_001B8 (0x00000010, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000060
 */
void sceSysreg_driver_0AE8E549 ()
{
  sub_001B8 (0x00000020, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x0000006C
 */
void sceSysreg_driver_55FF02E9 ()
{
  sub_001B8 (0x00000020, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000078
 */
void sceSysreg_driver_30C0A141 ()
{
  sub_001B8 (0x00000040, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x00000084
 */
void sceSysreg_driver_9306F27B ()
{
  sub_001B8 (0x00000040, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000090
 */
void sceSysreg_driver_64C8E8DD ()
{
  sub_001B8 (0x00000080, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x0000009C
 */
void sceSysreg_driver_8CFD0DCA ()
{
  sub_001B8 (0x00000080, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x000000A8
 */
void sceSysreg_driver_370419AD (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000002)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      sub_001B8 ((0x00000100 << arg1), 0x00000001);
    }
  }
  return;
}

/**
 * Subroutine at address 0x000000D4
 */
void sceSysreg_driver_7DD0CBEE (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000002)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      sub_001B8 ((0x00000100 << arg1), 0x00000000);
    }
  }
  return;
}

/**
 * Subroutine at address 0x00000100
 */
void sceSysreg_driver_C1A37B37 ()
{
  sub_001B8 (0x00000400, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x0000010C
 */
void sceSysreg_driver_2F9B03E0 ()
{
  sub_001B8 (0x00000400, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000118
 */
void sceSysreg_driver_866EEB74 ()
{
  sub_001B8 (0x00001000, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x00000124
 */
void sceSysreg_driver_9EB8C49E ()
{
  sub_001B8 (0x00001000, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000130
 */
void sceSysreg_driver_4A433DC3 ()
{
  sub_001B8 (0x00002000, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x0000013C
 */
void sceSysreg_driver_9B710D3C ()
{
  sub_001B8 (0x00002000, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000148
 */
void sceSysreg_driver_C6C75585 (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000002)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      sub_001B8 ((0x00004000 << arg1), 0x00000001);
    }
  }
  return;
}

/**
 * Subroutine at address 0x00000174
 */
void sceSysreg_driver_0995F8F6 (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000002)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      sub_001B8 ((0x00004000 << arg1), 0x00000000);
    }
  }
  return;
}

/**
 * Subroutine at address 0x000001A0
 */
void sceSysreg_driver_72887197 ()
{
  sub_001B8 (0x00010000, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x000001AC
 */
void sceSysreg_driver_32E02FDF ()
{
  sub_001B8 (0x00010000, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x000001B8
 */
void sub_001B8 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  ((int *) sp)[1] = arg1;
  ((int *) sp)[2] = arg2;
  var3 = InterruptManagerForKernel_092968F4 ();
  var4 = ((int *) sp)[1];
  var5 = ((int *) sp)[2];
  var6 = *((int *) 0xBC10004C);
  var7 = var6 & var4;
  ((int *) sp)[3] = ((0x00000000 < var7));
  *((int *) 0xBC10004C) = (!(var5) ? (var6 ^ var7) : (var6 | var4));
  InterruptManagerForKernel_5F10D406 (var3);
  ra = ((int *) sp)[0];
  var10 = ((int *) sp)[3];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00000210
 */
void sceSysreg_driver_73B3E52D ()
{
  var1 = *((int *) 0xBC10004C);
  return;
}

/**
 * Subroutine at address 0x00000220
 */
void sceSysreg_driver_38527743 ()
{
  sub_004B8 (0x00000001, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x0000022C
 */
void sceSysreg_driver_C4C21CAB ()
{
  sub_004B8 (0x00000001, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000238
 */
void sceSysreg_driver_51571E8F ()
{
  sub_004B8 (0x00000002, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x00000244
 */
void sceSysreg_driver_52B74976 ()
{
  sub_004B8 (0x00000002, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000250
 */
void sceSysreg_driver_44277D0D ()
{
  sub_004B8 (0x00000004, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x0000025C
 */
void sceSysreg_driver_7E1B1F28 ()
{
  sub_004B8 (0x00000004, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000268
 */
void sceSysreg_driver_C2E0E869 ()
{
  sub_004B8 (0x00000008, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x00000274
 */
void sceSysreg_driver_258782A3 ()
{
  sub_004B8 (0x00000008, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000280
 */
void sub_00280 ()
{
  sub_004B8 (0x00000010, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x000002F0
 */
void sceSysreg_driver_BBC721EA ()
{
  sub_004B8 (0x00000080, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x000002FC
 */
void sceSysreg_driver_867BD103 ()
{
  sub_004B8 (0x00000080, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000308
 */
void sceSysreg_driver_16909002 ()
{
  sub_004B8 (0x00000100, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x00000314
 */
void sceSysreg_driver_B6C10DF0 ()
{
  sub_004B8 (0x00000100, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000320
 */
void sceSysreg_driver_D7AD9705 ()
{
  sub_004B8 (0x00000200, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x0000032C
 */
void sceSysreg_driver_1D233EF9 ()
{
  sub_004B8 (0x00000200, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000338
 */
void sceSysreg_driver_93F96D8F (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000002)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      sub_004B8 ((0x00000400 << arg1), 0x00000001);
    }
  }
  return;
}

/**
 * Subroutine at address 0x00000364
 */
void sceSysreg_driver_F288E58E (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000002)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      sub_004B8 ((0x00000400 << arg1), 0x00000000);
    }
  }
  return;
}

/**
 * Subroutine at address 0x00000390
 */
void sceSysreg_driver_0BBD4ED6 ()
{
  sub_004B8 (0x00001000, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x0000039C
 */
void sceSysreg_driver_F1924607 ()
{
  sub_004B8 (0x00001000, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x000003A8
 */
void sceSysreg_driver_F97D9D73 ()
{
  sub_004B8 (0x00002000, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x000003B4
 */
void sceSysreg_driver_2D0F7755 ()
{
  sub_004B8 (0x00002000, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x000003C0
 */
void sceSysreg_driver_191D7461 ()
{
  sub_004B8 (0x00004000, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x000003CC
 */
void sceSysreg_driver_3D2CE374 ()
{
  sub_004B8 (0x00004000, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x000003D8
 */
void sceSysreg_driver_8B1DD83A (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000002)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      sub_004B8 ((0x00008000 << arg1), 0x00000001);
    }
  }
  return;
}

/**
 * Subroutine at address 0x00000404
 */
void sceSysreg_driver_85BA0C0B (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000002)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      sub_004B8 ((0x00008000 << arg1), 0x00000000);
    }
  }
  return;
}

/**
 * Subroutine at address 0x00000430
 */
void sceSysreg_driver_94B89638 ()
{
  sub_004B8 (0x00020000, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x0000043C
 */
void sceSysreg_driver_5F179286 ()
{
  sub_004B8 (0x00020000, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000448
 */
void sceSysreg_driver_35C23493 ()
{
  sub_004B8 (0x00040000, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x00000454
 */
void sceSysreg_driver_4479C9BD ()
{
  sub_004B8 (0x00040000, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000460
 */
void sceSysreg_driver_3BB0B2C8 (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000002)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      sub_004B8 ((0x00080000 << arg1), 0x00000001);
    }
  }
  return;
}

/**
 * Subroutine at address 0x0000048C
 */
void sceSysreg_driver_76E57DC6 (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000002)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      sub_004B8 ((0x00080000 << arg1), 0x00000000);
    }
  }
  return;
}

/**
 * Subroutine at address 0x000004B8
 */
void sub_004B8 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  ((int *) sp)[1] = arg1;
  ((int *) sp)[2] = arg2;
  var3 = InterruptManagerForKernel_092968F4 ();
  var4 = ((int *) sp)[1];
  var5 = ((int *) sp)[2];
  var6 = *((int *) 0xBC100050);
  var7 = var6 & var4;
  ((int *) sp)[3] = ((0x00000000 < var7));
  *((int *) 0xBC100050) = (!(var5) ? (var6 ^ var7) : (var6 | var4));
  InterruptManagerForKernel_5F10D406 (var3);
  ra = ((int *) sp)[0];
  var10 = ((int *) sp)[3];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00000510
 */
void sceSysreg_driver_6A9B0426 ()
{
  sub_00828 (0x00000001, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x0000051C
 */
void sceSysreg_driver_FC5CDD48 ()
{
  sub_00828 (0x00000001, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000528
 */
void sceSysreg_driver_018F913A ()
{
  sub_00828 (0x00000002, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x00000534
 */
void sceSysreg_driver_55373EE4 ()
{
  sub_00828 (0x00000002, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000540
 */
void sceSysreg_driver_08FE40F5 ()
{
  sub_00828 (0x00010000, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x0000054C
 */
void sceSysreg_driver_A781B599 ()
{
  sub_00828 (0x00010000, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000558
 */
void sceSysreg_driver_4DB0C55D (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000002)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      sub_00828 ((0x00000100 << arg1), 0x00000001);
    }
  }
  return;
}

/**
 * Subroutine at address 0x00000584
 */
void sceSysreg_driver_1E111B75 (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000002)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      sub_00828 ((0x00000100 << arg1), 0x00000000);
    }
  }
  return;
}

/**
 * Subroutine at address 0x000005B0
 */
void sceSysreg_driver_A7C82BDD (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000002)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      sub_00828 ((0x01000000 << arg1), 0x00000001);
    }
  }
  return;
}

/**
 * Subroutine at address 0x000005DC
 */
void sceSysreg_driver_FF0E07B1 (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000002)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      sub_00828 ((0x01000000 << arg1), 0x00000000);
    }
  }
  return;
}

/**
 * Subroutine at address 0x00000608
 */
void sceSysreg_driver_8835D1E1 (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000006)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      var3 = sub_00880 ((0x00000001 << arg1), 0x00000001);
    }
  }
  return;
}

/**
 * Subroutine at address 0x00000634
 */
void sceSysreg_driver_8B90B8B5 (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000006)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      var3 = sub_00880 ((0x00000001 << arg1), 0x00000000);
    }
  }
  return;
}

/**
 * Subroutine at address 0x00000660
 */
void sceSysreg_driver_7725CA08 (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000006)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      var3 = sub_00880 ((0x00000040 << arg1), 0x00000001);
    }
  }
  return;
}

/**
 * Subroutine at address 0x0000068C
 */
void sceSysreg_driver_A3E4154C (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000006)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      var3 = sub_00880 ((0x00000040 << arg1), 0x00000000);
    }
  }
  return;
}

/**
 * Subroutine at address 0x000006B8
 */
void sceSysreg_driver_74C6F776 (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000004)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      var3 = sub_00880 ((0x00001000 << arg1), 0x00000001);
    }
  }
  return;
}

/**
 * Subroutine at address 0x000006E4
 */
void sceSysreg_driver_DED12806 (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000004)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      var3 = sub_00880 ((0x00001000 << arg1), 0x00000000);
    }
  }
  return;
}

/**
 * Subroutine at address 0x00000710
 */
void sceSysreg_driver_B1751B06 (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000002)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      var3 = sub_00880 ((0x00010000 << arg1), 0x00000001);
    }
  }
  return;
}

/**
 * Subroutine at address 0x0000073C
 */
void sceSysreg_driver_092AF6A9 (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000002)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      var3 = sub_00880 ((0x00010000 << arg1), 0x00000000);
    }
  }
  return;
}

/**
 * Subroutine at address 0x00000768
 */
int sub_00768 ()
{
  var3 = sub_00880 (0x00040000, 0x00000001);
  return var3;
}

/**
 * Subroutine at address 0x00000774
 */
void sub_00774 ()
{
  var3 = sub_00880 (0x00040000, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000780
 */
void sub_00780 ()
{
  var3 = sub_00880 (0x00080000, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x0000078C
 */
void sub_0078C ()
{
  var3 = sub_00880 (0x00080000, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x000007B0
 */
void sub_007B0 ()
{
  var3 = sub_00880 (0x00200000, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x000007BC
 */
void sub_007BC ()
{
  var3 = sub_00880 (0x00200000, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x000007C8
 */
void sceSysreg_driver_6417CDD6 ()
{
  var3 = sub_00880 (0x00400000, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x000007D4
 */
void sceSysreg_driver_20388C9E ()
{
  var3 = sub_00880 (0x00400000, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x000007E0
 */
void sceSysreg_driver_283D7A95 ()
{
  var3 = sub_00880 (0x00800000, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x000007EC
 */
void sceSysreg_driver_A9EE3124 ()
{
  var3 = sub_00880 (0x00800000, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x000007F8
 */
void sceSysreg_driver_BE03D832 ()
{
  var3 = sub_00880 (0x01000000, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x00000804
 */
void sceSysreg_driver_D507A82D ()
{
  var3 = sub_00880 (0x01000000, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000810
 */
void sceSysreg_driver_F9C93DD4 ()
{
  var3 = sub_00880 (0x02000000, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x0000081C
 */
void sceSysreg_driver_B6296512 ()
{
  var3 = sub_00880 (0x02000000, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000828
 */
void sub_00828 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  ((int *) sp)[1] = arg1;
  ((int *) sp)[2] = arg2;
  var3 = InterruptManagerForKernel_092968F4 ();
  var4 = ((int *) sp)[1];
  var5 = ((int *) sp)[2];
  var6 = *((int *) 0xBC100054);
  var7 = var6 & var4;
  ((int *) sp)[3] = ((0x00000000 < var7));
  *((int *) 0xBC100054) = (!(var5) ? (var6 ^ var7) : (var6 | var4));
  InterruptManagerForKernel_5F10D406 (var3);
  ra = ((int *) sp)[0];
  var10 = ((int *) sp)[3];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00000880
 */
int sub_00880 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  ((int *) sp)[1] = arg1;
  ((int *) sp)[2] = arg2;
  var3 = InterruptManagerForKernel_092968F4 ();
  var4 = ((int *) sp)[1];
  var5 = ((int *) sp)[2];
  var6 = *((int *) 0xBC100058);
  var7 = var6 & var4;
  ((int *) sp)[3] = ((0x00000000 < var7));
  *((int *) 0xBC100058) = (!(var5) ? (var6 ^ var7) : (var6 | var4));
  InterruptManagerForKernel_5F10D406 (var3);
  ra = ((int *) sp)[0];
  var10 = ((int *) sp)[3];
  sp = sp + 0x00000010;
  return var10;
}

/**
 * Subroutine at address 0x000008D8
 */
void sceSysreg_driver_FC0131A7 ()
{
  sub_008F8 (0x00000001);
  return;
}

/**
 * Subroutine at address 0x000008E0
 */
void sceSysreg_driver_C9585F8E ()
{
  sub_008F8 (0x00000000);
  return;
}

/**
 * Subroutine at address 0x000008E8
 */
void sceSysreg_driver_68AE6434 ()
{
  sub_008F8 (0x00000003);
  return;
}

/**
 * Subroutine at address 0x000008F0
 */
void sceSysreg_driver_14EB1393 ()
{
  sub_008F8 (0x00000002);
  return;
}

/**
 * Subroutine at address 0x000008F8
 */
void sub_008F8 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  ((int *) sp)[1] = arg1;
  var3 = InterruptManagerForKernel_092968F4 ();
  var4 = ((int *) sp)[1];
  var5 = *((int *) 0xBC100054);
  var6 = *((int *) 0xBC100040);
  var7 = (var6 >> 31) & 0x00000001;
  var8 = (((var4 >> 1) & 0x00000001)) ? ((var7) ? 0x04010010 : 0x00010080) : ((var7) ? 0x00000010 : 0x00000090);
  var9 = var5 & (!(var8 | var8));
  *((int *) 0xBC100054) = (((var4 & 0x00000001)) ? (var9 | var8) : var9);
  InterruptManagerForKernel_5F10D406 (var3);
  ra = ((int *) sp)[0];
  var12 = ((int *) sp)[3];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00000974
 */
void sceSysreg_driver_84A279A4 (int arg1)
{
  sub_00984 (arg1, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x0000097C
 */
void sceSysreg_driver_6C0EE043 (int arg1)
{
  sub_00984 (arg1, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000984
 */
void sub_00984 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  ((int *) sp)[1] = arg1;
  ((int *) sp)[2] = arg2;
  var3 = InterruptManagerForKernel_092968F4 ();
  var4 = ((int *) sp)[1];
  var5 = ((int *) sp)[2];
  var6 = *((int *) 0xBC100054);
  var7 = (var6 >> 4) & 0x0000000F;
  ((int *) sp)[3] = var7;
  var8 = var7 | var4;
  *((int *) 0xBC100054) = ((var6 & 0xFFFFFF0F) | ((!(var5) ? var8 : (var7 | var4)) & 0x0000000F));
  InterruptManagerForKernel_5F10D406 (var3);
  ra = ((int *) sp)[0];
  var11 = ((int *) sp)[3];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000009E0
 */
void sceSysreg_driver_9DD1F821 ()
{
  sub_00CD8 (0x00000002, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x000009EC
 */
void sceSysreg_driver_1C4C4C7A ()
{
  sub_00CD8 (0x00000002, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x000009F8
 */
void sceSysreg_driver_95CA8AA1 ()
{
  sub_00CD8 (0x00000004, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x00000A04
 */
void sceSysreg_driver_C11B5C0D ()
{
  sub_00CD8 (0x00000004, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000A10
 */
void sceSysreg_driver_3E95AB4D ()
{
  sub_00CD8 (0x00000008, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x00000A1C
 */
void sceSysreg_driver_EB5C723A ()
{
  sub_00CD8 (0x00000008, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000A28
 */
void sceSysreg_driver_518E3F29 (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000002)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      sub_00CD8 ((0x00000010 << arg1), 0x00000001);
    }
  }
  return;
}

/**
 * Subroutine at address 0x00000A54
 */
void sceSysreg_driver_176E590A (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000002)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      sub_00CD8 ((0x00000010 << arg1), 0x00000000);
    }
  }
  return;
}

/**
 * Subroutine at address 0x00000A80
 */
void sub_00A80 ()
{
  sub_00CD8 (0x00000040, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x00000A8C
 */
void sub_00A8C ()
{
  sub_00CD8 (0x00000040, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000A98
 */
void sceSysreg_driver_4634C9DC (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000002)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      sub_00CD8 ((0x00000080 << arg1), 0x00000001);
    }
  }
  return;
}

/**
 * Subroutine at address 0x00000AC4
 */
void sceSysreg_driver_C60FAFB4 (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000002)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      sub_00CD8 ((0x00000080 << arg1), 0x00000000);
    }
  }
  return;
}

/**
 * Subroutine at address 0x00000AF0
 */
void sub_00AF0 ()
{
  sub_00CD8 (0x00000200, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x00000AFC
 */
void sub_00AFC ()
{
  sub_00CD8 (0x00000200, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000B08
 */
void sceSysreg_driver_4C49A8BC ()
{
  sub_00CD8 (0x00000400, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x00000B14
 */
void sceSysreg_driver_26FA0928 ()
{
  sub_00CD8 (0x00000400, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000B20
 */
void sceSysreg_driver_4B4CCE80 ()
{
  sub_00CD8 (0x00000800, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x00000B2C
 */
void sceSysreg_driver_E5764EAC ()
{
  sub_00CD8 (0x00000800, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000B58
 */
void sub_00B58 ()
{
  sub_00CD8 (0x00002000, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x00000B64
 */
void sub_00B64 ()
{
  sub_00CD8 (0x00002000, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000B70
 */
void sceSysreg_driver_5D5118CD ()
{
  sub_00CD8 (0x00004000, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x00000B7C
 */
void sceSysreg_driver_F4A3C03A ()
{
  sub_00CD8 (0x00004000, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000B88
 */
void sceSysreg_driver_7FD7A631 (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000006)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      sub_00CD8 ((0x00010000 << arg1), 0x00000001);
    }
  }
  return;
}

/**
 * Subroutine at address 0x00000BB4
 */
void sceSysreg_driver_BB823481 (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000006)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      sub_00CD8 ((0x00010000 << arg1), 0x00000000);
    }
  }
  return;
}

/**
 * Subroutine at address 0x00000BE0
 */
void sceSysreg_driver_8C5C53DE (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000006)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      sub_00CD8 ((0x01000000 << arg1), 0x00000001);
    }
  }
  return;
}

/**
 * Subroutine at address 0x00000C0C
 */
void sceSysreg_driver_A16E55F4 (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000006)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      sub_00CD8 ((0x01000000 << arg1), 0x00000000);
    }
  }
  return;
}

/**
 * Subroutine at address 0x00000C38
 */
void sceSysreg_driver_19F4C92D (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000002)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      sub_00CD8 ((0x00400000 << arg1), 0x00000001);
    }
  }
  return;
}

/**
 * Subroutine at address 0x00000C64
 */
void sceSysreg_driver_DA5B5ED9 (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000002)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      sub_00CD8 ((0x00400000 << arg1), 0x00000000);
    }
  }
  return;
}

/**
 * Subroutine at address 0x00000C90
 */
void sceSysreg_driver_0607A4C4 ()
{
  sub_00CD8 (0x40000000, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x00000C9C
 */
void sceSysreg_driver_803E5F37 ()
{
  sub_00CD8 (0x40000000, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000CA8
 */
void sub_00CA8 ()
{
  sub_00CD8 (0x00008000, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x00000CB4
 */
void sub_00CB4 ()
{
  sub_00CD8 (0x00008000, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000CC0
 */
void sub_00CC0 ()
{
  sub_00CD8 (0x80000000, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x00000CCC
 */
void sub_00CCC ()
{
  sub_00CD8 (0x80000000, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000CD8
 */
void sub_00CD8 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  ((int *) sp)[1] = arg1;
  ((int *) sp)[2] = arg2;
  var3 = InterruptManagerForKernel_092968F4 ();
  var4 = ((int *) sp)[1];
  var5 = ((int *) sp)[2];
  var6 = *((int *) 0xBC100078);
  var7 = var6 & var4;
  ((int *) sp)[3] = ((0x00000000 < var7));
  *((int *) 0xBC100078) = (!(var5) ? (var6 ^ var7) : (var6 | var4));
  InterruptManagerForKernel_5F10D406 (var3);
  ra = ((int *) sp)[0];
  var10 = ((int *) sp)[3];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00000D30
 */
void sceSysreg_driver_37FBACA5 (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000020)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      sub_00D88 ((0x00000001 << arg1), 0x00000001);
    }
  }
  return;
}

/**
 * Subroutine at address 0x00000D5C
 */
void sceSysreg_driver_15DC34BC (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000020)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      sub_00D88 ((0x00000001 << arg1), 0x00000000);
    }
  }
  return;
}

/**
 * Subroutine at address 0x00000D88
 */
void sub_00D88 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  ((int *) sp)[1] = arg1;
  ((int *) sp)[2] = arg2;
  var3 = InterruptManagerForKernel_092968F4 ();
  var4 = ((int *) sp)[1];
  var5 = ((int *) sp)[2];
  var6 = *((int *) 0xBC10007C);
  var7 = var6 & var4;
  ((int *) sp)[3] = ((0x00000000 < var7));
  *((int *) 0xBC10007C) = (!(var5) ? (var6 ^ var7) : (var6 | var4));
  InterruptManagerForKernel_5F10D406 (var3);
  ra = ((int *) sp)[0];
  var10 = ((int *) sp)[3];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00000DE0
 */
void sceSysreg_driver_33EE43F0 (int arg1)
{
  sub_00E28 (arg1, 0x00000000, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x00000DEC
 */
void sceSysreg_driver_6DA9347D (int arg1)
{
  sub_00E28 (arg1, 0x00000001, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x00000DF8
 */
void sceSysreg_driver_9E2F8FD5 (int arg1)
{
  sub_00E28 (arg1, 0x00000000, 0x00000002);
  return;
}

/**
 * Subroutine at address 0x00000E04
 */
void sceSysreg_driver_4C0BED71 (int arg1)
{
  sub_00E28 (arg1, 0x00000001, 0x00000002);
  return;
}

/**
 * Subroutine at address 0x00000E10
 */
void sceSysreg_driver_1561BCD2 ()
{
  sub_00E7C (0x00000100, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x00000E1C
 */
void sceSysreg_driver_9275DD37 ()
{
  sub_00E7C (0x00000100, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00000E28
 */
void sub_00E28 (int arg1, int arg2, int arg3)
{
  if (arg1 < 0)
  {

  label4:
  }
  else
  {
    if (((arg1 < 0x00000002)) == 0x00000000)
      goto label4;
    sub_00E7C ((arg3 << (arg1 << 0x00000002)), arg2);
  }
  return;
}

/**
 * Subroutine at address 0x00000E50
 */
void sceSysreg_driver_84E0F197 (int arg1, int arg2)
{
  if (arg1 < 0)
  {

  label4:
  }
  else
  {
    if (((arg1 < 0x00000002)) == 0x00000000)
      goto label4;
    sub_00E7C ((0x00010000 << (arg1 << 0x00000001)), arg2);
  }
  return;
}

/**
 * Subroutine at address 0x00000E7C
 */
void sub_00E7C (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  ((int *) sp)[1] = arg1;
  ((int *) sp)[2] = arg2;
  var3 = InterruptManagerForKernel_092968F4 ();
  var4 = ((int *) sp)[1];
  var5 = ((int *) sp)[2];
  var6 = *((int *) 0xBC100074);
  var7 = var6 & var4;
  ((int *) sp)[3] = ((0x00000000 < var7));
  *((int *) 0xBC100074) = (!(var5) ? (var6 ^ var7) : (var6 | var4));
  InterruptManagerForKernel_5F10D406 (var3);
  ra = ((int *) sp)[0];
  var10 = ((int *) sp)[3];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00000ED4
 */
void sceSysreg_driver_72C1CA96 ()
{
  var1 = *((int *) 0xBC100080);
  return;
}

/**
 * Subroutine at address 0x00000EE4
 */
void sceSysreg_driver_9A6E7BB8 ()
{
  var1 = *((int *) 0xBC100080);
  return;
}

/**
 * Subroutine at address 0x00000EF4
 */
void sceSysreg_driver_EC03F6E2 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  ((int *) sp)[1] = arg1;
  var3 = InterruptManagerForKernel_092968F4 ();
  var4 = ((int *) sp)[1];
  var5 = *((int *) 0xBC100080);
  var6 = (var5 >> 1) & 0x0000000F;
  ((int *) sp)[2] = var6;
  *((int *) 0xBC100080) = (((var4 & var6) & 0x0000000F) << 0x00000001);
  InterruptManagerForKernel_3B84732D (var3);
  ra = ((int *) sp)[0];
  var9 = ((int *) sp)[2];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00000F40
 */
void sceSysreg_driver_D3E23912 ()
{
  var1 = *((int *) 0xBC1000B0);
  return;
}

/**
 * Subroutine at address 0x00000F50
 */
void sceSysreg_driver_915B3772 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  ((int *) sp)[1] = arg1;
  var3 = InterruptManagerForKernel_092968F4 ();
  var4 = ((int *) sp)[1];
  var5 = *((int *) 0xBC1000B0);
  var6 = var5 & 0x00000007;
  ((int *) sp)[2] = var6;
  *((int *) 0xBC1000B0) = ((var4 & var6) & 0x00000007);
  InterruptManagerForKernel_3B84732D (var3);
  ra = ((int *) sp)[0];
  var9 = ((int *) sp)[2];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00000F98
 */
void sceSysreg_driver_20DF8278 (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000002)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      var1 = *((int *) 0xBC100080);
    }
  }
  return;
}

/**
 * Subroutine at address 0x00000FCC
 */
void sceSysreg_driver_BB6BAA00 (int arg1)
{
  if (arg1 < 0)
  {

  label5:
  }
  else
  {
    if (((arg1 < 0x00000002)) == 0x00000000)
    {
      goto label5;
    }
    else
    {
      var1 = *((int *) 0xBC100080);
    }
  }
  return;
}

/**
 * Subroutine at address 0x00001000
 */
void sceSysreg_driver_56E95BB6 (int arg1, int arg2)
{
  if (arg1 < 0)
  {

  label4:
  }
  else
  {
    if (((arg1 < 0x00000002)) == 0x00000000)
      goto label4;
    sp = sp + 0xFFFFFFF0;
    ((int *) sp)[0] = ra;
    ((int *) sp)[1] = arg1;
    ((int *) sp)[2] = arg2;
    var3 = InterruptManagerForKernel_092968F4 ();
    var4 = ((int *) sp)[1];
    var5 = ((int *) sp)[2];
    var6 = *((int *) 0xBC100080);
    var7 = var4 << 0x00000003;
    var8 = ((var6 >> var7) >> 9) & 0x00000007;
    ((int *) sp)[3] = var8;
    *((int *) 0xBC100080) = (((var5 & var8) << 0x00000009) << var7);
    InterruptManagerForKernel_3B84732D (var3);
    ra = ((int *) sp)[0];
    var11 = ((int *) sp)[3];
    sp = sp + 0x00000010;
  }
  return;
}

/**
 * Subroutine at address 0x0000107C
 */
void sceSysreg_driver_61FAE917 ()
{
  __asm__ ("sync;");
  *((int *) 0xBC100044) = 0x00000001;
  __asm__ ("sync;");
  return;
}

/**
 * Subroutine at address 0x00001098
 */
int sceSysreg_driver_0143E8A8 ()
{
  __asm__ ("mfc0       $v1, COP0_22;"
    : "=r"(var1));
  var2 = var1 + 0x00000001;
  __asm__ ("sync;");
  *((int *) 0xBC100048) = var2;
  var3 = *((int *) 0xBC100048);
  return (!(((var3 & 0x00000003) ^ var2)) ? 0x00000000 : 0xFFFFFFFF);
}

/**
 * Subroutine at address 0x000010C4
 */
void sceSysreg_driver_DB97C70E ()
{
  __asm__ ("sync;");
  *((int *) 0xBC100048) = 0x00000000;
  __asm__ ("sync;");
  return;
}

/**
 * Subroutine at address 0x000010E0
 */
int sceSysreg_driver_1E62714E (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  ((int *) sp)[1] = arg1;
  var3 = InterruptManagerForKernel_092968F4 ();
  while (1) {
    var6 = sceSysreg_driver_0143E8A8 ();
    if (var6 < 0)
      continue;
    break;
  }
  var7 = ((int *) sp)[1];
  var8 = ((int *) var7)[0];
  ((int *) sp)[3] = var8;
  sceSysreg_driver_DB97C70E ();
  InterruptManagerForKernel_5F10D406 ();
  ra = ((int *) sp)[0];
  var13 = ((int *) sp)[3];
  sp = sp + 0x00000010;
  return var13;
}

/**
 * Subroutine at address 0x0000112C
 */
int sceSysreg_driver_554E97F7 (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  ((int *) sp)[1] = arg1;
  ((int *) sp)[2] = arg2;
  ((int *) sp)[3] = arg3;
  var3 = InterruptManagerForKernel_092968F4 ();
  while (1) {
    var6 = sceSysreg_driver_0143E8A8 ();
    if (var6 < 0)
      continue;
    break;
  }
  var7 = ((int *) sp)[1];
  var8 = ((int *) sp)[2];
  var9 = ((int *) sp)[3];
  var10 = ((int *) var7)[0];
  ((int *) var7)[0] = ((var10 & var8) | var9);
  ((int *) sp)[3] = var10;
  sceSysreg_driver_DB97C70E ();
  InterruptManagerForKernel_5F10D406 ();
  ra = ((int *) sp)[0];
  var15 = ((int *) sp)[3];
  sp = sp + 0x00000010;
  return var15;
}

/**
 * Subroutine at address 0x00001194
 */
void sub_01194 ()
{
  return;
}

/**
 * Subroutine at address 0x0000119C
 */
void sub_0119C ()
{
  return;
}

/**
 * Subroutine at address 0x000011B4
 */
void sceDdr_driver_87D86769 (int arg1)
{
  __asm__ ("sync;");
  var1 = arg1 & 0x0000000F;
  *((int *) 0xBD000004) = var1;
  while (1) {
    var2 = *((int *) 0xBD000004);
    if ((var2 & var1) != 0x00000000)
      continue;
    break;
  }
  return;
}

/**
 * Subroutine at address 0x000011DC
 */
void sceDdr_driver_E0A39D3E (int arg1)
{
  *((int *) 0xBD00002C) = ((((arg1 < 0x00000001))) ? 0x00000000 : (0x80000000 | arg1));
  __asm__ ("sync;");
  return;
}

/**
 * Subroutine at address 0x00001200
 */
void sceDdr_driver_00E36648 ()
{
  var1 = *((int *) 0xBD00002C);
  return;
}

/**
 * Subroutine at address 0x00001218
 */
int sceDdr_driver_95B9A692 ()
{
0x00001218: 0x3C020000 '...<' - lui        $v0, 0x0000
0x0000121C: 0x24421238 '8.B$' - addiu      $v0, $v0, 4664
0x00001220: 0xBC4A0000 '..J.' - cache      0xA, 0($v0)
0x00001224: 0xBC4A0040 '@.J.' - cache      0xA, 64($v0)
0x00001228: 0x24020001 '...$' - li         $v0, 1
0x0000122C: 0x3C08BD00 '...<' - lui        $t0, 0xBD00
0x00001230: 0x24090040 '@..$' - li         $t1, 64
0x00001234: 0x240A002B '+..$' - li         $t2, 43
}

/**
 * Subroutine at address 0x00001238
 */
void sub_01238 (int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7)
{
  ((int *) arg5)[16] = arg7;
  var1 = ((int *) arg5)[16];
  var2 = ((int *) arg5)[16];
  var3 = arg6 + 0xFFFFFFFF;
  if ((var2 & 0x00000100) != 0x00000000)
  {

  label6:
    var4 = v0 + 0x00000001;
    while (1) {
      ((int *) arg5)[16] = 0x0000002A;
      0x00000000 = ((int *) arg5)[16];
      var4 = var4 + 0xFFFFFFFF;
      if (var4 != 0x00000000)
        continue;
      break;
    }
    ((int *) arg5)[16] = 0x00000020;
    __asm__ ("sync;");
  }
  else
  {
    if (!(var3 != 0x00000000))
      goto label6;
    sub_01238 (arg1, arg2, arg3, arg4, arg5, var3, arg7);
  }
  return;
}

/**
 * Subroutine at address 0x00001284
 */
void sceDdr_driver_77CD1FB3 (int arg1, int arg2, int arg3)
{
  while (1) {
    var1 = *((int *) 0xBD000020);
    if (((var1 >> 16) & 0x00000001) != 0x00000000)
      continue;
    break;
  }
  *((int *) 0xBD000024) = ((((arg1 & 0x00000001) << 0x0000000A) | (arg2 << 0x00000010)) | (arg3 & 0x00007BFF));
  __asm__ ("sync;");
  *((int *) 0xBD000020) = (arg1 | 0x00008000);
  __asm__ ("sync;");
  while (1) {
    var2 = *((int *) 0xBD000020);
    if (((var2 >> 16) & 0x00000001) != 0x00000000)
      continue;
    break;
  }
  return;
}

/**
 * Subroutine at address 0x000012DC
 */
void sceDdr_driver_9F882141 (int arg1, int arg2, int arg3, int arg4)
{
  var1 = ra;
  sceDdr_driver_3D50DEC9 (arg3);
  sceDdr_driver_6DE74D80 ();
  var6 = t8/* Invalid block 5 2 */;
  if (!(t8/* Invalid block 5 2 */ >= 0))
  {
    var6 = 0x00000001;
  }
  sceDdr_driver_397756C0 (t7/* Invalid block 5 2 */, var6);
  return;
}

/**
 * Subroutine at address 0x00001318
 */
void sceDdr_driver_3D50DEC9 (int arg1)
{
  var1 = 0x0000C174 + (arg1 << 0x00000003);
  var2 = ((int *) var1)[0];
  var3 = ((int *) var1)[1];
  var4 = *((int *) 0xBD000030);
  *((int *) 0xBD000030) = (((var4 | 0x00000031) ^ 0x00000031) | var2);
  *((int *) 0xBD000038) = var3;
  __asm__ ("sync;");
  return;
}

/**
 * Subroutine at address 0x00001354
 */
void sceDdr_driver_2AA39A80 ()
{
  var1 = *((int *) 0xBD000030);
  return;
}

/**
 * Subroutine at address 0x00001374
 */
void sceDdr_driver_397756C0 (int arg1, int arg2)
{
  var1 = ra;
  sceDdr_driver_77CD1FB3 (0x00000025, 0x00000000, 0x00000000);
  sceDdr_driver_77CD1FB3 (0x00000022, 0x00000000, 0x00000000);
  sceDdr_driver_77CD1FB3 (0x00000022, 0x00000000, 0x00000000);
  sceDdr_driver_77CD1FB3 (0x00000020, 0x00000000, ((a3/* Invalid block 7 2 */ << 0x00000004) | 0x00000001));
  sceDdr_driver_77CD1FB3 (0x00000020, 0x00000002, (t6/* Invalid block 9 2 */ << 0x00000005));
  return;
}

/**
 * Subroutine at address 0x000013DC
 */
void sceDdr_driver_0BAAE4C5 (int arg1, int arg2)
{
  sceDdr_driver_77CD1FB3 (0x00000020, 0x00000002, (arg2 << 0x00000005));
  return;
}

/**
 * Subroutine at address 0x000013F0
 */
void sub_013F0 (int arg1, int arg2, int arg3, int arg4, int arg5, int arg6)
{
  var1 = ra;
  sceDdr_driver_6DE74D80 ();
  if (!(t5/* Invalid block 3 2 */ < 0))
  {
    sceDdr_driver_4F30BFE8 (t5/* Invalid block 3 2 */);
  }
  *((int *) 0xBC100068) = (t4/* Invalid block 7 7 */ | 0x00000080);
  __asm__ ("sync;");
  if (!(t6/* Invalid block 7 7 */ < 0))
  {
    sceDdr_driver_F1005384 (t6/* Invalid block 7 7 */, t7/* Invalid block 7 7 */);
    var8 = 0x00000002;
    var9 = 0x0000015E;
    while (1) {
      var10 = *((int *) 0xBD000040);
      var9 = var9 + 0xFFFFFFFF;
      if (var9 < 0)
        break;
      if ((var10 & 0x00000100) == 0x00000000)
        continue;
      while (1) {
        var11 = *((int *) 0xBD000040);
        var9 = var9 + 0xFFFFFFFF;
        if (var9 < 0)
          break;
        if ((var11 & 0x00000100) != 0x00000000)
          continue;
        var8 = var8 + 0xFFFFFFFF;
        if (var8 > 0)
          continue;
        break;
      }
    }
    if (!(t8/* Invalid block 9 2 */ == 0x00000000))
    {
      while (1) {
        __asm__ ("cache      0x19, 0($t8);"
          : 
          : "=r"(t8/* Invalid block 9 2 */));
        var12 = ((int *) t8/* Invalid block 9 2 */)[0];
        var13 = ((int *) t8/* Invalid block 9 2 */)[1];
        var14 = ((int *) t8/* Invalid block 9 2 */)[2];
        var15 = ((int *) t8/* Invalid block 9 2 */)[3];
        if (((!(var13 & (var14 | var15))) | (var12 | ((ROTV (0x00000001, var14)) ^ var15))) != 0x00000000)
          continue;
        break;
      }
    }
  }
  return;
}

/**
 * Subroutine at address 0x000014D0
 */
void sceDdr_driver_6DE74D80 ()
{
  var1 = ra;
  sceDdr_driver_6DE74D80 ();
  var4 = ra + 0x000000D4;
  var5 = var4 + (a0/* Invalid block 3 2 */ << 0x00000003);
  var6 = ((int *) var5)[0];
  var7 = ((int *) var5)[1];
  var8 = *((int *) 0xBD000030);
  *((int *) 0xBD000030) = ((var8 & 0x00000031) | (var6 | ((a1/* Invalid block 3 2 */ + 0xFFFFFFFD) << 0x0000000C)));
  *((int *) 0xBD000044) = (var7 & 0x0000FFFF);
  *((int *) 0xBD000034) = (var7 >> 0x00000010);
  __asm__ ("sync;");
  return;
}

/**
 * Subroutine at address 0x00001528
 */
void sceDdr_driver_4F30BFE8 (int arg1)
{
  var1 = 0x00000040;
  while (1) {
    *((int *) 0xBD000040) = 0x0000002B;
    0x00000000 = *((int *) 0xBD000040);
    var1 = var1 + 0xFFFFFFFF;
    if (var1 != 0x00000000)
      continue;
    break;
  }
  var2 = arg1 + 0x00000001;
  while (1) {
    *((int *) 0xBD000040) = 0x0000002A;
    0x00000000 = *((int *) 0xBD000040);
    var2 = var2 + 0xFFFFFFFF;
    if (var2 != 0x00000000)
      continue;
    break;
  }
  return;
}

/**
 * Subroutine at address 0x0000156C
 */
void sceDdr_driver_F1005384 (int arg1, int arg2)
{
  *((int *) 0xBD000040) = (arg2 | 0x00000010);
  0x00000000 = *((int *) 0xBD000040);
  *((int *) 0xBD000040) = (arg1 | 0x00000010);
  0x00000000 = *((int *) 0xBD000040);
  *((int *) 0xBD000040) = 0x00000020;
  __asm__ ("sync;");
  return;
}

/**
 * Subroutine at address 0x00001630
 */
void module_start (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  var1 = arg2;
  ((int *) sp)[0] = s0;
  ((int *) sp)[2] = ra;
  var2 = arg1;
  sub_01718 ();
  sub_031B8 ();
  sub_03BFC ();
  sub_04B50 ();
  sub_05234 ();
  sub_0887C ();
  sub_09814 ();
  sub_0B014 ();
  ra = ((int *) sp)[2];
  var19 = ((int *) sp)[1];
  var20 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000016B8
 */
void module_reboot_before (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[1] = ra;
  var1 = arg1;
  sub_0B060 ();
  sub_09834 ();
  sub_0889C ();
  sub_052B8 ();
  sub_04C20 ();
  sub_03C1C ();
  sub_031D8 ();
  sub_01760 ();
  ra = ((int *) sp)[1];
  var18 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00001718
 */
void sub_01718 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[1] = ra;
  sceSysEventForKernel_D7D3FDCD (0x0000C600);
  sceSysreg_driver_1E881843 ();
  sceSysreg_driver_231EE757 ();
  sceSysEventForKernel_CD9E4BB5 (0x0000C600);
  ra = ((int *) sp)[1];
  var9 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00001760
 */
void sub_01760 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sceSysreg_driver_7AA8A8BE ();
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00001780
 */
void sub_01780 ()
{
  return;
}

/**
 * Subroutine at address 0x00001788
 */
void sceSysreg_driver_4841B2D2 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[2] = ra;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var3 = InterruptManagerForKernel_092968F4 ();
  var4 = *((int *) 0xBC10003C);
  *((int *) 0xBC10003C) = (!(arg1) ? ((var4 & 0xFFFFFFFE) | (0x00000000 & 0x00000001)) : (var4 | 0x00000001));
  InterruptManagerForKernel_3B84732D (var3);
  ra = ((int *) sp)[2];
  var7 = ((int *) sp)[1];
  var8 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000017E0
 */
void sceSysreg_driver_AFE47914 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  var1 = arg1;
  ((int *) sp)[0] = s0;
  var2 = 0x80000102;
  var3 = arg2;
  ((int *) sp)[2] = ra;
  if (!(((arg1 < 0x00000002)) == 0x00000000))
  {
    var2 = 0x80000107;
    if (!(((var3 < 0x00000004)) == 0x00000000))
    {
      var6 = InterruptManagerForKernel_092968F4 ();
      var7 = *((int *) 0xBC10003C);
      if (var3 == 0x00000001)
      {
        var16 = var7 | (0x00000001 << var1);

      label10:
        *((int *) 0xBC10003C) = var16;
      }
      else
      {
        if (var3 == 0x00000000)
        {
          var16 = var7 & (!(0x00000001 << var1));
          goto label10;
        }
        else
        {
          if (var3 == 0x00000002)
          {
            var15 = 0x00000001 << var1;
            var13 = var7 & (!var15);
            var14 = var7 | var15;

          label15:
            *((int *) 0xBC10003C) = var14;
            *((int *) 0xBC10003C) = var13;
          }
          else
          {
            var8 = 0x00000001 << var1;
            if (var3 == 0x00000003)
            {
              var13 = var7 | var8;
              var14 = var7 & (!var8);
              goto label15;
            }
          }
        }
      }
      InterruptManagerForKernel_3B84732D (var6);
      var2 = 0x00000000;
    }
  }
  ra = ((int *) sp)[2];
  var11 = ((int *) sp)[1];
  var12 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000018C8
 */
void sceSysreg_driver_AEC87DFD (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[2] = ra;
  ((int *) sp)[1] = s1;
  var3 = sceSysreg_driver_E2A5D1EE ();
  if (((0x004FFFFF < var3)) != 0x00000000)
  {
    var8 = InterruptManagerForKernel_092968F4 ();
    __asm__ ("sync;");
    var9 = *((int *) 0xBC100040);
    if (arg1 == 0x00000000)
    {
      *((int *) 0xBC100040) = ((var9 & 0xFFFFFEFF) | (0x00000000 & 0x00000001));
    }
    else
    {
      *((int *) 0xBC100040) = (var9 | 0x00000100);
    }
    InterruptManagerForKernel_3B84732D (var8);
  }
  ra = ((int *) sp)[2];
  var4 = ((int *) sp)[1];
  var5 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00001950
 */
int sceSysreg_driver_E2A5D1EE ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var1 = *((int *) 0x0000C640);
  ((int *) sp)[1] = s1;
  var2 = var1;
  ((int *) sp)[2] = ra;
  if (var1 == 0xFFFFFFFF)
  {
    var7 = InterruptManagerForKernel_092968F4 ();
    var8 = *((int *) 0xBC100040);
    var9 = (var8 & 0xFF000000) | (0x00000000 & 0x00FFFFFF);
    var10 = (var9) ? (var9 >> 0x00000008) : 0x00100000;
    *((int *) 0x0000C640) = var10;
    InterruptManagerForKernel_5F10D406 (var7);
    var2 = var10;
  }
  ra = ((int *) sp)[2];
  var3 = ((int *) sp)[1];
  var4 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return var2;
}

/**
 * Subroutine at address 0x000019C0
 */
void sceSysreg_driver_15786501 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = sceSysreg_driver_E2A5D1EE ();
  if (((0x004FFFFF < var3)) == 0x00000000)
  {

  label11:
    ra = ((int *) sp)[0];
  }
  else
  {
    if (((0x007FFFFF < var3)) != 0x00000000)
    {
      sub_00CC0 ();
      ra = ((int *) sp)[0];
    }
    else
    {
      sub_01BB8 (0x00000001);
      goto label11;
    }
  }
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00001A20
 */
void sceSysreg_driver_80944C8A ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = sceSysreg_driver_E2A5D1EE ();
  if (((0x004FFFFF < var3)) == 0x00000000)
  {

  label11:
    ra = ((int *) sp)[0];
  }
  else
  {
    if (((0x007FFFFF < var3)) != 0x00000000)
    {
      sub_00CCC ();
      ra = ((int *) sp)[0];
    }
    else
    {
      sub_01C3C (0x00000001);
      goto label11;
    }
  }
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00001A80
 */
void sceSysreg_driver_4E5C86AA ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = InterruptManagerForKernel_092968F4 ();
  var4 = *((int *) 0xBC10003C);
  *((int *) 0xBC10003C) = (var4 ^ 0x00000001);
  __asm__ ("sync;");
  *((int *) 0xBC10003C) = var4;
  InterruptManagerForKernel_3B84732D (var3);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00001AC4
 */
void sceSysreg_driver_9CD29D6C (int arg1, int arg2)
{
  __asm__ ("sync;");
  var1 = *((int *) 0xBC000044);
  if (arg2 == 0x00000000)
  {
    var2 = var1 & (!arg1);
  }
  else
  {
    var2 = var1 | arg1;
  }
  *((int *) 0xBC000044) = var2;
  __asm__ ("sync;");
  return;
}

/**
 * Subroutine at address 0x00001AF4
 */
void sceSysreg_driver_4F46EEDE ()
{
  var1 = *((int *) 0xBC100090);
  var2 = *((int *) 0xBC100094);
  return;
}

/**
 * Subroutine at address 0x00001B18
 */
void sceSysreg_driver_8F4F4E96 ()
{
  var1 = *((int *) 0xBC100098);
  return;
}

/**
 * Subroutine at address 0x00001B28
 */
void sceSysreg_driver_6F3B6D7D ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = sceSysreg_driver_E2A5D1EE ();
  if (((0x007FFFFF < var3)) != 0x00000000)
  {
    sub_00CA8 ();
    ra = ((int *) sp)[0];
  }
  else
  {
    sub_01BB8 (0x00000000);
    ra = ((int *) sp)[0];
  }
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00001B70
 */
void sceSysreg_driver_87B61303 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = sceSysreg_driver_E2A5D1EE ();
  if (((0x007FFFFF < var3)) != 0x00000000)
  {
    sub_00CB4 ();
    ra = ((int *) sp)[0];
  }
  else
  {
    sub_01C3C (0x00000000);
    ra = ((int *) sp)[0];
  }
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00001BB8
 */
void sub_01BB8 (int arg1)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  ((int *) sp)[0] = s0;
  ((int *) sp)[4] = ra;
  var1 = arg1;
  var4 = InterruptManagerForKernel_092968F4 ();
  var5 = *((unsigned char *) 0x0000C810);
  var6 = var5 & 0x000000FF;
  if (var6 == 0x00000000)
  {
    sceSysreg_driver_95CA8AA1 ();
    var5 = *((unsigned char *) 0x0000C810);
  }
  *((char *) 0x0000C810) = ((0x00000001 << var1) | var5);
  InterruptManagerForKernel_5F10D406 (var4);
  ra = ((int *) sp)[4];
  var9 = ((int *) sp)[3];
  var10 = ((int *) sp)[2];
  var11 = ((int *) sp)[1];
  var12 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00001C3C
 */
void sub_01C3C (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  ((int *) sp)[2] = ra;
  var1 = arg1;
  var4 = InterruptManagerForKernel_092968F4 ();
  var5 = *((unsigned char *) 0x0000C810);
  var6 = var5 & (!(0x00000001 << var1));
  *((char *) 0x0000C810) = var6;
  if ((var6 & 0x000000FF) == 0x00000000)
  {
    sceSysreg_driver_C11B5C0D ();
  }
  InterruptManagerForKernel_5F10D406 (var4);
  ra = ((int *) sp)[2];
  var9 = ((int *) sp)[1];
  var10 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00001CB8
 */
void sceSysreg_driver_6B3A3417 ()
{
  __asm__ ("lwc1       $fpr00, -15960($v1);");
  return;
}

/**
 * Subroutine at address 0x00001CC4
 */
void sceSysreg_driver_231EE757 ()
{
  var1 = *((int *) 0xBC100068);
  var2 = ((int *) (((var1 & 0x0000000F) << 0x00000002) + 0x0000C1B8))[0];
  *((int *) 0x0000C814) = var2;
  return;
}

/**
 * Subroutine at address 0x00001CF8
 */
void sceSysreg_driver_A5CC6025 ()
{
  __asm__ ("lwc1       $fpr00, -14316($v1);");
  return;
}

/**
 * Subroutine at address 0x00001D04
 */
void sceSysreg_driver_187F651D ()
{
  var1 = *((int *) 0xBC100068);
  return;
}

/**
 * Subroutine at address 0x00001D18
 */
void sceSysreg_driver_19A6E54B (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  var1 = arg1;
  ((int *) sp)[0] = s0;
  ((int *) sp)[2] = ra;
  if (var1 < 0)
  {

  label9:
  }
  else
  {
    if (!((((arg1 & 0x00000007) < 0x00000006)) != 0x00000000))
      goto label9;
    var6 = InterruptManagerForKernel_092968F4 ();
    var7 = *((int *) 0xBC100068);
    *((int *) 0xBC100068) = ((((var7 & 0xFFFFFFF0) | (0x00000000 & 0x0000000F)) | var1) | 0x00000080);
    var8 = *((int *) 0xBC100068);
    var9 = ((int *) (((var8 & 0x0000000F) << 0x00000002) + 0x0000C1B8))[0];
    *((int *) 0x0000C814) = var9;
    InterruptManagerForKernel_5F10D406 (var6);
  }
  ra = ((int *) sp)[2];
  var2 = ((int *) sp)[1];
  var3 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00001DC0
 */
void sceSysreg_driver_48124AFE (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[2] = s2;
  ((int *) sp)[0] = s0;
  var1 = 0x80000102;
  ((int *) sp)[3] = ra;
  if (!(((arg1 < 0x00000002)) == 0x00000000))
  {
    var1 = 0x800001FE;
    if (!(((arg2 < 0x00000003)) == 0x00000000))
    {
      var4 = InterruptManagerForKernel_092968F4 ();
      var5 = arg1 << 0x00000001;
      var6 = *((int *) 0xBC10005C);
      var1 = (var6 >> var5) & 0x00000003;
      *((int *) 0xBC10005C) = ((var6 & (!(0x00000003 << var5))) | (arg2 << var5));
      InterruptManagerForKernel_5F10D406 (var4);
    }
  }
  ra = ((int *) sp)[3];
  var9 = ((int *) sp)[2];
  var10 = ((int *) sp)[1];
  var11 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00001E5C
 */
void sceSysreg_driver_D3E8F2AF (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[2] = s2;
  ((int *) sp)[0] = s0;
  var1 = 0x80000102;
  ((int *) sp)[3] = ra;
  if (!(((arg1 < 0x00000002)) == 0x00000000))
  {
    var1 = 0x800001FE;
    if (!(((arg2 < 0x00000008)) == 0x00000000))
    {
      var4 = InterruptManagerForKernel_092968F4 ();
      var5 = arg1 << 0x00000002;
      var6 = *((int *) 0xBC000050);
      var1 = (var6 >> var5) & 0x00000007;
      *((int *) 0xBC000050) = ((var6 & (!(0x00000007 << var5))) | (arg2 << var5));
      InterruptManagerForKernel_5F10D406 (var4);
    }
  }
  ra = ((int *) sp)[3];
  var9 = ((int *) sp)[2];
  var10 = ((int *) sp)[1];
  var11 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00001EF8
 */
void sceSysreg_driver_C2F3061F (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[2] = s2;
  ((int *) sp)[0] = s0;
  var1 = 0x80000102;
  ((int *) sp)[3] = ra;
  if (!(((arg1 < 0x00000002)) == 0x00000000))
  {
    var1 = 0x800001FE;
    if (!(((arg2 < 0x00000004)) == 0x00000000))
    {
      var4 = InterruptManagerForKernel_092968F4 ();
      var5 = (arg1 << 0x00000001) + 0x0000000A;
      var6 = *((int *) 0xBC10005C);
      var1 = (var6 >> var5) & 0x00000003;
      *((int *) 0xBC10005C) = ((var6 & (!(0x00000003 << var5))) | (arg2 << var5));
      InterruptManagerForKernel_5F10D406 (var4);
    }
  }
  ra = ((int *) sp)[3];
  var9 = ((int *) sp)[2];
  var10 = ((int *) sp)[1];
  var11 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00001F98
 */
void sceSysreg_driver_A4706857 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[2] = s2;
  ((int *) sp)[0] = s0;
  var1 = 0x80000102;
  ((int *) sp)[3] = ra;
  if (!(((arg1 < 0x00000004)) == 0x00000000))
  {
    var1 = 0x800001FE;
    if (!(((arg2 < 0x00000008)) == 0x00000000))
    {
      var4 = InterruptManagerForKernel_092968F4 ();
      var5 = arg1 << 0x00000002;
      var6 = *((int *) 0xBC100060);
      var1 = (var6 >> var5) & 0x00000007;
      *((int *) 0xBC100060) = ((var6 & (!(0x00000007 << var5))) | (arg2 << var5));
      InterruptManagerForKernel_5F10D406 (var4);
    }
  }
  ra = ((int *) sp)[3];
  var9 = ((int *) sp)[2];
  var10 = ((int *) sp)[1];
  var11 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002034
 */
void sceSysreg_driver_C36775AD (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[2] = s2;
  ((int *) sp)[0] = s0;
  var1 = 0x80000102;
  ((int *) sp)[3] = ra;
  if (!(((arg1 < 0x00000002)) == 0x00000000))
  {
    var1 = 0x800001FE;
    if (!(((arg2 < 0x00000002)) == 0x00000000))
    {
      var4 = InterruptManagerForKernel_092968F4 ();
      var5 = arg1 + 0x00000010;
      var6 = *((int *) 0xBC100060);
      var1 = (var6 >> var5) & 0x00000001;
      *((int *) 0xBC100060) = ((var6 & (!(0x00000001 << var5))) | (arg2 << var5));
      InterruptManagerForKernel_5F10D406 (var4);
    }
  }
  ra = ((int *) sp)[3];
  var9 = ((int *) sp)[2];
  var10 = ((int *) sp)[1];
  var11 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000020D0
 */
void sceSysreg_driver_D6628A48 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[2] = s2;
  ((int *) sp)[0] = s0;
  var1 = 0x80000102;
  ((int *) sp)[3] = ra;
  if (!(((arg1 < 0x00000006)) == 0x00000000))
  {
    var1 = 0x800001FE;
    if (!(((arg2 < 0x00000008)) == 0x00000000))
    {
      var4 = InterruptManagerForKernel_092968F4 ();
      var5 = arg1 << 0x00000002;
      var6 = *((int *) 0xBC100064);
      var1 = (var6 >> var5) & 0x00000007;
      *((int *) 0xBC100064) = ((var6 & (!(0x00000007 << var5))) | (arg2 << var5));
      InterruptManagerForKernel_5F10D406 (var4);
    }
  }
  ra = ((int *) sp)[3];
  var9 = ((int *) sp)[2];
  var10 = ((int *) sp)[1];
  var11 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x0000216C
 */
void sceSysreg_driver_9746F3B2 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[1] = s1;
  var1 = arg2;
  ((int *) sp)[3] = s3;
  var2 = 0x80000102;
  var3 = arg1;
  ((int *) sp)[6] = ra;
  ((int *) sp)[5] = s5;
  ((int *) sp)[4] = s4;
  ((int *) sp)[2] = s2;
  ((int *) sp)[0] = s0;
  if (!((((arg2 + 0xFFFFFFFF) < 0x00000003)) == 0x00000000))
  {
    var4 = !((var1 ^ 0x00000003)) ? 0x00000000 : var1;
    var7 = sceSysreg_driver_E2A5D1EE ();
    if (((0x007FFFFF < var7)) != 0x00000000)
    {
      var2 = 0x80000102;
      if (!(((var3 < 0x00000003)) == 0x00000000))
      {
        if (var3 != 0x00000002)
        {

        label11:
          var10 = InterruptManagerForKernel_092968F4 ();
          var11 = *((int *) 0xBC100060);
          var12 = (var11 >> 20) & 0x00000007;
          var13 = !((var12 ^ 0x00000003)) ? 0x00000001 : var12;
          var16 = sceSysreg_driver_E2A5D1EE ();
          if (((var16 & 0xFFE00000) | (0x00000000 & 0x001FFFFF)) == 0x00800000)
          {
            var17 = var3 << 0x00000016;
            if (var4 != 0x00000003)
            {

            label21:
              var18 = (var11 & 0xFF8FFFFF) | (0x00000000 & 0x00000007);
            }
            else
            {
              var34 = *((int *) 0xBC100100);
              if ((var34 & 0x00000001) == 0x00000000)
              {
                var18 = (var11 & 0xFF8FFFFF) | (0x00000000 & 0x00000007);
              }
              else
              {
                var35 = *((int *) 0xBC100100);
                *((int *) 0xBC100100) = ((var35 & 0xFFFFFFFE) | (0x00000000 & 0x00000001));
                var17 = var3 << 0x00000016;
                goto label21;
              }
            }
          }
          else
          {
            var17 = var3 << 0x00000016;
            goto label21;
          }
          *((int *) 0xBC100060) = ((var18 | var17) | (var4 << 0x00000014));
          var21 = sceSysreg_driver_E2A5D1EE ();
          if (((var21 & 0xFFE00000) | (0x00000000 & 0x001FFFFF)) == 0x00800000)
          {
            if (!(var4 == 0x00000003))
            {
              var30 = *((int *) 0xBC1000E8);
              if (!((var30 & 0x00000AAA) != 0x00000000))
              {
                var31 = *((int *) 0xBC100058);
                if (!((var31 & 0x02000000) != 0x00000000))
                {
                  var32 = *((int *) 0xBC100100);
                  if (!((var32 & 0x00000001) != 0x00000000))
                  {
                    var33 = *((int *) 0xBC100100);
                    *((int *) 0xBC100100) = (var33 | 0x00000001);
                  }
                }
              }
            }
          }
          InterruptManagerForKernel_5F10D406 (var10);
          var2 = (!(var13) ? 0x00000003 : var13);
        }
        else
        {
          var2 = 0x80000102;
          if (!(var4 != 0x00000001))
          {
            var3 = 0x00000000;
            var4 = 0x00000003;
            goto label11;
          }
        }
      }
    }
    else
    {
      var2 = 0x80000102;
      if (!(((var3 < 0x00000002)) == 0x00000000))
        goto label11;
    }
  }
  ra = ((int *) sp)[6];
  var24 = ((int *) sp)[5];
  var25 = ((int *) sp)[4];
  var26 = ((int *) sp)[3];
  var27 = ((int *) sp)[2];
  var28 = ((int *) sp)[1];
  var29 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00002340
 */
void sceSysreg_driver_434E8AF1 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var1 = arg1;
  ((int *) sp)[2] = ra;
  var2 = 0x800001FE;
  ((int *) sp)[1] = s1;
  if (!((((arg1 + 0x00000001) < 0x00000003)) == 0x00000000))
  {
    var5 = InterruptManagerForKernel_092968F4 ();
    var6 = *((int *) 0xBC100060);
    if (var1 == 0x00000001)
    {
      var15 = *((int *) 0xBC100100);
      if (!((var15 & 0x00000001) == 0x00000000))
      {
        var16 = *((int *) 0xBC100100);
        *((int *) 0xBC100100) = ((var16 & 0xFFFFFFFE) | (0x00000000 & 0x00000001));
      }
    }
    if (!(var1 < 0))
    {
      *((int *) 0xBC100060) = (((var6 & 0xFEFFFFFF) | (0x00000000 & 0x00000001)) | (var1 << 0x00000018));
    }
    if (!(var1 == 0x00000001))
    {
      var7 = *((int *) 0xBC1000E8);
      if (!((var7 & 0x00000AAA) != 0x00000000))
      {
        var8 = *((int *) 0xBC100060);
        if (!((var8 & 0x00300000) == 0x00300000))
        {
          var9 = *((int *) 0xBC100100);
          if (!((var9 & 0x00000001) != 0x00000000))
          {
            var10 = *((int *) 0xBC100100);
            *((int *) 0xBC100100) = (var10 | 0x00000001);
          }
        }
      }
    }
    InterruptManagerForKernel_5F10D406 (var5);
    var2 = ((var6 >> 24) & 0x00000001);
  }
  ra = ((int *) sp)[2];
  var13 = ((int *) sp)[1];
  var14 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002450
 */
void sceSysreg_driver_6596EBC3 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var1 = 0x80000102;
  var2 = arg2;
  ((int *) sp)[2] = ra;
  if (!(((arg1 < 0x00000006)) == 0x00000000))
  {
    var1 = 0x800001FE;
    if (!(((var2 < 0x00000003)) == 0x00000000))
    {
      var5 = InterruptManagerForKernel_092968F4 ();
      var6 = *((int *) 0xBC1000E8);
      var7 = arg1 << 0x00000001;
      if (var2 == 0x00000002)
      {
        var17 = *((int *) 0xBC100100);
        if ((var17 & 0x00000001) == 0x00000000)
        {
        }
        else
        {
          var18 = *((int *) 0xBC100100);
          *((int *) 0xBC100100) = ((var18 & 0xFFFFFFFE) | (0x00000000 & 0x00000001));
        }
      }
      else
      {
      }
      var8 = (var6 & (!(0x00000003 << var7))) | (var2 << var7);
      *((int *) 0xBC1000E8) = var8;
      if (!((var8 & 0x00000AAA) != 0x00000000))
      {
        var9 = *((int *) 0xBC100060);
        if (!((var9 & 0x00300000) == 0x00300000))
        {
          var10 = *((int *) 0xBC100060);
          if (!((var10 & 0x01000000) != 0x00000000))
          {
            var11 = *((int *) 0xBC100100);
            if (!((var11 & 0x00000001) != 0x00000000))
            {
              var12 = *((int *) 0xBC100100);
              *((int *) 0xBC100100) = (var12 | 0x00000001);
            }
          }
        }
      }
      InterruptManagerForKernel_5F10D406 (var5);
      var1 = ((var6 >> var7) & 0x00000003);
    }
  }
  ra = ((int *) sp)[2];
  var15 = ((int *) sp)[1];
  var16 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002584
 */
void sceSysreg_driver_9057C9E2 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var1 = 0x800001FE;
  ((int *) sp)[2] = ra;
  if (!(((arg1 < 0x00000003)) == 0x00000000))
  {
    var4 = InterruptManagerForKernel_092968F4 ();
    var5 = *((int *) 0xBC10005C);
    var1 = (var5 >> 4) & 0x00000003;
    *((int *) 0xBC10005C) = (((var5 & 0xFFFFFFCF) | (0x00000000 & 0x00000003)) | (arg1 << 0x00000004));
    InterruptManagerForKernel_5F10D406 (var4);
  }
  ra = ((int *) sp)[2];
  var8 = ((int *) sp)[1];
  var9 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000025F0
 */
void sceSysreg_driver_48CF8E69 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var1 = 0x800001FE;
  ((int *) sp)[2] = ra;
  if (!(((arg1 < 0x00000003)) == 0x00000000))
  {
    var4 = InterruptManagerForKernel_092968F4 ();
    var5 = *((int *) 0xBC10005C);
    var1 = (var5 >> 8) & 0x00000003;
    *((int *) 0xBC10005C) = (((var5 & 0xFFFFFCFF) | (0x00000000 & 0x00000003)) | (arg1 << 0x00000008));
    InterruptManagerForKernel_5F10D406 (var4);
  }
  ra = ((int *) sp)[2];
  var8 = ((int *) sp)[1];
  var9 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x0000265C
 */
void sceSysreg_driver_41B0337B (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var1 = 0x800001FE;
  ((int *) sp)[2] = ra;
  if (!(((arg1 < 0x00000002)) == 0x00000000))
  {
    var4 = InterruptManagerForKernel_092968F4 ();
    var5 = *((int *) 0xBC100060);
    var1 = (var5 >> 18) & 0x00000001;
    *((int *) 0xBC100060) = (((var5 & 0xFFFBFFFF) | (0x00000000 & 0x00000001)) | (arg1 << 0x00000012));
    InterruptManagerForKernel_5F10D406 (var4);
  }
  ra = ((int *) sp)[2];
  var8 = ((int *) sp)[1];
  var9 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000026C8
 */
void sceSysreg_driver_D8E6CAE0 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var1 = arg1;
  ((int *) sp)[1] = ra;
  if (!(((((arg2 < 0x00000020)) ^ 0x00000001) | (((var1 < 0x00000002)) ^ 0x00000001)) != 0x00000000))
  {
    var4 = sceSysreg_driver_554E97F7 (((var1 << 0x00000002) + 0xBFC00400), 0x00000000, (0x00000001 << arg2));
    __asm__ ("mfc0       $t3, COP0_22;"
      : "=r"(var5));
    if (!(var1 == var5))
    {
      sceSysreg_driver_61FAE917 ();
    }
  }
  ra = ((int *) sp)[1];
  var8 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002744
 */
void sceSysreg_driver_1E881843 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  InterruptManagerForKernel_58DD8978 (0x0000001F, 0x00000002, 0x000028F0, 0x00000000, 0x0000C224);
  InterruptManagerForKernel_4D6E7305 (0x0000001F);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002784
 */
void sceSysreg_driver_7AA8A8BE ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  InterruptManagerForKernel_F987B1F0 (0x0000001F);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000027A4
 */
void sceSysreg_driver_BE1FF8BD (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var1 = arg1;
  var2 = 0x80000102;
  ((int *) sp)[1] = ra;
  if (!(((arg1 < 0x00000020)) == 0x00000000))
  {
    var5 = InterruptManagerForKernel_092968F4 ();
    var6 = *((int *) 0x0000C818);
    *((int *) 0x0000C818) = (var6 | (0x00000001 << var1));
    InterruptManagerForKernel_5F10D406 (var5);
    var2 = ((var6 >> var1) & 0x00000001);
  }
  ra = ((int *) sp)[1];
  var9 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x0000280C
 */
void sceSysreg_driver_BD7B035B (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var1 = arg1;
  var2 = 0x80000102;
  ((int *) sp)[1] = ra;
  if (!(((arg1 < 0x00000020)) == 0x00000000))
  {
    var5 = InterruptManagerForKernel_092968F4 ();
    var6 = *((int *) 0x0000C818);
    *((int *) 0x0000C818) = (var6 & (!(0x00000001 << var1)));
    InterruptManagerForKernel_5F10D406 (var5);
    var2 = ((var6 >> var1) & 0x00000001);
  }
  ra = ((int *) sp)[1];
  var9 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002878
 */
void sceSysreg_driver_20B1D0A9 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var1 = arg2;
  ((int *) sp)[1] = ra;
  var2 = 0x80000102;
  if (!(((((var1 < 0x00000020)) ^ 0x00000001) | (((arg1 < 0x00000002)) ^ 0x00000001)) != 0x00000000))
  {
    var5 = sceSysreg_driver_554E97F7 (((arg1 << 0x00000002) + 0xBFC00400), (!(0x00000001 << arg2)), 0x00000000);
    var2 = (var5 >> var1) & 0x00000001;
  }
  ra = ((int *) sp)[1];
  var6 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000028F0
 */
void sub_028F0 (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[4] = s4;
  ((int *) sp)[3] = s3;
  ((int *) sp)[5] = ra;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  __asm__ ("mfc0       $v0, COP0_22;"
    : "=r"(var1));
  var2 = (var1 << 0x00000002) + 0xBFC00400;
  var5 = sceSysreg_driver_1E62714E (var2);
  var6 = *((int *) 0x0000C818);
  var7 = var5 & var6;
  if (var7 != 0x00000000)
  {
    var13 = *((int *) 0x0000C81C);
    var14 = ((var13 - (CLZ ((ROTV (var13, var7))))) + 0x0000001F) & 0x0000001F;
    var17 = sceSysreg_driver_554E97F7 (var2, (!(0x00000001 << var14)), 0x00000000);
    var18 = *((int *) 0x0000C81C);
    *((int *) 0x0000C81C) = ((var18 + 0x00000001) & 0x0000001F);
    InterruptManagerForKernel_0C5F7AE3 (arg1, var14, var14, arg3);
    ra = ((int *) sp)[5];
  }
  else
  {
    ra = ((int *) sp)[5];
  }
  var8 = ((int *) sp)[4];
  var9 = ((int *) sp)[3];
  var10 = ((int *) sp)[2];
  var11 = ((int *) sp)[1];
  var12 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x000029C4
 */
void sub_029C4 (int arg1, int arg2)
{
  var1 = *((int *) 0x0000C818);
  *((int *) 0x0000C818) = (var1 | (0x00000001 << arg2));
  return;
}

/**
 * Subroutine at address 0x000029E4
 */
void sub_029E4 (int arg1, int arg2)
{
  var1 = *((int *) 0x0000C818);
  *((int *) 0x0000C818) = (var1 & (!(0x00000001 << arg2)));
  return;
}

/**
 * Subroutine at address 0x00002A08
 */
void sub_02A08 (int arg1, int arg2, int arg3)
{
  if (!(arg3 == 0x00000000))
  {
    var1 = *((int *) 0x0000C818);
    ((int *) arg3)[0] = ((var1 >> arg2) & 0x00000001);
  }
  var2 = *((int *) 0x0000C818);
  *((int *) 0x0000C818) = (var2 & (!(0x00000001 << arg2)));
  return;
}

/**
 * Subroutine at address 0x00002A40
 */
void sub_02A40 (int arg1, int arg2, int arg3)
{
  var1 = *((int *) 0x0000C818);
  *((int *) 0x0000C818) = (var1 | (arg3 << arg2));
  return;
}

/**
 * Subroutine at address 0x00002A5C
 */
void sub_02A5C (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[1] = ra;
  __asm__ ("mfc0       $v0, COP0_22;"
    : "=r"(var1));
  var4 = sceSysreg_driver_1E62714E (((var1 << 0x00000002) + 0xBFC00400));
  ra = ((int *) sp)[1];
  var5 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002A9C
 */
void sceSysreg_driver_3F6F2CC7 (int arg1, int arg2)
{
  var1 = 0x800001FE;
  if (!((((arg2 < arg1)) | (((arg1 < 0x00000200)) ^ 0x00000001)) != 0x00000000))
  {
    if (!(arg2 == 0x00000000))
    {
      *((int *) 0xBC200000) = (((arg1 & 0x000001FF) << 0x00000010) | (arg2 & 0x000001FF));
      __asm__ ("sync;");
      var1 = 0x00000000;
    }
  }
  return;
}

/**
 * Subroutine at address 0x00002AE4
 */
void sceSysreg_driver_2458B6AC (int arg1, int arg2)
{
  if (!(arg1 == 0x00000000))
  {
    var1 = *((int *) 0xBC200000);
    ((int *) arg1)[0] = ((var1 >> 16) & 0x000001FF);
  }
  if (!(arg2 == 0x00000000))
  {
    var2 = *((int *) 0xBC200000);
    ((int *) arg2)[0] = (var2 & 0x000001FF);
  }
  return;
}

/**
 * Subroutine at address 0x00002B1C
 */
void sceSysreg_driver_63E1EE9C (int arg1, int arg2)
{
  var1 = 0x800001FE;
  if (!((((arg2 < arg1)) | (((arg1 < 0x00000200)) ^ 0x00000001)) != 0x00000000))
  {
    if (!(arg2 == 0x00000000))
    {
      *((int *) 0xBC200004) = (((arg1 & 0x000001FF) << 0x00000010) | (arg2 & 0x000001FF));
      __asm__ ("sync;");
      var1 = 0x00000000;
    }
  }
  return;
}

/**
 * Subroutine at address 0x00002B64
 */
void sceSysreg_driver_7CF05E81 (int arg1, int arg2)
{
  if (!(arg1 == 0x00000000))
  {
    var1 = *((int *) 0xBC200004);
    ((int *) arg1)[0] = ((var1 >> 16) & 0x000001FF);
  }
  if (!(arg2 == 0x00000000))
  {
    var2 = *((int *) 0xBC200004);
    ((int *) arg2)[0] = (var2 & 0x000001FF);
  }
  return;
}

/**
 * Subroutine at address 0x00002B9C
 */
void sceSysreg_driver_B413B041 ()
{
  sp = sp + 0xFFFFFFE0;
  __asm__ ("swc1       $fpr20, 16($sp);"
    : 
    : "=r"(sp));
  ((int *) sp)[0] = ra;
  __asm__ ("mov.s      $fpr20, $fpr12;");
  sceSysreg_driver_A5CC6025 ();
  __asm__ ("lwc1       $fpr03, -15956($t1);");
  __asm__ ("mul.s      $fpr02, $fpr20, $fpr03;"
           "div.s      $fpr01, $fpr02, $fpr00;"
           "trunc.w.s  $fpr00, $fpr01;"
           "mfc1       $t0, $fpr0;"
    : "=r"(var3));
  *((int *) 0xBC200000) = ((((MIN ((MAX (var3, 0x00000001)), 0x000001FF)) & 0x000001FF) << 0x00000010) | 0x000001FF);
  __asm__ ("sync;");
  ra = ((int *) sp)[0];
  __asm__ ("lwc1       $fpr20, 16($sp);");
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00002C04
 */
void sceSysreg_driver_73EBC752 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sceSysreg_driver_A5CC6025 ();
  var3 = *((int *) 0xBC200000);
  ra = ((int *) sp)[0];
  var4 = (var3 >> 16) & 0x000001FF;
  __asm__ ("mtc1       $v0, $fpr2;"
    : 
    : "=r"(var4));
  var5 = var3 & 0x000001FF;
  __asm__ ("mtc1       $v1, $fpr1;"
           "cvt.s.w    $fpr05, $fpr02;"
           "cvt.s.w    $fpr04, $fpr01;"
           "mul.s      $fpr02, $fpr00, $fpr05;"
           "div.s      $fpr00, $fpr02, $fpr04;"
    : 
    : "=r"(var5));
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002C48
 */
void sceSysreg_driver_85B74FDA ()
{
  sp = sp + 0xFFFFFFE0;
  __asm__ ("swc1       $fpr20, 16($sp);"
    : 
    : "=r"(sp));
  ((int *) sp)[0] = ra;
  __asm__ ("mov.s      $fpr20, $fpr12;");
  sceSysreg_driver_A5CC6025 ();
  __asm__ ("lwc1       $fpr03, -15952($t1);");
  __asm__ ("mul.s      $fpr02, $fpr20, $fpr03;"
           "div.s      $fpr01, $fpr02, $fpr00;"
           "trunc.w.s  $fpr00, $fpr01;"
           "mfc1       $t0, $fpr0;"
    : "=r"(var3));
  *((int *) 0xBC200004) = ((((MIN ((MAX (var3, 0x00000001)), 0x000001FF)) & 0x000001FF) << 0x00000010) | 0x000001FF);
  __asm__ ("sync;");
  ra = ((int *) sp)[0];
  __asm__ ("lwc1       $fpr20, 16($sp);");
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00002CB0
 */
void sceSysreg_driver_96D74557 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sceSysreg_driver_A5CC6025 ();
  var3 = *((int *) 0xBC200004);
  ra = ((int *) sp)[0];
  var4 = (var3 >> 16) & 0x000001FF;
  __asm__ ("mtc1       $v1, $fpr5;"
    : 
    : "=r"(var4));
  var5 = (var3 & 0x000001FF) << 0x00000001;
  __asm__ ("cvt.s.w    $fpr02, $fpr05;"
           "mtc1       $v0, $fpr3;"
           "mul.s      $fpr01, $fpr00, $fpr02;"
           "cvt.s.w    $fpr04, $fpr03;"
           "div.s      $fpr00, $fpr01, $fpr04;"
    : 
    : "=r"(var5));
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002CFC
 */
void sub_02CFC ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  ((int *) sp)[3] = ra;
  var1 = 0x00000000;
  var4 = KDebugForKernel_E892D9A1 ();
  if (!(var4 == 0x00000000))
  {
    var5 = ((int *) var4)[16];
    var8 var9 = (*var5) ();
    var1 = var8;
  }
  *((int *) 0x0000C840) = var1;
  sceSysreg_driver_283D7A95 ();
  var12 = *((int *) 0xBE240000);
  var13 = *((int *) 0xBE240040);
  var14 = *((int *) 0xBE240010);
  var15 = *((int *) 0xBE240014);
  var16 = *((int *) 0xBE240018);
  var17 = *((int *) 0xBE24001C);
  var18 = var15 & var1;
  var19 = var17 & var1;
  var20 = var16 & var1;
  var21 = var14 & var1;
  *((int *) 0xBE240010) = var21;
  *((int *) 0x0000C820) = var12;
  *((int *) 0x0000C83C) = var13;
  *((int *) 0xBE240014) = var18;
  *((int *) 0x0000C838) = 0x00000000;
  *((int *) 0xBE240018) = var20;
  *((int *) 0xBE24001C) = var19;
  *((int *) 0x0000C844) = 0x00000000;
  *((int *) 0xBE240030) = 0x00000000;
  *((int *) 0x0000C824) = var21;
  *((int *) 0x0000C828) = var18;
  *((int *) 0x0000C82C) = var20;
  *((int *) 0x0000C830) = var19;
  *((int *) 0x0000C834) = 0x00000000;
  *((int *) 0xBE240034) = 0x00000000;
  InterruptManagerForKernel_58DD8978 (0x00000004, 0x00000002, 0x000036A8, 0x00000000, 0x0000C25C);
  InterruptManagerForKernel_4D6E7305 (0x00000004);
  sceSysEventForKernel_CD9E4BB5 (0x0000C644);
  ra = ((int *) sp)[3];
  var28 = ((int *) sp)[2];
  var29 = ((int *) sp)[1];
  var30 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002E24
 */
void sceGpio_driver_317D9D2C (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[0] = s0;
  var1 = arg1;
  ((int *) sp)[1] = s1;
  var2 = 0x80000102;
  var3 = arg2;
  ((int *) sp)[6] = ra;
  ((int *) sp)[5] = s5;
  ((int *) sp)[4] = s4;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  if (!(((arg1 < 0x00000020)) == 0x00000000))
  {
    if (arg2 == 0x00000001)
    {
      var4 = 0x00000000;
      var11 = 0x00000001;

    label10:
      var12 = 0x00000000;
      var15 = InterruptManagerForKernel_092968F4 ();
      var16 = *((int *) 0x0000C820);
      var17 = 0x00000001 << var1;
      if (!((var16 & var17) != 0x00000000))
      {
        var18 = *((int *) 0x0000C83C);
        var12 = !((var18 & var17)) ? 0x00000002 : 0x00000001;
      }
      var19 = *((int *) 0x0000C820);
      var20 = *((int *) 0x0000C83C);
      var21 = !(0x00000001 << var1);
      var22 = (var19 & var21) | (var4 << var1);
      var23 = (var20 & var21) | (var11 << var1);
      *((int *) 0x0000C820) = var22;
      *((int *) 0xBE240000) = var22;
      *((int *) 0x0000C83C) = var23;
      *((int *) 0xBE240040) = var23;
      if (var3 == 0x00000002)
      {
        sceSysreg_driver_15DC34BC (var1);
      }
      else
      {
        sceSysreg_driver_37FBACA5 (var1);
      }
      InterruptManagerForKernel_5F10D406 (var15);
      var2 = var12;
    }
    else
    {
      var4 = 0x00000001;
      if (((arg2 < 0x00000002)) != 0x00000000)
      {
        var11 = 0x00000000;
        if (arg2 == 0x00000000)
          goto label10;

      label23:
        var2 = 0x80000107;
      }
      else
      {
        if (!(var3 == 0x00000002))
          goto label23;
        var4 = 0x00000000;
        var11 = 0x00000000;
        goto label10;
      }
    }
  }
  ra = ((int *) sp)[6];
  var5 = ((int *) sp)[5];
  var6 = ((int *) sp)[4];
  var7 = ((int *) sp)[3];
  var8 = ((int *) sp)[2];
  var9 = ((int *) sp)[1];
  var10 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00002F80
 */
void sceGpio_driver_2B280C43 (int arg1)
{
  var1 = 0x00000001 << arg1;
  if (!(((arg1 < 0x00000020)) == 0x00000000))
  {
    var2 = *((int *) 0x0000C820);
    var3 = 0x00000000;
    if (!((var2 & var1) != 0x00000000))
    {
      var4 = *((int *) 0x0000C83C);
      var3 = !((var4 & var1)) ? 0x00000002 : 0x00000001;
    }
  }
  return;
}

/**
 * Subroutine at address 0x00002FD0
 */
void sceGpio_driver_FBC85E74 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[0] = s0;
  var1 = arg1;
  ((int *) sp)[4] = ra;
  var2 = 0x80000102;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  if (!(((arg1 < 0x00000020)) == 0x00000000))
  {
    var2 = 0x80000107;
    if (!(((arg2 < 0x00000005)) == 0x00000000))
    {
      var3 = ((int *) ((arg2 << 0x00000002) + 0x0000C268))[0];
      switch () {
      case 0:
        var4 = 0x00000001;

      label12:
        var5 = 0x00000001;
        var6 = 0x00000000;

      label13:
        var9 = InterruptManagerForKernel_092968F4 ();
        var10 = *((int *) 0x0000C824);
        var11 = *((int *) 0x0000C828);
        var12 = *((int *) 0x0000C82C);
        var13 = !(0x00000001 << var1);
        *((int *) 0x0000C82C) = ((var12 & var13) | (var6 << var1));
        *((int *) 0x0000C824) = ((var10 & var13) | (var4 << var1));
        *((int *) 0x0000C828) = ((var11 & var13) | (var5 << var1));
        while (1) {
          var14 = *((int *) 0xBE240048);
          if ((var14 & 0x00000003) != 0x00000000)
            continue;
          break;
        }
        var15 = *((int *) 0xBE240010);
        var16 = *((int *) 0x0000C840);
        var17 = *((int *) 0x0000C824);
        var18 = *((int *) 0x0000C828);
        *((int *) 0xBE240010) = ((var15 & var16) | var17);
        var19 = *((int *) 0xBE240014);
        var20 = *((int *) 0x0000C82C);
        *((int *) 0xBE240014) = ((var19 & var16) | var18);
        var21 = *((int *) 0xBE240018);
        *((int *) 0xBE240018) = ((var21 & var16) | var20);
        *((int *) 0xBE240024) = (0x00000001 << var1);
        InterruptManagerForKernel_3B84732D (var9);
        var2 = 0x00000000;
        goto label20;
      case 1:
        var4 = 0x00000001;

      label9:
        var5 = 0x00000000;

      label10:
        var6 = 0x00000001;
        goto label13;
      case 2:
        var4 = 0x00000000;
        goto label12;
      case 3:
        var4 = 0x00000000;
        goto label9;
      case 4:
        var4 = 0x00000000;
        var5 = 0x00000001;
        goto label10;
      }
    }
  }

label20:
  ra = ((int *) sp)[4];
  var24 = ((int *) sp)[3];
  var25 = ((int *) sp)[2];
  var26 = ((int *) sp)[1];
  var27 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00003164
 */
void sceGpio_driver_A21E44CB (int arg1)
{
  var1 = *((int *) 0x0000C824);
  var2 = *((int *) 0x0000C828);
  var3 = *((int *) 0x0000C82C);
  var4 = (var2 >> arg1) & 0x00000001;
  var5 = (var4 < 0x00000001);
  if (!(((var1 >> arg1) & 0x00000001) != 0x00000000))
  {
    var5 = 0x00000004;
    if (!((var4 & ((var3 >> arg1) & 0x00000001)) != 0x00000000))
    {
      var5 = !(var4) ? 0x00000003 : 0x00000002;
    }
  }
  return;
}

/**
 * Subroutine at address 0x000031B8
 */
void sub_031B8 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sub_02CFC ();
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000031D8
 */
void sub_031D8 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sceSysEventForKernel_D7D3FDCD (0x0000C644);
  InterruptManagerForKernel_F987B1F0 (0x00000004);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00003204
 */
void sceGpio_driver_4250D44A ()
{
  var1 = *((int *) 0xBE240004);
  return;
}

/**
 * Subroutine at address 0x00003214
 */
void sceGpio_driver_310F0CCF (int arg1)
{
  *((int *) 0xBE240008) = arg1;
  __asm__ ("sync;");
  return;
}

/**
 * Subroutine at address 0x0000322C
 */
void sceGpio_driver_103C3EB2 (int arg1)
{
  *((int *) 0xBE24000C) = arg1;
  __asm__ ("sync;");
  return;
}

/**
 * Subroutine at address 0x00003244
 */
void sceGpio_driver_2FFF2F8B (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[2] = ra;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var1 = arg1;
  var4 = InterruptManagerForKernel_092968F4 ();
  var5 = *((int *) 0xBE240004);
  *((int *) 0xBE24000C) = (var5 & var1);
  *((int *) 0xBE240008) = ((!var5) & var1);
  InterruptManagerForKernel_5F10D406 (var4);
  ra = ((int *) sp)[2];
  var8 = ((int *) sp)[1];
  var9 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000032AC
 */
void sceGpio_driver_EF1F40F5 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  var1 = arg1;
  ((int *) sp)[0] = s0;
  var2 = 0x80000102;
  ((int *) sp)[2] = ra;
  if (!(((arg1 < 0x00000020)) == 0x00000000))
  {
    var5 = InterruptManagerForKernel_092968F4 ();
    var6 = *((int *) 0x0000C830);
    var7 = *((int *) 0xBE24001C);
    var8 = *((int *) 0x0000C840);
    var9 = var6 | (0x00000001 << var1);
    *((int *) 0xBE24001C) = ((var7 & var8) | var9);
    var2 = (var6 >> var1) & 0x00000001;
    *((int *) 0x0000C830) = var9;
    InterruptManagerForKernel_5F10D406 (var5);
  }
  ra = ((int *) sp)[2];
  var12 = ((int *) sp)[1];
  var13 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00003338
 */
void sceGpio_driver_95D7F3B8 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  var1 = arg1;
  ((int *) sp)[0] = s0;
  var2 = 0x80000102;
  ((int *) sp)[2] = ra;
  if (!(((arg1 < 0x00000020)) == 0x00000000))
  {
    var5 = InterruptManagerForKernel_092968F4 ();
    var6 = *((int *) 0x0000C830);
    var7 = *((int *) 0xBE24001C);
    var8 = *((int *) 0x0000C840);
    var9 = var6 & (!(0x00000001 << var1));
    *((int *) 0xBE24001C) = ((var7 & var8) | var9);
    var2 = (var6 >> var1) & 0x00000001;
    *((int *) 0x0000C830) = var9;
    InterruptManagerForKernel_5F10D406 (var5);
  }
  ra = ((int *) sp)[2];
  var12 = ((int *) sp)[1];
  var13 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000033C8
 */
void sceGpio_driver_1BB49B65 (int arg1)
{
  var1 = 0x80000102;
  if (!(((arg1 < 0x00000020)) == 0x00000000))
  {
    var2 = *((int *) 0xBE240020);
    var1 = (var2 >> arg1) & 0x00000001;
  }
  return;
}

/**
 * Subroutine at address 0x000033F4
 */
void sceGpio_driver_1A730F20 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  var1 = arg1;
  ((int *) sp)[0] = s0;
  var2 = 0x80000102;
  ((int *) sp)[2] = ra;
  if (!(((arg1 < 0x00000020)) == 0x00000000))
  {
    var5 = InterruptManagerForKernel_092968F4 ();
    var6 = *((int *) 0xBE240020);
    var2 = (var6 >> var1) & 0x00000001;
    *((int *) 0xBE240024) = (var2 << var1);
    InterruptManagerForKernel_3B84732D (var5);
  }
  ra = ((int *) sp)[2];
  var9 = ((int *) sp)[1];
  var10 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x0000345C
 */
void sceGpio_driver_4DE658CC (int arg1)
{
  if (!(((arg1 < 0x00000004)) == 0x00000000))
  {
    var1 = *((int *) 0x0000C834);
  }
  return;
}

/**
 * Subroutine at address 0x00003488
 */
void sceGpio_driver_9C4CFE04 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  var1 = arg2;
  ((int *) sp)[0] = s0;
  ((int *) sp)[3] = ra;
  if (((((arg1 < 0x00000004)) ^ 0x00000001) | (arg2 >> 0x0000001F)) != 0x00000000)
  {

  label9:
  }
  else
  {
    if (!(((var1 < 0x00000020)) != 0x00000000))
      goto label9;
    var7 = InterruptManagerForKernel_092968F4 ();
    var8 = *((int *) 0x0000C834);
    var9 = arg1 << 0x00000003;
    var10 = (var8 & (!(0x0000001F << var9))) | (var1 << var9);
    *((int *) 0x0000C834) = var10;
    *((int *) 0xBE240030) = var10;
    InterruptManagerForKernel_3B84732D (var7);
  }
  ra = ((int *) sp)[3];
  var2 = ((int *) sp)[2];
  var3 = ((int *) sp)[1];
  var4 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00003538
 */
void sceGpio_driver_2605F404 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var1 = arg1;
  var2 = 0x80000102;
  ((int *) sp)[1] = ra;
  if (!(((arg1 < 0x00000004)) == 0x00000000))
  {
    var5 = InterruptManagerForKernel_092968F4 ();
    var6 = *((int *) 0x0000C838);
    var7 = var6 | (0x00000001 << var1);
    *((int *) 0x0000C838) = var7;
    *((int *) 0xBE240034) = var7;
    InterruptManagerForKernel_3B84732D (var5);
    var2 = ((var6 >> var1) & 0x00000001);
  }
  ra = ((int *) sp)[1];
  var10 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000035AC
 */
void sceGpio_driver_0C5B2EAF (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  var1 = arg1;
  ((int *) sp)[0] = s0;
  var2 = 0x80000102;
  ((int *) sp)[2] = ra;
  if (!(((arg1 < 0x00000004)) == 0x00000000))
  {
    var5 = InterruptManagerForKernel_092968F4 ();
    var6 = *((int *) 0x0000C838);
    var7 = var6 & (!(0x00000001 << var1));
    *((int *) 0x0000C838) = var7;
    var2 = (var6 >> var1) & 0x00000001;
    *((int *) 0xBE240034) = var7;
    InterruptManagerForKernel_3B84732D (var5);
  }
  ra = ((int *) sp)[2];
  var10 = ((int *) sp)[1];
  var11 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00003628
 */
void sub_03628 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  if (arg1 == 0x00004002)
  {

  label7:
    ra = ((int *) sp)[0];
  }
  else
  {
    if (!(arg1 == 0x00010002))
      goto label7;
    sceSysreg_driver_283D7A95 ();
    var3 = *((int *) 0xBE240000);
    var4 = *((int *) 0xBE240040);
    *((int *) 0x0000C83C) = var4;
    *((int *) 0x0000C838) = 0x00000000;
    *((int *) 0x0000C830) = 0x00000000;
    *((int *) 0x0000C824) = 0x00000000;
    *((int *) 0x0000C828) = 0x00000000;
    *((int *) 0x0000C82C) = 0x00000000;
    *((int *) 0x0000C834) = 0x00000000;
    *((int *) 0x0000C820) = var3;
    *((int *) 0xBE24001C) = 0x00000000;
    ra = ((int *) sp)[0];
  }
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000036A8
 */
void sub_036A8 (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var1 = *((int *) 0xBE24001C);
  var2 = *((int *) 0x0000C840);
  var3 = *((int *) 0xBE240020);
  var4 = (var1 & var3) & (!var2);
  if (var4 != 0x00000000)
  {
    var5 = *((int *) 0x0000C844);
    *((int *) 0x0000C844) = ((var5 + 0x00000001) & 0x0000001F);
    var6 = ((var5 - (CLZ ((ROTV (var5, var4))))) + 0x0000001F) & 0x0000001F;
    *((int *) 0xBE240024) = (0x00000001 << var6);
    InterruptManagerForKernel_0C5F7AE3 (arg1, var6, var6, arg3);
    ra = ((int *) sp)[0];
  }
  else
  {
    ra = ((int *) sp)[0];
  }
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00003738
 */
void sub_03738 (int arg1, int arg2)
{
  var1 = *((int *) 0x0000C830);
  var2 = var1 | (0x00000001 << arg2);
  *((int *) 0x0000C830) = var2;
  var3 = *((int *) 0x0000C840);
  var4 = *((int *) 0xBE24001C);
  *((int *) 0xBE24001C) = ((var4 & var3) | var2);
  return;
}

/**
 * Subroutine at address 0x00003778
 */
void sub_03778 (int arg1, int arg2)
{
  var1 = *((int *) 0x0000C830);
  var2 = var1 & (!(0x00000001 << arg2));
  *((int *) 0x0000C830) = var2;
  var3 = *((int *) 0x0000C840);
  var4 = *((int *) 0xBE24001C);
  *((int *) 0xBE24001C) = ((var4 & var3) | var2);
  return;
}

/**
 * Subroutine at address 0x000037BC
 */
void sub_037BC (int arg1, int arg2, int arg3)
{
  if (!(arg3 == 0x00000000))
  {
    var1 = *((int *) 0x0000C830);
    ((int *) arg3)[0] = ((var1 >> arg2) & 0x00000001);
  }
  var2 = *((int *) 0xBE24001C);
  var3 = *((int *) 0x0000C830);
  var4 = *((int *) 0x0000C840);
  var5 = var3 & (!(0x00000001 << arg2));
  *((int *) 0xBE24001C) = ((var2 & var4) | var5);
  *((int *) 0x0000C830) = var5;
  return;
}

/**
 * Subroutine at address 0x00003818
 */
void sub_03818 (int arg1, int arg2, int arg3)
{
  var1 = *((int *) 0x0000C830);
  var2 = var1 | (arg3 << arg2);
  *((int *) 0x0000C830) = var2;
  var3 = *((int *) 0x0000C840);
  var4 = *((int *) 0xBE24001C);
  *((int *) 0xBE24001C) = ((var4 & var3) | var2);
  return;
}

/**
 * Subroutine at address 0x00003854
 */
void sub_03854 (int arg1, int arg2)
{
  var1 = *((int *) 0xBE240020);
  return;
}

/**
 * Subroutine at address 0x0000386C
 */
void sub_0386C ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sub_00780 ();
  sub_00B58 ();
  var5 = 0x0000C848;
  var6 = 0xBE300000;
  var7 = 0x00000002;
  while (1) {
    var8 = ((int *) var6)[1];
    if ((var8 & 0x00000001) == 0x00000000)
    {
      ((char *) var5)[0] = 0x00000000;
    }
    else
    {
      ((char *) var5)[0] = 0x00000001;
    }
    var7 = var7 + 0xFFFFFFFF;
    var6 = var6 + 0x00000020;
    var5 = var5 + 0x00000001;
    if (var7 >= 0)
      continue;
    break;
  }
  sceSysEventForKernel_CD9E4BB5 (0x0000C684);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000038D8
 */
void sub_038D8 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sub_00780 ();
  sub_00B58 ();
  var5 = 0x0000C848;
  var6 = 0xBE300000;
  var7 = 0x00000002;
  while (1) {
    var8 = ((int *) var6)[1];
    if ((var8 & 0x00000001) == 0x00000000)
    {
      ((char *) var5)[0] = 0x00000000;
    }
    else
    {
      ((char *) var5)[0] = 0x00000001;
    }
    var7 = var7 + 0xFFFFFFFF;
    var6 = var6 + 0x00000020;
    var5 = var5 + 0x00000001;
    if (var7 >= 0)
      continue;
    break;
  }
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00003938
 */
void sub_03938 (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  if (arg1 == 0x00004004)
  {
    var3 = ((int *) arg3)[1];
    ra = ((int *) sp)[0];
    if (!(var3 == 0x00000002))
    {
      sub_00B64 ();
      sub_0078C ();
      var8 = 0x00000000;
      while (1) {
        var8 = var8 + 0x00000001;
        ((char *) (var8 + 0x0000C848))[0] = 0x00000000;
        if (((var8 < 0x00000003)) != 0x00000000)
          continue;
        break;
      }
      ra = ((int *) sp)[0];
    }
  }
  else
  {
    if (arg1 == 0x00010004)
    {
      sub_038D8 ();
      ra = ((int *) sp)[0];
    }
    else
    {
      ra = ((int *) sp)[0];
    }
  }
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000039C0
 */
void scePwm_driver_94552DD4 (int arg1, int arg2, int arg3, int arg4)
{
  var1 = 0x80000102;
  if (!(((arg1 < 0x00000003)) == 0x00000000))
  {
    var2 = (arg1 << 0x00000005) + 0xBE300000;
    while (1) {
      var3 = ((int *) var2)[0];
      if ((var3 & 0x00008000) != 0x00000000)
        continue;
      break;
    }
    var4 = ((unsigned char *) (arg1 + 0x0000C848))[0];
    if (var4 == 0x00000002)
    {
      var5 = ((int *) var2)[1];
      var1 = 0x80000021;
      if (!((var5 & 0x00000001) != 0x00000000))
      {
        var4 = 0x00000000;

      label8:
        ((char *) (arg1 + 0x0000C848))[0] = 0x00000001;
        var1 = var4;
        ((int *) var2)[0] = (arg2 & 0x0000003F);
        ((int *) var2)[4] = (arg3 & 0x0000FFFF);
        ((int *) var2)[5] = (arg4 & 0x0000FFFF);
        ((int *) var2)[2] = 0x00000001;
        ((int *) var2)[1] = 0x00000001;
      }
    }
    else
    goto label8;
  }
  return;
}

/**
 * Subroutine at address 0x00003A60
 */
void scePwm_driver_B99A9B50 (int arg1)
{
  var1 = arg1;
  var2 = arg1 + 0x0000C848;
  var3 = (var1 << 0x00000005) + 0xBE300000;
  var4 = 0x80000102;
  if (!(((var1 < 0x00000003)) == 0x00000000))
  {
    var5 = ((unsigned char *) var2)[0];
    var6 = var2;
    var4 = 0x00000000;
    if (var5 == 0x00000002)
    {
      var8 = ((int *) var3)[1];
      if (!((var8 & 0x00000001) != 0x00000000))
      {
        ((char *) var2)[0] = 0x00000000;
        var5 = 0x00000000;
      }
    }
    if (!(var5 == 0x00000000))
    {
      ((int *) var3)[1] = 0x00000000;
      var4 = var5;
      ((char *) var6)[0] = 0x00000002;
      var7 = ((int *) var3)[1];
      if ((var7 & 0x00000001) == 0x00000000)
      {
        ((char *) var6)[0] = 0x00000000;
      }
    }
  }
  return;
}

/**
 * Subroutine at address 0x00003AE8
 */
void scePwm_driver_14FB5CD9 (int arg1, int arg2, int arg3)
{
  var1 = 0x80000102;
  if (!(((arg1 < 0x00000003)) == 0x00000000))
  {
    var2 = ((unsigned char *) (arg1 + 0x0000C848))[0];
    var3 = (arg1 << 0x00000005) + 0xBE300000;
    var1 = 0x80000021;
    if (!(var2 == 0x00000002))
    {
      ((int *) var3)[4] = (arg2 & 0x0000FFFF);
      var1 = 0x00000000;
      ((int *) var3)[5] = (arg3 & 0x0000FFFF);
      ((int *) var3)[2] = 0x00000001;
    }
  }
  return;
}

/**
 * Subroutine at address 0x00003B48
 */
void scePwm_driver_36F98EBA (int arg1, int arg2, int arg3, int arg4)
{
  var1 = 0x80000102;
  if (!(((arg1 < 0x00000003)) == 0x00000000))
  {
    var2 = (arg1 << 0x00000005) + 0xBE300000;
    if (!(arg2 == 0x00000000))
    {
      var3 = ((int *) var2)[4];
      ((short *) arg2)[0] = var3;
    }
    if (!(arg3 == 0x00000000))
    {
      var4 = ((int *) var2)[5];
      ((short *) arg3)[0] = var4;
    }
    if (!(arg4 == 0x00000000))
    {
      var5 = ((int *) var2)[3];
      ((int *) arg4)[0] = var5;
    }
    var6 = arg1 + 0x0000C848;
    var7 = ((unsigned char *) var6)[0];
    if (var7 == 0x00000002)
    {
      var8 = ((int *) var2)[1];
      if ((var8 & 0x00000001) == 0x00000000)
      {
        ((char *) var6)[0] = 0x00000000;
      }
      var7 = 0x00000000;
    }
    var1 = var7;
  }
  return;
}

/**
 * Subroutine at address 0x00003BD0
 */
void scePwm_driver_D67982F3 (int arg1)
{
  if (!(((arg1 < 0x00000003)) == 0x00000000))
  {
    var1 = ((int *) ((arg1 << 0x00000005) + 0xBE300000))[2];
  }
  return;
}

/**
 * Subroutine at address 0x00003BFC
 */
void sub_03BFC ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sub_0386C ();
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00003C1C
 */
void sub_03C1C ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sceSysEventForKernel_D7D3FDCD (0x0000C684);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00003C40
 */
void scePwm_driver_12CCFDDD (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  scePwm_driver_36F98EBA (arg1, arg2, arg3, 0x00000000);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00003C5C
 */
void sub_03C5C (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  if (arg1 == 0x0000400F)
  {
    *((int *) 0x0000C854) = 0x00000001;

  label23:
  }
  else
  {
    if (((arg1 < 0x00004010)) == 0x00000000)
    {
      if (arg1 == 0x00010004)
      {
        sub_007B0 ();
        sub_00AF0 ();
        var10 = *((int *) 0x0000C864);
        var11 = *((int *) 0x0000C860);
        sceI2c_driver_62C7E1E4 (var11, var10);
      }
      else
      {
        if (!(arg1 != 0x00040000))
        {
          *((int *) 0x0000C854) = 0x00000000;
        }
      }
    }
    else
    {
      if (arg1 == 0x00000402)
      {
        var5 = *((int *) 0x0000C858);
      }
      else
      {
        if (!(arg1 == 0x00004004))
          goto label23;
        sub_00AFC ();
        sub_007BC ();
      }
    }
  }
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00003D24
 */
void sceI2c_driver_62C7E1E4 (int arg1, int arg2)
{
  *((int *) 0x0000C864) = arg2;
  *((int *) 0x0000C860) = arg1;
  return;
}

/**
 * Subroutine at address 0x00003D3C
 */
void sceI2c_driver_8CBD8CCF (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[1] = s1;
  var1 = arg3;
  ((int *) sp)[4] = s4;
  var2 = 0x80000104;
  var3 = arg1;
  ((int *) sp)[2] = s2;
  var4 = arg2;
  ((int *) sp)[5] = ra;
  ((int *) sp)[3] = s3;
  ((int *) sp)[0] = s0;
  if (!(((arg3 < 0x00000010)) == 0x00000000))
  {
    var5 = *((int *) 0x0000C854);
    if (var5 == 0x00000000)
    {
      var58 = *((int *) 0x0000C850);
      var61 = ThreadManForKernel_B011B11F (var58, 0x00000001, 0x00000000);
      var2 = var61;
      if (var61 >= 0)
      {

      label9:
        *((int *) 0x0000C858) = 0x00000001;
        var2 = 0x00000000;
      }
      else
      {
      }
    }
    else
    goto label9;
    if (!(var2 < 0))
    {
      var6 = *((int *) 0x0000C85C);
      if (var6 != 0x00000000)
      {
        var53 = ((int *) var6)[1];
        var56 var57 = (*var53) (var3, var4, var1, 0x0000C84C, arg5, arg6, arg7, arg8);
      }
      sub_04DC0 ();
      var9 = *((int *) 0xBE200008);
      if ((var9 & 0x00008000) != 0x00000000)
      {
        while (1) {
          ThreadManForKernel_CEADEB47 (0x00000064);
          var52 = *((int *) 0xBE200008);
          if ((var52 & 0x00008000) != 0x00000000)
            continue;
          break;
        }
      }
      *((int *) 0xBE200008) = var1;
      var10 = *((int *) 0xBE200008);
      if ((var10 & 0x00008000) != 0x00000000)
      {
        while (1) {
          ThreadManForKernel_CEADEB47 (0x00000064);
          var49 = *((int *) 0xBE200008);
          if ((var49 & 0x00008000) != 0x00000000)
            continue;
          break;
        }
      }
      *((int *) 0xBE20000C) = var3;
      var11 = 0x00000000;
      if (!(var1 <= 0))
      {
        var12 = var4 + 0x00000000;
        while (1) {
          var13 = ((unsigned char *) var12)[0];
          var11 = var11 + 0x00000001;
          *((int *) 0xBE20000C) = var13;
          var12 = var4 + var11;
          if (((var11 < var1)) != 0x00000000)
            continue;
          break;
        }
      }
      var14 = *((int *) 0xBE200004);
      if ((var14 & 0x00008000) != 0x00000000)
      {
        while (1) {
          ThreadManForKernel_CEADEB47 (0x00000064);
          var46 = *((int *) 0xBE200004);
          if ((var46 & 0x00008000) != 0x00000000)
            continue;
          break;
        }
      }
      *((int *) 0xBE200004) = 0x00000087;
      var15 = *((int *) 0xBE200004);
      if ((var15 & 0x00008000) != 0x00000000)
      {
        while (1) {
          ThreadManForKernel_CEADEB47 (0x00000064);
          var43 = *((int *) 0xBE200004);
          if ((var43 & 0x00008000) != 0x00000000)
            continue;
          break;
        }
      }
      sub_04D20 ();
      var18 = *((unsigned short *) 0x0000C868);
      var19 = *((int *) 0x0000C85C);
      var20 = var18 & 0x00000020;
      var21 = !(var20) ? 0x00000000 : 0x803F4900;
      if (var19 != 0x00000000)
      {
        var36 = ((int *) var19)[2];
        var39 var40 = (*var36) (var18);
      }
      *((int *) 0xBE20001C) = 0x00000000;
      var22 = *((int *) 0xBE20001C);
      if ((var22 & 0x00008000) != 0x00000000)
      {
        while (1) {
          ThreadManForKernel_CEADEB47 (0x00000064);
          var35 = *((int *) 0xBE20001C);
          if ((var35 & 0x00008000) != 0x00000000)
            continue;
          break;
        }
        var23 = *((int *) 0x0000C854);
      }
      else
      {
        var23 = *((int *) 0x0000C854);
      }
      if (var23 == 0x00000000)
      {
        var29 = *((int *) 0x0000C850);
        var32 = ThreadManForKernel_6B30100F (var29, 0x00000001);
        if (var32 >= 0)
        {
          *((int *) 0x0000C858) = 0x00000000;

        label61:
          var2 = var21;
        }
        else
        {
          var2 = var21;
        }
      }
      else
      {
        *((int *) 0x0000C858) = 0x00000000;
        goto label61;
      }
    }
  }
  ra = ((int *) sp)[5];
  var24 = ((int *) sp)[4];
  var25 = ((int *) sp)[3];
  var26 = ((int *) sp)[2];
  var27 = ((int *) sp)[1];
  var28 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00003FD4
 */
void sceI2c_driver_49B159DE (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[5] = s5;
  var1 = arg3 + 0xFFFFFFFF;
  ((int *) sp)[0] = s0;
  var2 = arg3;
  ((int *) sp)[3] = s3;
  var3 = 0x80000104;
  var4 = arg1;
  ((int *) sp)[1] = s1;
  var5 = arg2;
  ((int *) sp)[6] = ra;
  ((int *) sp)[4] = s4;
  ((int *) sp)[2] = s2;
  if (!(((var1 < 0x00000010)) == 0x00000000))
  {
    var6 = *((int *) 0x0000C854);
    if (var6 == 0x00000000)
    {
      var111 = *((int *) 0x0000C850);
      var114 = ThreadManForKernel_B011B11F (var111, 0x00000001, 0x00000000);
      var7 = var114;
      if (var114 >= 0)
      {

      label9:
        *((int *) 0x0000C858) = 0x00000001;
        var7 = 0x00000000;
      }
      else
      {
      }
    }
    else
    goto label9;
    var3 = var7;
    if (!(var7 < 0))
    {
      var8 = *((int *) 0x0000C85C);
      if (var8 != 0x00000000)
      {
        var106 = ((int *) var8)[3];
        var109 var110 = (*var106) (var4, var2, 0x0000C84C, arg4, arg5, arg6, arg7, arg8);
      }
      sub_04DC0 ();
      var11 = *((int *) 0xBE200008);
      if ((var11 & 0x00008000) != 0x00000000)
      {
        while (1) {
          ThreadManForKernel_CEADEB47 (0x00000064);
          var105 = *((int *) 0xBE200008);
          if ((var105 & 0x00008000) != 0x00000000)
            continue;
          break;
        }
      }
      *((int *) 0xBE200008) = 0x00000000;
      var12 = *((int *) 0xBE200008);
      var13 = var4 | 0x00000001;
      if ((var12 & 0x00008000) != 0x00000000)
      {
        while (1) {
          ThreadManForKernel_CEADEB47 (0x00000064);
          var102 = *((int *) 0xBE200008);
          var13 = var4 | 0x00000001;
          if ((var102 & 0x00008000) != 0x00000000)
            continue;
          break;
        }
      }
      *((int *) 0xBE20000C) = var13;
      var14 = *((int *) 0xBE200004);
      if ((var14 & 0x00008000) != 0x00000000)
      {
        while (1) {
          ThreadManForKernel_CEADEB47 (0x00000064);
          var99 = *((int *) 0xBE200004);
          if ((var99 & 0x00008000) != 0x00000000)
            continue;
          break;
        }
      }
      *((int *) 0xBE200004) = 0x00000085;
      var15 = *((int *) 0xBE200004);
      if ((var15 & 0x00008000) != 0x00000000)
      {
        while (1) {
          ThreadManForKernel_CEADEB47 (0x00000064);
          var96 = *((int *) 0xBE200004);
          if ((var96 & 0x00008000) != 0x00000000)
            continue;
          break;
        }
      }
      sub_04D20 ();
      var18 = *((unsigned short *) 0x0000C868);
      var19 = var18 & 0x00000020;
      if (var19 != 0x00000000)
      {
        var79 = *((int *) 0x0000C85C);
        if (var79 != 0x00000000)
        {
          var89 = ((int *) var79)[4];
          var92 var93 = (*var89) (var18, 0x00000000, 0x00000000);
        }
        *((int *) 0xBE20001C) = 0x00000000;
        var80 = *((int *) 0xBE20001C);
        if ((var80 & 0x00008000) != 0x00000000)
        {
          while (1) {
            ThreadManForKernel_CEADEB47 (0x00000064);
            var88 = *((int *) 0xBE20001C);
            if ((var88 & 0x00008000) != 0x00000000)
              continue;
            break;
          }
          var81 = *((int *) 0x0000C854);
        }
        else
        {
          var81 = *((int *) 0x0000C854);
        }
        if (var81 == 0x00000000)
        {
          var82 = *((int *) 0x0000C850);
          var85 = ThreadManForKernel_6B30100F (var82, 0x00000001);
          if (var85 >= 0)
          {
            *((int *) 0x0000C858) = 0x00000000;

          label61:
          }
          else
          {
          }
        }
        else
        {
          *((int *) 0x0000C858) = 0x00000000;
          goto label61;
        }
        var3 = 0x803F4900;
      }
      else
      {
        var20 = *((int *) 0xBE200008);
        if ((var20 & 0x00008000) != 0x00000000)
        {
          while (1) {
            ThreadManForKernel_CEADEB47 (0x00000064);
            var78 = *((int *) 0xBE200008);
            if ((var78 & 0x00008000) != 0x00000000)
              continue;
            break;
          }
        }
        *((int *) 0xBE200008) = var1;
        var21 = *((int *) 0xBE200008);
        if ((var21 & 0x00008000) != 0x00000000)
        {
          while (1) {
            ThreadManForKernel_CEADEB47 (0x00000064);
            var75 = *((int *) 0xBE200008);
            if ((var75 & 0x00008000) != 0x00000000)
              continue;
            break;
          }
        }
        var22 = *((int *) 0xBE200004);
        if ((var22 & 0x00008000) != 0x00000000)
        {
          while (1) {
            ThreadManForKernel_CEADEB47 (0x00000064);
            var72 = *((int *) 0xBE200004);
            if ((var72 & 0x00008000) != 0x00000000)
              continue;
            break;
          }
        }
        *((int *) 0xBE200004) = 0x0000008A;
        var23 = *((int *) 0xBE200004);
        if ((var23 & 0x00008000) != 0x00000000)
        {
          while (1) {
            ThreadManForKernel_CEADEB47 (0x00000064);
            var69 = *((int *) 0xBE200004);
            if ((var69 & 0x00008000) != 0x00000000)
              continue;
            break;
          }
        }
        sub_04D20 ();
        var26 = *((unsigned short *) 0x0000C868);
        var27 = var26 & 0x00000020;
        if (var27 != 0x00000000)
        {
          var52 = *((int *) 0x0000C85C);
          if (var52 != 0x00000000)
          {
            var62 = ((int *) var52)[4];
            var65 var66 = (*var62) (var26, 0x00000000, 0x00000001);
          }
          *((int *) 0xBE20001C) = 0x00000000;
          var53 = *((int *) 0xBE20001C);
          if ((var53 & 0x00008000) != 0x00000000)
          {
            while (1) {
              ThreadManForKernel_CEADEB47 (0x00000064);
              var61 = *((int *) 0xBE20001C);
              if ((var61 & 0x00008000) != 0x00000000)
                continue;
              break;
            }
            var54 = *((int *) 0x0000C854);
          }
          else
          {
            var54 = *((int *) 0x0000C854);
          }
          if (var54 == 0x00000000)
          {
            var55 = *((int *) 0x0000C850);
            var58 = ThreadManForKernel_6B30100F (var55, 0x00000001);
            if (var58 >= 0)
            {
              *((int *) 0x0000C858) = 0x00000000;

            label106:
            }
            else
            {
            }
          }
          else
          {
            *((int *) 0x0000C858) = 0x00000000;
            goto label106;
          }
          var3 = 0x803F4901;
        }
        else
        {
          var28 = 0x00000000;
          if (!(var2 <= 0))
          {
            while (1) {
              var29 = *((int *) 0xBE20000C);
              var28 = var28 + 0x00000001;
              ((char *) (var5 + var28))[0] = var29;
              if (((var28 < var2)) != 0x00000000)
                continue;
              break;
            }
          }
          var30 = *((int *) 0x0000C85C);
          if (var30 != 0x00000000)
          {
            var46 = *((unsigned short *) 0x0000C868);
            var47 = ((int *) var30)[4];
            var50 var51 = (*var47) (var46, var5, var2);
          }
          *((int *) 0xBE20001C) = 0x00000000;
          var31 = *((int *) 0xBE20001C);
          if ((var31 & 0x00008000) != 0x00000000)
          {
            while (1) {
              ThreadManForKernel_CEADEB47 (0x00000064);
              var45 = *((int *) 0xBE20001C);
              if ((var45 & 0x00008000) != 0x00000000)
                continue;
              break;
            }
            var32 = *((int *) 0x0000C854);
          }
          else
          {
            var32 = *((int *) 0x0000C854);
          }
          if (var32 == 0x00000000)
          {
            var39 = *((int *) 0x0000C850);
            var42 = ThreadManForKernel_6B30100F (var39, 0x00000001);
            if (var42 >= 0)
            {
              *((int *) 0x0000C858) = 0x00000000;

            label130:
              var3 = var7;
            }
            else
            {
              var3 = var7;
            }
          }
          else
          {
            *((int *) 0x0000C858) = 0x00000000;
            goto label130;
          }
        }
      }
    }
  }
  ra = ((int *) sp)[6];
  var33 = ((int *) sp)[5];
  var34 = ((int *) sp)[4];
  var35 = ((int *) sp)[3];
  var36 = ((int *) sp)[2];
  var37 = ((int *) sp)[1];
  var38 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x000044A8
 */
void sceI2c_driver_47BDEAAA (int arg1, int arg2, int arg3, int arg4, int arg5, int arg6)
{
  sp = sp + 0xFFFFFFD0;
  ((int *) sp)[0] = s0;
  var1 = arg3;
  ((int *) sp)[1] = s1;
  var2 = arg6;
  var3 = (var2 < 0x00000001);
  var4 = (((arg3 + 0xFFFFFFFF) < 0x0000000F)) ^ 0x00000001;
  ((int *) sp)[7] = s7;
  var5 = arg4;
  ((int *) sp)[5] = s5;
  var6 = arg5;
  ((int *) sp)[3] = s3;
  var7 = arg1;
  ((int *) sp)[2] = s2;
  var8 = arg2;
  ((int *) sp)[8] = ra;
  ((int *) sp)[6] = s6;
  ((int *) sp)[4] = s4;
  if ((var4 | var3) != 0x00000000)
  {

  label169:
  }
  else
  {
    if (!(((var2 < 0x00000011)) != 0x00000000))
      goto label169;
    var17 = *((int *) 0x0000C854);
    if (var17 == 0x00000000)
    {
      var148 = *((int *) 0x0000C850);
      var151 = ThreadManForKernel_B011B11F (var148, 0x00000001, 0x00000000);
      var18 = var151;
      if (var151 >= 0)
      {

      label10:
        *((int *) 0x0000C858) = 0x00000001;
        var18 = 0x00000000;
      }
      else
      {
      }
    }
    else
    goto label10;
    if (!(var18 < 0))
    {
      var19 = *((int *) 0x0000C85C);
      if (var19 != 0x00000000)
      {
        var143 = ((int *) var19)[5];
        var146 var147 = (*var143) (var7, var8, var1, var5, var2, var4, var3, 0x00000001);
      }
      sub_04DC0 ();
      var22 = *((int *) 0xBE200008);
      if ((var22 & 0x00008000) != 0x00000000)
      {
        while (1) {
          ThreadManForKernel_CEADEB47 (0x00000064);
          var142 = *((int *) 0xBE200008);
          if ((var142 & 0x00008000) != 0x00000000)
            continue;
          break;
        }
      }
      *((int *) 0xBE200008) = var1;
      var23 = *((int *) 0xBE200008);
      if ((var23 & 0x00008000) != 0x00000000)
      {
        while (1) {
          ThreadManForKernel_CEADEB47 (0x00000064);
          var139 = *((int *) 0xBE200008);
          if ((var139 & 0x00008000) != 0x00000000)
            continue;
          break;
        }
      }
      *((int *) 0xBE20000C) = var7;
      var24 = 0x00000000;
      if (!(var1 <= 0))
      {
        var25 = var8 + 0x00000000;
        while (1) {
          var26 = ((unsigned char *) var25)[0];
          var24 = var24 + 0x00000001;
          *((int *) 0xBE20000C) = var26;
          var25 = var8 + var24;
          if (((var24 < var1)) != 0x00000000)
            continue;
          break;
        }
      }
      var27 = *((int *) 0xBE200004);
      if ((var27 & 0x00008000) != 0x00000000)
      {
        while (1) {
          ThreadManForKernel_CEADEB47 (0x00000064);
          var136 = *((int *) 0xBE200004);
          if ((var136 & 0x00008000) != 0x00000000)
            continue;
          break;
        }
      }
      *((int *) 0xBE200004) = 0x00000085;
      var28 = *((int *) 0xBE200004);
      if ((var28 & 0x00008000) != 0x00000000)
      {
        while (1) {
          ThreadManForKernel_CEADEB47 (0x00000064);
          var133 = *((int *) 0xBE200004);
          if ((var133 & 0x00008000) != 0x00000000)
            continue;
          break;
        }
      }
      sub_04D20 ();
      var31 = *((unsigned short *) 0x0000C868);
      if ((var31 & 0x00000020) != 0x00000000)
      {
        var121 = *((int *) 0x0000C85C);
        if (var121 != 0x00000000)
        {
          var126 = ((int *) var121)[6];
          var129 var130 = (*var126) (var31, 0x00000000, 0x00000000);
        }
        *((int *) 0xBE20001C) = 0x00000000;
        var122 = *((int *) 0xBE20001C);
        if ((var122 & 0x00008000) == 0x00000000)
        {

        label90:
          var96 = *((int *) 0x0000C854);
        }
        else
        {
          while (1) {
            ThreadManForKernel_CEADEB47 (0x00000064);
            var125 = *((int *) 0xBE20001C);
            if ((var125 & 0x00008000) != 0x00000000)
              continue;
            break;
          }
          var96 = *((int *) 0x0000C854);
        }

      label91:
        if (var96 == 0x00000000)
        {
          var97 = *((int *) 0x0000C850);
          var100 = ThreadManForKernel_6B30100F (var97, 0x00000001);
          if (var100 >= 0)
          {
            *((int *) 0x0000C858) = 0x00000000;

          label99:
          }
          else
          {
          }
        }
        else
        {
          *((int *) 0x0000C858) = 0x00000000;
          goto label99;
        }
      }
      else
      {
        var32 = *((int *) 0xBE200008);
        if ((var32 & 0x00008000) != 0x00000000)
        {
          while (1) {
            ThreadManForKernel_CEADEB47 (0x00000064);
            var120 = *((int *) 0xBE200008);
            if ((var120 & 0x00008000) != 0x00000000)
              continue;
            break;
          }
        }
        *((int *) 0xBE200008) = 0x00000000;
        var33 = *((int *) 0xBE200008);
        var34 = var5 | 0x00000001;
        if ((var33 & 0x00008000) != 0x00000000)
        {
          while (1) {
            ThreadManForKernel_CEADEB47 (0x00000064);
            var117 = *((int *) 0xBE200008);
            var34 = var5 | 0x00000001;
            if ((var117 & 0x00008000) != 0x00000000)
              continue;
            break;
          }
        }
        *((int *) 0xBE20000C) = var34;
        var35 = *((int *) 0xBE200004);
        if ((var35 & 0x00008000) != 0x00000000)
        {
          while (1) {
            ThreadManForKernel_CEADEB47 (0x00000064);
            var114 = *((int *) 0xBE200004);
            if ((var114 & 0x00008000) != 0x00000000)
              continue;
            break;
          }
        }
        *((int *) 0xBE200004) = 0x00000085;
        var36 = *((int *) 0xBE200004);
        if ((var36 & 0x00008000) != 0x00000000)
        {
          while (1) {
            ThreadManForKernel_CEADEB47 (0x00000064);
            var111 = *((int *) 0xBE200004);
            if ((var111 & 0x00008000) != 0x00000000)
              continue;
            break;
          }
        }
        sub_04D20 ();
        var39 = *((unsigned short *) 0x0000C868);
        if ((var39 & 0x00000020) != 0x00000000)
        {
          var94 = *((int *) 0x0000C85C);
          if (var94 != 0x00000000)
          {
            var104 = ((int *) var94)[6];
            var107 var108 = (*var104) (var39, 0x00000000, 0x00000001);
          }
          *((int *) 0xBE20001C) = 0x00000000;
          var95 = *((int *) 0xBE20001C);
          if (!((var95 & 0x00008000) != 0x00000000))
            goto label90;
          while (1) {
            ThreadManForKernel_CEADEB47 (0x00000064);
            var103 = *((int *) 0xBE20001C);
            if ((var103 & 0x00008000) != 0x00000000)
              continue;
            break;
          }
          var96 = *((int *) 0x0000C854);
          goto label91;
        }
        else
        {
          var40 = *((int *) 0xBE200008);
          if ((var40 & 0x00008000) != 0x00000000)
          {
            while (1) {
              ThreadManForKernel_CEADEB47 (0x00000064);
              var93 = *((int *) 0xBE200008);
              if ((var93 & 0x00008000) != 0x00000000)
                continue;
              break;
            }
          }
          *((int *) 0xBE200008) = (var2 + 0xFFFFFFFF);
          var41 = *((int *) 0xBE200008);
          if ((var41 & 0x00008000) != 0x00000000)
          {
            while (1) {
              ThreadManForKernel_CEADEB47 (0x00000064);
              var90 = *((int *) 0xBE200008);
              if ((var90 & 0x00008000) != 0x00000000)
                continue;
              break;
            }
          }
          var42 = *((int *) 0xBE200004);
          if ((var42 & 0x00008000) != 0x00000000)
          {
            while (1) {
              ThreadManForKernel_CEADEB47 (0x00000064);
              var87 = *((int *) 0xBE200004);
              if ((var87 & 0x00008000) != 0x00000000)
                continue;
              break;
            }
          }
          *((int *) 0xBE200004) = 0x0000008A;
          var43 = *((int *) 0xBE200004);
          if ((var43 & 0x00008000) != 0x00000000)
          {
            while (1) {
              ThreadManForKernel_CEADEB47 (0x00000064);
              var84 = *((int *) 0xBE200004);
              if ((var84 & 0x00008000) != 0x00000000)
                continue;
              break;
            }
          }
          sub_04D20 ();
          var46 = *((unsigned short *) 0x0000C868);
          if ((var46 & 0x00000020) != 0x00000000)
          {
            var67 = *((int *) 0x0000C85C);
            if (var67 != 0x00000000)
            {
              var77 = ((int *) var67)[6];
              var80 var81 = (*var77) (var46, 0x00000000, 0x00000002);
            }
            *((int *) 0xBE20001C) = 0x00000000;
            var68 = *((int *) 0xBE20001C);
            if ((var68 & 0x00008000) != 0x00000000)
            {
              while (1) {
                ThreadManForKernel_CEADEB47 (0x00000064);
                var76 = *((int *) 0xBE20001C);
                if ((var76 & 0x00008000) != 0x00000000)
                  continue;
                break;
              }
              var69 = *((int *) 0x0000C854);
            }
            else
            {
              var69 = *((int *) 0x0000C854);
            }
            if (var69 == 0x00000000)
            {
              var70 = *((int *) 0x0000C850);
              var73 = ThreadManForKernel_6B30100F (var70, 0x00000001);
              if (var73 >= 0)
              {
                *((int *) 0x0000C858) = 0x00000000;

              label144:
              }
              else
              {
              }
            }
            else
            {
              *((int *) 0x0000C858) = 0x00000000;
              goto label144;
            }
          }
          else
          {
            var47 = 0x00000000;
            if (!(var2 <= 0))
            {
              while (1) {
                var48 = *((int *) 0xBE20000C);
                var49 = var6 + var47;
                var47 = var47 + 0x00000001;
                var50 = (var47 < var2);
                ((char *) var49)[0] = var48;
                if (var50 != 0x00000000)
                  continue;
                break;
              }
            }
            var51 = *((int *) 0x0000C85C);
            if (var51 != 0x00000000)
            {
              var61 = *((unsigned short *) 0x0000C868);
              var62 = ((int *) var51)[6];
              var65 var66 = (*var62) (var61, var6, var2);
            }
            *((int *) 0xBE20001C) = 0x00000000;
            var52 = *((int *) 0xBE20001C);
            if ((var52 & 0x00008000) != 0x00000000)
            {
              while (1) {
                ThreadManForKernel_CEADEB47 (0x00000064);
                var60 = *((int *) 0xBE20001C);
                if ((var60 & 0x00008000) != 0x00000000)
                  continue;
                break;
              }
              var53 = *((int *) 0x0000C854);
            }
            else
            {
              var53 = *((int *) 0x0000C854);
            }
            if (var53 == 0x00000000)
            {
              var54 = *((int *) 0x0000C850);
              var57 = ThreadManForKernel_6B30100F (var54, 0x00000001);
              if (var57 >= 0)
              {
                *((int *) 0x0000C858) = 0x00000000;

              label168:
              }
              else
              {
              }
            }
            else
            {
              *((int *) 0x0000C858) = 0x00000000;
              goto label168;
            }
          }
        }
      }
    }
  }
  ra = ((int *) sp)[8];
  var9 = ((int *) sp)[7];
  var10 = ((int *) sp)[6];
  var11 = ((int *) sp)[5];
  var12 = ((int *) sp)[4];
  var13 = ((int *) sp)[3];
  var14 = ((int *) sp)[2];
  var15 = ((int *) sp)[1];
  var16 = ((int *) sp)[0];
  sp = sp + 0x00000030;
  return;
}

/**
 * Subroutine at address 0x00004B50
 */
void sub_04B50 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[3] = ra;
  ((int *) sp)[0] = s0;
  *((int *) 0x0000C84C) = 0x00000000;
  *((int *) 0x0000C850) = 0x00000000;
  *((int *) 0x0000C854) = 0x00000000;
  *((int *) 0x0000C858) = 0x00000000;
  *((int *) 0x0000C85C) = 0x00000000;
  *((int *) 0x0000C860) = 0x00000000;
  *((int *) 0x0000C864) = 0x00000000;
  *((int *) 0x0000C868) = 0x00000000;
  sub_007B0 ();
  sub_00AF0 ();
  sceI2c_driver_62C7E1E4 (0x00000009, 0x00000009);
  var9 = ThreadManForKernel_B7D098C6 (0x0000C0D4, 0x00000001, 0x00000000, 0x00000000);
  *((int *) 0x0000C850) = var9;
  var12 = ThreadManForKernel_55C20A00 (0x0000C0D4, 0x00000001, 0x00000000, 0x00000000);
  *((int *) 0x0000C84C) = var12;
  InterruptManagerForKernel_58DD8978 (0x0000000C, 0x00000002, 0x00004CC8, 0x00000000, 0x00000000);
  sceSysEventForKernel_CD9E4BB5 (0x0000C6C4);
  ra = ((int *) sp)[3];
  var17 = ((int *) sp)[2];
  var18 = ((int *) sp)[1];
  var19 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00004C20
 */
void sub_04C20 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = ra;
  ((int *) sp)[0] = s0;
  sceSysEventForKernel_D7D3FDCD (0x0000C6C4);
  InterruptManagerForKernel_F987B1F0 (0x0000000C);
  var5 = *((int *) 0x0000C850);
  ThreadManForKernel_F8170FBE (var5);
  var8 = *((int *) 0x0000C84C);
  ThreadManForKernel_EF9E4C70 (var8);
  ra = ((int *) sp)[1];
  var11 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00004C6C
 */
void sceI2c_driver_DBE12CED (int arg1)
{
  *((int *) 0x0000C85C) = arg1;
  return;
}

/**
 * Subroutine at address 0x00004C7C
 */
void sceI2c_driver_4020DC7E (int arg1)
{
  *((int *) 0x0000C854) = arg1;
  return;
}

/**
 * Subroutine at address 0x00004C8C
 */
void sceI2c_driver_D35FC17D ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  *((int *) 0xBE200020) = 0x00000001;
  ((int *) sp)[1] = ra;
  ThreadManForKernel_CEADEB47 (0x00000064);
  *((int *) 0xBE200020) = 0x00000000;
  ra = ((int *) sp)[1];
  var3 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00004CC8
 */
void sub_04CC8 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = ra;
  ((int *) sp)[0] = s0;
  *((int *) 0xBE200028) = 0x00000001;
  var1 = *((int *) 0xBE200000);
  *((short *) 0x0000C868) = var1;
  InterruptManagerForKernel_D774BA45 (0x0000000C);
  var4 = *((int *) 0x0000C84C);
  ThreadManForKernel_1FB15A32 (var4, 0x00000001);
  ra = ((int *) sp)[1];
  var7 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00004D20
 */
void sub_04D20 ()
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[4] = s0;
  var1 = *((int *) 0x0000C854);
  ((int *) sp)[5] = ra;
  if (var1 == 0x00000000)
  {
    InterruptManagerForKernel_4D6E7305 (0x0000000C);
    var8 = *((int *) 0x0000C84C);
    var9 = sp;
    var12 = ThreadManForKernel_402FCF22 (var8, 0x00000001, 0x00000011, var9, 0x00000000);
    InterruptManagerForKernel_D774BA45 (0x0000000C);
    ra = ((int *) sp)[5];
  }
  else
  {
    while (1) {
      var2 = *((int *) 0xBE200028);
      if ((var2 & 0x00000001) == 0x00000000)
        continue;
      break;
    }
    *((int *) 0xBE200028) = 0x00000001;
    while (1) {
      var3 = *((int *) 0xBE200028);
      if ((var3 & 0x00008000) != 0x00000000)
        continue;
      break;
    }
    var4 = *((int *) 0xBE200000);
    *((short *) 0x0000C868) = var4;
    ra = ((int *) sp)[5];
  }
  var5 = ((int *) sp)[4];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00004DC0
 */
void sub_04DC0 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[2] = ra;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  *((int *) 0xBE20001C) = 0x00000001;
  var1 = *((int *) 0xBE20001C);
  if ((var1 & 0x00008000) != 0x00000000)
  {
    while (1) {
      ThreadManForKernel_CEADEB47 (0x00000064);
      var26 = *((int *) 0xBE20001C);
      if ((var26 & 0x00008000) != 0x00000000)
        continue;
      break;
    }
  }
  *((int *) 0xBE20002C) = 0x00000001;
  var2 = *((int *) 0x0000C860);
  var3 = *((int *) 0xBE200010);
  if (var3 == var2)
  {

  label18:
    var6 = *((int *) 0x0000C864);
  }
  else
  {
    var4 = *((int *) 0xBE200010);
    if ((var4 & 0x00008000) != 0x00000000)
    {
      while (1) {
        ThreadManForKernel_CEADEB47 (0x00000064);
        var23 = *((int *) 0xBE200010);
        if ((var23 & 0x00008000) != 0x00000000)
          continue;
        break;
      }
    }
    *((int *) 0xBE200010) = var2;
    var5 = *((int *) 0xBE200010);
    if (!((var5 & 0x00008000) != 0x00000000))
      goto label18;
    while (1) {
      ThreadManForKernel_CEADEB47 (0x00000064);
      var20 = *((int *) 0xBE200010);
      if ((var20 & 0x00008000) != 0x00000000)
        continue;
      break;
    }
    var6 = *((int *) 0x0000C864);
  }
  var7 = *((int *) 0xBE200014);
  ra = ((int *) sp)[2];
  if (var7 == var6)
  {

  label30:
    var10 = ((int *) sp)[1];
  }
  else
  {
    var8 = *((int *) 0xBE200014);
    if ((var8 & 0x00008000) != 0x00000000)
    {
      while (1) {
        ThreadManForKernel_CEADEB47 (0x00000064);
        var17 = *((int *) 0xBE200014);
        if ((var17 & 0x00008000) != 0x00000000)
          continue;
        break;
      }
    }
    *((int *) 0xBE200014) = var6;
    var9 = *((int *) 0xBE200014);
    ra = ((int *) sp)[2];
    if (!((var9 & 0x00008000) != 0x00000000))
      goto label30;
    while (1) {
      ThreadManForKernel_CEADEB47 (0x00000064);
      var14 = *((int *) 0xBE200014);
      ra = ((int *) sp)[2];
      if ((var14 & 0x00008000) != 0x00000000)
        continue;
      break;
    }
    var10 = ((int *) sp)[1];
  }
  var11 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00004F50
 */
void sub_04F50 (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = ra;
  ((int *) sp)[0] = s0;
  if (arg1 == 0x00004004)
  {
    var18 = ((int *) arg3)[1];
    if (!(var18 == 0x00000002))
    {
      sub_059BC ();
    }
    sub_06138 ();
    sub_06808 ();
    sub_06BD4 ();
    sub_06D5C ();

  label36:
    ra = ((int *) sp)[1];
  }
  else
  {
    if (((arg1 < 0x00004005)) == 0x00000000)
    {
      if (arg1 != 0x00010004)
      {
      }
      else
      {
        var4 = ((int *) arg3)[1];
        var5 = ((int *) var4)[1];
        sub_00280 ();
        sub_054B8 ((((var5 ^ 0x80000000) < 0x00000001)));
        sub_0614C ();
        sub_06810 ();
        sub_06BDC ();
        sub_075E8 ();
      }
      goto label36;
    }
    else
    {
      if (arg1 == 0x00000402)
      {
        sub_0530C ();
        ra = ((int *) sp)[1];
      }
      else
      {
        goto label36;
      }
    }
  }
  var1 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00005034
 */
int sub_05034 (int arg1)
{
  var1 = 0x00000000;
  if (arg1 == 0x00000000)
  {

  label6:
  }
  else
  {
    var1 = 0x80000102;
    if (((arg1 < 0x0000000A)) == 0x00000000)
      goto label6;
    var2 = (arg1 + (arg1 >> 0x0000001F)) >> 0x00000001;
    if ((arg1 & 0x00000001) != 0x00000000)
    {
      var4 = *((int *) 0xBC800018);
      var1 = (var4 >> var2) & 0x00000001;
      goto label6;
    }
    else
    {
      var3 = *((int *) 0xBC800014);
      var1 = (var3 >> var2) & 0x00000001;
    }
  }
  return var1;
}

/**
 * Subroutine at address 0x0000508C
 */
void sub_0508C (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var1 = arg1;
  ((int *) sp)[1] = ra;
  if (!(arg1 == 0x00000000))
  {
    if (!(((arg1 < 0x0000000A)) == 0x00000000))
    {
      var4 = InterruptManagerForKernel_092968F4 ();
      var5 = (var1 + (var1 >> 0x0000001F)) >> 0x00000001;
      if ((var1 & 0x00000001) != 0x00000000)
      {
        var11 = *((int *) 0xBC80000C);
        var7 = (var11 >> var5) & 0x00000001;
        *((int *) 0xBC800010) = (var7 << var5);
      }
      else
      {
        var6 = *((int *) 0xBC800004);
        var7 = (var6 >> var5) & 0x00000001;
        *((int *) 0xBC800008) = (var7 << var5);
      }
      InterruptManagerForKernel_3B84732D (var4);
    }
  }
  ra = ((int *) sp)[1];
  var10 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x0000512C
 */
void sub_0512C (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[2] = s2;
  ((int *) sp)[5] = ra;
  var1 = *((unsigned short *) 0x0000E03C);
  ((int *) sp)[4] = s4;
  var2 = arg1;
  ((int *) sp)[3] = s3;
  var3 = arg3;
  ((int *) sp)[1] = s1;
  var4 = 0x00000000;
  ((int *) sp)[0] = s0;
  var5 = 0x00000000;
  while (1) {
    var6 = 0x00000001 << var4;
    if (!(var5 == 0x00000000))
    {
      var7 = *((int *) 0xBC800004);
      if (!((var7 & var6) == 0x00000000))
      {
        *((int *) 0xBC800008) = var6;
        if ((var1 & (0x00000001 << var5)) != 0x00000000)
        {
          InterruptManagerForKernel_0C5F7AE3 (var2, var5, var5, var3);
        }
      }
    }
    var8 = *((int *) 0xBC80000C);
    var9 = var5 + 0x00000001;
    var10 = 0x00000001 << var4;
    var5 = var5 + 0x00000002;
    var4 = var4 + 0x00000001;
    if ((var8 & var10) == 0x00000000)
    {

    label14:
      var11 = (var5 < 0x0000000A);
    }
    else
    {
      *((int *) 0xBC800010) = var10;
      if (!((var1 & (0x00000001 << var9)) != 0x00000000))
        goto label14;
      InterruptManagerForKernel_0C5F7AE3 (var2, var9, var9, var3);
      var11 = (var5 < 0x0000000A);
    }
    if (!(var11 != 0x00000000))
      break;
    continue;
  }
  ra = ((int *) sp)[5];
  var12 = ((int *) sp)[4];
  var13 = ((int *) sp)[3];
  var14 = ((int *) sp)[2];
  var15 = ((int *) sp)[1];
  var16 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00005234
 */
void sub_05234 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sub_00280 ();
  *((short *) 0x0000E03C) = 0x00000000;
  InterruptManagerForKernel_58DD8978 (0x00000015, 0x00000002, 0x0000512C, 0x00000000, 0x0000C2A8);
  InterruptManagerForKernel_4D6E7305 (0x00000015);
  sub_053B4 ();
  sub_05FB8 ();
  sub_066E4 ();
  sub_06AB0 ();
  sub_074A0 ();
  sceSysEventForKernel_CD9E4BB5 (0x0000C704);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000052B8
 */
void sub_052B8 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sceSysEventForKernel_D7D3FDCD (0x0000C704);
  sub_0756C ();
  sub_06B5C ();
  sub_06790 ();
  sub_060C0 ();
  sub_05964 ();
  InterruptManagerForKernel_F987B1F0 (0x00000015);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x0000530C
 */
void sub_0530C ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = sub_059B4 ();
  ra = ((int *) sp)[0];
  if (!(var3 < 0))
  {
    var6 = sub_06120 ();
    ra = ((int *) sp)[0];
    if (!(var6 < 0))
    {
      var9 = sub_067F0 ();
      ra = ((int *) sp)[0];
      if (!(var9 < 0))
      {
        var12 = sub_06BBC ();
        ra = ((int *) sp)[0];
        if (!(var12 < 0))
        {
          var15 = sub_075E0 ();
          ra = ((int *) sp)[0];
        }
      }
    }
  }
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00005370
 */
void sub_05370 (int arg1, int arg2)
{
  var1 = *((unsigned short *) 0x0000E03C);
  *((short *) 0x0000E03C) = (var1 | (0x00000001 << arg2));
  return;
}

/**
 * Subroutine at address 0x00005390
 */
void sub_05390 (int arg1, int arg2)
{
  var1 = *((unsigned short *) 0x0000E03C);
  *((short *) 0x0000E03C) = (var1 & (!(0x00000001 << arg2)));
  return;
}

/**
 * Subroutine at address 0x000053B4
 */
void sub_053B4 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = ra;
  ((int *) sp)[0] = s0;
  SysclibForKernel_10F3BB61 (0x0000C8C0, 0x00000000, 0x00001000);
  var5 = InterruptManagerForKernel_092968F4 ();
  var6 = *((int *) 0xBC800110);
  var7 = *((unsigned short *) 0x0000E03E);
  var8 = (var7 & 0xFFFFFFFE) | (0x00000000 & 0x00000001);
  var9 = 0x00000000;
  *((int *) 0x0000C86C) = 0x00000000;
  *((int *) 0x0000C870) = 0xFFFFFFFF;
  *((short *) 0x0000E03E) = var8;
  if (!((var6 & 0x00000001) == 0x00000000))
  {
    var10 = *((int *) 0xBC80010C);
    *((short *) 0x0000E03E) = (var8 | 0x00000001);
    var11 = *((int *) 0xBC800108);
    var12 = *((int *) 0xBC800104);
    *((int *) 0x0000C87C) = var10;
    *((int *) 0x0000C880) = var12;
    *((int *) 0x0000C878) = var11;
    if (!(var10 == 0x00000000))
    {
      var9 = *((int *) 0xBC800100);
    }
  }
  sceDmacplus_driver_A3AA8D00 (var9);
  InterruptManagerForKernel_FFA8B183 (0x00000015, 0x00000001, 0x00005A40, 0x00000000);
  InterruptManagerForKernel_FB8E22EC (0x00000015, 0x00000001);
  var19 = *((int *) 0xBC800110);
  *((int *) 0xBC800110) = (var19 | 0x00000002);
  InterruptManagerForKernel_3B84732D (var5);
  sceDmacplus_driver_ED849260 ();
  ra = ((int *) sp)[1];
  var24 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000054B8
 */
void sub_054B8 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  if (arg1 != 0x00000000)
  {
    *((int *) 0x0000C870) = 0x00000000;
    sceDmacplus_driver_A3AA8D00 (0x00000000);
    ra = ((int *) sp)[0];

  label12:
  }
  else
  {
    var1 = *((int *) 0x0000C87C);
    var2 = *((int *) 0x0000C878);
    var3 = *((int *) 0x0000C880);
    var4 = *((int *) 0x0000C874);
    *((int *) 0xBC800110) = 0x00000002;
    *((int *) 0xBC800108) = var2;
    *((int *) 0xBC80010C) = var1;
    *((int *) 0xBC800104) = var3;
    if (var4 != 0x00000000)
    {
      *((int *) 0xBC800100) = ((var4 >> 0) & 0x1FFFFFFF);
      *((int *) 0xBC80010C) = var1;
      var5 = *((int *) 0x0000C86C);
    }
    else
    {
      *((int *) 0xBC800100) = ((0x0000C8C0 >> 0) & 0x1FFFFFFF);
      *((int *) 0xBC80010C) = 0x00000000;
      var5 = *((int *) 0x0000C86C);
    }
    ra = ((int *) sp)[0];
    if (var5 != 0x00000000)
      goto label12;
    var6 = *((unsigned short *) 0x0000E03E);
    if (!((var6 & 0x00000001) == 0x00000000))
    {
      var7 = *((int *) 0xBC800110);
      *((int *) 0xBC800110) = (var7 | 0x00000001);
      ra = ((int *) sp)[0];
      goto label12;
    }
  }
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x0000559C
 */
void sceDmacplus_driver_A3AA8D00 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var1 = arg1;
  ((int *) sp)[1] = ra;
  if (arg1 == 0x00000000)
  {

  label12:
    var7 = InterruptManagerForKernel_092968F4 ();
    if (var1 == 0x00000000)
    {
      var18 = *((int *) 0x0000C870);
      if (var18 == 0x00000001)
      {
        var11 = *((int *) 0x0000C86C);
      }
      else
      {
        var17 = *((int *) 0xBC800110);
        *((int *) 0x0000C870) = 0x00000001;
        *((int *) 0xBC800110) = ((var17 & 0xFFFFFFFE) | (0x00000000 & 0x00000001));
        *((int *) 0xBC800100) = ((0x0000C8C0 >> 0) & 0x1FFFFFFF);

      label23:
        *((int *) 0xBC80010C) = 0x00000000;
        *((int *) 0xBC800110) = var17;
        var11 = *((int *) 0x0000C86C);
      }
    }
    else
    {
      if (((var1 >> 14) & 0x00007FFF) == 0x00000004)
      {
        if (((0x00000035 >> ((var1 >> 29) & 0x00000007)) & 0x00000001) == 0x00000000)
        {

        label25:
          var8 = *((int *) 0x0000C870);
          if (var8 == 0x00000000)
          {
            *((int *) 0xBC800100) = ((var1 >> 0) & 0x1FFFFFFF);
            var11 = *((int *) 0x0000C86C);
          }
          else
          {
            var9 = *((int *) 0xBC800110);
            var10 = *((int *) 0x0000C87C);
            *((int *) 0xBC800110) = ((var9 & 0xFFFFFFFE) | (0x00000000 & 0x00000001));
            *((int *) 0xBC800100) = ((var1 >> 0) & 0x1FFFFFFF);
            *((int *) 0xBC80010C) = var10;
            *((int *) 0xBC800110) = var9;
            *((int *) 0x0000C870) = 0x00000000;
            var11 = *((int *) 0x0000C86C);
          }
        }
        else
        {
          var16 = *((int *) 0x0000C870);
          if (var16 == 0x00000002)
          {
            var11 = *((int *) 0x0000C86C);
          }
          else
          {
            var17 = *((int *) 0xBC800110);
            *((int *) 0x0000C870) = 0x00000002;
            *((int *) 0xBC800110) = ((var17 & 0xFFFFFFFE) | (0x00000000 & 0x00000001));
            *((int *) 0xBC800100) = ((var1 >> 0) & 0x1FFFFFFF);
            goto label23;
          }
        }
      }
      else
      {
        goto label25;
      }
    }
    *((int *) 0x0000C874) = var1;
    if (!(var11 == 0x00000000))
    {
      var12 = *((unsigned short *) 0x0000E03E);
      if (!((var12 & 0x00000001) == 0x00000000))
      {
        var13 = *((int *) 0xBC800110);
        *((int *) 0xBC800110) = (var13 | 0x00000001);
      }
    }
    InterruptManagerForKernel_3B84732D (var7);
    var2 = 0x00000000;
  }
  else
  {
    var2 = 0x80000103;
    if (!((arg1 & 0x0000000F) != 0x00000000))
    {
      if (((var1 >> 23) & 0x0000003F) == 0x00000008)
      {
        var3 = (var1 >> 27) & 0x0000001F;
        if (((0x00000035 >> ((var1 >> 29) & 0x00000007)) & 0x00000001) != 0x00000000)
          goto label12;

      label8:
        if (((0x00220202 >> var3) & 0x00000001) != 0x00000000)
          goto label12;
        if (((var1 >> 14) & 0x00007FFF) == 0x00000004)
        {
          if (!(((0x00000035 >> ((var1 >> 29) & 0x00000007)) & 0x00000001) == 0x00000000))
            goto label12;

        label36:
          var2 = 0x80000103;
        }
        else
        {
          goto label36;
        }
      }
      else
      {
        var3 = (var1 >> 27) & 0x0000001F;
        goto label8;
      }
    }
  }
  ra = ((int *) sp)[1];
  var4 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000057C0
 */
void sceDmacplus_driver_88ACB6F1 (int arg1, int arg2, int arg3)
{
  var1 = 0x80000104;
  if (!((arg1 & 0x00000007) != 0x00000000))
  {
    if (!((arg2 & 0x0000003F) != 0x00000000))
    {
      var1 = 0x80000108;
      if (!(((arg3 < 0x00000004)) == 0x00000000))
      {
        var2 = *((int *) 0x0000C86C);
        var1 = 0x80000021;
        if (var2 != 0x00000000)
        {

        label7:
          *((int *) 0x0000C880) = arg3;
          var1 = 0x00000000;
          *((int *) 0x0000C878) = arg1;
          *((int *) 0x0000C87C) = arg2;
          *((int *) 0xBC800108) = arg1;
          *((int *) 0xBC80010C) = arg2;
          *((int *) 0xBC800104) = arg3;
        }
        else
        {
          var3 = *((unsigned short *) 0x0000E03E);
          if (!((var3 & 0x00000001) != 0x00000000))
            goto label7;
        }
      }
    }
  }
  return;
}

/**
 * Subroutine at address 0x00005844
 */
void sceDmacplus_driver_33CD36DD (int arg1, int arg2, int arg3)
{
  if (!(arg1 == 0x00000000))
  {
    var1 = *((int *) 0x0000C878);
    ((int *) arg1)[0] = var1;
  }
  if (!(arg2 == 0x00000000))
  {
    var2 = *((int *) 0x0000C87C);
    ((int *) arg2)[0] = var2;
  }
  if (!(arg3 == 0x00000000))
  {
    var3 = *((int *) 0x0000C880);
    ((int *) arg3)[0] = var3;
  }
  return;
}

/**
 * Subroutine at address 0x0000587C
 */
void sceDmacplus_driver_ED849260 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[1] = ra;
  var3 = InterruptManagerForKernel_092968F4 ();
  var4 = *((unsigned short *) 0x0000E03E);
  var5 = var4 & 0x00000001;
  if (var5 == 0x00000000)
  {

  label6:
    *((short *) 0x0000E03E) = (var4 | 0x00000001);
    var7 = *((int *) 0x0000C874);
    var8 = (0x0000C8C0 >> 0) & 0x1FFFFFFF;
    *((int *) 0x0000C86C) = 0x00000000;
    if (var7 == 0x00000000)
    {

    label9:
      *((int *) 0xBC800100) = var8;
      *((int *) 0xBC80010C) = 0x00000000;
    }
    else
    {
      if (((var7 >> 14) & 0x00007FFF) == 0x00000004)
      {
        var8 = (var7 >> 0) & 0x1FFFFFFF;
        if (!(((0x00000035 >> ((var7 >> 29) & 0x00000007)) & 0x00000001) == 0x00000000))
          goto label9;

      label10:
        var9 = *((int *) 0x0000C874);
        var10 = *((int *) 0x0000C87C);
        *((int *) 0xBC800100) = ((var9 >> 0) & 0x1FFFFFFF);
        *((int *) 0xBC80010C) = var10;
      }
      else
      goto label10;
    }
    var11 = *((int *) 0xBC800110);
    *((int *) 0xBC800110) = (var11 | 0x00000001);
  }
  else
  {
    var6 = *((int *) 0x0000C86C);
    if (!(var6 == 0x00000000))
      goto label6;
  }
  InterruptManagerForKernel_3B84732D (var3);
  ra = ((int *) sp)[1];
  var14 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00005964
 */
void sub_05964 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = ra;
  ((int *) sp)[0] = s0;
  var3 = InterruptManagerForKernel_092968F4 ();
  var4 = *((int *) 0xBC800110);
  *((int *) 0xBC800110) = ((var4 & 0xFFFFFFFD) | (0x00000000 & 0x00000001));
  InterruptManagerForKernel_D61E6961 (0x00000015, 0x00000001);
  InterruptManagerForKernel_5F10D406 (var3);
  ra = ((int *) sp)[1];
  var9 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000059B4
 */
int sub_059B4 ()
{
  return 0x00000000;
}

/**
 * Subroutine at address 0x000059BC
 */
void sub_059BC ()
{
  *((int *) 0xBC800110) = 0x00000000;
  return;
}

/**
 * Subroutine at address 0x000059D0
 */
void sceDmacplus_driver_CCCF6069 ()
{
  var1 = *((int *) 0x0000C874);
  return;
}

/**
 * Subroutine at address 0x000059DC
 */
void sceDmacplus_driver_E9B746F9 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[1] = ra;
  var3 = InterruptManagerForKernel_092968F4 ();
  var4 = *((unsigned short *) 0x0000E03E);
  var5 = var4 & 0x00000001;
  if (!(var5 == 0x00000000))
  {
    var6 = *((int *) 0xBC800110);
    *((short *) 0x0000E03E) = (var4 - var5);
    *((int *) 0xBC800110) = ((var6 & 0xFFFFFFFE) | (0x00000000 & 0x00000001));
  }
  InterruptManagerForKernel_3B84732D (var3);
  ra = ((int *) sp)[1];
  var9 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00005A40
 */
void sub_05A40 ()
{
  var1 = *((int *) 0xBC800110);
  *((int *) 0xBC800110) = ((var1 & 0xFFFFFFFE) | (0x00000000 & 0x00000001));
  *((int *) 0x0000C874) = 0x00000000;
  *((int *) 0x0000C86C) = 0x00000001;
  return;
}

/**
 * Subroutine at address 0x00005A70
 */
void sceDmacplus_driver_D126494B (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[2] = s2;
  var1 = arg2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var2 = arg3;
  ((int *) sp)[4] = ra;
  ((int *) sp)[3] = s3;
  if (!(arg1 == 0x00000000))
  {
    var5 = InterruptManagerForKernel_092968F4 ();
    var6 = *((unsigned short *) 0x0000E03E);
    var7 = *((int *) 0x0000D908);
    var8 = k1 >> 0x0000001F;
    var9 = var8 << 0x0000001E;
    var10 = var6 | 0x00000002;
    if (((var6 & 0x0000FFFF) & (!(var7) ? 0x0000000A : 0x0000001A)) != 0x00000000)
    {
      InterruptManagerForKernel_5F10D406 (var5);
    }
    else
    {
      *((short *) 0x0000E03E) = var10;
      if (!(var7 == 0x00000000))
      {
        *((short *) 0x0000E03E) = (var10 | 0xFFFF8000);
      }
      var11 = ((int *) var2)[4];
      var12 = ((int *) var2)[5];
      var13 = ((int *) var2)[6];
      var14 = ((int *) var2)[7];
      var15 = ((int *) var2)[8];
      var16 = ((int *) var2)[9];
      var17 = ((int *) var2)[10];
      var18 = ((int *) var2)[11];
      *((int *) 0xBC800120) = ((var9 & 0xE0000000) | (var11 & 0x1FFFFFFF));
      *((int *) 0xBC800124) = ((var9 & 0xE0000000) | (var12 & 0x1FFFFFFF));
      *((int *) 0xBC800128) = ((var9 & 0xE0000000) | (var13 & 0x1FFFFFFF));
      *((int *) 0xBC80012C) = ((var9 & 0xE0000000) | (var14 & 0x1FFFFFFF));
      *((int *) 0xBC800130) = ((var9 & 0xE0000000) | (var15 & 0x1FFFFFFF));
      *((int *) 0xBC800134) = ((var9 & 0xE0000000) | (var16 & 0x1FFFFFFF));
      *((int *) 0xBC800138) = ((var9 & 0xE0000000) | (var17 & 0x1FFFFFFF));
      *((int *) 0xBC80013C) = ((var9 & 0xE0000000) | (var18 & 0x1FFFFFFF));
      *((int *) 0xBC800144) = ((var9 & 0xE0000000) | (arg1 & 0x1FFFFFFF));
      *((int *) 0xBC800148) = ((var9 & 0xE0000000) | (var1 & 0x1FFFFFFF));
      if (var1 == 0x00000000)
      {
        var35 = *((int *) 0x0000D908);
        var36 = *((int *) 0x0000D904);
        var21 = (var36 << 0x00000008) | (var35 << 0x00000001);
      }
      else
      {
        var19 = *((int *) 0x0000D908);
        var20 = *((int *) 0x0000D904);
        var21 = ((var20 << 0x00000008) | (var19 << 0x00000001)) | 0x00000001;
      }
      *((int *) 0xBC80014C) = var21;
      var22 = ((int *) var2)[1];
      var23 = ((int *) var2)[0];
      var24 = ((int *) var2)[2];
      var25 = ((int *) var2)[3];
      var26 = *((int *) 0x0000D8C0);
      *((int *) 0xBC800140) = (((((var23 & 0x0000003F) << 0x00000010) | ((var22 & 0x0000003F) << 0x00000008)) | ((var24 & 0x00000001) << 0x00000002)) | ((var25 & 0x00000001) << 0x00000001));
      *((int *) 0xBC800160) = 0x0000000D;
      ThreadManForKernel_812346E4 (var26, 0xFFFFFFFC);
      InterruptManagerForKernel_3B84732D (var5);
    }
  }
  ra = ((int *) sp)[4];
  var31 = ((int *) sp)[3];
  var32 = ((int *) sp)[2];
  var33 = ((int *) sp)[1];
  var34 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00005C94
 */
void sceDmacplus_driver_9C492B9B (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[2] = s2;
  var1 = arg2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var2 = arg3;
  ((int *) sp)[4] = ra;
  ((int *) sp)[3] = s3;
  if (!(arg1 == 0x00000000))
  {
    var5 = InterruptManagerForKernel_092968F4 ();
    var6 = ((int *) var2)[1];
    var7 = *((int *) 0x0000D908);
    var8 = *((unsigned short *) 0x0000E03E);
    var9 = k1 >> 0x0000001F;
    var10 = var9 << 0x0000001E;
    if (((var8 & 0x0000FFFF) & (!(((var6 & 0x00000007) | var7)) ? 0x0000000A : 0x0000001A)) != 0x00000000)
    {
      InterruptManagerForKernel_5F10D406 (var5);
    }
    else
    {
      var11 = ((int *) var2)[4];
      var12 = ((int *) var2)[5];
      var13 = ((int *) var2)[6];
      var14 = ((int *) var2)[7];
      var15 = ((int *) var2)[8];
      var16 = ((int *) var2)[9];
      *((short *) 0x0000E03E) = (var8 | 0xFFFF8002);
      *((int *) 0xBC800120) = ((var10 & 0xE0000000) | (var11 & 0x1FFFFFFF));
      var17 = var7 << 0x00000001;
      *((int *) 0xBC800128) = ((var10 & 0xE0000000) | (var12 & 0x1FFFFFFF));
      *((int *) 0xBC800130) = ((var10 & 0xE0000000) | (var13 & 0x1FFFFFFF));
      *((int *) 0xBC800134) = ((var10 & 0xE0000000) | (var14 & 0x1FFFFFFF));
      *((int *) 0xBC800138) = ((var10 & 0xE0000000) | (var15 & 0x1FFFFFFF));
      *((int *) 0xBC80013C) = ((var10 & 0xE0000000) | (var16 & 0x1FFFFFFF));
      *((int *) 0xBC800144) = ((var10 & 0xE0000000) | (arg1 & 0x1FFFFFFF));
      *((int *) 0xBC800148) = ((var10 & 0xE0000000) | (var1 & 0x1FFFFFFF));
      if (var1 == 0x00000000)
      {
        var33 = *((int *) 0x0000D904);
        var19 = (var33 << 0x00000008) | var17;
      }
      else
      {
        var18 = *((int *) 0x0000D904);
        var19 = ((var18 << 0x00000008) | var17) | 0x00000001;
      }
      *((int *) 0xBC80014C) = var19;
      var20 = ((int *) var2)[0];
      var21 = ((int *) var2)[1];
      var22 = ((int *) var2)[2];
      var23 = ((int *) var2)[3];
      var24 = *((int *) 0x0000D8C0);
      *((int *) 0xBC800140) = ((((((var20 & 0x0000003F) << 0x00000010) | ((var21 & 0x0000003F) << 0x00000008)) | ((var22 & 0x00000001) << 0x00000002)) | ((var23 & 0x00000001) << 0x00000001)) | 0x00000001);
      *((int *) 0xBC800160) = 0x0000000D;
      ThreadManForKernel_812346E4 (var24, 0xFFFFFFFC);
      InterruptManagerForKernel_3B84732D (var5);
    }
  }
  ra = ((int *) sp)[4];
  var29 = ((int *) sp)[3];
  var30 = ((int *) sp)[2];
  var31 = ((int *) sp)[1];
  var32 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00005E8C
 */
void sceDmacplus_driver_BF0DB45E (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[4] = s0;
  var1 = arg2;
  ((int *) sp)[6] = ra;
  ((int *) sp)[5] = s1;
  if (arg1 == 0x00000000)
  {
    var25 = *((int *) 0x0000D8C0);
    var26 = sp;
    var29 = ThreadManForKernel_402FCF22 (var25, 0x00000003, 0x00000001, var26, 0x00000000);
    var8 = var29;

  label10:
    var2 = var8;
    if (var8 < 0)
    {

    label15:
      ra = ((int *) sp)[6];
    }
    else
    {
      var9 = ((int *) sp)[0];
      ra = ((int *) sp)[6];
      if (!((var9 & 0x00000002) == 0x00000000))
      {
        if (!(var1 == 0x00000000))
        {
          var10 = *((int *) 0x0000D8C4);
          ((int *) var1)[0] = var10;
          var11 = *((int *) 0x0000D8C8);
          ((int *) var1)[1] = var11;
          var12 = *((int *) 0x0000D8CC);
          ((int *) var1)[2] = var12;
          var13 = *((int *) 0x0000D8D0);
          ((int *) var1)[3] = var13;
          var14 = *((int *) 0x0000D8D4);
          ((int *) var1)[4] = var14;
          var15 = *((int *) 0x0000D8D8);
          ((int *) var1)[5] = var15;
          var16 = *((int *) 0x0000D8DC);
          ((int *) var1)[6] = var16;
          var17 = *((int *) 0x0000D8E0);
          ((int *) var1)[7] = var17;
          var18 = *((int *) 0x0000D8E4);
          ((int *) var1)[8] = var18;
          var19 = *((int *) 0x0000D8E8);
          ((int *) var1)[9] = var19;
          var20 = *((int *) 0x0000D8EC);
          ((int *) var1)[10] = var20;
          var21 = *((int *) 0x0000D8F0);
          ((int *) var1)[11] = var21;
        }
        var22 = *((unsigned short *) 0x0000E03E);
        *((short *) 0x0000E03E) = (var22 & 0x00007FFD);
        var2 = 0xFFFFFFFF;
        goto label15;
      }
    }
  }
  else
  {
    var2 = 0x80000107;
    if (arg1 != 0x00000001)
      goto label15;
    var3 = *((int *) 0x0000D8C0);
    var4 = sp;
    var7 = ThreadManForKernel_30FD48F0 (var3, 0x00000003, 0x00000001, var4);
    var8 = var7;
    var2 = 0x00000001;
    if (var7 == 0x800201AF)
      goto label15;
    goto label10;
  }
  var23 = ((int *) sp)[5];
  var24 = ((int *) sp)[4];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00005FB8
 */
void sub_05FB8 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  ((int *) sp)[3] = ra;
  ((int *) sp)[2] = s2;
  var3 = InterruptManagerForKernel_092968F4 ();
  SysclibForKernel_10F3BB61 (0x0000D8C0, 0x00000000, 0x0000004C);
  var6 = *((int *) 0xBC800150);
  *((int *) 0x0000D8F4) = var6;
  var7 = *((int *) 0xBC800154);
  *((int *) 0x0000D8F8) = var7;
  var8 = *((int *) 0xBC800158);
  *((int *) 0x0000D8FC) = var8;
  var9 = *((int *) 0xBC80015C);
  *((int *) 0x0000D900) = var9;
  var12 = ThreadManForKernel_55C20A00 ("SceDmacplusAvc", 0x00000201, 0x00000001, 0x00000000);
  *((int *) 0x0000D8C0) = var12;
  InterruptManagerForKernel_FFA8B183 (0x00000015, 0x00000003, 0x000062DC, 0x00000000);
  InterruptManagerForKernel_FFA8B183 (0x00000015, 0x00000002, 0x000063DC, 0x00000000);
  InterruptManagerForKernel_FB8E22EC (0x00000015, 0x00000003);
  InterruptManagerForKernel_FB8E22EC (0x00000015, 0x00000002);
  *((int *) 0xBC800160) = 0x00000000;
  InterruptManagerForKernel_3B84732D (var3);
  ra = ((int *) sp)[3];
  var23 = ((int *) sp)[2];
  var24 = ((int *) sp)[1];
  var25 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000060C0
 */
void sub_060C0 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = ra;
  ((int *) sp)[0] = s0;
  var3 = InterruptManagerForKernel_092968F4 ();
  *((int *) 0xBC800160) = 0x00000000;
  InterruptManagerForKernel_D61E6961 (0x00000015, 0x00000003);
  InterruptManagerForKernel_D61E6961 (0x00000015, 0x00000002);
  var8 = *((int *) 0x0000D8C0);
  ThreadManForKernel_EF9E4C70 (var8);
  InterruptManagerForKernel_5F10D406 (var3);
  ra = ((int *) sp)[1];
  var13 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00006120
 */
int sub_06120 ()
{
  var1 = *((unsigned short *) 0x0000E03E);
  return (!((var1 & 0x00000002)) ? 0x00000000 : 0xFFFFFFFF);
}

/**
 * Subroutine at address 0x00006138
 */
void sub_06138 ()
{
  *((int *) 0xBC800160) = 0x00000000;
  return;
}

/**
 * Subroutine at address 0x0000614C
 */
void sub_0614C ()
{
  var1 = *((int *) 0x0000D8F4);
  *((int *) 0xBC800150) = var1;
  var2 = *((int *) 0x0000D8F8);
  *((int *) 0xBC800154) = var2;
  var3 = *((int *) 0x0000D8FC);
  *((int *) 0xBC800158) = var3;
  var4 = *((int *) 0x0000D900);
  *((int *) 0xBC80015C) = var4;
  return;
}

/**
 * Subroutine at address 0x0000619C
 */
void sceDmacplus_driver_B269EAC9 (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  ((int *) sp)[3] = ra;
  var1 = arg3;
  var4 = InterruptManagerForKernel_092968F4 ();
  var5 = *((unsigned short *) 0x0000E03E);
  if ((var5 & 0x00000002) != 0x00000000)
  {
    InterruptManagerForKernel_5F10D406 (var4);
  }
  else
  {
    var6 = ((unsigned short *) var1)[2];
    var7 = ((unsigned short *) var1)[1];
    var8 = ((unsigned short *) var1)[5];
    var9 = ((unsigned short *) var1)[4];
    var10 = ((unsigned short *) var1)[8];
    var11 = ((unsigned short *) var1)[7];
    var12 = ((unsigned short *) var1)[10];
    var13 = ((unsigned short *) var1)[6];
    var14 = ((unsigned short *) var1)[0];
    var15 = ((unsigned short *) var1)[3];
    var16 = ((unsigned char *) var1)[18];
    var17 = (((var6 & 0x000003FF) << 0x00000014) | ((var7 & 0x000003FF) << 0x0000000A)) | (var14 & 0x000003FF);
    var18 = (((var8 & 0x000003FF) << 0x00000014) | ((var9 & 0x000003FF) << 0x0000000A)) | (var15 & 0x000003FF);
    var19 = (((var10 & 0x000003FF) << 0x00000014) | ((var11 & 0x000003FF) << 0x0000000A)) | (var13 & 0x000003FF);
    var20 = ((var12 & 0x00000001) << 0x00000008) | var16;
    *((int *) 0x0000D908) = arg1;
    *((int *) 0xBC800150) = var17;
    *((int *) 0x0000D904) = arg2;
    *((int *) 0xBC800154) = var18;
    *((int *) 0xBC800158) = var19;
    *((int *) 0xBC80015C) = var20;
    *((int *) 0x0000D8F4) = var17;
    *((int *) 0x0000D8F8) = var18;
    *((int *) 0x0000D8FC) = var19;
    *((int *) 0x0000D900) = var20;
    InterruptManagerForKernel_5F10D406 (var4);
  }
  ra = ((int *) sp)[3];
  var23 = ((int *) sp)[2];
  var24 = ((int *) sp)[1];
  var25 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000062DC
 */
void sub_062DC ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var1 = *((int *) 0xBC800160);
  *((int *) 0xBC800160) = ((var1 & 0xFFFFFFFE) | (0x00000000 & 0x00000001));
  var2 = *((int *) 0xBC800120);
  *((int *) 0x0000D8C4) = var2;
  var3 = *((int *) 0xBC800124);
  *((int *) 0x0000D8C8) = var3;
  var4 = *((int *) 0xBC800128);
  *((int *) 0x0000D8CC) = var4;
  var5 = *((int *) 0xBC80012C);
  *((int *) 0x0000D8D0) = var5;
  var6 = *((int *) 0xBC800130);
  *((int *) 0x0000D8D4) = var6;
  var7 = *((int *) 0xBC800134);
  var8 = *((int *) 0x0000D8C0);
  *((int *) 0x0000D8D8) = var7;
  var9 = *((int *) 0xBC800138);
  *((int *) 0x0000D8DC) = var9;
  var10 = *((int *) 0xBC80013C);
  *((int *) 0x0000D8E0) = var10;
  var11 = *((int *) 0xBC800140);
  *((int *) 0x0000D8E4) = var11;
  var12 = *((int *) 0xBC800144);
  *((int *) 0x0000D8E8) = var12;
  var13 = *((int *) 0xBC800148);
  *((int *) 0x0000D8EC) = var13;
  var14 = *((int *) 0xBC80014C);
  *((int *) 0x0000D8F0) = var14;
  ThreadManForKernel_1FB15A32 (var8, 0x00000002);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000063DC
 */
void sub_063DC ()
{
  var1 = *((int *) 0x0000D8C0);
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  ThreadManForKernel_1FB15A32 (var1, 0x00000001);
  var4 = *((unsigned short *) 0x0000E03E);
  ra = ((int *) sp)[0];
  *((short *) 0x0000E03E) = (var4 & 0x00007FFD);
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00006418
 */
void sceDmacplus_driver_9EBF7D3E (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[2] = s2;
  var1 = 0x80000104;
  ((int *) sp)[1] = s1;
  ((int *) sp)[4] = ra;
  ((int *) sp)[3] = s3;
  if (!(((arg3 < 0x00001000)) == 0x00000000))
  {
    var4 = InterruptManagerForKernel_092968F4 ();
    var5 = *((unsigned short *) 0x0000E03E);
    if ((var5 & 0x0000000C) != 0x00000000)
    {
      InterruptManagerForKernel_5F10D406 (var4);
      var1 = 0x80000021;
    }
    else
    {
      var6 = *((int *) 0x0000D90C);
      *((short *) 0x0000E03E) = (var5 | 0x00000004);
      *((int *) 0xBC800180) = ((arg2 >> 0) & 0x1FFFFFFF);
      *((int *) 0xBC800184) = ((arg1 >> 0) & 0x1FFFFFFF);
      *((int *) 0xBC800188) = 0x00000000;
      *((int *) 0xBC80018C) = (arg3 | 0x82909000);
      *((int *) 0xBC800190) = 0x0000C001;
      ThreadManForKernel_812346E4 (var6, 0xFFFFFFFC);
      InterruptManagerForKernel_3B84732D (var4);
      var1 = 0x00000000;
    }
  }
  ra = ((int *) sp)[4];
  var11 = ((int *) sp)[3];
  var12 = ((int *) sp)[2];
  var13 = ((int *) sp)[1];
  var14 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00006508
 */
void sceDmacplus_driver_282CA0D7 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  ((int *) sp)[2] = ra;
  var1 = arg1;
  var4 = InterruptManagerForKernel_092968F4 ();
  var5 = var4;
  var6 = *((unsigned short *) 0x0000E03E);
  if ((var6 & 0x0000000C) != 0x00000000)
  {
    InterruptManagerForKernel_5F10D406 (var5);
  }
  else
  {
    var7 = ((int *) var1)[0];
    *((short *) 0x0000E03E) = (var6 | 0x00000004);
    *((int *) 0xBC800180) = var7;
    var8 = ((int *) var1)[1];
    *((int *) 0xBC800184) = var8;
    var9 = ((int *) var1)[2];
    *((int *) 0xBC800188) = var9;
    var10 = ((int *) var1)[3];
    if ((var10 & 0x08000000) != 0x00000000)
    {
      *((int *) 0xBC80018C) = (var10 | 0x0A909000);
    }
    else
    {
      *((int *) 0xBC80018C) = (var10 | 0x02489000);
    }
    var11 = *((int *) 0x0000D90C);
    *((int *) 0xBC800190) = 0x0000C001;
    ThreadManForKernel_812346E4 (var11, 0xFFFFFFFC);
    InterruptManagerForKernel_3B84732D (var5);
  }
  ra = ((int *) sp)[2];
  var16 = ((int *) sp)[1];
  var17 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000065F8
 */
void sceDmacplus_driver_47D400CB (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[4] = s0;
  var1 = arg2;
  ((int *) sp)[6] = ra;
  ((int *) sp)[5] = s1;
  if (arg1 == 0x00000000)
  {
    var17 = *((int *) 0x0000D90C);
    var18 = sp;
    var21 = ThreadManForKernel_402FCF22 (var17, 0x00000003, 0x00000001, var18, 0x00000000);
    var8 = var21;

  label10:
    var2 = var8;
    if (var8 < 0)
    {

    label15:
      ra = ((int *) sp)[6];
    }
    else
    {
      var9 = ((int *) sp)[0];
      ra = ((int *) sp)[6];
      if (!((var9 & 0x00000002) == 0x00000000))
      {
        if (!(var1 == 0x00000000))
        {
          var10 = *((int *) 0x0000D910);
          ((int *) var1)[0] = var10;
          var11 = *((int *) 0x0000D914);
          ((int *) var1)[1] = var11;
          var12 = *((int *) 0x0000D918);
          ((int *) var1)[2] = var12;
          var13 = *((int *) 0x0000D91C);
          ((int *) var1)[3] = var13;
        }
        var14 = *((unsigned short *) 0x0000E03E);
        *((short *) 0x0000E03E) = ((var14 & 0xFFFFFFFB) | (0x00000000 & 0x00000001));
        var2 = 0xFFFFFFFF;
        goto label15;
      }
    }
  }
  else
  {
    var2 = 0x80000107;
    if (arg1 != 0x00000001)
      goto label15;
    var3 = *((int *) 0x0000D90C);
    var4 = sp;
    var7 = ThreadManForKernel_30FD48F0 (var3, 0x00000003, 0x00000001, var4);
    var8 = var7;
    var2 = 0x00000001;
    if (var7 == 0x800201AF)
      goto label15;
    goto label10;
  }
  var15 = ((int *) sp)[5];
  var16 = ((int *) sp)[4];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x000066E4
 */
void sub_066E4 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = ra;
  ((int *) sp)[0] = s0;
  var3 = InterruptManagerForKernel_092968F4 ();
  var4 = *((unsigned short *) 0x0000E03E);
  *((short *) 0x0000E03E) = ((var4 & 0xFFFFFFFB) | (0x00000000 & 0x00000001));
  var7 = ThreadManForKernel_55C20A00 ("SceDmacplusSc2Me", 0x00000201, 0x00000001, 0x00000000);
  *((int *) 0x0000D90C) = var7;
  InterruptManagerForKernel_FFA8B183 (0x00000015, 0x00000005, 0x00006818, 0x00000000);
  InterruptManagerForKernel_FFA8B183 (0x00000015, 0x00000004, 0x00006898, 0x00000000);
  InterruptManagerForKernel_FB8E22EC (0x00000015, 0x00000005);
  InterruptManagerForKernel_FB8E22EC (0x00000015, 0x00000004);
  InterruptManagerForKernel_3B84732D (var3);
  ra = ((int *) sp)[1];
  var18 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00006790
 */
void sub_06790 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = ra;
  ((int *) sp)[0] = s0;
  var3 = InterruptManagerForKernel_092968F4 ();
  *((int *) 0xBC800190) = 0x00000000;
  InterruptManagerForKernel_D61E6961 (0x00000015, 0x00000005);
  InterruptManagerForKernel_D61E6961 (0x00000015, 0x00000004);
  var8 = *((int *) 0x0000D90C);
  ThreadManForKernel_EF9E4C70 (var8);
  InterruptManagerForKernel_3B84732D (var3);
  ra = ((int *) sp)[1];
  var13 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000067F0
 */
int sub_067F0 ()
{
  var1 = *((unsigned short *) 0x0000E03E);
  return (!((var1 & 0x00000004)) ? 0x00000000 : 0xFFFFFFFF);
}

/**
 * Subroutine at address 0x00006808
 */
void sub_06808 ()
{
  return;
}

/**
 * Subroutine at address 0x00006810
 */
void sub_06810 ()
{
  return;
}

/**
 * Subroutine at address 0x00006818
 */
void sub_06818 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var1 = *((int *) 0xBC800190);
  *((int *) 0xBC800190) = ((var1 & 0xFFFFFFFE) | (0x00000000 & 0x00000001));
  var2 = *((int *) 0xBC800180);
  *((int *) 0x0000D910) = var2;
  var3 = *((int *) 0xBC800184);
  *((int *) 0x0000D914) = var3;
  var4 = *((int *) 0xBC800188);
  var5 = *((int *) 0x0000D90C);
  *((int *) 0x0000D918) = var4;
  var6 = *((int *) 0xBC80018C);
  *((int *) 0x0000D91C) = var6;
  ThreadManForKernel_1FB15A32 (var5, 0x00000002);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00006898
 */
void sub_06898 ()
{
  var1 = *((int *) 0x0000D90C);
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  ThreadManForKernel_1FB15A32 (var1, 0x00000001);
  var4 = *((unsigned short *) 0x0000E03E);
  ra = ((int *) sp)[0];
  *((short *) 0x0000E03E) = ((var4 & 0xFFFFFFFB) | (0x00000000 & 0x00000001));
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000068D4
 */
void sceDmacplus_driver_DBD8526F (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[2] = s2;
  var1 = 0x80000104;
  ((int *) sp)[1] = s1;
  ((int *) sp)[4] = ra;
  ((int *) sp)[3] = s3;
  if (!(((arg3 < 0x00001000)) == 0x00000000))
  {
    var4 = InterruptManagerForKernel_092968F4 ();
    var5 = *((unsigned short *) 0x0000E03E);
    if ((var5 & 0x0000000E) != 0x00000000)
    {
      InterruptManagerForKernel_5F10D406 (var4);
      var1 = 0x80000021;
    }
    else
    {
      var6 = *((int *) 0x0000D920);
      *((short *) 0x0000E03E) = (var5 | 0x00000008);
      *((int *) 0xBC8001A0) = ((arg2 >> 0) & 0x1FFFFFFF);
      *((int *) 0xBC8001A4) = ((arg1 >> 0) & 0x1FFFFFFF);
      *((int *) 0xBC8001A8) = 0x00000000;
      *((int *) 0xBC8001AC) = (arg3 | 0x81909000);
      *((int *) 0xBC8001B0) = 0x0000C001;
      ThreadManForKernel_812346E4 (var6, 0xFFFFFFFC);
      InterruptManagerForKernel_3B84732D (var4);
      var1 = 0x00000000;
    }
  }
  ra = ((int *) sp)[4];
  var11 = ((int *) sp)[3];
  var12 = ((int *) sp)[2];
  var13 = ((int *) sp)[1];
  var14 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x000069C4
 */
void sceDmacplus_driver_5FCF43BD (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[4] = s0;
  var1 = arg2;
  ((int *) sp)[6] = ra;
  ((int *) sp)[5] = s1;
  if (arg1 == 0x00000000)
  {
    var17 = *((int *) 0x0000D920);
    var18 = sp;
    var21 = ThreadManForKernel_402FCF22 (var17, 0x00000003, 0x00000001, var18, 0x00000000);
    var8 = var21;

  label10:
    var2 = var8;
    if (var8 < 0)
    {

    label15:
      ra = ((int *) sp)[6];
    }
    else
    {
      var9 = ((int *) sp)[0];
      ra = ((int *) sp)[6];
      if (!((var9 & 0x00000002) == 0x00000000))
      {
        if (!(var1 == 0x00000000))
        {
          var10 = *((int *) 0x0000D924);
          ((int *) var1)[0] = var10;
          var11 = *((int *) 0x0000D928);
          ((int *) var1)[1] = var11;
          var12 = *((int *) 0x0000D92C);
          ((int *) var1)[2] = var12;
          var13 = *((int *) 0x0000D930);
          ((int *) var1)[3] = var13;
        }
        var14 = *((unsigned short *) 0x0000E03E);
        *((short *) 0x0000E03E) = ((var14 & 0xFFFFFFF7) | (0x00000000 & 0x00000001));
        var2 = 0xFFFFFFFF;
        goto label15;
      }
    }
  }
  else
  {
    var2 = 0x80000107;
    if (arg1 != 0x00000001)
      goto label15;
    var3 = *((int *) 0x0000D920);
    var4 = sp;
    var7 = ThreadManForKernel_30FD48F0 (var3, 0x00000003, 0x00000001, var4);
    var8 = var7;
    var2 = 0x00000001;
    if (var7 == 0x800201AF)
      goto label15;
    goto label10;
  }
  var15 = ((int *) sp)[5];
  var16 = ((int *) sp)[4];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00006AB0
 */
void sub_06AB0 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = ra;
  ((int *) sp)[0] = s0;
  var3 = InterruptManagerForKernel_092968F4 ();
  var4 = *((unsigned short *) 0x0000E03E);
  *((short *) 0x0000E03E) = ((var4 & 0xFFFFFFF7) | (0x00000000 & 0x00000001));
  var7 = ThreadManForKernel_55C20A00 ("SceDmacplusMe2Sc", 0x00000201, 0x00000001, 0x00000000);
  *((int *) 0x0000D920) = var7;
  InterruptManagerForKernel_FFA8B183 (0x00000015, 0x00000007, 0x00006CA0, 0x00000000);
  InterruptManagerForKernel_FFA8B183 (0x00000015, 0x00000006, 0x00006D20, 0x00000000);
  InterruptManagerForKernel_FB8E22EC (0x00000015, 0x00000007);
  InterruptManagerForKernel_FB8E22EC (0x00000015, 0x00000006);
  InterruptManagerForKernel_3B84732D (var3);
  ra = ((int *) sp)[1];
  var18 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00006B5C
 */
void sub_06B5C ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = ra;
  ((int *) sp)[0] = s0;
  var3 = InterruptManagerForKernel_092968F4 ();
  *((int *) 0xBC8001B0) = 0x00000000;
  InterruptManagerForKernel_D61E6961 (0x00000015, 0x00000007);
  InterruptManagerForKernel_D61E6961 (0x00000015, 0x00000006);
  var8 = *((int *) 0x0000D920);
  ThreadManForKernel_EF9E4C70 (var8);
  InterruptManagerForKernel_3B84732D (var3);
  ra = ((int *) sp)[1];
  var13 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00006BBC
 */
int sub_06BBC ()
{
  var1 = *((unsigned short *) 0x0000E03E);
  return (!((var1 & 0x00000008)) ? 0x00000000 : 0xFFFFFFFF);
}

/**
 * Subroutine at address 0x00006BD4
 */
void sub_06BD4 ()
{
  return;
}

/**
 * Subroutine at address 0x00006BDC
 */
void sub_06BDC ()
{
  return;
}

/**
 * Subroutine at address 0x00006BE4
 */
void sceDmacplus_driver_6945F1D3 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  ((int *) sp)[2] = ra;
  var1 = arg1;
  var4 = InterruptManagerForKernel_092968F4 ();
  var5 = *((unsigned short *) 0x0000E03E);
  if ((var5 & 0x0000000E) != 0x00000000)
  {
    InterruptManagerForKernel_5F10D406 (var4);
  }
  else
  {
    var6 = ((int *) var1)[0];
    *((short *) 0x0000E03E) = (var5 | 0x00000008);
    *((int *) 0xBC8001A0) = var6;
    var7 = ((int *) var1)[1];
    var8 = *((int *) 0x0000D920);
    *((int *) 0xBC8001A4) = var7;
    var9 = ((int *) var1)[2];
    *((int *) 0xBC8001A8) = var9;
    var10 = ((int *) var1)[3];
    *((int *) 0xBC8001AC) = var10;
    *((int *) 0xBC8001B0) = 0x0000C001;
    ThreadManForKernel_812346E4 (var8, 0xFFFFFFFC);
    InterruptManagerForKernel_3B84732D (var4);
  }
  ra = ((int *) sp)[2];
  var15 = ((int *) sp)[1];
  var16 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00006CA0
 */
void sub_06CA0 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var1 = *((int *) 0xBC8001B0);
  *((int *) 0xBC8001B0) = ((var1 & 0xFFFFFFFE) | (0x00000000 & 0x00000001));
  var2 = *((int *) 0xBC8001A0);
  *((int *) 0x0000D924) = var2;
  var3 = *((int *) 0xBC8001A4);
  *((int *) 0x0000D928) = var3;
  var4 = *((int *) 0xBC8001A8);
  var5 = *((int *) 0x0000D920);
  *((int *) 0x0000D92C) = var4;
  var6 = *((int *) 0xBC8001AC);
  *((int *) 0x0000D930) = var6;
  ThreadManForKernel_1FB15A32 (var5, 0x00000002);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00006D20
 */
void sub_06D20 ()
{
  var1 = *((int *) 0x0000D920);
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  ThreadManForKernel_1FB15A32 (var1, 0x00000001);
  var4 = *((unsigned short *) 0x0000E03E);
  ra = ((int *) sp)[0];
  *((short *) 0x0000E03E) = ((var4 & 0xFFFFFFF7) | (0x00000000 & 0x00000001));
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00006D5C
 */
void sub_06D5C ()
{
  var1 = *((unsigned short *) 0x0000E03E);
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  if ((var1 & 0x00000010) != 0x00000000)
  {
    while (1) {
      var4 = sub_05034 (0x00000008);
      if (var4 != 0x00000000)
        break;
      var7 = sub_05034 (0x00000009);
      if (var7 == 0x00000000)
        continue;
      sub_06E30 ();
      var10 = 0x00000009;
      goto label15;
    }
    sub_06DDC ();
    var10 = 0x00000008;

  label15:
    sub_0508C (var10);
    ra = ((int *) sp)[0];
  }
  else
  {
    ra = ((int *) sp)[0];
  }
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00006DDC
 */
void sub_06DDC ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = ra;
  ((int *) sp)[0] = s0;
  var1 = *((unsigned short *) 0x0000E03E);
  var2 = *((int *) 0x0000D938);
  *((short *) 0x0000E03E) = ((var1 & 0xFFFFFFEF) | (0x00000000 & 0x00000001));
  ThreadManForKernel_1FB15A32 (var2, 0x00000001);
  var5 = *((int *) 0x0000D934);
  ThreadManForKernel_3F53E640 (var5, 0x00000001);
  ra = ((int *) sp)[1];
  var8 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00006E30
 */
void sub_06E30 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var1 = *((int *) 0xBC8001C0);
  *((int *) 0x0000D93C) = var1;
  var2 = *((int *) 0xBC8001C4);
  *((int *) 0x0000D940) = var2;
  var3 = *((int *) 0xBC8001C8);
  var4 = *((unsigned short *) 0x0000E03E);
  *((int *) 0x0000D944) = var3;
  var5 = *((int *) 0xBC8001CC);
  var6 = *((int *) 0x0000D938);
  *((short *) 0x0000E03E) = ((var4 & 0xFFFFFFEF) | (0x00000000 & 0x00000001));
  *((int *) 0x0000D948) = var5;
  ThreadManForKernel_1FB15A32 (var6, 0x00000002);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00006EB0
 */
void sceDmacplus_driver_2C5FC1E3 (int arg1, int arg2, int arg3)
{
  sub_06EC0 (arg1, arg2, arg3, 0x00000000);
  return;
}

/**
 * Subroutine at address 0x00006EB8
 */
void sceDmacplus_driver_D57D5BC2 (int arg1, int arg2, int arg3)
{
  sub_06EC0 (arg1, arg2, arg3, 0x00000001);
  return;
}

/**
 * Subroutine at address 0x00006EC0
 */
void sub_06EC0 (int arg1, int arg2, int arg3, int arg4)
{
  sp = sp + 0xFFFFFC70;
  ((int *) sp)[217] = s1;
  var1 = arg3;
  ((int *) sp)[220] = s4;
  var2 = arg1;
  var3 = arg2;
  ((int *) sp)[225] = ra;
  var4 = 0x00000000;
  var5 = 0x80000104;
  ((int *) sp)[224] = fp;
  ((int *) sp)[223] = s7;
  ((int *) sp)[222] = s6;
  ((int *) sp)[221] = s5;
  ((int *) sp)[219] = s3;
  ((int *) sp)[218] = s2;
  ((int *) sp)[216] = s0;
  ((int *) sp)[209] = arg4;
  if (!(var1 == 0x00000000))
  {
    var5 = 0x80000103;
    if (!((((arg1 < 0x00000001)) | ((var3 < 0x00000001))) != 0x00000000))
    {
      var6 = k1 << 0x0000000B;
      ((int *) sp)[211] = k1;
      k1 = var6;
      if ((var6 & (((var3 + var1) | var3) | var1)) < 0)
      {

      label73:
        k1 = ((int *) sp)[211];
        var5 = 0x80000023;
      }
      else
      {
        if ((var6 & (((var2 + var1) | var2) | var1)) >= 0)
        {
          var16 = ((((var3 >> 0x0000001F) ^ 0x00000001) << 0x0000001E) & 0xE0000000) | (var3 & 0x1FFFFFFF);
          var17 = ((((var2 >> 0x0000001F) ^ 0x00000001) << 0x0000001E) & 0xE0000000) | (var2 & 0x1FFFFFFF);
          var18 = CLZ ((BITREV ((((var16 ^ var17) & 0x0000000F) | 0x00000010))));
          var19 = (0x00012333 >> (var18 << 0x00000002)) & 0x00000007;
          var20 = 0x00000001 << var18;
          var21 = var2 | (((var2 >> 0x0000001F) + 0x00000002) << 0x0000001D);
          var22 = var16 & (var20 + 0xFFFFFFFF);
          var23 = var3 | (((var3 >> 0x0000001F) + 0x00000002) << 0x0000001D);
          ((int *) sp)[210] = ((((var18 << 0x00000012) | (var19 << 0x0000000C)) | 0x0C000000) | ((var18 << 0x00000015) | (var19 << 0x0000000F)));
          if (!(var22 == 0x00000000))
          {
            var24 = var22 - var20;
            var1 = var1 + var24;
            var16 = var16 - var24;
            var17 = var17 - var24;
            while (1) {
              var25 = ((unsigned char *) var23)[0];
              var24 = var24 + 0x00000001;
              var23 = var23 + 0x00000001;
              ((char *) var21)[0] = var25;
              var21 = var21 + 0x00000001;
              if (var24 != 0x00000000)
                continue;
              break;
            }
          }
          var26 = var1 & ((0x00000001 << var18) + 0xFFFFFFFF);
          if (var26 == 0x00000000)
          {
            var30 = (var1 < 0x00000101);
          }
          else
          {
            var1 = var1 - var26;
            var27 = var21 + var1;
            var28 = var23 + var1;
            if (!(var26 <= 0))
            {
              while (1) {
                var29 = ((unsigned char *) var28)[0];
                var26 = var26 + 0xFFFFFFFF;
                var28 = var28 + 0x00000001;
                ((char *) var27)[0] = var29;
                var27 = var27 + 0x00000001;
                if (var26 != 0x00000000)
                  continue;
                break;
              }
            }
            var30 = (var1 < 0x00000101);
          }
          if (var30 != 0x00000000)
          {
            SysclibForKernel_AB7592FF (var21, var23, var1);
            k1 = ((int *) sp)[211];
            var5 = 0x00000000;
          }
          else
          {
            if (var1 == 0x00000000)
            {

            label71:
              k1 = ((int *) sp)[211];
              var5 = var4;
            }
            else
            {
              var31 = sp | 0x0000003F;
              ((int *) sp)[214] = var31;
              var32 = 0x00000FFF << var18;
              var33 = ((int *) sp)[214];
              while (1) {
                var34 = 0x00000000;
                var35 = (var33 ^ 0x0000003F) + 0x00000040;
                var36 = var35;
                ((int *) sp)[212] = var16;
                ((int *) sp)[213] = var17;
                if (((var32 < var1)) != 0x00000000)
                {
                  var80 = ((int *) sp)[210];
                  var38 = var80 | 0x00000FFF;
                  var16 = var16 + var32;
                  var17 = var17 + var32;
                  var1 = var1 - var32;
                  var81 = 0x00000000;
                  while (1) {
                    var82 = var36 + 0x00000010;
                    ((int *) var36)[0] = var16;
                    ((int *) var36)[1] = var17;
                    if (((var32 < var1)) == 0x00000000)
                    {
                      var83 = ((int *) sp)[210];
                      var1 = 0x00000000;
                      var81 = var81 + 0x00000001;
                      ((int *) var36)[3] = ((var83 | (var1 >> var18)) | 0x80000000);
                      ((int *) var36)[2] = 0x00000000;
                    }
                    else
                    {
                      if (var81 == 0x0000002F)
                      {
                        ((int *) var36)[2] = 0x00000000;
                        ((int *) var36)[3] = (var80 | 0x80000FFF);
                      }
                      else
                      {
                        ((int *) var36)[2] = ((var82 >> 0) & 0x1FFFFFFF);
                        ((int *) var36)[3] = var38;
                      }
                      var81 = var81 + 0x00000001;
                      var36 = var82;
                      var16 = var16 + var32;
                      var17 = var17 + var32;
                      var1 = var1 - var32;
                      if (((var81 < 0x00000030)) != 0x00000000)
                        continue;
                      break;
                    }
                  }
                  var34 = var81;
                }
                else
                {
                  var37 = ((int *) sp)[210];
                  var38 = (var37 | (var1 >> var18)) | 0x80000000;
                  var35 = 0x00000000;
                  var1 = 0x00000000;
                }
                var39 = ((int *) sp)[209];
                if (var39 != 0x00000000)
                {
                  var77 = *((int *) 0x0000D934);
                  var43 = ThreadManForKernel_58B1F937 (var77, 0x00000001);
                }
                else
                {
                  var40 = *((int *) 0x0000D934);
                  var43 = ThreadManForKernel_4E3A1105 (var40, 0x00000001, 0x00000000);
                }
                if (var43 < 0)
                {
                  k1 = ((int *) sp)[211];
                  var5 = ((var43 ^ 0x800201AD)) ? var43 : 0x80000021;
                }
                else
                {
                  if (!(var35 == 0x00000000))
                  {
                    var44 = var34 + 0x00000003;
                    var45 = (var44 + ((var44 >> 0x0000001F) >> 0x0000001E)) >> 0x00000002;
                    var46 = var45;
                    if (!(var45 <= 0))
                    {
                      var47 = var35;
                      while (1) {
                        __asm__ ("cache      0x1A, 0($v0);"
                          : 
                          : "=r"(var47));
                        var46 = var46 + 0xFFFFFFFF;
                        var47 = var47 + 0x00000040;
                        if (var46 != 0x00000000)
                          continue;
                        break;
                      }
                    }
                    __asm__ ("mfc0       $a3, COP0_24;"
                      : "=r"(var48));
                    if (!((var48 & 0x00000001) == 0x00000000))
                    {
                      __asm__ ("sync;");
                      *((int *) 0xA7F00000) = (((var35 & 0x07FFFFC0) | ((((var44 + ((var44 >> 0x0000001F) >> 0x0000001E)) >> 0x00000002) + 0xFFFFFFFF) & 0x0000003F)) | 0xA0000000);
                      var49 = *((int *) 0xA7F00000);
                    }
                  }
                  var52 = InterruptManagerForKernel_092968F4 ();
                  var53 = *((short *) 0x0000E03E);
                  var54 = var52;
                  if (var53 < 0)
                  {
                    while (1) {
                      InterruptManagerForKernel_5F10D406 (var54);
                      sceDmacplus_driver_BF0DB45E (0x00000000, 0x00000000);
                      var75 = InterruptManagerForKernel_092968F4 ();
                      var76 = *((short *) 0x0000E03E);
                      if (var76 < 0)
                        continue;
                      break;
                    }
                  }
                  else
                  {
                  }
                  var55 = *((unsigned short *) 0x0000E03E);
                  var56 = ((int *) sp)[212];
                  var57 = ((int *) sp)[213];
                  *((short *) 0x0000E03E) = (var55 | 0x00000010);
                  *((int *) 0xBC8001C0) = var56;
                  *((int *) 0xBC8001C4) = var57;
                  *((int *) 0xBC8001C8) = ((var35 >> 0) & 0x1FFFFFFF);
                  *((int *) 0xBC8001CC) = var38;
                  *((int *) 0xBC8001D0) = 0x0000C001;
                  InterruptManagerForKernel_3B84732D (var54);
                  var60 = *((int *) 0x0000D938);
                  var61 = sp + 0x00000340;
                  var64 = ThreadManForKernel_402FCF22 (var60, 0x00000003, 0x00000021, var61, 0x00000000);
                  var4 = var64;
                  if (!(var64 != 0x00000000))
                  {
                    var65 = ((int *) sp)[208];
                    if ((var65 & 0x00000002) != 0x00000000)
                    {
                      var66 = *((int *) 0x0000D934);
                      var4 = 0x80000103;
                      ThreadManForKernel_3F53E640 (var66, 0x00000001);
                    }
                  }
                  var33 = ((int *) sp)[214];
                  if (var1 != 0x00000000)
                    continue;
                  break;
                }
                goto label74;
              }
              goto label71;
            }
          }
        }
        else
        {
          goto label73;
        }
      }
    }
  }

label74:
  ra = ((int *) sp)[225];
  var7 = ((int *) sp)[224];
  var8 = ((int *) sp)[223];
  var9 = ((int *) sp)[222];
  var10 = ((int *) sp)[221];
  var11 = ((int *) sp)[220];
  var12 = ((int *) sp)[219];
  var13 = ((int *) sp)[218];
  var14 = ((int *) sp)[217];
  var15 = ((int *) sp)[216];
  sp = sp + 0x00000390;
  return;
}

/**
 * Subroutine at address 0x000073B8
 */
void sceDmacplus_driver_B0EC610D (int arg1)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[6] = s2;
  ((int *) sp)[4] = s0;
  var1 = *((int *) 0x0000D934);
  ((int *) sp)[5] = s1;
  ((int *) sp)[7] = ra;
  var4 = ThreadManForKernel_4E3A1105 (var1, 0x00000001, 0x00000000);
  var5 = (0xA0000000 & 0xE0000000) | (arg1 & 0x1FFFFFFF);
  var6 = var4;
  if (var4 < 0)
  {

  label12:
  }
  else
  {
    var7 = ((int *) var5)[0];
    *((int *) 0xBC8001C0) = var7;
    var8 = ((int *) var5)[1];
    *((int *) 0xBC8001C4) = var8;
    var9 = ((int *) var5)[2];
    *((int *) 0xBC8001C8) = var9;
    var10 = ((int *) var5)[3];
    *((int *) 0xBC8001CC) = var10;
    *((int *) 0xBC8001D0) = 0x0000C001;
    __asm__ ("sync;");
    var11 = sp;
    var12 = *((int *) 0x0000D938);
    var15 = ThreadManForKernel_402FCF22 (var12, 0x00000003, 0x00000021, var11, 0x00000000);
    var6 = var15;
    if (var15 != 0x00000000)
      goto label12;
    var16 = ((int *) sp)[0];
    if (!((var16 & 0x00000002) != 0x00000000))
      goto label12;
    var20 = *((int *) 0x0000D934);
    ThreadManForKernel_3F53E640 (var20, 0x00000001);
  }
  ra = ((int *) sp)[7];
  var17 = ((int *) sp)[6];
  var18 = ((int *) sp)[5];
  var19 = ((int *) sp)[4];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x000074A0
 */
void sub_074A0 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[3] = ra;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var3 = InterruptManagerForKernel_092968F4 ();
  var6 = ThreadManForKernel_D6DA4BA1 (0x0000C120, 0x00000001, 0x00000001, 0x00000001, 0x00000000);
  *((int *) 0x0000D934) = var6;
  var9 = ThreadManForKernel_55C20A00 (0x0000C120, 0x00000201, 0x00000000, 0x00000000);
  *((int *) 0x0000D938) = var9;
  InterruptManagerForKernel_FFA8B183 (0x00000015, 0x00000008, 0x00006DDC, 0x00000000);
  InterruptManagerForKernel_FFA8B183 (0x00000015, 0x00000009, 0x00006E30, 0x00000000);
  InterruptManagerForKernel_FB8E22EC (0x00000015, 0x00000008);
  InterruptManagerForKernel_FB8E22EC (0x00000015, 0x00000009);
  InterruptManagerForKernel_5F10D406 (var3);
  ra = ((int *) sp)[3];
  var20 = ((int *) sp)[2];
  var21 = ((int *) sp)[1];
  var22 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x0000756C
 */
void sub_0756C ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[2] = ra;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var3 = InterruptManagerForKernel_092968F4 ();
  *((int *) 0xBC8001D0) = 0x00000000;
  InterruptManagerForKernel_D61E6961 (0x00000015, 0x00000008);
  InterruptManagerForKernel_D61E6961 (0x00000015, 0x00000009);
  var8 = *((int *) 0x0000D934);
  ThreadManForKernel_28B6489C (var8);
  var11 = *((int *) 0x0000D938);
  ThreadManForKernel_EF9E4C70 (var11);
  InterruptManagerForKernel_5F10D406 (var3);
  ra = ((int *) sp)[2];
  var16 = ((int *) sp)[1];
  var17 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000075E0
 */
int sub_075E0 ()
{
  return 0x00000000;
}

/**
 * Subroutine at address 0x000075E8
 */
void sub_075E8 ()
{
  return;
}

/**
 * Subroutine at address 0x000075F0
 */
void sub_075F0 ()
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[3] = s3;
  ((int *) sp)[1] = s1;
  ((int *) sp)[5] = ra;
  ((int *) sp)[4] = s4;
  ((int *) sp)[2] = s2;
  ((int *) sp)[0] = s0;
  SysclibForKernel_10F3BB61 (0x0000D94C, 0x00000000, 0x00000078);
  *((int *) 0x0000D94C) = 0x00000001;
  var5 = sub_00768 ();
  sub_00A80 ();
  var10 = sceSysreg_driver_E2A5D1EE ();
  *((int *) 0x0000D950) = var10;
  if (((0x004FFFFF < var10)) != 0x00000000)
  {
    if (((0x007FFFFF < var10)) != 0x00000000)
    {
      var11 = 0xBE140100;
      if (!(var5 != 0x00000000))
      {
        *((int *) 0xBE140000) = 0x00000000;
        *((int *) 0xBE140200) = 0x00000001;
      }
      *((char *) 0x0000C39D) = 0x00000002;
      *((int *) 0x0000D954) = 0x00000001;
      *((int *) 0x0000C308) = 0xFFFFFFFF;
      *((char *) 0x0000C365) = 0x00000004;
      *((int *) 0x0000D958) = 0x00000001;
      *((char *) 0x0000C2D8) = 0x00000002;
      *((char *) 0x0000C2D9) = 0x00000002;
      *((int *) 0x0000C2EC) = 0xFFFFFFFF;
      *((char *) 0x0000C32C) = 0x00000002;
      *((char *) 0x0000C32D) = 0x00000004;
      *((char *) 0x0000C348) = 0x00000002;
      *((char *) 0x0000C349) = 0x00000004;
      *((char *) 0x0000C364) = 0x00000002;
      *((char *) 0x0000C39C) = 0x00000002;
      *((int *) 0xBE140170) = 0x00000001;
    }
    else
    {
      *((int *) 0x0000D958) = 0x00000003;
      *((int *) 0x0000D954) = 0x00000001;
      *((int *) 0x0000C308) = 0xFFFFFFFF;
      *((char *) 0x0000C39D) = 0x00000001;
      *((int *) 0xBE140070) = 0x00000001;
      *((char *) 0x0000C2BD) = 0x00000001;
      *((char *) 0x0000C2D8) = 0x00000001;
      *((char *) 0x0000C2D9) = 0x00000001;
      *((int *) 0x0000C2EC) = 0xFFFFFFFF;
      *((char *) 0x0000C32C) = 0x00000001;
      *((char *) 0x0000C32D) = 0x00000001;
      *((char *) 0x0000C348) = 0x00000001;
      *((char *) 0x0000C349) = 0x00000001;
      *((char *) 0x0000C364) = 0x00000001;
      *((char *) 0x0000C365) = 0x00000001;
      *((char *) 0x0000C381) = 0x00000001;
      *((char *) 0x0000C39C) = 0x00000001;

    label17:
    }
  }
  else
  {
    *((int *) 0x0000D958) = 0x00000001;
    goto label17;
  }
  *((int *) 0x0000D96C) = var11;
  sceLcdc_driver_5DF2F52A ();
  var14 = ((int *) var11)[0];
  ((int *) var11)[0] = (var14 | 0x00000003);
  sceSysEventForKernel_CD9E4BB5 (0x0000C744);
  ra = ((int *) sp)[5];
  var17 = ((int *) sp)[4];
  var18 = ((int *) sp)[3];
  var19 = ((int *) sp)[2];
  var20 = ((int *) sp)[1];
  var21 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00007788
 */
void sub_07788 ()
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[4] = ra;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  sub_00774 ();
  var3 = *((unsigned char *) 0x0000C2BD);
  sceSysreg_driver_9746F3B2 (0x00000000, var3);
  var8 = sub_00768 ();
  var9 = *((int *) 0x0000D950);
  if (((0x007FFFFF < var9)) == 0x00000000)
  {
    var10 = *((int *) 0x0000D96C);
  }
  else
  {
    *((int *) 0xBE140000) = 0x00000000;
    *((int *) 0xBE140200) = 0x00000001;
    var10 = *((int *) 0x0000D96C);
  }
  var11 = *((unsigned char *) 0x0000D97A);
  ((int *) var10)[1] = var11;
  var12 = *((int *) 0x0000D950);
  if (!(((0x007FFFFF < var12)) == 0x00000000))
  {
    var13 = *((int *) 0xBE1401A0);
    if (!((var13 & 0x00000001) != 0x00000000))
    {
      var14 = *((unsigned char *) 0x0000D97B);
      if ((var14 & 0x00000001) != 0x00000000)
      {
        sub_07DD8 ();
      }
    }
    var15 = *((unsigned char *) 0x0000D97B);
    *((int *) 0xBE1401A0) = ((var15 & 0xFFFFFFFE) | (0x00000000 & 0x00000001));
    var16 = *((int *) 0x0000D9A8);
    *((int *) 0xBE140180) = var16;
    var17 = *((int *) 0x0000D9AC);
    *((int *) 0xBE140184) = var17;
    var18 = *((int *) 0x0000D9B0);
    *((int *) 0xBE140188) = var18;
    var19 = *((int *) 0x0000D9B4);
    *((int *) 0xBE14018C) = var19;
    var20 = *((int *) 0x0000D9B8);
    *((int *) 0xBE140190) = var20;
    var21 = *((int *) 0x0000D9BC);
    *((int *) 0xBE140194) = var21;
    var22 = *((int *) 0x0000D9C0);
    *((int *) 0xBE140198) = var22;
  }
  var23 = *((int *) 0x0000D968);
  var24 = *((unsigned short *) 0x0000D97E);
  var25 = *((unsigned short *) 0x0000D980);
  var26 = *((unsigned short *) 0x0000D97C);
  var27 = *((unsigned short *) 0x0000D982);
  var28 = *((unsigned short *) 0x0000D986);
  var29 = *((unsigned short *) 0x0000D988);
  var30 = *((unsigned short *) 0x0000D984);
  var31 = *((unsigned short *) 0x0000D98A);
  ((int *) var10)[2] = var23;
  ((int *) var10)[4] = var24;
  ((int *) var10)[5] = var25;
  ((int *) var10)[6] = var26;
  ((int *) var10)[7] = var27;
  ((int *) var10)[8] = var28;
  ((int *) var10)[9] = var29;
  ((int *) var10)[10] = var30;
  ((int *) var10)[11] = var31;
  var32 = *((int *) 0x0000D994);
  ((int *) var10)[16] = var32;
  var33 = *((int *) 0x0000D990);
  ((int *) var10)[17] = var33;
  var34 = *((int *) 0x0000D998);
  ((int *) var10)[18] = var34;
  var35 = *((int *) 0x0000D99C);
  ((int *) var10)[19] = var35;
  var36 = *((int *) 0x0000D950);
  if (!(((0x007FFFFF < var36)) == 0x00000000))
  {
    var37 = *((unsigned char *) 0x0000D97B);
    *((int *) 0xBE1401A0) = var37;
  }
  var38 = ((int *) var10)[0];
  ((int *) var10)[0] = (var38 | 0x00000003);
  var39 = *((int *) 0x0000D954);
  if (!(var39 == 0x00000000))
  {
    ((int *) var10)[28] = 0x00000001;
  }
  sub_00774 ();
  var42 = *((int *) 0x0000D950);
  if (((0x007FFFFF < var42)) != 0x00000000)
  {
    var57 = *((unsigned char *) 0x0000D978);
    sceSysreg_driver_9746F3B2 (var57, 0x00000001);
    var60 = *((unsigned char *) 0x0000D979);
    *((int *) 0xBE1401B0) = (var60 + 0xFFFFFFFF);
  }
  else
  {
    var43 = *((unsigned char *) 0x0000D979);
    var44 = *((unsigned char *) 0x0000D978);
    sceSysreg_driver_9746F3B2 (var44, var43);
  }
  var49 = sub_00768 ();
  var50 = *((int *) 0x0000D94C);
  if (var50 != 0x00000000)
  {
    sub_00A80 ();
    ra = ((int *) sp)[4];
  }
  else
  {
    ra = ((int *) sp)[4];
  }
  var51 = ((int *) sp)[3];
  var52 = ((int *) sp)[2];
  var53 = ((int *) sp)[1];
  var54 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x000079D4
 */
void sceLcdc_driver_5DF2F52A ()
{
  var1 = 0x0000D94C;
  var2 = *((int *) 0x0000D96C);
  var3 = *((int *) 0x0000D950);
  var4 = ((int *) var2)[1];
  *((char *) 0x0000D97A) = var4;
  if (!(((0x007FFFFF < var3)) == 0x00000000))
  {
    var5 = *((int *) 0xBE1401A0);
    *((char *) 0x0000D97B) = var5;
    var6 = *((int *) 0xBE140180);
    *((int *) 0x0000D9A8) = var6;
    var7 = *((int *) 0xBE140184);
    *((int *) 0x0000D9AC) = var7;
    var8 = *((int *) 0xBE140188);
    *((int *) 0x0000D9B0) = var8;
    var9 = *((int *) 0xBE14018C);
    *((int *) 0x0000D9B4) = var9;
    var10 = *((int *) 0xBE140190);
    *((int *) 0x0000D9B8) = var10;
    var11 = *((int *) 0xBE140194);
    *((int *) 0x0000D9BC) = var11;
    var12 = *((int *) 0xBE140198);
    *((int *) 0x0000D9C0) = var12;
  }
  var13 = ((int *) var2)[2];
  var14 = *((unsigned char *) 0x0000D97A);
  *((int *) 0x0000D968) = var13;
  var15 = ((int *) var2)[4];
  var16 = ((int *) var2)[5];
  var17 = ((int *) var2)[6];
  var18 = ((int *) var2)[7];
  var19 = ((int *) var2)[8];
  var20 = ((int *) var2)[9];
  var21 = ((int *) var2)[10];
  var22 = ((int *) var2)[11];
  var23 = ((int *) var2)[16];
  *((short *) 0x0000D97E) = var15;
  *((int *) 0x0000D994) = var23;
  var24 = ((int *) var2)[17];
  *((short *) 0x0000D980) = var16;
  *((int *) 0x0000D990) = var24;
  var25 = ((int *) var2)[18];
  *((short *) 0x0000D97C) = var17;
  *((int *) 0x0000D998) = var25;
  var26 = ((int *) var2)[19];
  __asm__ ("lwc1       $fpr01, -15948($t5);");
  *((short *) 0x0000D982) = var18;
  *((short *) 0x0000D986) = var19;
  *((short *) 0x0000D988) = var20;
  *((short *) 0x0000D984) = var21;
  *((short *) 0x0000D98A) = var22;
  __asm__ ("swc1       $fpr01, 40($t6);"
    : 
    : "=r"(0x0000D94C));
  *((int *) 0x0000D99C) = var26;
  if (var14 != 0x00000000)
  {
    var68 = *((int *) 0x0000D9A8);
    if (var68 == 0x00000001)
    {
      var69 = *((int *) 0x0000D9AC);
      var70 = *((int *) 0x0000D9B0);
      *((int *) 0x0000D960) = var69;
      *((int *) 0x0000D964) = var70;
    }
    else
    {
      *((int *) 0x0000D964) = var26;
      *((int *) 0x0000D960) = var25;
    }
  }
  else
  {
    *((int *) 0x0000D964) = (var22 & 0x0000FFFF);
    *((int *) 0x0000D960) = (var18 & 0x0000FFFF);
  }
  var27 = *((int *) 0xBC100060);
  var28 = var27 & 0x00300000;
  *((char *) 0x0000D978) = ((var27 >> 22) & 0x00000001);
  if (var28 == 0x00100000)
  {
    var29 = 0x00000001;

  label17:
    *((char *) 0x0000D979) = var29;

  label18:
  }
  else
  {
    if (((0x00100000 < var28)) != 0x00000000)
    {
      var29 = 0x00000002;
      if (var28 == 0x00200000)
        goto label17;
      if (var28 != 0x00300000)
      {
      }
      else
      {
        *((char *) 0x0000D979) = 0x00000001;
        *((char *) 0x0000D978) = 0x00000002;
      }
    }
    else
    {
      var29 = 0x00000003;
      if (var28 == 0x00000000)
        goto label17;
      goto label18;
    }
  }
  var30 = *((int *) 0x0000D950);
  if (((0x007FFFFF < var30)) == 0x00000000)
  {
    var33 = *((unsigned short *) 0x0000D984);
  }
  else
  {
    var31 = *((int *) 0xBE1401B0);
    var32 = *((unsigned char *) 0x0000D979);
    *((char *) 0x0000D979) = (var32 * (var31 + 0x00000001));
    var33 = *((unsigned short *) 0x0000D984);
  }
  var34 = *((unsigned short *) 0x0000D97C);
  var35 = *((unsigned short *) 0x0000D97E);
  var36 = *((unsigned short *) 0x0000D986);
  var37 = *((unsigned short *) 0x0000D988);
  var38 = *((unsigned short *) 0x0000D980);
  var39 = *((unsigned short *) 0x0000D982);
  var40 = *((unsigned short *) 0x0000D98A);
  var41 = *((unsigned char *) 0x0000D97B);
  var42 = 0x0000D94C;
  var43 = *((int *) 0x0000D958);
  var44 = 0x0000C2B4;
  var45 = 0x00000000;
  while (1) {
    var46 = ((unsigned short *) var44)[6];
    var47 = ((unsigned short *) var44)[7];
    var48 = ((unsigned short *) var44)[8];
    var49 = ((unsigned short *) var44)[9];
    var45 = var45 + 0x00000001;
    if ((((var34 + var35) + var38) + var39) == ((((var46 + var47) + var48) + var49) * var43))
    {
      var60 = ((unsigned short *) var44)[10];
      var61 = ((unsigned short *) var44)[11];
      var62 = ((unsigned short *) var44)[12];
      var63 = ((unsigned short *) var44)[13];
      if ((((var33 + var36) + var37) + var40) != (((var60 + var61) + var62) + var63))
      {

      label32:
        var44 = var44 + 0x0000001C;
        if (((var45 < 0x0000000D)) != 0x00000000)
          continue;
        break;
      }
      else
      {
        if (var36 != var61)
          goto label32;
        var64 = ((unsigned char *) var44)[11];
        if ((var41 & 0x00000007) != var64)
          goto label32;
        __asm__ ("lwc1       $fpr02, 4($a1);");
        var65 = ((int *) var44)[0];
        __asm__ ("swc1       $fpr02, 40($t7);"
          : 
          : "=r"(0x0000D94C));
        *((int *) 0x0000D95C) = var65;
        if (var65 == 0x00000000)
          goto label33;
        var66 = *((unsigned char *) 0x0000D97A);
        if (!(var66 != 0x00000000))
        {
          var67 = *((unsigned short *) 0x0000D980);
          if (var43 == 0x00000000)
          {
            __asm__ ("break      0x00007;");
          }
          *((int *) 0x0000D98C) = ((var67 / var43) - var48);
          goto label33;
        }
      }
    }
    else
    goto label32;
    goto label34;
  }

label33:

label34:
  var50 = *((int *) 0x0000D9A8);
  var51 = 0x00000001;
  *((int *) 0x0000D9A4) = 0x00000000;
  *((int *) 0x0000D9A0) = 0x00000000;
  if (var50 == 0x00000001)
  {
    var53 = 0x0000C420;
    var54 = 0x00000000;
    var55 = 0x0000C42C;
    while (1) {
      var56 = ((unsigned short *) var55)[0];
      var57 = *((int *) 0x0000D9C0);
      var54 = var54 + 0x00000001;
      var55 = var55 + 0x00000010;
      if (var57 == var56)
      {
        var59 = ((int *) var53)[0];
        *((int *) 0x0000D9A0) = var59;
      }
      else
      {
        var53 = var53 + 0x00000010;
        if (((var54 < 0x00000008)) != 0x00000000)
          continue;
        break;
      }
    }
    var58 = *((int *) 0x0000D9A0);
    if (!(var58 != 0x00000000))
    {
      var51 = 0x00000002;

    label42:
      *((int *) 0x0000D9A4) = var51;
    }
  }
  else
  {
    var52 = *((unsigned char *) 0x0000D97B);
    if (!((var52 & 0x00000020) == 0x00000000))
      goto label42;
  }
  return;
}

/**
 * Subroutine at address 0x00007D50
 */
void sub_07D50 (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  if (arg1 == 0x00004004)
  {
    var7 = ((int *) arg3)[1];
    if (var7 == 0x00000002)
    {
      ra = ((int *) sp)[0];
    }
    else
    {
      sub_00A8C ();
      sub_00774 ();
      ra = ((int *) sp)[0];
    }
  }
  else
  {
    if (arg1 == 0x00010004)
    {
      var1 = ((int *) arg3)[1];
      var2 = ((int *) var1)[1];
      if (var2 == 0x80000000)
      {
        sceLcdc_driver_5DF2F52A ();
        ra = ((int *) sp)[0];
      }
      else
      {
        sub_07788 ();
        ra = ((int *) sp)[0];
      }
    }
    else
    {
      ra = ((int *) sp)[0];
    }
  }
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00007DD8
 */
void sub_07DD8 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sceSysreg_driver_DED12806 (0x00000000);
  sceSysreg_driver_A4706857 (0x00000000, 0x00000004);
  sceSysreg_driver_74C6F776 (0x00000000);
  while (1) {
    var7 = *((int *) 0xBE700020);
    if ((var7 & 0x00000004) != 0x00000000)
      continue;
    break;
  }
  *((int *) 0xBE700000) = 0x00000000;
  while (1) {
    var8 = *((int *) 0xBE700020);
    if ((var8 & 0x00000004) != 0x00000000)
      continue;
    break;
  }
  while (1) {
    var9 = *((int *) 0xBE700020);
    if ((var9 & 0x00000002) != 0x00000000)
      continue;
    break;
  }
  *((int *) 0xBE700004) = 0x00000000;
  while (1) {
    var10 = *((int *) 0xBE700020);
    if ((var10 & 0x00000008) != 0x00000000)
      continue;
    break;
  }
  *((int *) 0xBE70000C) = 0xFFFFFFFF;
  while (1) {
    var11 = *((int *) 0xBE700020);
    if ((var11 & 0x00000010) != 0x00000000)
      continue;
    break;
  }
  *((int *) 0xBE700010) = 0x00000000;
  while (1) {
    var12 = *((int *) 0xBE700020);
    if ((var12 & 0x00000020) != 0x00000000)
      continue;
    break;
  }
  *((int *) 0xBE700014) = 0x00000000;
  while (1) {
    var13 = *((int *) 0xBE700020);
    if ((var13 & 0x0000003A) != 0x00000000)
      continue;
    break;
  }
  *((int *) 0xBE700000) = 0x00000001;
  while (1) {
    var14 = *((int *) 0xBE700020);
    if ((var14 & 0x00000004) != 0x00000000)
      continue;
    break;
  }
  sceSysreg_driver_DED12806 (0x00000000);
  sceSysreg_driver_A4706857 (0x00000000, 0x00000006);
  sceSysreg_driver_74C6F776 (0x00000000);
  ra = ((int *) sp)[0];
  *((int *) 0xBE700024) = 0x00000001;
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00007EF8
 */
int sceLcdc_driver_BAF165CE (int arg1, int arg2, int arg3, int arg4)
{
  var1 = 0x80000108;
  if (!(((arg4 < 0x00000004)) == 0x00000000))
  {
    var2 = 0x0000C2B4;
    var3 = 0x00000000;
    var4 = 0x0000C2B4;
    var5 = *((int *) 0x0000C2B4);
    while (1) {
      var3 = var3 + 0x00000001;
      var6 = var4;
      var2 = var2 + 0x0000001C;
      var4 = var4 + 0x0000001C;
      if (var5 == arg1)
        break;
      if (((var3 < 0x0000000D)) != 0x00000000)
      {
        var5 = ((int *) var2)[0];
        continue;
      }
      else
      {
        var6 = 0x00000000;
      }
    }
    var1 = 0x80000107;
    if (!(var6 == 0x00000000))
    {
      if (((arg2 < 0x000001E0)) == 0x00000000)
      {
        var10 = ((unsigned short *) var6)[9];
        var1 = 0x80000104;
        if (((var10 < arg2)) == 0x00000000)
        {

        label14:
          var1 = 0x80000104;
          if (!((arg2 & 0x00000003) != 0x00000000))
          {
            if (((arg3 < 0x00000110)) == 0x00000000)
            {
              var9 = ((unsigned short *) var6)[13];
              var1 = 0x80000104;
              if (((var9 < arg3)) == 0x00000000)
              {

              label20:
                var1 = 0x00000000;
              }
              else
              {
              }
            }
            else
            {
              var8 = ((unsigned short *) var6)[13];
              var1 = 0x80000104;
              if (!(((var8 < 0x00000110)) == 0x00000000))
                goto label20;
            }
          }
        }
        else
        {
        }
      }
      else
      {
        var7 = ((unsigned short *) var6)[9];
        var1 = 0x80000104;
        if (!(((var7 < 0x000001E0)) == 0x00000000))
          goto label14;
      }
    }
  }
  return var1;
}

/**
 * Subroutine at address 0x00007FD8
 */
void sceLcdc_driver_E9DBD35F (int arg1, int arg2, int arg3, int arg4)
{
  sp = sp + 0xFFFFFFD0;
  ((int *) sp)[5] = s5;
  var1 = arg1;
  ((int *) sp)[4] = s4;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  ((int *) sp)[8] = ra;
  ((int *) sp)[7] = s7;
  ((int *) sp)[6] = s6;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var4 = sceLcdc_driver_BAF165CE (arg1, arg2, arg3, arg4);
  var5 = var4;
  if (!(var4 < 0))
  {
    var6 = *((int *) 0x0000D958);
    var7 = 0x0000C2B4;
    var8 = 0x0000C2B4;
    var9 = 0x00000000;
    var10 = *((int *) 0x0000C2B4);
    while (1) {
      var9 = var9 + 0x00000001;
      var11 = var8;
      var7 = var7 + 0x0000001C;
      var8 = var8 + 0x0000001C;
      if (var10 == var1)
        break;
      if (((var9 < 0x0000000D)) != 0x00000000)
      {
        var10 = ((int *) var7)[0];
        continue;
      }
      else
      {
        var11 = 0x00000000;
      }
    }
    var14 = InterruptManagerForKernel_092968F4 ();
    *((int *) 0x0000D960) = (arg2 * var6);
    *((int *) 0x0000D964) = arg3;
    *((int *) 0x0000D968) = arg4;
    *((int *) 0x0000D95C) = var1;
    var15 = *((unsigned short *) 0x0000D978);
    var16 = ((unsigned short *) var11)[4];
    if (!(var15 == var16))
    {
      sub_00774 ();
      var19 = *((int *) 0x0000D950);
      var20 = ((unsigned char *) var11)[8];
      if (((0x007FFFFF < var19)) != 0x00000000)
      {
        sceSysreg_driver_9746F3B2 (var20, 0x00000001);
        var142 = ((unsigned char *) var11)[9];
        *((int *) 0xBE1401B0) = (var142 + 0xFFFFFFFF);
      }
      else
      {
        var21 = ((unsigned char *) var11)[9];
        sceSysreg_driver_9746F3B2 (var20, var21);
      }
      var26 = sub_00768 ();
    }
    var27 = ((int *) var11)[0];
    var28 = *((int *) 0x0000D958);
    *((int *) 0x0000D970) = var27;
    var29 = ((int *) var11)[1];
    *((int *) 0x0000D974) = var29;
    var30 = ((int *) var11)[2];
    *((int *) 0x0000D978) = var30;
    var31 = ((int *) var11)[3];
    *((int *) 0x0000D97C) = var31;
    var32 = ((int *) var11)[4];
    *((int *) 0x0000D980) = var32;
    var33 = ((int *) var11)[5];
    *((int *) 0x0000D984) = var33;
    var34 = ((int *) var11)[6];
    *((int *) 0x0000D988) = var34;
    if (!(var28 == 0x00000001))
    {
      var35 = *((unsigned short *) 0x0000D97E);
      var36 = *((unsigned short *) 0x0000D982);
      var37 = *((unsigned short *) 0x0000D980);
      var38 = *((unsigned short *) 0x0000D97C);
      *((short *) 0x0000D97E) = (var35 * var28);
      *((short *) 0x0000D982) = (var36 * var28);
      *((short *) 0x0000D980) = (var37 * var28);
      *((short *) 0x0000D97C) = (var38 * var28);
    }
    var39 = *((unsigned char *) 0x0000D97A);
    if (var39 == 0x00000001)
    {
      var138 = *((unsigned short *) 0x0000D982);
      var139 = *((int *) 0x0000D960);
      if (var138 == var139)
      {
        *((char *) 0x0000D97A) = 0x00000000;

      label30:
      }
      else
      {
      }
    }
    else
    goto label30;
    var40 = *((int *) 0x0000D9A4);
    if (var40 == 0x00000001)
    {
      var137 = *((unsigned char *) 0x0000D97B);
      if (!((var137 & 0x00000001) == 0x00000000))
      {
        *((char *) 0x0000D97B) = (var137 | 0x00000020);
      }
    }
    else
    {
    }
    var41 = *((unsigned char *) 0x0000D97A);
    *((int *) 0x0000D9A8) = 0x00000000;
    if (var41 != 0x00000000)
    {
      var92 = *((unsigned short *) 0x0000D982);
      if (((var92 < 0x000001E1)) != 0x00000000)
      {
        var106 = *((int *) 0x0000D9A4);

      label42:
        if (var106 == 0x00000002)
        {
          var131 = *((int *) 0x0000D964);
          var132 = *((int *) 0x0000D960);
          var133 = *((unsigned short *) 0x0000D98A);
          var134 = *((unsigned short *) 0x0000D982);
          var135 = var133 - var131;
          var136 = var134 - var132;
          *((int *) 0x0000D9A8) = 0x00000001;
          *((int *) 0x0000D994) = ((var135 + (var135 >> 0x0000001F)) >> 0x00000001);
          *((int *) 0x0000D9AC) = var132;
          *((int *) 0x0000D990) = ((var136 + (var136 >> 0x0000001F)) >> 0x00000001);
          *((int *) 0x0000D9B0) = var131;
          *((int *) 0x0000D998) = var132;
          *((int *) 0x0000D9B4) = 0x00000800;
          *((int *) 0x0000D99C) = var131;
          *((int *) 0x0000D9B8) = 0x00000800;
          *((int *) 0x0000D9BC) = 0x00001000;
          *((int *) 0x0000D9C0) = 0x00001000;
        }
        else
        {
          var107 = *((unsigned short *) 0x0000D98A);
          var108 = *((int *) 0x0000D964);
          var109 = *((unsigned short *) 0x0000D982);
          var110 = *((int *) 0x0000D960);
          var111 = (var107 & 0x0000FFFF) - var108;
          var112 = var109 - var110;
          var113 = !((var1 ^ 0x00000006)) ? 0x00000000 : ((var111 + (var111 >> 0x0000001F)) >> 0x00000001);
          if (!(var113 != 0x00000000))
          {
            var114 = *((unsigned char *) 0x0000D97B);
            var115 = *((unsigned short *) 0x0000D988);
            var113 = 0x00000001;
            var116 = !((var114 & 0x00000001)) ? 0x00000001 : 0x00000002;
            *((short *) 0x0000D988) = (var115 - var116);
            *((short *) 0x0000D98A) = (var107 + var116);
          }
          var117 = *((int *) 0x0000D958);
          var118 = var117 << 0x00000003;
          if (var118 == 0x00000000)
          {
            __asm__ ("break      0x00007;");
          }
          var119 = ((((var112 + (var112 >> 0x0000001F)) >> 0x00000001) / var118) * var118);
          if (((var119 < 0x000000F0)) != 0x00000000)
          {
          }
          else
          {
            var120 = *((unsigned short *) 0x0000D980);
            var121 = var119 + 0xFFFFFF10;
            var122 = *((unsigned short *) 0x0000D982);
            var123 = var120 + var121;
            var124 = var123 & 0x0000FFFF;
            *((short *) 0x0000D982) = (var122 - var121);
            var119 = 0x000000F0;
            *((short *) 0x0000D980) = var123;
            if (!(((var124 < 0x00000100)) != 0x00000000))
            {
              var125 = *((int *) 0x0000D950);
              *((short *) 0x0000D980) = 0x000000FF;
              var126 = var124 + 0xFFFFFF01;
              if (!(((0x004FFFFF < var125)) == 0x00000000))
              {
                var127 = *((unsigned short *) 0x0000D97E);
                *((short *) 0x0000D97E) = (var127 + var126);
                var126 = 0x00000000;
              }
              var128 = *((unsigned short *) 0x0000D982);
              *((short *) 0x0000D982) = (var128 + var126);
            }
          }
          var129 = *((int *) 0x0000D960);
          var130 = *((int *) 0x0000D964);
          *((int *) 0x0000D994) = var113;
          *((int *) 0x0000D99C) = var130;
          *((int *) 0x0000D990) = var119;
          *((int *) 0x0000D998) = var129;

        label61:
        }
      }
      else
      {
        var93 = *((int *) 0x0000D9A0);
        if (var93 == 0x00000000)
        {
          var106 = *((int *) 0x0000D9A4);
          goto label42;
        }
        else
        {
          var94 = (var93 << 0x00000004) + 0x0000C410;
          var95 = ((unsigned short *) var94)[5];
          var96 = ((unsigned short *) var94)[2];
          var97 = *((unsigned short *) 0x0000D98A);
          var98 = ((unsigned short *) var94)[6];
          var99 = var92 - var96;
          var100 = var97 - var95;
          var101 = ((unsigned short *) var94)[4];
          var102 = ((unsigned short *) var94)[7];
          var103 = ((unsigned short *) var94)[3];
          var104 = *((int *) 0x0000D960);
          var105 = *((int *) 0x0000D964);
          *((int *) 0x0000D9A8) = 0x00000001;
          *((int *) 0x0000D994) = ((var100 + (var100 >> 0x0000001F)) >> 0x00000001);
          *((int *) 0x0000D9AC) = var104;
          *((int *) 0x0000D990) = ((var99 + (var99 >> 0x0000001F)) >> 0x00000001);
          *((int *) 0x0000D9B0) = var105;
          *((int *) 0x0000D998) = var96;
          *((int *) 0x0000D9B4) = var101;
          *((int *) 0x0000D99C) = var95;
          *((int *) 0x0000D9B8) = var102;
          *((int *) 0x0000D9BC) = var103;
          *((int *) 0x0000D9C0) = var98;
        }
      }
    }
    else
    {
      var42 = *((int *) 0x0000D95C);
      *((int *) 0x0000D994) = 0x00000000;
      var43 = 0x00000000;
      *((int *) 0x0000D990) = 0x00000000;
      if (!(var42 == 0x00000000))
      {
        var44 = *((int *) 0x0000D958);
        var45 = *((int *) 0x0000D98C);
        var43 = (var45 * var44);
      }
      var46 = *((unsigned short *) 0x0000D98A);
      var47 = *((unsigned short *) 0x0000D980);
      var48 = *((unsigned short *) 0x0000D97C);
      var49 = *((int *) 0x0000D964);
      *((short *) 0x0000D980) = (var47 + var43);
      *((short *) 0x0000D97C) = (var48 - var43);
      if (!(((var49 < (var46 & 0x0000FFFF))) == 0x00000000))
      {
        var50 = *((unsigned short *) 0x0000D964);
        var51 = *((unsigned short *) 0x0000D984);
        *((short *) 0x0000D98A) = var50;
        *((short *) 0x0000D984) = (var51 + (var46 - var50));
      }
      goto label61;
    }
    var52 = *((int *) 0x0000D96C);
    var53 = *((unsigned char *) 0x0000D97A);
    ((int *) var52)[1] = var53;
    var54 = *((int *) 0x0000D950);
    if (((0x007FFFFF < var54)) == 0x00000000)
    {
    }
    else
    {
      var55 = *((int *) 0xBE1401A0);
      if ((var55 & 0x00000001) != 0x00000000)
      {
      }
      else
      {
        var56 = *((unsigned char *) 0x0000D97B);
        if ((var56 & 0x00000001) != 0x00000000)
        {
          sub_07DD8 ();
        }
        else
        {
        }
      }
      var57 = *((unsigned char *) 0x0000D97B);
      *((int *) 0xBE1401A0) = ((var57 & 0xFFFFFFFE) | (0x00000000 & 0x00000001));
      var58 = *((int *) 0x0000D9A8);
      *((int *) 0xBE140180) = var58;
      var59 = *((int *) 0x0000D9AC);
      *((int *) 0xBE140184) = var59;
      var60 = *((int *) 0x0000D9B0);
      *((int *) 0xBE140188) = var60;
      var61 = *((int *) 0x0000D9B4);
      *((int *) 0xBE14018C) = var61;
      var62 = *((int *) 0x0000D9B8);
      *((int *) 0xBE140190) = var62;
      var63 = *((int *) 0x0000D9BC);
      *((int *) 0xBE140194) = var63;
      var64 = *((int *) 0x0000D9C0);
      *((int *) 0xBE140198) = var64;
    }
    var65 = *((int *) 0x0000D968);
    var66 = *((unsigned short *) 0x0000D97E);
    var67 = *((unsigned short *) 0x0000D980);
    var68 = *((unsigned short *) 0x0000D97C);
    var69 = *((unsigned short *) 0x0000D982);
    var70 = *((unsigned short *) 0x0000D986);
    var71 = *((unsigned short *) 0x0000D988);
    var72 = *((unsigned short *) 0x0000D984);
    var73 = *((unsigned short *) 0x0000D98A);
    ((int *) var52)[2] = var65;
    ((int *) var52)[4] = var66;
    ((int *) var52)[5] = var67;
    ((int *) var52)[6] = var68;
    ((int *) var52)[7] = var69;
    ((int *) var52)[8] = var70;
    ((int *) var52)[9] = var71;
    ((int *) var52)[10] = var72;
    ((int *) var52)[11] = var73;
    var74 = *((int *) 0x0000D994);
    ((int *) var52)[16] = var74;
    var75 = *((int *) 0x0000D990);
    ((int *) var52)[17] = var75;
    var76 = *((int *) 0x0000D998);
    ((int *) var52)[18] = var76;
    var77 = *((int *) 0x0000D99C);
    ((int *) var52)[19] = var77;
    var78 = *((int *) 0x0000D950);
    if (!(((0x007FFFFF < var78)) == 0x00000000))
    {
      var79 = *((unsigned char *) 0x0000D97B);
      *((int *) 0xBE1401A0) = var79;
    }
    if (var1 == 0x0000000E)
    {
      *((int *) 0x0000D954) = 0x00000000;
      ((int *) var52)[28] = 0x00000000;
    }
    InterruptManagerForKernel_5F10D406 (var14);
    var5 = 0x00000000;
  }
  ra = ((int *) sp)[8];
  var82 = ((int *) sp)[7];
  var83 = ((int *) sp)[6];
  var84 = ((int *) sp)[5];
  var85 = ((int *) sp)[4];
  var86 = ((int *) sp)[3];
  var87 = ((int *) sp)[2];
  var88 = ((int *) sp)[1];
  var89 = ((int *) sp)[0];
  sp = sp + 0x00000030;
  return;
}

/**
 * Subroutine at address 0x00008618
 */
void sceLcdc_driver_88C3D167 (int arg1, int arg2, int arg3, int arg4)
{
  if (!(arg1 == 0x00000000))
  {
    var1 = *((int *) 0x0000D95C);
    ((int *) arg1)[0] = var1;
  }
  if (!(arg2 == 0x00000000))
  {
    var2 = *((int *) 0x0000D958);
    var3 = *((int *) 0x0000D960);
    if (var2 == 0x00000000)
    {
      __asm__ ("break      0x00007;");
    }
    ((int *) arg2)[0] = (var3 / var2);
  }
  if (!(arg3 == 0x00000000))
  {
    var4 = *((int *) 0x0000D964);
    ((int *) arg3)[0] = var4;
  }
  if (!(arg4 == 0x00000000))
  {
    var5 = *((int *) 0x0000D968);
    ((int *) arg4)[0] = var5;
  }
  return;
}

/**
 * Subroutine at address 0x0000867C
 */
void sceLcdc_driver_C004BBE0 ()
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  ((int *) sp)[0] = s0;
  ((int *) sp)[4] = ra;
  ((int *) sp)[1] = s1;
  var3 = InterruptManagerForKernel_092968F4 ();
  var4 = *((int *) 0x0000D96C);
  var5 = ((int *) var4)[0];
  ((int *) var4)[0] = ((var5 & 0xFFFFFFFE) | (0x00000000 & 0x00000001));
  var6 = *((int *) 0x0000D950);
  if (((0x007FFFFF < var6)) != 0x00000000)
  {
    var15 = ThreadManForKernel_369ED59D ();
    while (1) {
      var18 = ThreadManForKernel_369ED59D ();
      if ((((var18 - var15) < 0x00000040)) != 0x00000000)
        continue;
      break;
    }
  }
  ((int *) var4)[0] = var5;
  InterruptManagerForKernel_5F10D406 (var3);
  ra = ((int *) sp)[4];
  var9 = ((int *) sp)[3];
  var10 = ((int *) sp)[2];
  var11 = ((int *) sp)[1];
  var12 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00008728
 */
void sceLcdc_driver_2D80BB2E (int arg1, int arg2, int arg3, int arg4, int arg5)
{
  if (!(arg1 == 0x00000000))
  {
    var1 = *((unsigned short *) 0x0000D984);
    ((int *) arg1)[0] = var1;
  }
  if (!(arg2 == 0x00000000))
  {
    var2 = *((unsigned short *) 0x0000D986);
    ((int *) arg2)[0] = var2;
  }
  if (!(arg3 == 0x00000000))
  {
    var3 = *((unsigned short *) 0x0000D988);
    ((int *) arg3)[0] = var3;
  }
  if (!(arg4 == 0x00000000))
  {
    var4 = *((unsigned short *) 0x0000D984);
    var5 = *((unsigned short *) 0x0000D986);
    var6 = *((unsigned short *) 0x0000D988);
    ((int *) arg4)[0] = ((var4 + var5) + var6);
  }
  if (!(arg5 == 0x00000000))
  {
    var7 = *((unsigned short *) 0x0000D984);
    var8 = *((unsigned short *) 0x0000D986);
    var9 = *((unsigned short *) 0x0000D988);
    var10 = *((unsigned short *) 0x0000D98A);
    ((int *) arg5)[0] = (((var7 + var8) + var9) + var10);
  }
  return;
}

/**
 * Subroutine at address 0x000087B4
 */
void sceLcdc_driver_525E7EB1 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[2] = ra;
  var1 = *((int *) 0x0000D96C);
  ((int *) sp)[0] = s0;
  var4 = InterruptManagerForKernel_092968F4 ();
  var5 = 0x00000001;
  while (1) {
    var6 = 0xFFFFFFFF;
    if (((var5 < 0x00000065)) == 0x00000000)
      break;
    var6 = ((int *) var1)[12];
    var7 = ((int *) var1)[12];
    var5 = var5 + 0x00000001;
    if (var7 != var6)
      continue;
    break;
  }
  InterruptManagerForKernel_5F10D406 (var4);
  ra = ((int *) sp)[2];
  var10 = ((int *) sp)[1];
  var11 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00008818
 */
void sceLcdc_driver_35F45B50 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[2] = ra;
  var1 = *((int *) 0x0000D96C);
  ((int *) sp)[0] = s0;
  var4 = InterruptManagerForKernel_092968F4 ();
  var5 = 0x00000001;
  while (1) {
    var6 = 0xFFFFFFFF;
    if (((var5 < 0x00000004)) == 0x00000000)
      break;
    var6 = ((int *) var1)[13];
    var7 = ((int *) var1)[13];
    var5 = var5 + 0x00000001;
    if (var7 != var6)
      continue;
    break;
  }
  InterruptManagerForKernel_5F10D406 (var4);
  ra = ((int *) sp)[2];
  var10 = ((int *) sp)[1];
  var11 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x0000887C
 */
void sub_0887C ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sub_075F0 ();
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x0000889C
 */
void sub_0889C ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sceSysEventForKernel_D7D3FDCD (0x0000C744);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000088C0
 */
void sceLcdc_driver_0BFF31C5 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sub_00A80 ();
  ra = ((int *) sp)[0];
  *((int *) 0x0000D94C) = 0x00000001;
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000088EC
 */
void sceLcdc_driver_3EDBFCB9 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sub_00A8C ();
  ra = ((int *) sp)[0];
  *((int *) 0x0000D94C) = 0x00000000;
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00008914
 */
void sceLcdc_driver_451FE1A1 (int arg1)
{
  var1 = 0x80000107;
  if (!(((arg1 < 0x00000009)) == 0x00000000))
  {
    *((int *) 0x0000D9A0) = arg1;
    var1 = 0x00000000;
  }
  return;
}

/**
 * Subroutine at address 0x00008938
 */
void sceLcdc_driver_A3DCEF64 (int arg1)
{
  var1 = 0x80000107;
  if (!(((arg1 < 0x00000003)) == 0x00000000))
  {
    *((int *) 0x0000D9A4) = arg1;
    var1 = 0x00000000;
  }
  return;
}

/**
 * Subroutine at address 0x0000895C
 */
void sceLcdc_driver_94F83F74 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[1] = ra;
  var1 = arg2;
  var4 = InterruptManagerForKernel_092968F4 ();
  var5 = *((int *) 0x0000D95C);
  var6 = *((int *) 0x0000D98C);
  *((int *) 0x0000D98C) = var1;
  if (!(var5 == 0x00000000))
  {
    var7 = *((unsigned char *) 0x0000D97A);
    if (!(var7 != 0x00000000))
    {
      var8 = *((int *) 0x0000D958);
      var9 = *((unsigned short *) 0x0000D97C);
      var10 = *((unsigned short *) 0x0000D980);
      var11 = *((int *) 0x0000D96C);
      var12 = *((unsigned short *) 0x0000D982);
      var13 = ((var1 - var6) * var8);
      var14 = var9 - var13;
      ((int *) var11)[6] = (var14 & 0x0000FFFF);
      *((short *) 0x0000D980) = (var10 + var13);
      ((int *) var11)[7] = var12;
      *((short *) 0x0000D97C) = var14;
    }
  }
  InterruptManagerForKernel_5F10D406 (var4);
  ra = ((int *) sp)[1];
  var17 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000089F0
 */
void sceLcdc_driver_1F01BD08 ()
{
  __asm__ ("lwc1       $fpr00, 12($v1);"
           "lwc1       $fpr03, 40($v1);"
           "cvt.s.w    $fpr04, $fpr00;");
  __asm__ ("mul.s      $fpr00, $fpr03, $fpr04;");
  return;
}

/**
 * Subroutine at address 0x00008A0C
 */
void sceLcdc_driver_BB839185 ()
{
  var1 = *((int *) 0x0000D958);
  return;
}

/**
 * Subroutine at address 0x00008A18
 */
void sceLcdc_driver_56307DBC ()
{
  __asm__ ("lwc1       $fpr00, -9868($v1);");
  return;
}

/**
 * Subroutine at address 0x00008A24
 */
void sceLcdc_driver_C943B9A2 ()
{
  var1 = *((unsigned short *) 0x0000D97C);
  var2 = *((unsigned short *) 0x0000D97E);
  var3 = *((unsigned short *) 0x0000D980);
  __asm__ ("lwc1       $fpr04, 12($a2);");
  var4 = *((unsigned short *) 0x0000D982);
  __asm__ ("cvt.s.w    $fpr05, $fpr04;");
  var5 = ((var1 + var2) + var3) + var4;
  __asm__ ("lwc1       $fpr02, 40($a2);"
           "mtc1       $v0, $fpr1;"
           "mul.s      $fpr04, $fpr02, $fpr05;"
           "cvt.s.w    $fpr03, $fpr01;"
    : 
    : "=r"(var5));
  __asm__ ("div.s      $fpr00, $fpr04, $fpr03;");
  return;
}

/**
 * Subroutine at address 0x00008A68
 */
void sceLcdc_driver_9D4FB8B1 ()
{
  var1 = *((unsigned short *) 0x0000D97C);
  var2 = *((unsigned short *) 0x0000D97E);
  var3 = *((unsigned short *) 0x0000D980);
  var4 = *((unsigned short *) 0x0000D982);
  var5 = *((unsigned char *) 0x0000D97B);
  var6 = *((unsigned short *) 0x0000D984);
  var7 = *((unsigned short *) 0x0000D986);
  var8 = *((unsigned short *) 0x0000D988);
  var9 = *((unsigned short *) 0x0000D98A);
  var10 = ((var1 + var2) + var3) + var4;
  __asm__ ("lwc1       $fpr02, 12($t4);"
           "lwc1       $fpr05, 40($t4);"
           "cvt.s.w    $fpr06, $fpr02;");
  var11 = ((!(((var5 & 0x00000005) ^ 0x00000005)) ? (var10 >> 0x00000001) : var10) * (((var6 + var7) + var8) + var9));
  __asm__ ("mtc1       $v1, $fpr1;"
           "mul.s      $fpr03, $fpr05, $fpr06;"
           "cvt.s.w    $fpr04, $fpr01;"
    : 
    : "=r"(var11));
  __asm__ ("div.s      $fpr00, $fpr03, $fpr04;");
  return;
}

/**
 * Subroutine at address 0x00008AE4
 */
void sceLcdc_driver_75C4DA9A ()
{
  var1 = *((int *) 0x0000D96C);
  var2 = ((int *) var1)[20];
  if (var2 == 0x00000001)
  {
    ((int *) var1)[20] = var2;
  }
  return;
}

/**
 * Subroutine at address 0x00008B10
 */
void sceLcdc_driver_90AA786C ()
{
  var1 = *((int *) 0xBE700004);
  var2 = *((int *) 0xBE700004);
  if (var1 != var2)
  {
    sceLcdc_driver_90AA786C ();
  }
  else
  {
  }
  return;
}

/**
 * Subroutine at address 0x00008B30
 */
void sub_08B30 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[3] = ra;
  ((int *) sp)[0] = s0;
  SysclibForKernel_10F3BB61 (0x0000D9C4, 0x00000000, 0x00000040);
  sceSysreg_driver_F97D9D73 ();
  sceSysreg_driver_9DD1F821 ();
  var9 = ThreadManForKernel_B7D098C6 (0x0000C13C, 0x00000801, 0x00000000, 0x00000000);
  *((int *) 0x0000D9C4) = var9;
  var12 = ThreadManForKernel_55C20A00 (0x0000C13C, 0x00000001, 0x00000000, 0x00000000);
  *((int *) 0x0000D9C8) = var12;
  var15 = KDebugForKernel_E892D9A1 ();
  *((int *) 0x0000D9CC) = 0x00000000;
  *((int *) 0x0000D9D0) = var15;
  *((int *) 0xBD101038) = 0x00000303;
  var18 = sceSysreg_driver_E2A5D1EE ();
  if (((0x004FFFFF < var18)) != 0x00000000)
  {
    *((int *) 0x0000D9FC) = 0x0B060309;
  }
  else
  {
    *((int *) 0x0000D9FC) = 0x0B040205;
  }
  var19 = *((int *) 0x0000D9FC);
  *((int *) 0xBD101200) = var19;
  InterruptManagerForKernel_58DD8978 (0x00000014, 0x00000002, 0x00008C98, 0x00000000, 0x00000000);
  InterruptManagerForKernel_4D6E7305 (0x00000014);
  sceSysEventForKernel_CD9E4BB5 (0x0000C784);
  sceNand_driver_AE4438C7 (0x00000000);
  var30 = sub_08C88 ();
  if (var30 != 0x00000000)
  {
    sceNand_driver_7AF7B77A (0x00000000);
    sceNand_driver_D897C343 ();
  }
  else
  {
    *((int *) 0x0000D9F8) = 0x00000001;
  }
  sceNand_driver_41FFA822 ();
  ra = ((int *) sp)[3];
  var33 = ((int *) sp)[2];
  var34 = ((int *) sp)[1];
  var35 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00008C88
 */
int sub_08C88 ()
{
  var1 = *((int *) 0xBD101004);
  return (var1 & 0x00000001);
}

/**
 * Subroutine at address 0x00008C98
 */
void sub_08C98 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[2] = ra;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var1 = *((int *) 0xBD101038);
  *((int *) 0xBD101038) = ((((var1 & 0xFFFFFFFC) | (0x00000000 & 0x00000003)) | ((var1 & (var1 >> 0x00000008)) & 0x00000003)) | 0x00000300);
  __asm__ ("sync;");
  var2 = *((int *) 0x0000D9D4);
  if (var2 == 0x00000003)
  {
    var43 = *((int *) 0x0000D9EC);
    var44 = *((int *) 0x0000D9E8);
    var45 = *((int *) 0x0000D9E0);
    var46 = *((int *) 0x0000D9E4);
    var49 = sub_09A58 (var43, var45, var46, var44);
    var50 = *((int *) 0x0000D9D8);
    var51 = *((int *) 0x0000D9E0);
    var52 = *((int *) 0x0000D9E4);
    *((int *) 0x0000D9D8) = (var50 | var49);
    *((int *) 0x0000D9E0) = (var51 + 0x00000001);
    if (!(var52 == 0x00000000))
    {
      *((int *) 0x0000D9E4) = (var52 + 0x00000200);
    }
    var53 = *((int *) 0x0000D9E8);
    if (var53 == 0x00000000)
    {
    }
    else
    {
      var54 = *((int *) 0x0000D9EC);
      var55 = var53 + 0x00000010;
      if (!((var54 & 0x00000001) != 0x00000000))
      {
        var55 = var53 + 0x0000000C;
      }
      *((int *) 0x0000D9E8) = var55;
    }
    var56 = *((int *) 0x0000D9DC);
    var57 = var56 + 0xFFFFFFFF;
    *((int *) 0x0000D9DC) = var57;
    if (var57 <= 0)
    {

    label64:
    }
    else
    {
      var60 = sub_08C88 ();
      if (var60 == 0x00000000)
      {
        var66 = *((int *) 0xBD101038);
        *((int *) 0xBD101038) = (var66 & 0xFFFFFDFC);
        var69 = sub_08C88 ();
        if (var69 == 0x00000000)
        {
          var42 = 0x00000001;

        label44:
          *((int *) 0x0000D9D4) = var42;
          goto label64;
        }
        else
        {
          var70 = *((int *) 0xBD101038);
          *((int *) 0xBD101038) = (((var70 & 0xFFFFFFFE) | (0x00000000 & 0x00000001)) | 0x00000202);

        label21:
          var61 = *((int *) 0x0000D9EC);
          *((int *) 0x0000D9D4) = 0x00000003;
          var62 = *((int *) 0x0000D9E0);
          if ((var61 & 0x00000010) == 0x00000000)
          {
            var65 = *((int *) 0xBD101000);
            var64 = var65 | 0x00010000;
          }
          else
          {
            var63 = *((int *) 0xBD101000);
            var64 = (var63 & 0xFFFEFFFF) | (0x00000000 & 0x00000001);
          }
          *((int *) 0xBD101000) = var64;
          var20 = var62 << 0x0000000A;

        label57:
          *((int *) 0xBD101020) = var20;
          var21 = *((int *) 0xBD101038);
          *((int *) 0xBD101038) = (var21 & 0xFFFFFEFC);
          *((int *) 0xBD101024) = 0x00000301;
        }
      }
      else
      goto label21;
    }

  label65:
    var4 = *((int *) 0x0000D9DC);
  }
  else
  {
    if (((var2 < 0x00000004)) == 0x00000000)
    {
      if (var2 != 0x00000004)
      {

      label49:
        var23 = *((int *) 0x0000D9D4);
        KDebugForKernel_84F370BC ("PANIC: EMC_SM interrupt occured!! (%08X, %08X)\n", var23);
        goto label65;
      }
      else
      {
        var26 = *((int *) 0xBD101028);
        var27 = *((int *) 0x0000D9D8);
        var28 = *((int *) 0x0000D9E0);
        var29 = *((int *) 0x0000D9E4);
        *((int *) 0x0000D9D8) = (var27 | ((0x00000000 < var26)));
        *((int *) 0x0000D9E0) = (var28 + 0x00000001);
        if (!(var29 == 0x00000000))
        {
          *((int *) 0x0000D9E4) = (var29 + 0x00000200);
        }
        var30 = *((int *) 0x0000D9E8);
        if (var30 == 0x00000000)
        {
        }
        else
        {
          var31 = *((int *) 0x0000D9EC);
          if ((var31 & 0x00000001) == 0x00000000)
          {
            *((int *) 0x0000D9E8) = (var30 + 0x0000000C);
          }
          else
          {
            *((int *) 0x0000D9E8) = (var30 + 0x00000010);
          }
        }
        var32 = *((int *) 0x0000D9DC);
        var33 = var32 + 0xFFFFFFFF;
        *((int *) 0x0000D9DC) = var33;
        if (var33 <= 0)
          goto label64;
        var36 = sub_08C88 ();
        if (var36 == 0x00000000)
        {
          var37 = *((int *) 0xBD101038);
          *((int *) 0xBD101038) = (var37 & 0xFFFFFDFC);
          var40 = sub_08C88 ();
          if (var40 == 0x00000000)
          {
            var42 = 0x00000002;
            goto label44;
          }
          else
          {
            var41 = *((int *) 0xBD101038);
            *((int *) 0xBD101038) = (((var41 & 0xFFFFFFFE) | (0x00000000 & 0x00000001)) | 0x00000202);

          label46:
            var10 = *((int *) 0x0000D9E8);
            var11 = *((int *) 0x0000D9EC);
            var12 = *((int *) 0x0000D9E0);
            var13 = *((int *) 0x0000D9E4);
            *((int *) 0x0000D9D4) = 0x00000004;

          label61:
            sub_09C7C (var11, var12, var13, var10);
            var4 = *((int *) 0x0000D9DC);
          }
        }
        else
        goto label46;
      }
    }
    else
    {
      if (var2 < 0)
      {
        goto label49;
      }
      else
      {
        var3 = *((int *) 0x0000D9D4);
        if (var3 == 0x00000001)
        {
          var16 = *((int *) 0x0000D9EC);
          *((int *) 0x0000D9D4) = 0x00000003;
          var17 = *((int *) 0x0000D9E0);
          if ((var16 & 0x00000010) == 0x00000000)
          {
            var22 = *((int *) 0xBD101000);
            var19 = var22 | 0x00010000;
          }
          else
          {
            var18 = *((int *) 0xBD101000);
            var19 = (var18 & 0xFFFEFFFF) | (0x00000000 & 0x00000001);
          }
          var20 = var17 << 0x0000000A;
          *((int *) 0xBD101000) = var19;
          goto label57;
        }
        else
        {
          if (!(var3 == 0x00000002))
            goto label64;
          var10 = *((int *) 0x0000D9E8);
          var11 = *((int *) 0x0000D9EC);
          var12 = *((int *) 0x0000D9E0);
          var13 = *((int *) 0x0000D9E4);
          *((int *) 0x0000D9D4) = 0x00000004;
          goto label61;
        }
      }
    }
  }
  if (var4 == 0x00000000)
  {
    var7 = *((int *) 0x0000D9C8);
    ThreadManForKernel_1FB15A32 (var7, 0x00000001);
    *((int *) 0x0000D9D4) = 0xFFFFFFFF;
  }
  ra = ((int *) sp)[2];
  var5 = ((int *) sp)[1];
  var6 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00009014
 */
void sceNand_driver_84EE5D76 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[2] = ra;
  ((int *) sp)[0] = s0;
  var1 = *((int *) 0xBD101004);
  if (arg1 == 0x00000000)
  {
    *((int *) 0xBD101004) = (var1 | 0x00000080);
    while (1) {
      var4 = *((int *) 0xBD101004);
      if ((var4 & 0x00000080) == 0x00000000)
        continue;
      break;
    }
    *((int *) 0x0000D9F0) = 0x00000001;
    var7 = ThreadManForKernel_369ED59D ();
    *((int *) 0x0000D9F4) = var7;
  }
  else
  {
    *((int *) 0xBD101004) = ((var1 & 0xFFFFFF7F) | (0x00000000 & 0x00000001));
  }
  ra = ((int *) sp)[2];
  var2 = ((int *) sp)[1];
  var3 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00009094
 */
void sceNand_driver_AE4438C7 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  var1 = *((int *) 0x0000D9C4);
  ((int *) sp)[0] = s0;
  ((int *) sp)[2] = ra;
  var4 = ThreadManForKernel_B011B11F (var1, 0x00000001, 0x00000000);
  var5 = var4;
  if (!(var4 < 0))
  {
    var6 = *((int *) 0x0000D9CC);
    if (var6 == 0x00000000)
    {
      *((int *) 0x0000D9CC) = 0x00000001;
      sceSysreg_driver_F97D9D73 ();
    }
    var7 = 0x00000000;
    if (!(arg1 != 0x00000000))
    {
      var7 = 0x00000001;
    }
    sceNand_driver_84EE5D76 (var7);
    var5 = 0x00000000;
  }
  ra = ((int *) sp)[2];
  var10 = ((int *) sp)[1];
  var11 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00009114
 */
void sceNand_driver_41FFA822 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  ((int *) sp)[2] = ra;
  *((int *) 0x0000DA00) = 0x00000000;
  sceNand_driver_84EE5D76 (0x00000001);
  var3 = *((int *) 0x0000D9D0);
  if (var3 == 0x00000000)
  {

  label8:
    *((int *) 0x0000D9CC) = 0x00000000;
    sceSysreg_driver_2D0F7755 ();
    var12 = *((int *) 0x0000D9C4);
  }
  else
  {
    var4 = ((int *) var3)[3];
    var7 var8 = (*var4) ();
    var9 = *((int *) 0x0000D9C4);
    if (!(var7 != 0x00000000))
      goto label8;
  }
  var15 = ThreadManForKernel_6B30100F (var12, 0x00000001);
  ra = ((int *) sp)[2];
  var16 = ((int *) sp)[1];
  var17 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00009180
 */
void sceNand_driver_7AF7B77A (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var1 = arg1;
  ((int *) sp)[1] = ra;
  var2 = *((int *) 0xBD101038);
  *((int *) 0xBD101038) = ((var2 & 0xFFFFFFFE) | (0x00000000 & 0x00000001));
  *((int *) 0xBD101008) = 0x000000FF;
  var5 = sub_09EEC ();
  var6 = var5;
  if (!(var5 < 0))
  {
    *((int *) 0xBD101008) = 0x00000070;
    var7 = *((int *) 0xBD101300);
    if (var1 != 0x00000000)
    {
      ((char *) var1)[0] = var7;
    }
    *((int *) 0xBD101014) = 0x00000001;
    var6 = !((var7 & 0x00000001)) ? 0x00000000 : 0x80230001;
  }
  ra = ((int *) sp)[1];
  var8 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00009208
 */
int sceNand_driver_FCDF7610 (int arg1, int arg2)
{
  *((int *) 0xBD101008) = 0x00000090;
  var1 = 0x00000000;
  *((int *) 0xBD10100C) = 0x00000000;
  if (!(arg2 <= 0))
  {
    while (1) {
      var2 = *((int *) 0xBD101300);
      var1 = var1 + 0x00000001;
      if (!(arg1 == 0x00000000))
      {
        ((char *) (arg1 + var1))[0] = (var2 & 0x000000FF);
      }
      if (!(((var1 < arg2)) != 0x00000000))
        break;
      continue;
    }
  }
  *((int *) 0xBD101014) = 0x00000001;
  return 0x00000000;
}

/**
 * Subroutine at address 0x00009260
 */
int sceNand_driver_766756EF (int arg1, int arg2, int arg3, int arg4, int arg5)
{
  sp = sp + 0xFFFFFFD0;
  ((int *) sp)[5] = s5;
  var1 = arg5;
  ((int *) sp)[4] = s4;
  var2 = arg1;
  ((int *) sp)[3] = s3;
  var3 = arg3;
  ((int *) sp)[2] = s2;
  var4 = arg2;
  ((int *) sp)[1] = s1;
  var5 = arg4;
  var6 = 0x80000104;
  ((int *) sp)[8] = ra;
  ((int *) sp)[7] = s7;
  ((int *) sp)[6] = s6;
  ((int *) sp)[0] = s0;
  if (!(((arg4 < 0x00000021)) == 0x00000000))
  {
    var6 = 0x80230008;
    if (!(((((arg1 & 0x0000001F) + var5) < 0x00000021)) == 0x00000000))
    {
      var6 = 0x80000103;
      if (!(((var4 | var3) & 0x00000003) != 0x00000000))
      {
        var9 = InterruptManagerForKernel_092968F4 ();
        *((int *) 0x0000D9DC) = var5;
        *((int *) 0x0000D9E4) = var4;
        *((int *) 0x0000D9E8) = var3;
        *((int *) 0x0000D9D8) = 0x00000000;
        *((int *) 0x0000D9E0) = var2;
        *((int *) 0x0000D9EC) = var1;
        var12 = sub_08C88 ();
        if (var12 == 0x00000000)
        {
          var32 = *((int *) 0xBD101038);
          *((int *) 0xBD101038) = (var32 & 0xFFFFFDFC);
          var35 = sub_08C88 ();
          if (var35 == 0x00000000)
          {
            *((int *) 0x0000D9D4) = 0x00000001;
          }
          else
          {
            var36 = *((int *) 0xBD101038);
            *((int *) 0xBD101038) = (((var36 & 0xFFFFFFFE) | (0x00000000 & 0x00000001)) | 0x00000202);

          label16:
            *((int *) 0x0000D9D4) = 0x00000003;
            if ((var1 & 0x00000010) == 0x00000000)
            {
              var31 = *((int *) 0xBD101000);
              var14 = var31 | 0x00010000;
            }
            else
            {
              var13 = *((int *) 0xBD101000);
              var14 = (var13 & 0xFFFEFFFF) | (0x00000000 & 0x00000001);
            }
            *((int *) 0xBD101000) = var14;
            *((int *) 0xBD101020) = (var2 << 0x0000000A);
            var15 = *((int *) 0xBD101038);
            *((int *) 0xBD101038) = (var15 & 0xFFFFFEFC);
            *((int *) 0xBD101024) = 0x00000301;
          }
        }
        else
        {
          goto label16;
        }
        InterruptManagerForKernel_3B84732D (var9);
        var18 = *((int *) 0x0000D9C8);
        var21 = ThreadManForKernel_402FCF22 (var18, 0x00000001, 0x00000021, 0x00000000, 0x00000000);
        var6 = var21;
        if (!(var21 < 0))
        {
          var22 = *((int *) 0x0000D9D8);
          var6 = 0x80230003;
          if (!((var22 & 0x00000001) != 0x00000000))
          {
            var6 = !((var22 & 0x00000002)) ? 0x00000000 : 0x80230009;
          }
        }
      }
    }
  }
  ra = ((int *) sp)[8];
  var23 = ((int *) sp)[7];
  var24 = ((int *) sp)[6];
  var25 = ((int *) sp)[5];
  var26 = ((int *) sp)[4];
  var27 = ((int *) sp)[3];
  var28 = ((int *) sp)[2];
  var29 = ((int *) sp)[1];
  var30 = ((int *) sp)[0];
  sp = sp + 0x00000030;
  return var6;
}

/**
 * Subroutine at address 0x00009444
 */
int sceNand_driver_0ADC8686 (int arg1, int arg2, int arg3, int arg4, int arg5)
{
  sp = sp + 0xFFFFFFD0;
  ((int *) sp)[1] = s1;
  var1 = arg4;
  ((int *) sp)[5] = s5;
  var2 = 0x80000104;
  var3 = arg2;
  ((int *) sp)[4] = s4;
  var4 = arg5;
  ((int *) sp)[3] = s3;
  var5 = arg1;
  ((int *) sp)[2] = s2;
  var6 = arg3;
  ((int *) sp)[8] = ra;
  ((int *) sp)[7] = s7;
  ((int *) sp)[6] = s6;
  ((int *) sp)[0] = s0;
  if (((arg4 < 0x00000021)) == 0x00000000)
  {

  label33:
    ra = ((int *) sp)[8];
  }
  else
  {
    var2 = 0x80230008;
    if (((((arg1 & 0x0000001F) + var1) < 0x00000021)) == 0x00000000)
      goto label33;
    var2 = 0x80000103;
    if ((var6 & 0x00000003) != 0x00000000)
      goto label33;
    if (var3 == 0x00000000)
    {
      var2 = 0x80000107;
      if ((var4 & 0x00000010) != 0x00000000)
      {

      label8:
        if (var6 == 0x00000000)
        {
          var2 = 0x80000107;
          if ((var4 & 0x00000020) != 0x00000000)
          {

          label11:
            var9 = sub_09EEC ();
            var2 = var9;
            if (!(var9 < 0))
            {
              var12 = InterruptManagerForKernel_092968F4 ();
              *((int *) 0x0000D9DC) = var1;
              *((int *) 0x0000D9D8) = 0x00000000;
              *((int *) 0x0000D9E0) = var5;
              *((int *) 0x0000D9E4) = var3;
              *((int *) 0x0000D9E8) = var6;
              *((int *) 0x0000D9EC) = var4;
              var15 = sub_08C88 ();
              var16 = var5;
              if (var15 == 0x00000000)
              {
                var34 = *((int *) 0xBD101038);
                *((int *) 0xBD101038) = (var34 & 0xFFFFFDFC);
                var37 = sub_08C88 ();
                if (var37 == 0x00000000)
                {
                  *((int *) 0x0000D9D4) = 0x00000002;
                }
                else
                {
                  var38 = *((int *) 0xBD101038);
                  *((int *) 0xBD101038) = (((var38 & 0xFFFFFFFE) | (0x00000000 & 0x00000001)) | 0x00000202);
                  var16 = var5;

                label25:
                  *((int *) 0x0000D9D4) = 0x00000004;
                  sub_09C7C (var4, var16, var3, var6);
                }
              }
              else
              goto label25;
              InterruptManagerForKernel_3B84732D (var12);
              var21 = *((int *) 0x0000D9C8);
              var24 = ThreadManForKernel_402FCF22 (var21, 0x00000001, 0x00000021, 0x00000000, 0x00000000);
              var2 = var24;
              if (!(var24 < 0))
              {
                var25 = *((int *) 0x0000D9D8);
                var2 = !(var25) ? 0x00000000 : 0x80230005;
              }
            }
            goto label33;
          }
          else
          {
            ra = ((int *) sp)[8];
          }
        }
        else
        goto label11;
      }
      else
      {
        ra = ((int *) sp)[8];
      }
    }
    else
    goto label8;
  }
  var26 = ((int *) sp)[7];
  var27 = ((int *) sp)[6];
  var28 = ((int *) sp)[5];
  var29 = ((int *) sp)[4];
  var30 = ((int *) sp)[3];
  var31 = ((int *) sp)[2];
  var32 = ((int *) sp)[1];
  var33 = ((int *) sp)[0];
  sp = sp + 0x00000030;
  return var2;
}

/**
 * Subroutine at address 0x00009608
 */
int sceNand_driver_EB0A0022 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  ((int *) sp)[2] = ra;
  var1 = arg1;
  var4 = sub_09EEC ();
  var5 = var4;
  if (!(var4 < 0))
  {
    var6 = *((int *) 0x0000D9F0);
    if (var6 != 0x00000000)
    {
      *((int *) 0x0000D9F0) = 0x00000000;
      var18 = ThreadManForKernel_369ED59D ();
      var19 = *((int *) 0x0000D9F4);
      if ((((var18 - var19) < 0x0000000A)) == 0x00000000)
      {

      label12:
        var7 = var1 << 0x0000000A;
      }
      else
      {
        ThreadManForKernel_CEADEB47 (0x0000000A);
        var7 = var1 << 0x0000000A;
      }
    }
    else
    goto label12;
    *((int *) 0xBD101008) = 0x00000060;
    *((int *) 0xBD10100C) = var7;
    var8 = *((int *) 0xBD101038);
    *((int *) 0xBD101038) = ((var8 & 0xFFFFFFFE) | (0x00000000 & 0x00000001));
    *((int *) 0xBD101008) = 0x000000D0;
    var11 = sub_09EEC ();
    var5 = var11;
    if (!(var11 < 0))
    {
      *((int *) 0xBD101008) = 0x00000070;
      var12 = *((int *) 0xBD101300);
      var5 = 0x80230007;
      *((int *) 0xBD101014) = 0x00000001;
      var13 = var12 & 0x000000FF;
      if (((char) var13) < 0)
      {
        var5 = !((var13 & 0x00000001)) ? 0x00000000 : 0x80230004;
      }
    }
  }
  ra = ((int *) sp)[2];
  var14 = ((int *) sp)[1];
  var15 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return var5;
}

/**
 * Subroutine at address 0x0000970C
 */
void sceNand_driver_5182C394 (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[3] = s3;
  var1 = arg3;
  ((int *) sp)[1] = s1;
  var2 = 0x80000104;
  var3 = arg1;
  ((int *) sp)[0] = s0;
  var4 = arg2;
  ((int *) sp)[5] = ra;
  ((int *) sp)[4] = s4;
  ((int *) sp)[2] = s2;
  if (!(((arg3 < 0x00000021)) == 0x00000000))
  {
    var2 = 0x80230008;
    if (!(((((arg1 & 0x0000001F) + var1) < 0x00000021)) == 0x00000000))
    {
      var2 = 0x80000103;
      if (!(var4 == 0x00000000))
      {
        var5 = 0x00000000;
        var6 = 0x00000000;
        if (!(var1 <= 0))
        {
          while (1) {
            var9 = sub_09EEC ();
            var5 = var9;
            if (var9 < 0)
              break;
            *((int *) 0xBD101008) = 0x00000050;
            var10 = 0x00000003;
            *((int *) 0xBD10100C) = (var3 << 0x0000000A);
            while (1) {
              var11 = *((int *) 0xBD101300);
              var10 = var10 + 0xFFFFFFFF;
              ((char *) var4)[1] = (var11 >> 0x00000008);
              ((char *) var4)[2] = (var11 >> 0x00000010);
              ((char *) var4)[3] = (var11 >> 0x00000018);
              ((char *) var4)[0] = var11;
              var4 = var4 + 0x00000004;
              if (var10 >= 0)
                continue;
              break;
            }
            var6 = var6 + 0x00000001;
            var3 = var3 + 0x00000001;
            if (((var6 < var1)) != 0x00000000)
              continue;
            break;
          }
        }
        *((int *) 0xBD101014) = 0x00000001;
        var2 = var5;
      }
    }
  }
  ra = ((int *) sp)[5];
  var12 = ((int *) sp)[4];
  var13 = ((int *) sp)[3];
  var14 = ((int *) sp)[2];
  var15 = ((int *) sp)[1];
  var16 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00009814
 */
void sub_09814 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sub_08B30 ();
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00009834
 */
void sub_09834 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = ra;
  ((int *) sp)[0] = s0;
  sceNand_driver_AE4438C7 (0x00000000);
  sceSysEventForKernel_D7D3FDCD (0x0000C784);
  var5 = *((int *) 0x0000D9C4);
  ThreadManForKernel_F8170FBE (var5);
  var8 = *((int *) 0x0000D9C8);
  ThreadManForKernel_EF9E4C70 (var8);
  InterruptManagerForKernel_F987B1F0 (0x00000014);
  ra = ((int *) sp)[1];
  var13 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00009888
 */
void sceNand_driver_E41A11DE ()
{
  *((int *) 0xBD101008) = 0x00000070;
  var1 = *((int *) 0xBD101300);
  *((int *) 0xBD101014) = 0x00000001;
  return;
}

/**
 * Subroutine at address 0x000098BC
 */
void sceNand_driver_0BEE8F36 (int arg1)
{
  *((int *) 0x0000DA00) = arg1;
  return;
}

/**
 * Subroutine at address 0x000098CC
 */
int sceNand_driver_89BDCA08 (int arg1, int arg2, int arg3, int arg4)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = ra;
  ((int *) sp)[0] = s0;
  var3 = sceNand_driver_766756EF (arg1, arg2, arg3, arg4, 0x00000000);
  ra = ((int *) sp)[1];
  var4 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return (((((arg3 < 0x00000001)) & (((var3 ^ 0x80230009) < 0x00000001)))) ? 0x00000000 : var3);
}

/**
 * Subroutine at address 0x00009910
 */
int sceNand_driver_8AF0AB9F (int arg1, int arg2, int arg3, int arg4)
{
  var1 = (arg2) ? 0x00000000 : 0x00000010;
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var4 = sceNand_driver_0ADC8686 (arg1, arg2, arg3, arg4, (!(arg3) ? (var1 | 0x00000020) : var1));
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return var4;
}

/**
 * Subroutine at address 0x00009938
 */
void sceNand_driver_E05AE88D (int arg1, int arg2, int arg3, int arg4)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = sceNand_driver_766756EF (arg1, arg2, arg3, arg4, 0x00000020);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00009954
 */
void sceNand_driver_8932166A (int arg1, int arg2, int arg3, int arg4)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = sceNand_driver_0ADC8686 (arg1, arg2, arg3, arg4, (!(arg2) ? 0x00000030 : 0x00000020));
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00009978
 */
int sceNand_driver_C478C1DE (int arg1, int arg2, int arg3, int arg4)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = sceNand_driver_766756EF (arg1, arg2, arg3, arg4, 0x00000031);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return var3;
}

/**
 * Subroutine at address 0x00009994
 */
void sceNand_driver_BADD5D46 (int arg1, int arg2, int arg3, int arg4)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = sceNand_driver_0ADC8686 (arg1, arg2, arg3, arg4, 0x00000031);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000099B0
 */
void sub_099B0 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = ra;
  ((int *) sp)[0] = s0;
  if (arg1 == 0x00004004)
  {

  label18:
    ra = ((int *) sp)[1];
  }
  else
  {
    if (!(arg1 == 0x00010004))
      goto label18;
    sceSysreg_driver_F97D9D73 ();
    sceSysreg_driver_9DD1F821 ();
    var6 = *((int *) 0x0000D9FC);
    *((int *) 0xBD101038) = 0x00000303;
    *((int *) 0xBD101200) = var6;
    sceNand_driver_84EE5D76 (0x00000000);
    var9 = *((int *) 0x0000D9D0);
    if (var9 == 0x00000000)
    {

    label15:
      *((int *) 0x0000D9CC) = 0x00000000;
      sceSysreg_driver_2D0F7755 ();
      ra = ((int *) sp)[1];
    }
    else
    {
      var10 = ((int *) var9)[3];
      var13 var14 = (*var10) ();
      if (!(var13 != 0x00000000))
        goto label15;
      *((int *) 0x0000D9CC) = 0x00000001;
      goto label18;
    }
  }
  var1 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00009A58
 */
int sub_09A58 (int arg1, int arg2, int arg3, int arg4)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[6] = s2;
  var1 = arg2;
  var2 = 0x00000000;
  ((int *) sp)[5] = s1;
  var3 = arg1;
  ((int *) sp)[4] = s0;
  var4 = arg4;
  ((int *) sp)[7] = ra;
  if (arg3 == 0x00000000)
  {

  label15:
    var24 = var3 & 0x00000010;
  }
  else
  {
    var5 = arg3;
    var6 = 0x9FF00000;
    __asm__ ("cache      0x19, 0($t4);"
             "cache      0x19, 64($t4);"
             "cache      0x19, 128($t4);"
             "cache      0x19, 192($t4);"
             "cache      0x19, 256($t4);"
             "cache      0x19, 320($t4);"
             "cache      0x19, 384($t4);"
             "cache      0x19, 448($t4);"
      : 
      : "=r"(0x9FF00000));
    if (((0x000000D3 >> ((arg3 >> 29) & 0x00000007)) & 0x00000001) == 0x00000000)
    {
    }
    else
    {
      var7 = arg3 & 0x0000003F;
      if (var7 == 0x00000000)
      {
        __asm__ ("cache      0x18, 0($a2);"
          : 
          : "=r"(arg3));
      }
      __asm__ ("cache      0x18, 64($a2);"
               "cache      0x18, 128($a2);"
               "cache      0x18, 192($a2);"
               "cache      0x18, 256($a2);"
               "cache      0x18, 320($a2);"
               "cache      0x18, 384($a2);"
        : 
        : "=r"(arg3));
      if (var7 == 0x00000000)
      {
        __asm__ ("cache      0x18, 448($a2);"
          : 
          : "=r"(arg3));
      }
    }
    var8 = *((int *) 0x0000DA00);
    var9 = 0x0000007F;
    if (var8 == 0x00000000)
    {
      while (1) {
        var46 = ((int *) var6)[0];
        var9 = var9 + 0xFFFFFFFF;
        var6 = var6 + 0x00000004;
        ((int *) var5)[0] = var46;
        var5 = var5 + 0x00000004;
        if (var9 >= 0)
          continue;
        break;
      }
      var24 = var3 & 0x00000010;
    }
    else
    {
      var10 = ROTV (0x00000015, var8);
      var11 = (ROTV (0x00000011, var1)) ^ ((var10 << 0x00000003) - var10);
      var12 = (0x9FF00000 & 0xFFFFFE0F) | ((var1 ^ var10) & 0x0000001F);
      while (1) {
        var13 = ((int *) var12)[0];
        var14 = ((int *) var12)[1];
        var15 = ((int *) var12)[2];
        var16 = ((int *) var12)[3];
        var17 = var13 - var11;
        var18 = var11 + var17;
        ((int *) var5)[0] = var17;
        var19 = var14 - var18;
        var20 = var18 ^ var19;
        ((int *) var5)[1] = var19;
        var21 = var15 - var20;
        var22 = var20 - var21;
        ((int *) var5)[2] = var21;
        var23 = var16 - var22;
        ((int *) var5)[3] = var23;
        var5 = var5 + 0x00000010;
        var12 = ((var12 + 0x00000010) & 0xFFFFFDFF) | (0x00000000 & 0x00000001);
        var11 = BITREV (((var22 + var23) + var10));
        if (var5 != (var5 + 0x00000200))
          continue;
        break;
      }
      goto label15;
    }
  }
  if (!(var24 != 0x00000000))
  {
    var25 = *((int *) 0xBD101028);
    var2 = (var25) ? 0x00000001 : 0x00000000;
  }
  var26 = *((int *) 0xBFF00800);
  ((int *) sp)[0] = var26;
  var27 = *((int *) 0xBFF00900);
  ((int *) sp)[1] = var27;
  var28 = *((int *) 0xBFF00904);
  ((int *) sp)[2] = var28;
  var29 = *((int *) 0xBFF00908);
  ((int *) sp)[3] = var29;
  if ((var3 & 0x00000020) == 0x00000000)
  {
    var40 = ((unsigned char *) sp)[13];
    var41 = ((unsigned char *) sp)[12];
    var42 = sp + 0x00000004;
    var45 = sceNand_driver_B795D2ED (var42, (((var40 << 0x00000008) | var41) & 0x00000FFF));
    var2 = !((var45 ^ 0xFFFFFFFD)) ? (var2 | 0x00000002) : var2;
  }
  if (!(var4 == 0x00000000))
  {
    var30 = ((int *) sp)[2];
    if ((var3 & 0x00000001) == 0x00000000)
    {
      var38 = ((int *) sp)[3];
      var39 = ((int *) sp)[1];
      ((int *) var4)[1] = var30;
      ((int *) var4)[0] = var39;
      ((int *) var4)[2] = var38;
    }
    else
    {
      var31 = ((int *) sp)[1];
      var32 = ((int *) sp)[2];
      var33 = ((int *) sp)[3];
      var34 = ((int *) sp)[0];
      ((int *) var4)[1] = var31;
      ((int *) var4)[0] = var34;
      ((int *) var4)[3] = var33;
      ((int *) var4)[2] = var32;
    }
  }
  ra = ((int *) sp)[7];
  var35 = ((int *) sp)[6];
  var36 = ((int *) sp)[5];
  var37 = ((int *) sp)[4];
  sp = sp + 0x00000020;
  return var2;
}

/**
 * Subroutine at address 0x00009C7C
 */
void sub_09C7C (int arg1, int arg2, int arg3, int arg4)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[4] = s0;
  var1 = arg1;
  var2 = arg2;
  ((int *) sp)[5] = ra;
  var3 = 0x9FF00000;
  __asm__ ("cache      0x18, 0($t5);"
           "cache      0x18, 64($t5);"
           "cache      0x18, 128($t5);"
           "cache      0x18, 192($t5);"
           "cache      0x18, 256($t5);"
           "cache      0x18, 320($t5);"
           "cache      0x18, 384($t5);"
           "cache      0x18, 448($t5);"
    : 
    : "=r"(0x9FF00000));
  if (arg3 == 0x00000000)
  {
    var40 = 0x0000007F;
    while (1) {
      var40 = var40 + 0xFFFFFFFF;
      ((int *) var3)[0] = 0xFFFFFFFF;
      var3 = var3 + 0x00000004;
      if (var40 >= 0)
        continue;
      break;
    }
  }
  else
  {
    var4 = *((int *) 0x0000DA00);
    var5 = 0x00000000;
    if (var4 == 0x00000000)
    {
      while (1) {
        var39 = ((int *) arg3)[0];
        var5 = var5 + 0x00000001;
        ((int *) var3)[0] = var39;
        arg3 = arg3 + 0x00000004;
        var3 = var3 + 0x00000004;
        if (((var5 < 0x00000080)) != 0x00000000)
          continue;
        break;
      }
    }
    else
    {
      var6 = ROTV (0x00000015, var4);
      var7 = (ROTV (0x00000011, var2)) ^ ((var6 << 0x00000003) - var6);
      var8 = (0x9FF00000 & 0xFFFFFE0F) | ((var2 ^ var6) & 0x0000001F);
      while (1) {
        var9 = ((int *) arg3)[0];
        var10 = ((int *) arg3)[1];
        var11 = ((int *) arg3)[2];
        var12 = ((int *) arg3)[3];
        arg3 = arg3 + 0x00000010;
        var13 = var7 + var9;
        ((int *) var8)[0] = (var9 + var7);
        var14 = var13 ^ var10;
        ((int *) var8)[1] = (var10 + var13);
        var15 = var14 - var11;
        ((int *) var8)[2] = (var11 + var14);
        ((int *) var8)[3] = (var12 + var15);
        var8 = ((var8 + 0x00000010) & 0xFFFFFDFF) | (0x00000000 & 0x00000001);
        var7 = BITREV (((var15 + var12) + var6));
        if (arg3 != (arg3 + 0x00000200))
          continue;
        break;
      }
    }
  }
  __asm__ ("cache      0x1B, 0($v0);"
           "cache      0x1B, 64($v0);"
           "cache      0x1B, 128($v0);"
           "cache      0x1B, 192($v0);"
           "cache      0x1B, 256($v0);"
           "cache      0x1B, 320($v0);"
           "cache      0x1B, 384($v0);"
           "cache      0x1B, 448($v0);"
    : 
    : "=r"(0x9FF00000));
  if ((var1 & 0x00000010) == 0x00000000)
  {
    var38 = *((int *) 0xBD101000);
    var22 = var38 | 0x00020000;
  }
  else
  {
    var17 = 0xFFFFFFFF;
    if (!(((var1 & 0x00000001) & ((0x00000000 < arg4))) == 0x00000000))
    {
      var18 = ((unsigned char *) arg4)[2];
      var19 = ((unsigned char *) arg4)[1];
      var20 = ((unsigned char *) arg4)[0];
      var17 = ((var18 << 0x00000010) | (var19 << 0x00000008)) | var20;
    }
    *((int *) 0xBFF00800) = var17;
    var21 = *((int *) 0xBD101000);
    var22 = (var21 & 0xFFFDFFFF) | (0x00000000 & 0x00000001);
  }
  *((int *) 0xBD101000) = var22;
  if (arg4 == 0x00000000)
  {
    var26 = 0xFFFFFFFF;
    *((int *) 0xBFF00900) = 0xFFFFFFFF;
    *((int *) 0xBFF00904) = 0xFFFFFFFF;
    var27 = var2 << 0x0000000A;
  }
  else
  {
    var23 = ((var1 & 0x00000001)) ? (arg4 + 0x00000004) : arg4;
    if ((var1 & 0x00000020) == 0x00000000)
    {
      var30 = ((int *) var23)[0];
      var31 = sp;
      ((int *) sp)[0] = var30;
      var32 = ((int *) var23)[1];
      ((int *) sp)[1] = var32;
      var35 = sceNand_driver_EF55F193 (var31);
      var36 = ((int *) sp)[0];
      var26 = var35 | 0xFFFFF000;
      *((int *) 0xBFF00900) = var36;
      var37 = ((int *) sp)[1];
      *((int *) 0xBFF00904) = var37;
      var27 = var2 << 0x0000000A;
    }
    else
    {
      var24 = ((int *) var23)[0];
      *((int *) 0xBFF00900) = var24;
      var25 = ((int *) var23)[1];
      *((int *) 0xBFF00904) = var25;
      var26 = ((int *) var23)[2];
      var27 = var2 << 0x0000000A;
    }
  }
  *((int *) 0xBFF00908) = var26;
  *((int *) 0xBD101020) = var27;
  var28 = *((int *) 0xBD101038);
  ra = ((int *) sp)[5];
  *((int *) 0xBD101038) = (var28 & 0xFFFFFEFC);
  *((int *) 0xBD101024) = 0x00000303;
  var29 = ((int *) sp)[4];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00009EEC
 */
int sub_09EEC ()
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[4] = ra;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var3 = sub_08C88 ();
  var4 = 0x00000000;
  if (var3 == 0x00000000)
  {
    var11 = InterruptManagerForKernel_FE28C6D9 ();
    if (var11 == 0x00000000)
    {
      var18 = InterruptManagerForKernel_092968F4 ();
      var19 = var18;
      *((int *) 0x0000D9D4) = 0x00000000;
      *((int *) 0x0000D9DC) = 0x00000000;
      var22 = sub_08C88 ();
      if (var22 == 0x00000000)
      {
        var25 = *((int *) 0xBD101038);
        *((int *) 0xBD101038) = (var25 & 0xFFFFFDFC);
        var28 = sub_08C88 ();
        if (var28 == 0x00000000)
        {
          InterruptManagerForKernel_3B84732D (var19);
          var32 = *((int *) 0x0000D9C8);
          var35 = ThreadManForKernel_402FCF22 (var32, 0x00000001, 0x00000021, 0x00000000, 0x00000000);
          var4 = MIN (var35, var28);
        }
        else
        {
          var29 = *((int *) 0xBD101038);
          *((int *) 0xBD101038) = (((var29 & 0xFFFFFFFE) | (0x00000000 & 0x00000001)) | 0x00000202);

        label22:
          *((int *) 0x0000D9D4) = 0xFFFFFFFF;
          InterruptManagerForKernel_3B84732D (var19);
          var4 = 0x00000000;
        }
      }
      else
      goto label22;
    }
    else
    {
      while (1) {
        var14 = sub_08C88 ();
        var4 = 0x00000000;
        if (var14 != 0x00000000)
          break;
        var15 = 0x000003E6;
        while (1) {
          if (!(var15 >= 0))
            break;
          var15 = var15 + 0xFFFFFFFF;
          continue;
        }
        continue;
      }
    }
  }
  ra = ((int *) sp)[4];
  var5 = ((int *) sp)[3];
  var6 = ((int *) sp)[2];
  var7 = ((int *) sp)[1];
  var8 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return var4;
}

/**
 * Subroutine at address 0x0000A010
 */
void sceNand_driver_D897C343 ()
{
  sp = sp + 0xFFFFFFE0;
  var1 = sp;
  ((int *) sp)[5] = ra;
  ((int *) sp)[4] = s0;
  var4 = sceNand_driver_FCDF7610 (var1, 0x00000002);
  var5 = var4;
  if (!(var4 < 0))
  {
    var6 = ((unsigned char *) sp)[1];
    var7 = ((unsigned char *) sp)[0];
    *((int *) 0x0000E034) = 0x00000000;
    *((char *) 0x0000E039) = var6;
    *((int *) 0x0000E02C) = 0x00000000;
    var8 = 0x00000000;
    *((int *) 0x0000E030) = 0x00000000;
    *((char *) 0x0000E038) = var7;
    var9 = 0x0000C4A0;
    while (1) {
      var10 = ((unsigned char *) var9)[0];
      if (var10 == var7)
      {
        var23 = ((unsigned char *) var9)[1];
        if (!(var23 != var6))
          break;
        var8 = var8 + 0x00000001;

      label12:
        var9 = var9 + 0x0000000C;
        if (((var8 < 0x00000017)) != 0x00000000)
          continue;
        var5 = 0x80000004;
        if (!(0x00000000 == 0x00000000))
        {
          var11 = var8 << 0x00000001;
          goto label15;
        }
      }
      else
      {
        var8 = var8 + 0x00000001;
        goto label12;
      }
      goto label22;
    }
    var11 = var8 << 0x00000001;

  label15:
    var12 = ((var11 + var8) << 0x00000002) + 0x0000C4A0;
    var13 = ((unsigned char *) var12)[3];
    var14 = ((unsigned short *) var12)[3];
    var15 = ((int *) var12)[2];
    var16 = ((unsigned short *) var12)[2];
    *((int *) 0x0000E030) = var14;
    *((int *) 0x0000E034) = var15;
    *((char *) 0x0000E03A) = var13;
    *((int *) 0x0000E02C) = var16;
    var19 = sceSysreg_driver_E2A5D1EE ();
    if (!(((0x004FFFFF < var19)) != 0x00000000))
    {
      *((char *) 0x0000E03A) = 0x00000001;
    }
    var20 = *((int *) 0x0000E02C);
    if (var20 != 0x00000200)
    {

    label21:
      var5 = 0x80000003;
    }
    else
    {
      var21 = *((int *) 0x0000E030);
      var5 = 0x00000000;
      if (!(var21 == 0x00000020))
        goto label21;
    }
  }

label22:
  ra = ((int *) sp)[5];
  var22 = ((int *) sp)[4];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x0000A134
 */
int sceNand_driver_B2B021E5 (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[5] = ra;
  ((int *) sp)[4] = s4;
  ((int *) sp)[3] = s3;
  var1 = arg2;
  ((int *) sp)[2] = s2;
  var2 = arg3;
  ((int *) sp)[1] = s1;
  var3 = 0x00000000;
  ((int *) sp)[0] = s0;
  var4 = arg1;
  while (1) {
    var7 = sceNand_driver_8933B2E0 (var4);
    var3 = var3 + 0x00000001;
    var8 = var4;
    var9 = var1;
    if (!(var7 < 0))
    {
      var10 = *((int *) 0x0000E030);
      var13 = sceNand_driver_8AF0AB9F (var8, var9, var2, var10);
      var7 = MIN (var13, 0x00000000);
      var8 = var4;
      var9 = var1;
    }
    var14 = var7;
    if (var7 < 0)
      break;
    var17 = sceNand_driver_5AC02755 (var8, var9, var2);
    var14 = 0x00000000;
    if (var17 >= 0)
      break;
    var14 = var17;
    if (((var3 < 0x00000004)) != 0x00000000)
      continue;
    break;
  }
  ra = ((int *) sp)[5];
  var18 = ((int *) sp)[4];
  var19 = ((int *) sp)[3];
  var20 = ((int *) sp)[2];
  var21 = ((int *) sp)[1];
  var22 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return var14;
}

/**
 * Subroutine at address 0x0000A1E8
 */
void sceNand_driver_C32EA051 (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[5] = ra;
  ((int *) sp)[4] = s4;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var1 = 0x00000000;
  while (1) {
    var2 = *((int *) 0x0000E030);
    var5 = sceNand_driver_89BDCA08 (arg1, arg2, arg3, var2);
    var1 = var1 + 0x00000001;
    var6 = 0x00000000;
    if (var5 >= 0)
      break;
    var6 = var5;
    if (((var1 < 0x00000004)) != 0x00000000)
      continue;
    break;
  }
  ra = ((int *) sp)[5];
  var7 = ((int *) sp)[4];
  var8 = ((int *) sp)[3];
  var9 = ((int *) sp)[2];
  var10 = ((int *) sp)[1];
  var11 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x0000A26C
 */
int sceNand_driver_5AC02755 (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFC0;
  ((int *) sp)[9] = s5;
  ((int *) sp)[6] = s2;
  var1 = 0x00000000;
  var2 = arg2;
  ((int *) sp)[5] = s1;
  var3 = arg3;
  ((int *) sp)[13] = ra;
  ((int *) sp)[12] = fp;
  ((int *) sp)[11] = s7;
  ((int *) sp)[10] = s6;
  ((int *) sp)[8] = s4;
  ((int *) sp)[7] = s3;
  ((int *) sp)[4] = s0;
  var4 = *((int *) 0x0000E030);
  ((int *) sp)[0] = arg1;
  if (var4 <= 0)
  {

  label20:
    var17 = 0x00000000;

  label21:
    ra = ((int *) sp)[13];
  }
  else
  {
    ((int *) sp)[1] = 0x00000000;
    while (1) {
      var5 = ((int *) sp)[0];
      var6 = ((int *) sp)[1];
      var7 = 0x00000000;
      var8 = var5 + var1;
      var9 = var8;
      while (1) {
        var12 = sceNand_driver_89BDCA08 (var9, 0x0000DA04, 0x0000DC04, 0x00000001);
        if (var12 < 0)
        {
          var7 = var7 + 0x00000001;
          var17 = var12;
          if (((var7 < 0x00000004)) != 0x00000000)
          {

          label10:
            if (var2 == 0x00000000)
            {

            label14:
              if (var3 == 0x00000000)
              {

              label18:
                var9 = var8;
                if (var12 < 0)
                  continue;
                var21 = ((int *) sp)[1];
                var22 = *((int *) 0x0000E030);
                var1 = var1 + 0x00000001;
                ((int *) sp)[1] = (var21 + 0x0000000C);
                if (((var1 < var22)) != 0x00000000)
                  continue;
                goto label20;
              }
              else
              {
                var20 = SysclibForKernel_81D0D1F7 (0x0000DC04, (var3 + var6), 0x00000008);
                var17 = 0x80230006;
                if (var20 != 0x00000000)
                  break;
                goto label18;
              }
            }
            else
            {
              var13 = *((int *) 0x0000E02C);
              var16 = SysclibForKernel_81D0D1F7 (0x0000DA04, (var2 + (var13 * var1)), var13);
              var17 = 0x80230006;
              if (var16 != 0x00000000)
                break;
              goto label14;
            }
          }
          else
          {
            ra = ((int *) sp)[13];
          }
        }
        else
        goto label10;
        goto label22;
      }
    }
    goto label21;
  }

label22:
  var23 = ((int *) sp)[12];
  var24 = ((int *) sp)[11];
  var25 = ((int *) sp)[10];
  var26 = ((int *) sp)[9];
  var27 = ((int *) sp)[8];
  var28 = ((int *) sp)[7];
  var29 = ((int *) sp)[6];
  var30 = ((int *) sp)[5];
  var31 = ((int *) sp)[4];
  sp = sp + 0x00000040;
  return var17;
}

/**
 * Subroutine at address 0x0000A3BC
 */
int sceNand_driver_8933B2E0 (int arg1)
{
  var1 = *((int *) 0x0000E030);
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  var2 = 0x80230008;
  ((int *) sp)[2] = ra;
  ((int *) sp)[0] = s0;
  if (var1 == 0x00000000)
  {
    __asm__ ("break      0x00007;");
  }
  var3 = 0x00000000;
  if (!((arg1 % var1) != 0x00000000))
  {
    while (1) {
      var6 = sceNand_driver_EB0A0022 (arg1);
      var3 = var3 + 0x00000001;
      var2 = 0x00000000;
      if (var6 >= 0)
        break;
      var2 = var6;
      if (((var3 < 0x00000004)) != 0x00000000)
        continue;
      break;
    }
  }
  ra = ((int *) sp)[2];
  var7 = ((int *) sp)[1];
  var8 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return var2;
}

/**
 * Subroutine at address 0x0000A430
 */
void sceNand_driver_01F09203 (int arg1)
{
  var1 = *((int *) 0x0000E030);
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[5] = s1;
  var2 = 0x80230008;
  ((int *) sp)[6] = ra;
  ((int *) sp)[4] = s0;
  if (var1 == 0x00000000)
  {
    __asm__ ("break      0x00007;");
  }
  var3 = 0x00000000;
  if (!((arg1 % var1) != 0x00000000))
  {
    while (1) {
      var4 = sp;
      var3 = var3 + 0x00000001;
      var7 = sceNand_driver_C478C1DE (arg1, 0x00000000, var4, 0x00000001);
      if (var7 >= 0)
      {
        var10 = ((unsigned char *) sp)[5];
        var2 = (0x00000000 < (var10 ^ 0x000000FF));
      }
      else
      {
        var2 = var7;
        if (((var3 < 0x00000004)) != 0x00000000)
          continue;
        break;
      }
    }
  }
  ra = ((int *) sp)[6];
  var8 = ((int *) sp)[5];
  var9 = ((int *) sp)[4];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x0000A4BC
 */
void sceNand_driver_C29DA136 (int arg1)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[5] = s5;
  ((int *) sp)[1] = s1;
  var1 = arg1;
  ((int *) sp)[7] = ra;
  ((int *) sp)[6] = s6;
  ((int *) sp)[4] = s4;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  ((int *) sp)[0] = s0;
  var2 = *((int *) 0x0000E030);
  if (var2 == 0x00000000)
  {
    __asm__ ("break      0x00007;");
  }
  var3 = 0x80230008;
  if (!((arg1 % var2) != 0x00000000))
  {
    SysclibForKernel_10F3BB61 (0x0000DC10, 0x00000000, 0x00000200);
    SysclibForKernel_10F3BB61 (0x0000DE10, 0x000000FF, 0x0000000C);
    var8 = *((int *) 0x0000E030);
    *((char *) 0x0000DE11) = 0xFFFFFFF0;
    var9 = 0x00000000;
    var10 = 0x00000000;
    if (!(var8 <= 0))
    {
      var11 = var1 + 0x00000000;
      while (1) {
        var12 = var11;
        while (1) {
          var15 = sceNand_driver_8AF0AB9F (var12, 0x0000DC10, 0x0000DE10, 0x00000001);
          if (var15 >= 0)
            break;
          var9 = var9 + 0x00000001;
          var12 = var11;
          if (((var9 < 0x00000004)) != 0x00000000)
            continue;
          var16 = *((int *) 0x0000E030);
          goto label18;
        }
        var16 = *((int *) 0x0000E030);

      label18:
        var10 = var10 + 0x00000001;
        var11 = var1 + var10;
        if (((var10 < var16)) != 0x00000000)
          continue;
        break;
      }
    }
    var3 = 0x00000000;
  }
  ra = ((int *) sp)[7];
  var17 = ((int *) sp)[6];
  var18 = ((int *) sp)[5];
  var19 = ((int *) sp)[4];
  var20 = ((int *) sp)[3];
  var21 = ((int *) sp)[2];
  var22 = ((int *) sp)[1];
  var23 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x0000A5C8
 */
void sceNand_driver_3F76BC21 ()
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[6] = s6;
  ((int *) sp)[1] = s1;
  var1 = 0x00000000;
  ((int *) sp)[0] = s0;
  ((int *) sp)[7] = ra;
  ((int *) sp)[5] = s5;
  ((int *) sp)[4] = s4;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  var2 = *((int *) 0x0000E034);
  var3 = 0x00000000;
  if (var2 <= 0)
  {

  label21:
    var9 = var1;
  }
  else
  {
    while (1) {
      var4 = *((int *) 0x0000E030);
      var5 = 0x00000000;
      var8 = sceNand_driver_2FF6081B ((var3 * var4));
      var9 = var8;
      if (var8 < 0)
        break;
      if (var8 == 0x00000001)
      {
        var1 = var1 + 0x00000001;

      label19:
        var14 = *((int *) 0x0000E034);
      }
      else
      {
        var10 = *((int *) 0x0000E030);
        var13 = sceNand_driver_9B2AC433 ((var3 * var10));
        if (var13 < 0)
        {
          var22 = *((int *) 0x0000E030);
          var5 = 0x00000001;
          sceNand_driver_C29DA136 ((var3 * var22));
        }
        if (var5 == 0x00000000)
        {
          var14 = *((int *) 0x0000E034);
        }
        else
        {
          var1 = var1 + 0x00000001;
          goto label19;
        }
      }
      var3 = var3 + 0x00000001;
      if (((var3 < var14)) != 0x00000000)
        continue;
      goto label21;
    }
  }
  ra = ((int *) sp)[7];
  var15 = ((int *) sp)[6];
  var16 = ((int *) sp)[5];
  var17 = ((int *) sp)[4];
  var18 = ((int *) sp)[3];
  var19 = ((int *) sp)[2];
  var20 = ((int *) sp)[1];
  var21 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x0000A6B4
 */
void sceNand_driver_EBA0E6C6 ()
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var1 = 0x00000000;
  ((int *) sp)[4] = ra;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  var2 = *((int *) 0x0000E034);
  var3 = 0x00000000;
  if (var2 <= 0)
  {

  label9:
    var8 = var1;
  }
  else
  {
    var4 = *((int *) 0x0000E030);
    while (1) {
      var3 = var3 + 0x00000001;
      var7 = sceNand_driver_2FF6081B ((var3 * var4));
      var1 = var1 + (((var7 ^ 0x00000001) < 0x00000001));
      var8 = var7;
      if (var7 < 0)
        break;
      var9 = *((int *) 0x0000E034);
      if (!(((var3 < var9)) != 0x00000000))
        goto label9;
      var4 = *((int *) 0x0000E030);
      continue;
    }
  }
  ra = ((int *) sp)[4];
  var10 = ((int *) sp)[3];
  var11 = ((int *) sp)[2];
  var12 = ((int *) sp)[1];
  var13 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x0000A748
 */
int sceNand_driver_2FF6081B (int arg1)
{
  sp = sp + 0xFFFFFFD0;
  ((int *) sp)[6] = s6;
  ((int *) sp)[5] = s5;
  var1 = 0x00000000;
  ((int *) sp)[4] = s4;
  ((int *) sp)[9] = ra;
  ((int *) sp)[8] = fp;
  ((int *) sp)[7] = s7;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var2 = *((unsigned char *) 0x0000E03A);
  var3 = 0x00000000;
  if (var2 == 0x00000000)
  {

  label10:
    var8 = 0x00000000;
  }
  else
  {
    while (1) {
      var4 = var4 + 0x00000001;
      var7 = sceNand_driver_C478C1DE ((arg1 + var3), 0x0000DE1C, 0x0000E01C, 0x00000001);
      if (var7 >= 0)
      {
        var18 = *((unsigned char *) 0x0000E021);
        var1 = ((var18 ^ 0x000000FF)) ? 0x00000001 : var1;
        var8 = 0x00000001;
        if (var1 != 0x00000000)
          break;
        var19 = *((unsigned char *) 0x0000E03A);
        var3 = var3 + 0x00000001;
        if (((var3 < var19)) != 0x00000000)
          continue;
        goto label10;
      }
      else
      {
        var8 = var7;
        if (((var4 < 0x00000004)) != 0x00000000)
          continue;
      }
    }
  }
  ra = ((int *) sp)[9];
  var9 = ((int *) sp)[8];
  var10 = ((int *) sp)[7];
  var11 = ((int *) sp)[6];
  var12 = ((int *) sp)[5];
  var13 = ((int *) sp)[4];
  var14 = ((int *) sp)[3];
  var15 = ((int *) sp)[2];
  var16 = ((int *) sp)[1];
  var17 = ((int *) sp)[0];
  sp = sp + 0x00000030;
  return var8;
}

/**
 * Subroutine at address 0x0000A840
 */
void sceNand_driver_2674CFFE ()
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var1 = 0x00000000;
  ((int *) sp)[4] = ra;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  var2 = *((int *) 0x0000E034);
  var3 = 0x00000000;
  if (!(var2 <= 0))
  {
    var4 = *((int *) 0x0000E030);
    while (1) {
      var3 = var3 + 0x00000001;
      var7 = sceNand_driver_8933B2E0 ((var3 * var4));
      var1 = var1 + ((var7 < 0x00000000));
      if (var7 == 0x80230007)
      {
        var1 = 0x80230007;
      }
      else
      {
        var8 = *((int *) 0x0000E034);
        if (!(((var3 < var8)) != 0x00000000))
          break;
        var4 = *((int *) 0x0000E030);
        continue;
      }
    }
  }
  ra = ((int *) sp)[4];
  var9 = ((int *) sp)[3];
  var10 = ((int *) sp)[2];
  var11 = ((int *) sp)[1];
  var12 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x0000A8D8
 */
int sceNand_driver_9B2AC433 (int arg1)
{
  sp = sp + 0xFFFFBDE0;
  ((int *) sp)[4226] = s2;
  ((int *) sp)[4225] = s1;
  var1 = arg1;
  ((int *) sp)[4229] = ra;
  ((int *) sp)[4228] = s4;
  ((int *) sp)[4227] = s3;
  ((int *) sp)[4224] = s0;
  var2 = *((int *) 0x0000E030);
  if (var2 == 0x00000000)
  {
    __asm__ ("break      0x00007;");
  }
  var3 = 0x80230008;
  if (!((arg1 % var2) != 0x00000000))
  {
    var6 = sceNand_driver_8933B2E0 (arg1);
    var3 = var6;
    if (!(var6 < 0))
    {
      var7 = *((int *) 0x0000E030);
      var8 = sp + 0x00004000;
      var9 = sp;
      var12 = sceNand_driver_C478C1DE (var1, var9, var8, var7);
      var3 = var12;
      if (!(var12 < 0))
      {
        var13 = *((int *) 0x0000E030);
        var14 = 0x00000000;
        if (var13 <= 0)
        {

        label21:
          var25 = 0x00000000;
          var26 = sp;
          while (1) {
            if (var25 == 0x00000000)
            {
              SysclibForKernel_10F3BB61 (var26, 0x00000000, 0x00004000);

            label30:
              SysclibForKernel_10F3BB61 (var8, 0x000000FF, 0x00000180);
              var27 = var1;
            }
            else
            {
              if (var25 == 0x00000001)
              {
                SysclibForKernel_10F3BB61 (var26, 0x000000FF, 0x00004000);
                goto label30;
              }
              else
              {
                var27 = var1;
              }
            }
            var28 = sp;
            var31 = sceNand_driver_B2B021E5 (var27, var28, var8);
            var25 = var25 + 0x00000001;
            var32 = var31;
            if (var32 < 0)
              break;
            var33 = sp;
            if (((var25 < 0x00000002)) != 0x00000000)
              continue;
            break;
          }
          var36 = sceNand_driver_8933B2E0 (var1);
          var3 = var32;
        }
        else
        {
          var15 = sp;
          var16 = sp;
          while (1) {
            var17 = 0x00000000;
            var18 = var16;
            var19 = var18 + 0x00000000;
            while (1) {
              var20 = ((int *) var19)[0];
              var17 = var17 + 0x00000004;
              var3 = 0x80230004;
              if (var20 != 0xFFFFFFFF)
                break;
              var19 = var18 + var17;
              if (((var17 < 0x00000200)) != 0x00000000)
                continue;
              var21 = 0x00000004;
              var22 = var15;
              var23 = var22 + 0x00000004;
              while (1) {
                var24 = ((unsigned char *) var23)[16384];
                var21 = var21 + 0x00000001;
                var3 = 0x80230004;
                if (var24 != 0x000000FF)
                  break;
                if (((var21 < 0x00000010)) != 0x00000000)
                {
                  var23 = var22 + var21;
                  continue;
                }
                else
                {
                  var14 = var14 + 0x00000001;
                  var16 = var16 + 0x00000200;
                  var15 = var15 + 0x00000010;
                  if (((var14 < var13)) != 0x00000000)
                    continue;
                  goto label21;
                }
              }
            }
          }
        }
      }
    }
  }
  ra = ((int *) sp)[4229];
  var37 = ((int *) sp)[4228];
  var38 = ((int *) sp)[4227];
  var39 = ((int *) sp)[4226];
  var40 = ((int *) sp)[4225];
  var41 = ((int *) sp)[4224];
  sp = sp + 0x00004220;
  return var3;
}

/**
 * Subroutine at address 0x0000AA88
 */
void sceNand_driver_CE9843E6 ()
{
  var1 = *((int *) 0x0000E02C);
  return;
}

/**
 * Subroutine at address 0x0000AA94
 */
void sceNand_driver_B07C41D4 ()
{
  var1 = *((int *) 0x0000E030);
  return;
}

/**
 * Subroutine at address 0x0000AAA0
 */
void sceNand_driver_C1376222 ()
{
  var1 = *((int *) 0x0000E034);
  return;
}

/**
 * Subroutine at address 0x0000AAAC
 */
void sceNand_driver_716CD2B2 (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  ((int *) sp)[3] = ra;
  var3 = sceNand_driver_8933B2E0 (arg1);
  if (!(var3 < 0))
  {
    var4 = *((int *) 0x0000E030);
    var7 = sceNand_driver_8AF0AB9F (arg1, arg2, arg3, var4);
  }
  ra = ((int *) sp)[3];
  var8 = ((int *) sp)[2];
  var9 = ((int *) sp)[1];
  var10 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x0000AB0C
 */
int sceNand_driver_EF55F193 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var1 = ((unsigned char *) arg1)[0];
  var2 = ((unsigned char *) arg1)[1];
  var3 = ((unsigned char *) arg1)[2];
  var4 = ((unsigned char *) arg1)[3];
  var5 = ((unsigned char *) arg1)[4];
  var6 = var1 ^ var2;
  var7 = ((unsigned char *) arg1)[5];
  var8 = ((unsigned char *) arg1)[6];
  var9 = var4 ^ (var3 ^ var6);
  var10 = ((unsigned char *) arg1)[7];
  var11 = (var10 ^ (var8 ^ (var7 ^ (var5 ^ var9)))) & 0x000000FF;
  var12 = var9 & 0x000000FF;
  var13 = (var10 ^ (var8 ^ (var5 ^ var7))) & 0x000000FF;
  var14 = (var10 ^ (var8 ^ (var3 ^ var4))) & 0x000000FF;
  var15 = (var7 ^ (var5 ^ var6)) & 0x000000FF;
  var16 = (var10 ^ (var7 ^ (var2 ^ var4))) & 0x000000FF;
  var17 = (var8 ^ (var5 ^ (var1 ^ var3))) & 0x000000FF;
  var18 = ((int *) sp)[3];
  var19 = ((int *) sp)[2];
  var20 = ((int *) sp)[1];
  var21 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return (((((((((0x00006996 >> (var11 >> 0x00000004)) & 0x00000001) << 0x00000008) | (((0x00006996 >> (var11 & 0x0000000F)) & 0x00000001) << 0x00000002)) | ((((0x00006996 >> (var11 & 0x0000000C)) ^ (0x00006996 >> ((var11 & 0x000000CC) >> 0x00000004))) & 0x00000001) << 0x00000007)) | ((((0x00006996 >> (var11 & 0x00000003)) ^ (0x00006996 >> ((var11 >> 4) & 0x00000003))) & 0x00000001) << 0x00000001)) | ((((0x00006996 >> (var11 & 0x0000000A)) ^ (0x00006996 >> ((var11 & 0x000000AA) >> 0x00000004))) & 0x00000001) << 0x00000006)) | (((0x00006996 >> (var11 & 0x00000005)) ^ (0x00006996 >> ((var11 & 0x00000055) >> 0x00000004))) & 0x00000001)) | (((((((((0x00006996 >> (var13 & 0x0000000F)) ^ (0x00006996 >> (var13 >> 0x00000004))) & 0x00000001) << 0x0000000B) | ((((0x00006996 >> (var12 & 0x0000000F)) ^ (0x00006996 >> (var12 >> 0x00000004))) & 0x00000001) << 0x00000005)) | ((((0x00006996 >> (var14 & 0x0000000F)) ^ (0x00006996 >> (var14 >> 0x00000004))) & 0x00000001) << 0x0000000A)) | ((((0x00006996 >> (var15 & 0x0000000F)) ^ (0x00006996 >> (var15 >> 0x00000004))) & 0x00000001) << 0x00000004)) | ((((0x00006996 >> (var16 & 0x0000000F)) ^ (0x00006996 >> (var16 >> 0x00000004))) & 0x00000001) << 0x00000009)) | ((((0x00006996 >> (var17 & 0x0000000F)) ^ (0x00006996 >> (var17 >> 0x00000004))) & 0x00000001) << 0x00000003)));
}

/**
 * Subroutine at address 0x0000AD38
 */
void sceNand_driver_18B78661 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = sub_0AD70 (arg1, arg2, 0x00000000);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x0000AD54
 */
int sceNand_driver_B795D2ED (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = sub_0AD70 (arg1, arg2, 0x00000001);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return var3;
}

/**
 * Subroutine at address 0x0000AD70
 */
int sub_0AD70 (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[4] = s4;
  ((int *) sp)[2] = s2;
  ((int *) sp)[5] = s5;
  ((int *) sp)[3] = s3;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var1 = ((unsigned char *) arg1)[0];
  var2 = ((unsigned char *) arg1)[1];
  var3 = ((unsigned char *) arg1)[2];
  var4 = ((unsigned char *) arg1)[3];
  var5 = ((unsigned char *) arg1)[4];
  var6 = var1 ^ var2;
  var7 = ((unsigned char *) arg1)[5];
  var8 = ((unsigned char *) arg1)[6];
  var9 = var4 ^ (var3 ^ var6);
  var10 = ((unsigned char *) arg1)[7];
  var11 = (var10 ^ (var8 ^ (var7 ^ (var5 ^ var9)))) & 0x000000FF;
  var12 = var9 & 0x000000FF;
  var13 = (var10 ^ (var8 ^ (var5 ^ var7))) & 0x000000FF;
  var14 = (var10 ^ (var8 ^ (var3 ^ var4))) & 0x000000FF;
  var15 = (var7 ^ (var5 ^ var6)) & 0x000000FF;
  var16 = (var10 ^ (var7 ^ (var2 ^ var4))) & 0x000000FF;
  var17 = (var8 ^ (var5 ^ (var1 ^ var3))) & 0x000000FF;
  var18 = (((((((((0x00006996 >> (var11 >> 0x00000004)) & 0x00000001) << 0x00000008) | (((0x00006996 >> (var11 & 0x0000000F)) & 0x00000001) << 0x00000002)) | ((((0x00006996 >> (var11 & 0x0000000C)) ^ (0x00006996 >> ((var11 & 0x000000CC) >> 0x00000004))) & 0x00000001) << 0x00000007)) | ((((0x00006996 >> (var11 & 0x00000003)) ^ (0x00006996 >> ((var11 >> 4) & 0x00000003))) & 0x00000001) << 0x00000001)) | ((((0x00006996 >> (var11 & 0x0000000A)) ^ (0x00006996 >> ((var11 & 0x000000AA) >> 0x00000004))) & 0x00000001) << 0x00000006)) | (((0x00006996 >> (var11 & 0x00000005)) ^ (0x00006996 >> ((var11 & 0x00000055) >> 0x00000004))) & 0x00000001)) | (((((((((0x00006996 >> (var13 & 0x0000000F)) ^ (0x00006996 >> (var13 >> 0x00000004))) & 0x00000001) << 0x0000000B) | ((((0x00006996 >> (var12 & 0x0000000F)) ^ (0x00006996 >> (var12 >> 0x00000004))) & 0x00000001) << 0x00000005)) | ((((0x00006996 >> (var14 & 0x0000000F)) ^ (0x00006996 >> (var14 >> 0x00000004))) & 0x00000001) << 0x0000000A)) | ((((0x00006996 >> (var15 & 0x0000000F)) ^ (0x00006996 >> (var15 >> 0x00000004))) & 0x00000001) << 0x00000004)) | ((((0x00006996 >> (var16 & 0x0000000F)) ^ (0x00006996 >> (var16 >> 0x00000004))) & 0x00000001) << 0x00000009)) | ((((0x00006996 >> (var17 & 0x0000000F)) ^ (0x00006996 >> (var17 >> 0x00000004))) & 0x00000001) << 0x00000003))) ^ arg2;
  var19 = 0x00000000;
  if (!(var18 == 0x00000000))
  {
    var20 = ((var18 >> 0x00000006) ^ var18) & 0x0000003F;
    var21 = 0x00000000;
    if (var20 == 0x0000003F)
    {
      var19 = 0xFFFFFFFF;
      if (!(arg3 == 0x00000000))
      {
        ((char *) arg1)[7] = (var10 ^ 0x00000080);
      }
    }
    else
    {
      while (1) {
        var19 = var19 + 0x00000001;
        var21 = var21 + ((var20 >> var19) & 0x00000001);
        if (((var19 < 0x00000006)) != 0x00000000)
          continue;
        break;
      }
      var19 = ((var21 ^ 0x00000001)) ? 0xFFFFFFFD : 0xFFFFFFFE;
    }
  }
  var22 = ((int *) sp)[5];
  var23 = ((int *) sp)[4];
  var24 = ((int *) sp)[3];
  var25 = ((int *) sp)[2];
  var26 = ((int *) sp)[1];
  var27 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return var19;
}

/**
 * Subroutine at address 0x0000B014
 */
void sub_0B014 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sub_01194 ();
  SysclibForKernel_AB7592FF (0xBFC00C00, 0x000013F0, (0x00001630 - 0x000013F0));
  DmacManForKernel_32757C57 (0x000011B4);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x0000B060
 */
void sub_0B060 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  DmacManForKernel_32757C57 (0x00000000);
  sub_0119C ();
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x0000B088
 */
void sceDdr_driver_CF07B9E2 (int arg1)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[1] = s1;
  var1 = arg1;
  ((int *) sp)[3] = s3;
  var2 = 0x800001FE;
  ((int *) sp)[5] = ra;
  ((int *) sp)[4] = s4;
  ((int *) sp)[2] = s2;
  ((int *) sp)[0] = s0;
  if (!((((arg1 | 0x00000008) < 0x0000000E)) == 0x00000000))
  {
    var5 = InterruptManagerForKernel_092968F4 ();
    var6 = *((int *) 0x0000C7C4);
    if (!(var6 < 0))
    {
      var9 = sceDdr_driver_95B9A692 ();
      ((int *) ((var6 << 0x00000002) + 0x0000C7C8))[0] = var9;
    }
    *((int *) 0x0000C7C4) = var1;
    var10 = ((int *) ((var1 << 0x00000002) + 0x0000C7C8))[0];
    UtilsForKernel_79D1C3FA ();
    var13 = *((int *) 0xBC000044);
    var14 = 0x0000000F;
    *((int *) 0xBC000044) = ((var13 & 0xC000FFFF) | (0x00000000 & 0x00003FFF));
    var15 = *((int *) 0xBC100068);
    var16 = *((int *) 0xBC10004C);
    if ((var16 & 0x00000004) != 0x00000000)
    {
      var14 = 0x00000005;
    }
    sceDdr_driver_87D86769 (var14);
    var21 var22 = (*0xBFC00C00) (var1, 0x00000003, var10, 0x00000008, 0x0000000A, 0x0000C5C0);
    *((int *) 0xBC000044) = var13;
    sceSysreg_driver_231EE757 ();
    InterruptManagerForKernel_3B84732D (var5);
    var2 = 0x00000000;
  }
  ra = ((int *) sp)[5];
  var27 = ((int *) sp)[4];
  var28 = ((int *) sp)[3];
  var29 = ((int *) sp)[2];
  var30 = ((int *) sp)[1];
  var31 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

