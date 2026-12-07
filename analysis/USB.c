#include <pspsdk.h>
#include "USB.h"

/*
 * Imports from library: InterruptManagerForKernel
 */
extern int InterruptManagerForKernel_092968F4 ();
extern void InterruptManagerForKernel_3B84732D (int arg1);
extern void InterruptManagerForKernel_4D6E7305 (int arg1);
extern int InterruptManagerForKernel_58DD8978 (int arg1, int arg2, int arg3, int arg4, int arg5);
extern void InterruptManagerForKernel_5F10D406 (int arg1);
extern void InterruptManagerForKernel_D774BA45 (int arg1);
extern void InterruptManagerForKernel_F987B1F0 (int arg1);
extern int InterruptManagerForKernel_FE28C6D9 ();

/*
 * Imports from library: SysclibForKernel
 */
extern int SysclibForKernel_52DF196C (int arg1);
extern int SysclibForKernel_7AB35214 (int arg1, int arg2, int arg3);
extern void SysclibForKernel_B49A7697 (int arg1, int arg2, int arg3);

/*
 * Imports from library: sceSysEventForKernel
 */
extern int sceSysEventForKernel_CD9E4BB5 (int arg1);
extern void sceSysEventForKernel_D7D3FDCD (int arg1);

/*
 * Imports from library: SysMemForKernel
 */
extern void SysMemForKernel_181065AB (int arg1, int arg2, int arg3);
extern int SysMemForKernel_C90B0992 (int arg1, int arg2);

/*
 * Imports from library: sceSuspendForKernel
 */
extern void sceSuspendForKernel_3AEE7261 (int arg1);
extern void sceSuspendForKernel_EADB1BD7 (int arg1);

/*
 * Imports from library: ThreadManForKernel
 */
extern void ThreadManForKernel_1FB15A32 (int arg1, int arg2);
extern void ThreadManForKernel_28B6489C (int arg1);
extern int ThreadManForKernel_328C546A (int arg1, int arg2, int arg3, int arg4, int arg5);
extern void ThreadManForKernel_3F53E640 (int arg1, int arg2);
extern int ThreadManForKernel_402FCF22 (int arg1, int arg2, int arg3, int arg4, int arg5);
extern int ThreadManForKernel_4E3A1105 (int arg1, int arg2, int arg3);
extern int ThreadManForKernel_55C20A00 (int arg1, int arg2, int arg3, int arg4);
extern int ThreadManForKernel_57CF62DD ();
extern int ThreadManForKernel_623AE665 (int arg1, int arg2);
extern int ThreadManForKernel_6652B8CA (int arg1, int arg2, int arg3);
extern void ThreadManForKernel_7E65B999 (int arg1);
extern void ThreadManForKernel_812346E4 (int arg1, int arg2);
extern int ThreadManForKernel_C07BB470 (int arg1, int arg2, int arg3, int arg4, int arg5, int arg6);
extern void ThreadManForKernel_C11BA8C4 (int arg1, int arg2);
extern void ThreadManForKernel_CD203292 (int arg1, int arg2, int arg3);
extern void ThreadManForKernel_CEADEB47 (int arg1);
extern int ThreadManForKernel_D6DA4BA1 (int arg1, int arg2, int arg3, int arg4, int arg5);
extern void ThreadManForKernel_ED1410E0 (int arg1);
extern void ThreadManForKernel_EF9E4C70 (int arg1);

/*
 * Imports from library: UtilsForKernel
 */
extern void UtilsForKernel_3EE30821 (int arg1, int arg2);
extern void UtilsForKernel_BFA98062 (int arg1, int arg2);

/*
 * Imports from library: sceDdr_driver
 */
extern void sceDdr_driver_87D86769 (int arg1);

/*
 * Imports from library: sceGpio_driver
 */
extern void sceGpio_driver_103C3EB2 (int arg1);
extern void sceGpio_driver_310F0CCF (int arg1);
extern int sceGpio_driver_317D9D2C (int arg1, int arg2);

/*
 * Imports from library: sceIdStorage_driver
 */
extern int sceIdStorage_driver_6FE062D1 (int arg1, int arg2, int arg3, int arg4);
extern int sceIdStorage_driver_EB830733 ();

/*
 * Imports from library: sceOpenPSID_driver
 */
extern int sceOpenPSID_driver_C69BEBCE (int arg1);

/*
 * Imports from library: scePower_driver
 */
extern int scePower_driver_5F5006D2 ();
extern void scePower_driver_72D1B53A ();
extern void scePower_driver_7EAA4247 ();

/*
 * Imports from library: sceSyscon_driver
 */
extern int sceSyscon_driver_28F7032E ();
extern int sceSyscon_driver_3AC3D2A4 (int arg1, int arg2, int arg3, int arg4);
extern void sceSyscon_driver_6C388E02 (int arg1, int arg2);
extern int sceSyscon_driver_DF20C984 ();
extern int sceSyscon_driver_F350F666 (int arg1, int arg2);
extern int sceSyscon_driver_FD5C58CB ();

/*
 * Imports from library: sceSysreg_driver
 */
extern void sceSysreg_driver_1561BCD2 ();
extern void sceSysreg_driver_1D233EF9 ();
extern void sceSysreg_driver_30C0A141 ();
extern void sceSysreg_driver_6C0EE043 (int arg1);
extern void sceSysreg_driver_6F3B6D7D ();
extern int sceSysreg_driver_72C1CA96 ();
extern void sceSysreg_driver_84A279A4 (int arg1);
extern void sceSysreg_driver_87B61303 ();
extern void sceSysreg_driver_9275DD37 ();
extern void sceSysreg_driver_9306F27B ();
extern int sceSysreg_driver_9A6E7BB8 ();
extern void sceSysreg_driver_D7AD9705 ();
extern int sceSysreg_driver_E2A5D1EE ();
extern void sceSysreg_driver_EC03F6E2 (int arg1);

/**
 * Subroutine at address 0x00000000
 */
void sceUsb_driver_E20B23A6 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[2] = s2;
  var1 = arg1;
  ((int *) sp)[1] = s1;
  var2 = k1;
  k1 = k1 << 0x0000000B;
  ((int *) sp)[0] = s0;
  var3 = arg2;
  ((int *) sp)[3] = ra;
  if (arg2 == 0x00000001)
  {
    var12 = scePower_driver_5F5006D2 ();
    if (var12 == 0x00000000)
    {
      var3 = 0x00000000;

    label9:
      var4 = var1;
    }
    else
    {
      var4 = var1;
    }
    sub_00078 (var4, var3);
  }
  else
  {
    if (!(arg2 != 0x00000000))
      goto label9;
  }
  k1 = var2;
  ra = ((int *) sp)[3];
  var7 = ((int *) sp)[2];
  var8 = ((int *) sp)[1];
  var9 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00000078
 */
void sub_00078 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  ((int *) sp)[6] = ra;
  ((int *) sp)[5] = s5;
  ((int *) sp)[4] = s4;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var3 = InterruptManagerForKernel_FE28C6D9 ();
  var4 = 0x80020064;
  if (!(var3 != 0x00000000))
  {
    var5 = *((int *) 0x00009970);
    var8 = ThreadManForKernel_4E3A1105 (var5, 0x00000001, 0x00000000);
    var4 = var8;
    if (!(var8 < 0))
    {
      var9 = *((int *) 0x000098DC);
      var10 = 0x80243007;
      if (var9 == 0x00000000)
      {

      label63:

      label64:
        var18 = *((int *) 0x00009970);
        ThreadManForKernel_3F53E640 (var18, 0x00000001);
        var4 = var10;
      }
      else
      {
        var11 = *((int *) 0x000098E8);
        var10 = 0x80243001;
        if (var11 == 0x00000200)
          goto label63;
        var12 = *((int *) 0x00009800);
        var10 = 0x80243005;
        if (var12 == 0x00000000)
          goto label63;
        var15 = sub_00804 ();
        var10 = 0x80243002;
        if (var15 < 0)
          goto label63;
        var16 = *((int *) 0x000098F4);
        if (((var16 < 0x00000009)) == 0x00000000)
        {

        label62:
          var10 = 0x80243003;
          goto label63;
        }
        else
        {
          var17 = *((int *) 0x000098F8);
          if (!(((var17 < 0x0000000A)) != 0x00000000))
            goto label62;
          *((int *) 0x00009994) = arg2;
          var29 = sub_08E70 (arg1);
          var32 = sub_00848 ();
          var10 = 0x80243002;
          if (var32 < 0)
            goto label63;
          sub_00A98 ();
          var10 = 0x80243004;
          var37 = sub_0363C ();
          if (var37 < 0)
            goto label64;
          var40 = sub_00B24 (var29);
          var10 = 0x80243004;
          if (var40 != 0x00000000)
            goto label63;
          var43 = sub_017F4 ();
          var10 = 0x80243004;
          if (var43 < 0)
          {

          label38:
            var64 = *((int *) 0x00009978);
            ThreadManForKernel_ED1410E0 (var64);
            var67 = *((int *) 0x0000997C);
            ThreadManForKernel_ED1410E0 (var67);
            var70 = *((int *) 0x00009900);
            if (var70 == 0x00000000)
            {
            }
            else
            {
              var71 = *((int *) 0x00009980);
              ThreadManForKernel_ED1410E0 (var71);
            }
            goto label64;
          }
          else
          {
            *((int *) 0x00009954) = 0x00000001;
            *((int *) 0x00009960) = 0x00000000;
            *((int *) 0x0000994C) = 0x00000000;
            *((int *) 0x00009950) = 0x00000000;
            *((int *) 0x00009958) = 0x00000000;
            *((int *) 0x00009964) = 0x00000000;
            *((int *) 0x00009968) = 0x00000000;
            *((int *) 0x0000995C) = 0x00000000;
            *((int *) 0x00009948) = 0x0000993C;
            var46 = sub_033DC ();
            var10 = var46;
            if (var46 < 0)
            {
              var61 = *((int *) 0x00009984);
              ThreadManForKernel_ED1410E0 (var61);
              goto label38;
            }
            else
            {
              var49 = InterruptManagerForKernel_092968F4 ();
              *((int *) 0x000098E8) = 0x00000200;
              sub_0079C ();
              var52 = *((int *) 0x000098EC);
              if (var52 == 0x00000020)
              {
                var58 = *((int *) 0x000098E4);
                if (!(var58 != 0x00000010))
                {
                  sub_05D88 ();
                }
              }
              InterruptManagerForKernel_5F10D406 (var49);
              var55 = *((int *) 0x00009970);
              ThreadManForKernel_3F53E640 (var55, 0x00000001);
              var4 = 0x00000000;
            }
          }
        }
      }
    }
  }
  ra = ((int *) sp)[6];
  var21 = ((int *) sp)[5];
  var22 = ((int *) sp)[4];
  var23 = ((int *) sp)[3];
  var24 = ((int *) sp)[2];
  var25 = ((int *) sp)[1];
  var26 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x000002A8
 */
void sceUsb_driver_C572A9C8 ()
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[3] = s3;
  var1 = k1;
  k1 = k1 << 0x0000000B;
  ((int *) sp)[6] = ra;
  ((int *) sp)[5] = s5;
  ((int *) sp)[4] = s4;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var4 = InterruptManagerForKernel_FE28C6D9 ();
  if (var4 != 0x00000000)
  {
    k1 = var1;
  }
  else
  {
    var5 = *((int *) 0x00009970);
    var8 = ThreadManForKernel_4E3A1105 (var5, 0x00000001, 0x00000000);
    if (var8 < 0)
    {
      k1 = var1;
    }
    else
    {
      var9 = *((int *) 0x000098DC);
      var10 = 0x80243007;
      if (!(var9 == 0x00000000))
      {
        var11 = *((int *) 0x000098E8);
        var10 = 0x80243001;
        if (!(var11 == 0x00000100))
        {
          var14 = InterruptManagerForKernel_092968F4 ();
          var15 = *((int *) 0x000098E4);
          *((int *) 0x000098E8) = 0x00000100;
          if (var15 == 0x00000010)
          {
            var44 = *((int *) 0x000098EC);
            if (var44 == 0x00000020)
            {
              sub_038BC ();
              var45 = *((int *) 0x000098F0);
            }
            else
            {
              var45 = *((int *) 0x000098F0);
            }
            if (!(var45 != 0x00000002))
            {
              var46 = 0x00000000;
              sub_022B0 ();
              var49 = *((int *) 0x000098F8);
              if (!(var49 <= 0))
              {
                while (1) {
                  var52 = sub_026D4 (var46);
                  var53 = *((int *) 0x000098F8);
                  var46 = var46 + 0x00000001;
                  if (((var46 < var53)) != 0x00000000)
                    continue;
                  break;
                }
              }
            }
          }
          sub_05D4C ();
          var18 = *((int *) 0x00009984);
          ThreadManForKernel_ED1410E0 (var18);
          var21 = *((int *) 0x00009978);
          ThreadManForKernel_ED1410E0 (var21);
          var24 = *((int *) 0x0000997C);
          ThreadManForKernel_ED1410E0 (var24);
          var27 = *((int *) 0x00009900);
          if (var27 != 0x00000000)
          {
            var41 = *((int *) 0x00009980);
            ThreadManForKernel_ED1410E0 (var41);
          }
          else
          {
          }
          *((int *) 0x000098F0) = 0x00000001;
          var10 = 0x00000000;
          *((int *) 0x00009920) = 0x00000000;
          *((int *) 0x00009930) = 0x00000000;
          sub_0079C ();
          InterruptManagerForKernel_5F10D406 (var14);
        }
      }
      var32 = *((int *) 0x00009970);
      ThreadManForKernel_3F53E640 (var32, 0x00000001);
      k1 = var1;
    }
  }
  ra = ((int *) sp)[6];
  var35 = ((int *) sp)[5];
  var36 = ((int *) sp)[4];
  var37 = ((int *) sp)[3];
  var38 = ((int *) sp)[2];
  var39 = ((int *) sp)[1];
  var40 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00000448
 */
void sceUsb_driver_9A1DE1D5 (int arg1)
{
  sp = sp + 0xFFFFFFD0;
  ((int *) sp)[5] = s1;
  var1 = k1;
  k1 = k1 << 0x0000000B;
  ((int *) sp)[4] = s0;
  var2 = arg1;
  ((int *) sp)[8] = ra;
  ((int *) sp)[7] = s3;
  ((int *) sp)[6] = s2;
  var5 = ThreadManForKernel_57CF62DD ();
  var6 = sp;
  if (var5 == 0x00000008)
  {
    var13 = SysMemForKernel_C90B0992 (var2, var6);
    var14 = k1 >> 0x0000001F;
    if (var13 != 0x00000000)
    {

    label19:
    }
    else
    {
      var15 = ((int *) sp)[0];
      var16 = ((unsigned short *) var15)[11];
      var17 = 0x00000000;
      if (((var14) ? (var16 & 0x00000002) : 0x00000002) == 0x00000000)
        goto label19;
      var20 = InterruptManagerForKernel_092968F4 ();
      var21 = *((int *) 0x00009998);
      if (var21 < 0)
      {
        var24 = *((int *) 0x000098EC);
        var25 = *((int *) 0x000098E8);
        var26 = *((int *) 0x000098F0);
        *((int *) 0x00009998) = var2;
        ThreadManForKernel_C11BA8C4 (var2, ((var25 | var24) | var26));
      }
      else
      {
        var17 = 0x00000001;
      }
      InterruptManagerForKernel_5F10D406 (var20);
    }
  }
  else
  goto label19;
  k1 = var1;
  ra = ((int *) sp)[8];
  var7 = ((int *) sp)[7];
  var8 = ((int *) sp)[6];
  var9 = ((int *) sp)[5];
  var10 = ((int *) sp)[4];
  sp = sp + 0x00000030;
  return;
}

/**
 * Subroutine at address 0x00000538
 */
void sceUsb_driver_C6418665 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  var1 = k1;
  ((int *) sp)[0] = s0;
  k1 = k1 << 0x0000000B;
  ((int *) sp)[3] = ra;
  ((int *) sp)[2] = s2;
  if (!(arg1 < 0))
  {
    var2 = 0x00000000;
    var5 = InterruptManagerForKernel_092968F4 ();
    var6 = *((int *) 0x00009998);
    if (var6 == arg1)
    {
      *((int *) 0x00009998) = 0xFFFFFFFF;
    }
    else
    {
      var2 = 0x00000001;
    }
    InterruptManagerForKernel_5F10D406 (var5);
  }
  k1 = var1;
  ra = ((int *) sp)[3];
  var9 = ((int *) sp)[2];
  var10 = ((int *) sp)[1];
  var11 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000005C4
 */
void sceUsbBus_driver_EDA8A020 (int arg1)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[3] = s3;
  var1 = k1;
  k1 = k1 << 0x0000000B;
  ((int *) sp)[6] = s6;
  ((int *) sp)[7] = ra;
  ((int *) sp)[5] = s5;
  ((int *) sp)[4] = s4;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var4 = InterruptManagerForKernel_FE28C6D9 ();
  if (var4 != 0x00000000)
  {
    k1 = var1;
  }
  else
  {
    var5 = *((int *) 0x00009970);
    var8 = ThreadManForKernel_4E3A1105 (var5, 0x00000001, 0x00000000);
    var9 = var8;
    if (var8 < 0)
    {
      k1 = var1;
    }
    else
    {
      var10 = *((int *) 0x000098DC);
      if (var10 == 0x00000000)
      {

      label13:
        var9 = 0x80243007;
      }
      else
      {
        var11 = *((int *) 0x000098E8);
        if (var11 == 0x00000100)
          goto label13;
        var14 = InterruptManagerForKernel_092968F4 ();
        var15 = *((int *) 0x000098E4);
        *((int *) 0x000098E8) = 0x00000100;
        if (var15 == 0x00000010)
        {
          var47 = *((int *) 0x000098EC);
          if (var47 == 0x00000020)
          {
            sub_038BC ();
            var48 = *((int *) 0x000098F0);
          }
          else
          {
            var48 = *((int *) 0x000098F0);
          }
          if (!(var48 != 0x00000002))
          {
            var49 = 0x00000000;
            sub_022B0 ();
            var52 = *((int *) 0x000098F8);
            if (!(var52 <= 0))
            {
              while (1) {
                var55 = sub_026D4 (var49);
                var56 = *((int *) 0x000098F8);
                var49 = var49 + 0x00000001;
                if (((var49 < var56)) != 0x00000000)
                  continue;
                break;
              }
            }
          }
        }
        sub_035C4 ();
        *((int *) 0x000098F0) = 0x00000001;
        *((int *) 0x000098E8) = 0x00000200;
        sub_0079C ();
        *((int *) 0x000098E8) = 0x00000100;
        InterruptManagerForKernel_5F10D406 (var14);
        ThreadManForKernel_CEADEB47 (arg1);
        var26 = InterruptManagerForKernel_092968F4 ();
        sub_0353C ();
        *((int *) 0x000098E8) = 0x00000200;
        sub_0079C ();
        var31 = *((int *) 0x000098EC);
        if (var31 == 0x00000020)
        {
          var44 = *((int *) 0x000098E4);
          if (!(var44 != 0x00000010))
          {
            sub_05D88 ();
          }
        }
        InterruptManagerForKernel_5F10D406 (var26);
      }
      var34 = *((int *) 0x00009970);
      ThreadManForKernel_3F53E640 (var34, 0x00000001);
      k1 = var1;
    }
  }
  ra = ((int *) sp)[7];
  var37 = ((int *) sp)[6];
  var38 = ((int *) sp)[5];
  var39 = ((int *) sp)[4];
  var40 = ((int *) sp)[3];
  var41 = ((int *) sp)[2];
  var42 = ((int *) sp)[1];
  var43 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x0000079C
 */
void sub_0079C ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var1 = *((int *) 0x00009974);
  ((int *) sp)[1] = ra;
  ThreadManForKernel_812346E4 (var1, 0x00000000);
  var4 = *((int *) 0x000098E8);
  var5 = *((int *) 0x000098EC);
  var6 = *((int *) 0x000098F0);
  var7 = *((int *) 0x00009974);
  ThreadManForKernel_1FB15A32 (var7, ((var4 | var5) | var6));
  var10 = *((int *) 0x000098E8);
  var11 = *((int *) 0x000098EC);
  var12 = *((int *) 0x000098F0);
  var13 = *((int *) 0x00009998);
  ThreadManForKernel_C11BA8C4 (var13, ((var10 | var11) | var12));
  ra = ((int *) sp)[1];
  var16 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00000804
 */
int sub_00804 ()
{
  var1 = *((int *) 0x00009800);
  var2 = ((int *) var1)[16];
  var3 = 0x00000000;
  if (!(var2 == 0x00000000))
  {
    if (!(var1 == 0x00000000))
    {
      var4 = ((int *) var1)[6];
      while (1) {
        var5 = ((unsigned char *) var4)[4];
        var3 = 0xFFFFFFFF;
        if (var5 != 0x00000000)
          break;
        var1 = ((int *) var1)[16];
        if (var1 != 0x00000000)
        {
          var4 = ((int *) var1)[6];
          continue;
        }
        else
        {
          var3 = 0x00000000;
        }
      }
    }
  }
  return var3;
}

/**
 * Subroutine at address 0x00000848
 */
int sub_00848 ()
{
  var1 = *((int *) 0x00009800);
  sp = sp + 0xFFFFFFE0;
  if (!(var1 == 0x00000000))
  {
    while (1) {
      var2 = ((int *) var1)[3];
      var1 = ((int *) var1)[16];
      ((int *) var2)[1] = 0xFFFFFFFF;
      if (var1 != 0x00000000)
        continue;
      break;
    }
  }
  var3 = sp;
  var4 = 0x00000007;
  while (1) {
    var4 = var4 + 0xFFFFFFFF;
    ((int *) var3)[0] = 0xFFFFFFFE;
    var3 = var3 + 0x00000004;
    if (var4 >= 0)
      continue;
    break;
  }
  var5 = *((int *) 0x00009800);
  if (var5 == 0x00000000)
  {

  label19:
    var14 = *((int *) 0x000098F4);
    var15 = 0x00000000;
    if (var14 <= 0)
    {

    label47:
      var20 = 0x00000000;
      var21 = 0x00000000;
      while (1) {
        var22 = 0x00000000;
        if (var20 == 0x00000000)
        {
          var23 = *((int *) 0x00009800);
        }
        else
        {
          var23 = ((int *) var20)[16];
        }
        var24 = ((int *) var23)[3];
        if (!(var23 == 0x00000000))
        {
          while (1) {
            var25 = ((int *) var24)[1];
            if (var25 == var21)
              break;
            var22 = var23;
            var23 = ((int *) var23)[16];
            var24 = ((int *) var23)[3];
            if (var23 != 0x00000000)
              continue;
            break;
          }
        }
        if (var22 == 0x00000000)
        {
          var28 = ((int *) var24)[2];
        }
        else
        {
          var26 = ((int *) var23)[16];
          ((int *) var22)[16] = var26;
          if (var20 == 0x00000000)
          {
            var31 = *((int *) 0x00009800);
            ((int *) var23)[16] = var31;
            *((int *) 0x00009800) = var23;
          }
          else
          {
            var27 = ((int *) var20)[16];
            ((int *) var23)[16] = var27;
            ((int *) var20)[16] = var23;
          }
          var28 = ((int *) var24)[2];
        }
        var29 = ((int *) var23)[16];
        var20 = var23;
        var21 = var21 + var28;
        if (var29 != 0x00000000)
          continue;
        break;
      }
      var12 = 0x00000000;

    label62:
      var30 = var12;
    }
    else
    {
      var16 = sp;
      while (1) {
        var17 = ((int *) var16)[0];
        var18 = *((int *) 0x00009800);
        if (var17 == 0xFFFFFFFE)
        {
          if (var18 == 0x00000000)
          {
            var35 = ((int *) var16)[0];
          }
          else
          {
            var32 = var15 << 0x00000002;
            var33 = ((int *) var18)[3];
            while (1) {
              var34 = ((int *) var33)[0];
              if (var34 == 0xFFFFFFFF)
              {
                var36 = ((int *) var33)[1];
                if (var36 != var34)
                {
                  var18 = ((int *) var18)[16];

                label41:
                  if (!(var18 != 0x00000000))
                    break;
                  var33 = ((int *) var18)[3];
                  continue;
                }
                else
                {
                  var37 = ((int *) var33)[2];
                  var38 = 0x00000000;
                  if (!(var37 <= 0))
                  {
                    var39 = var32 + sp;
                    var40 = ((int *) var39)[0];
                    while (1) {
                      var39 = var39 + 0x00000004;
                      if (var40 != 0xFFFFFFFE)
                        break;
                      var38 = var38 + 0x00000001;
                      if (!(((var38 < var37)) != 0x00000000))
                        break;
                      var40 = ((int *) var39)[0];
                      continue;
                    }
                  }
                  if (((var38 < var37)) != 0x00000000)
                  {
                    var18 = ((int *) var18)[16];
                    goto label41;
                  }
                  else
                  {
                    var41 = var32 + sp;
                    var42 = 0x00000000;
                    if (!(var37 <= 0))
                    {
                      while (1) {
                        ((int *) var41)[0] = var34;
                        var42 = var42 + 0x00000001;
                        var43 = ((int *) var33)[2];
                        var41 = var41 + 0x00000004;
                        if (((var42 < var43)) == 0x00000000)
                          break;
                        var34 = ((int *) var33)[0];
                        continue;
                      }
                    }
                    ((int *) var33)[1] = var15;
                  }
                }
              }
              else
              {
                var18 = ((int *) var18)[16];
                goto label41;
              }
            }
            var35 = ((int *) var16)[0];
          }
          if (var35 != 0xFFFFFFFE)
          {

          label46:
            var19 = *((int *) 0x000098F4);
            var15 = var15 + 0x00000001;
            var16 = var16 + 0x00000004;
            if (((var15 < var19)) != 0x00000000)
              continue;
            break;
          }
          else
          {
            var30 = 0xFFFFFFFF;
          }
        }
        else
        goto label46;
        goto label63;
      }
      goto label47;
    }
  }
  else
  {
    var6 = ((int *) var5)[3];
    while (1) {
      var7 = ((int *) var6)[0];
      if (var7 == 0xFFFFFFFF)
      {
        var5 = ((int *) var5)[16];

      label16:
        if (var5 != 0x00000000)
        {
          var6 = ((int *) var5)[3];
          continue;
        }
        else
        {
          goto label19;
        }
      }
      else
      {
        var8 = ((int *) var6)[2];
        var9 = var7;
        if (((var7 < (var7 + var8))) == 0x00000000)
        {

        label15:
          ((int *) var6)[1] = var7;
          var5 = ((int *) var5)[16];
          goto label16;
        }
        else
        {
          var10 = (var7 << 0x00000002) + sp;
          while (1) {
            var11 = ((int *) var10)[0];
            var9 = var9 + 0x00000001;
            var12 = 0xFFFFFFFF;
            if (var11 != 0xFFFFFFFE)
              break;
            ((int *) var10)[0] = var7;
            var7 = ((int *) var6)[0];
            var13 = ((int *) var6)[2];
            var10 = var10 + 0x00000004;
            if (((var9 < (var7 + var13))) != 0x00000000)
              continue;
            goto label15;
          }
          goto label62;
        }
      }
      goto label63;
    }
    goto label62;
  }

label63:
  sp = sp + 0x00000020;
  return var30;
}

/**
 * Subroutine at address 0x00000A98
 */
void sub_00A98 ()
{
  var1 = *((int *) 0x00009800);
  var2 = 0x00000000;
  if (!(var1 == 0x00000000))
  {
    while (1) {
      var3 = ((int *) var1)[2];
      var4 = 0x00000001;
      ((int *) var3)[1] = 0x00000000;
      var5 = ((int *) var1)[1];
      var6 = 0x0000000C;
      if (!(((0x00000001 < var5)) == 0x00000000))
      {
        while (1) {
          var7 = var6 + var3;
          var8 = ((int *) var7)[0];
          var4 = var4 + 0x00000001;
          var6 = var6 + 0x0000000C;
          var9 = var2 + var8;
          ((int *) var7)[1] = var9;
          var5 = ((int *) var1)[1];
          ((int *) ((((var9 << 0x00000001) + var9) << 0x00000003) + 0x00009800))[1] = var7;
          if (((var4 < var5)) == 0x00000000)
            break;
          var3 = ((int *) var1)[2];
          continue;
        }
      }
      var1 = ((int *) var1)[16];
      var2 = (var2 + var5) + 0xFFFFFFFF;
      if (var1 != 0x00000000)
        continue;
      break;
    }
  }
  return;
}

/**
 * Subroutine at address 0x00000B24
 */
int sub_00B24 (int arg1)
{
  sp = sp + 0xFFFFFFC0;
  ((int *) sp)[12] = s0;
  ((int *) sp)[13] = ra;
  var1 = sp;
  var4 = sub_00BC0 (arg1, var1);
  var5 = sp;
  var6 = 0xFFFFFFFF;
  if (!(var4 < 0))
  {
    var9 = sub_00F74 (0x00000001, var5);
    *((int *) 0x00009908) = var9;
    if (var9 == 0x00000000)
    {
      var22 = *((int *) 0x00009978);
      ThreadManForKernel_ED1410E0 (var22);
      var10 = *((int *) 0x000098FC);
    }
    else
    {
      var10 = *((int *) 0x000098FC);
    }
    var11 = sp;
    if (var10 != 0x00000000)
    {
      var15 = sub_00F74 (0x00000002, var11);
      *((int *) 0x00009900) = var15;
      if (var15 != 0x00000000)
      {

      label21:
        var6 = 0x00000000;
      }
      else
      {
        var16 = *((int *) 0x0000997C);
        ThreadManForKernel_ED1410E0 (var16);
        var19 = *((int *) 0x00009978);
        ThreadManForKernel_ED1410E0 (var19);
        var6 = 0xFFFFFFFF;
      }
    }
    else
    goto label21;
  }
  ra = ((int *) sp)[13];
  var12 = ((int *) sp)[12];
  sp = sp + 0x00000040;
  return var6;
}

/**
 * Subroutine at address 0x00000BC0
 */
int sub_00BC0 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFC0;
  ((int *) sp)[12] = fp;
  var1 = 0x00000000;
  ((int *) sp)[10] = s6;
  var2 = 0x00000002;
  ((int *) sp)[9] = s5;
  var3 = 0x00000000;
  ((int *) sp)[8] = s4;
  var4 = 0x00000000;
  ((int *) sp)[7] = s3;
  var5 = 0x00000000;
  ((int *) sp)[6] = s2;
  var6 = arg2;
  ((int *) sp)[13] = ra;
  ((int *) sp)[11] = s7;
  ((int *) sp)[5] = s1;
  ((int *) sp)[4] = s0;
  var7 = *((int *) 0x00009800);
  ((int *) sp)[1] = arg1;
  ((int *) arg2)[8] = 0x00000000;
  if (var7 == 0x00000000)
  {

  label19:
    var2 = 0x00000001;
  }
  else
  {
    var8 = arg2;
    while (1) {
      var9 = ((int *) var7)[4];
      if (var9 == 0x00000000)
      {
        var2 = 0x00000001;
      }
      else
      {
        var10 = ((int *) var7)[5];
        if (var10 == 0x00000000)
        {
          var2 = 0x00000001;
        }
      }
      var11 = ((int *) var7)[6];
      if (var1 != 0x00000000)
      {
        var95 = ((unsigned char *) var11)[7];
        var96 = ((unsigned short *) var11)[1];
        var5 = (((var95 < var5))) ? var95 : var5;
        var4 = MIN (var4, var96);
      }
      else
      {
        var4 = ((unsigned short *) var11)[1];
        var5 = ((unsigned char *) var11)[7];
      }
      var12 = ((unsigned char *) var11)[16];
      var13 = ((int *) var7)[8];
      var3 = !((var12 ^ 0x00000003)) ? 0x00000003 : var3;
      ((int *) var8)[0] = 0x00000000;
      var14 = var1 << 0x00000002;
      if (var13 == 0x00000000)
      {

      label16:
        var16 = var14 + var6;
      }
      else
      {
        var15 = ((unsigned char *) var13)[0];
        var16 = var14 + var6;
        if (!(var15 == 0x00000000))
        {
          var17 = var8;
          var18 = ((int *) var17)[0];
          while (1) {
            var13 = var13 + 0x00000040;
            ((int *) var17)[0] = (var18 + 0x00000001);
            var19 = ((unsigned char *) var13)[0];
            if (!(var19 != 0x00000000))
              break;
            var18 = ((int *) var17)[0];
            continue;
          }
          goto label16;
        }
      }
      var20 = ((int *) var16)[0];
      var21 = ((int *) var6)[8];
      var7 = ((int *) var7)[16];
      var1 = var1 + 0x00000001;
      ((int *) var6)[8] = (var21 + var20);
      var8 = var8 + 0x00000004;
      if (var7 != 0x00000000)
        continue;
      break;
    }
    if (!(((var4 < 0x00000200)) == 0x00000000))
      goto label19;
  }
  var22 = 0x00000028;
  if (!(var2 == 0x00000002))
  {
    *((int *) 0x00009900) = 0x00000000;
    var22 = 0x00000014;
    *((int *) 0x000098FC) = 0x00000000;
  }
  var23 = ((int *) var6)[8];
  var24 = var22 + 0x000000C0;
  if (!(var23 == 0x00000000))
  {
    var24 = (var24 + (var23 << 0x00000006)) + 0x00000040;
  }
  var27 = ThreadManForKernel_C07BB470 ("SceUsbDevDesc", 0x00000001, 0x00000100, var24, 0x00000001, 0x00000000);
  *((int *) 0x00009978) = var27;
  var28 = 0xFFFFFFFF;
  if (!(var27 < 0))
  {
    var29 = sp;
    var32 = ThreadManForKernel_623AE665 (var27, var29);
    var33 = *((int *) 0x00009800);
    if (var32 < 0)
    {
      var92 = *((int *) 0x00009978);
      ThreadManForKernel_ED1410E0 (var92);
      var28 = 0xFFFFFFFF;
    }
    else
    {
      var34 = ((int *) sp)[0];
      *((int *) 0x00009904) = var34;
      var35 = ((int *) var33)[6];
      ((int *) sp)[0] = (var34 + 0x00000014);
      SysMemForKernel_181065AB (var34, var35, 0x00000014);
      var38 = *((int *) 0x00009904);
      ((char *) var38)[7] = var5;
      ((short *) var38)[1] = var4;
      if (var2 == 0x00000002)
      {
        var82 = ((int *) sp)[0];
        var83 = *((int *) 0x00009800);
        *((int *) 0x000098FC) = var82;
        var84 = ((int *) var83)[4];
        ((int *) sp)[0] = (var82 + 0x00000014);
        SysMemForKernel_181065AB (var82, var84, 0x00000014);
        var87 = ((int *) var83)[16];
        var39 = ((int *) sp)[0];
        if (!(var87 == 0x00000000))
        {
          var88 = *((int *) 0x000098FC);
          var89 = ((int *) var87)[4];
          while (1) {
            var90 = ((unsigned short *) var88)[1];
            var91 = ((unsigned short *) var89)[1];
            if ((((var91 & 0x0000FFFF) < var90)) != 0x00000000)
            {
              ((short *) var88)[1] = var91;
            }
            var87 = ((int *) var87)[16];
            if (!(var87 != 0x00000000))
              break;
            var89 = ((int *) var87)[4];
            continue;
          }
          var39 = ((int *) sp)[0];
        }
      }
      else
      {
        var39 = ((int *) sp)[0];
      }
      *((int *) 0x00009924) = var39;
      var40 = 0x00000001;
      var41 = 0x00009804;
      while (1) {
        var42 = ((int *) var41)[72];
        var40 = var40 + 0xFFFFFFFF;
        ((int *) var41)[73] = (var42 + 0x00000040);
        var41 = var41 + 0x00000004;
        if (var40 >= 0)
          continue;
        break;
      }
      var43 = ((int *) sp)[1];
      ((int *) sp)[0] = (var39 + 0x000000C0);
      sub_01544 (var43);
      sub_01728 (var3);
      if (var2 == 0x00000002)
      {
        var71 = *((int *) 0x00009904);
        var72 = *((int *) 0x000098FC);
        var73 = ((unsigned char *) var71)[14];
        var74 = ((unsigned short *) var71)[4];
        var75 = ((unsigned short *) var71)[5];
        ((char *) var72)[14] = var73;
        var76 = *((int *) 0x00009904);
        var77 = *((int *) 0x000098FC);
        ((short *) var72)[4] = var74;
        var78 = ((unsigned char *) var76)[15];
        ((short *) var72)[5] = var75;
        ((char *) var77)[15] = var78;
        var79 = *((int *) 0x00009904);
        var80 = *((int *) 0x000098FC);
        var81 = ((unsigned char *) var79)[16];
        ((char *) var80)[16] = var81;
      }
      var48 = ((int *) var6)[8];
      if (var48 == 0x00000000)
      {
        *((int *) 0x0000990C) = 0x00000000;
      }
      else
      {
        var49 = ((int *) sp)[0];
        var50 = *((int *) 0x00009800);
        *((int *) 0x0000990C) = var49;
        var51 = var49;
        if (!(var50 == 0x00000000))
        {
          while (1) {
            var52 = ((int *) var6)[0];
            if (var52 != 0x00000000)
            {
              var67 = ((int *) var50)[8];
              SysMemForKernel_181065AB (var51, var67, (var52 << 0x00000006));
              var70 = ((int *) var6)[0];
              var51 = var51 + (var70 << 0x00000006);
            }
            var50 = ((int *) var50)[16];
            var6 = var6 + 0x00000004;
            if (var50 != 0x00000000)
              continue;
            break;
          }
        }
        ((char *) var51)[0] = 0x00000000;
      }
      var53 = *((int *) 0x00009930);
      if (var53 != 0x00000000)
      {

      label68:
        *((int *) 0x00009920) = 0x0000999C;
      }
      else
      {
        var54 = *((int *) 0x0000990C);
        if (var54 != 0x00000000)
          goto label68;
        *((int *) 0x00009920) = 0x00000000;
      }
      var55 = *((int *) 0x00009904);
      UtilsForKernel_3EE30821 (var55, var24);
      var28 = 0x00000000;
    }
  }
  ra = ((int *) sp)[13];
  var58 = ((int *) sp)[12];
  var59 = ((int *) sp)[11];
  var60 = ((int *) sp)[10];
  var61 = ((int *) sp)[9];
  var62 = ((int *) sp)[8];
  var63 = ((int *) sp)[7];
  var64 = ((int *) sp)[6];
  var65 = ((int *) sp)[5];
  var66 = ((int *) sp)[4];
  sp = sp + 0x00000040;
  return var28;
}

/**
 * Subroutine at address 0x00000F74
 */
int sub_00F74 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFF10;
  ((int *) sp)[54] = s6;
  var1 = 0x00000000;
  ((int *) sp)[53] = s5;
  ((int *) sp)[52] = s4;
  var2 = 0x00000000;
  ((int *) sp)[57] = ra;
  ((int *) sp)[56] = fp;
  ((int *) sp)[55] = s7;
  ((int *) sp)[51] = s3;
  ((int *) sp)[50] = s2;
  ((int *) sp)[49] = s1;
  ((int *) sp)[48] = s0;
  var3 = *((int *) 0x00009800);
  ((int *) sp)[37] = arg1;
  ((int *) sp)[41] = var3;
  ((int *) sp)[38] = arg2;
  ((int *) sp)[36] = 0x00000000;
  ((int *) sp)[8] = 0x00000000;
  ((int *) sp)[20] = 0x00000000;
  ((int *) sp)[32] = 0x00000000;
  if (!(var3 == 0x00000000))
  {
    var4 = sp;
    while (1) {
      var5 = ((int *) sp)[37];
      var6 = ((int *) sp)[41];
      if (var5 == 0x00000001)
      {
        var168 = ((int *) sp)[41];
        var169 = ((int *) var168)[7];
        ((int *) sp)[40] = var169;
      }
      else
      {
        var7 = ((int *) var6)[5];
        ((int *) sp)[40] = var7;
      }
      var8 = ((int *) sp)[40];
      var9 = ((int *) var8)[0];
      var10 = ((int *) var8)[1];
      var11 = ((unsigned char *) var9)[4];
      var12 = ((unsigned short *) var9)[1];
      ((int *) var4)[12] = 0x00000000;
      var2 = var2 + var12;
      ((int *) var4)[0] = var11;
      if (!(var11 == 0x00000000))
      {
        var13 = var11;
        var14 = var4;
        while (1) {
          var15 = ((int *) var10)[2];
          var16 = ((int *) var14)[12];
          var13 = var13 + 0xFFFFFFFF;
          var10 = var10 + 0x0000000C;
          ((int *) var14)[12] = (var16 + var15);
          if (var13 != 0x00000000)
            continue;
          break;
        }
      }
      var17 = ((int *) sp)[41];
      var18 = (var1 << 0x00000002) + sp;
      var19 = ((int *) sp)[41];
      var20 = ((int *) var17)[1];
      var21 = ((int *) var18)[12];
      var22 = ((int *) var19)[16];
      var23 = var20 + 0xFFFFFFFF;
      ((int *) var18)[24] = var23;
      var1 = var1 + 0x00000001;
      var4 = var4 + 0x00000004;
      ((int *) sp)[41] = var22;
      var24 = ((int *) var18)[0];
      var25 = ((int *) sp)[8];
      var26 = ((int *) sp)[20];
      var27 = ((int *) sp)[32];
      var28 = ((int *) sp)[41];
      ((int *) sp)[8] = (var25 + var24);
      ((int *) sp)[20] = (var26 + var21);
      ((int *) sp)[32] = (var27 + var23);
      if (var28 != 0x00000000)
        continue;
      break;
    }
  }
  var29 = ((int *) sp)[8];
  var30 = ((int *) sp)[20];
  var31 = ((int *) sp)[32];
  var32 = var2 - ((var1 << 0x00000003) + var1);
  var33 = ((int *) sp)[37];
  var34 = 0x0000997C;
  if (!(var33 == 0x00000001))
  {
    var34 = 0x00009980;
  }
  var37 = ThreadManForKernel_C07BB470 ("SceUsbConfig", 0x00000001, 0x00000100, (((((var32 + 0x00000028) + (((var29 << 0x00000001) + var29) << 0x00000002)) + ((var30 << 0x00000004) - var30)) + ((var31 << 0x00000003) + var31)) + 0x00000028), 0x00000001, 0x00000000);
  ((int *) var34)[0] = var37;
  var38 = 0x00000000;
  if (!(var37 < 0))
  {
    var39 = sp + 0x00000090;
    var42 = ThreadManForKernel_623AE665 (var37, var39);
    var43 = ((int *) sp)[36];
    if (var42 < 0)
    {
      var165 = ((int *) var34)[0];
      ThreadManForKernel_ED1410E0 (var165);
      var38 = 0x00000000;
    }
    else
    {
      var44 = ((int *) sp)[8];
      var45 = ((int *) sp)[20];
      ((int *) sp)[39] = var43;
      var46 = ((int *) sp)[39];
      var47 = ((int *) sp)[39];
      var48 = var46 + 0x00000028;
      var49 = var48 + (((var44 << 0x00000001) + var44) << 0x00000002);
      var50 = ((int *) sp)[32];
      var51 = (var49 + (((var45 << 0x00000001) + var45) << 0x00000003)) + 0x00000018;
      var52 = var47 + 0x00000010;
      ((int *) var47)[0] = var52;
      var53 = var49;
      var54 = var48;
      ((int *) var47)[1] = var48;
      ((int *) var47)[2] = var49;
      ((int *) sp)[36] = var51;
      if (var50 == 0x00000000)
      {
        var164 = ((int *) sp)[39];
        ((int *) var164)[3] = 0x00000000;
      }
      else
      {
        var55 = ((int *) sp)[39];
        ((int *) sp)[36] = ((var51 + (var50 << 0x00000004)) + 0x00000010);
        ((int *) var55)[3] = var51;
      }
      var56 = ((int *) sp)[39];
      var57 = ((int *) sp)[37];
      var58 = ((int *) var56)[3];
      if (var57 == 0x00000001)
      {
        var163 = *((int *) 0x00009800);
        var60 = ((int *) var163)[7];
      }
      else
      {
        var59 = *((int *) 0x00009800);
        var60 = ((int *) var59)[5];
      }
      var61 = ((int *) var60)[0];
      SysMemForKernel_181065AB (var52, var61, 0x00000018);
      ((char *) var52)[6] = 0x00000000;
      var64 = ((unsigned char *) sp)[32];
      ((short *) var52)[1] = (var32 + 0x00000009);
      ((char *) var52)[4] = var64;
      var65 = *((int *) 0x00009994);
      if (var65 == 0x00000001)
      {
        ((char *) var52)[7] = 0xFFFFFF80;
        ((char *) var52)[8] = 0xFFFFFFFA;
      }
      else
      {
        ((char *) var52)[7] = 0xFFFFFFC0;
        ((char *) var52)[8] = 0x00000001;
      }
      var66 = *((int *) 0x00009800);
      var67 = *((int *) 0x00009930);
      ((int *) var52)[3] = var48;
      var68 = 0x00000000;
      ((int *) sp)[41] = var66;
      ((int *) sp)[42] = 0x00000000;
      ((int *) sp)[43] = 0x00000000;
      ((int *) sp)[44] = var67;
      if (!(var66 == 0x00000000))
      {
        while (1) {
          var69 = ((int *) sp)[37];
          var70 = ((int *) sp)[41];
          if (var69 == 0x00000001)
          {
            var161 = ((int *) sp)[41];
            var162 = ((int *) var161)[7];
            ((int *) sp)[40] = var162;
          }
          else
          {
            var71 = ((int *) var70)[5];
            ((int *) sp)[40] = var71;
          }
          var72 = var68 << 0x00000002;
          var73 = var72 + sp;
          var74 = ((int *) var73)[0];
          var75 = ((int *) sp)[40];
          var76 = ((int *) var75)[1];
          ((int *) sp)[45] = var72;
          SysMemForKernel_181065AB (var54, var76, (((var74 << 0x00000001) + var74) << 0x00000002));
          var79 = ((int *) var73)[12];
          var80 = ((int *) sp)[40];
          var81 = ((int *) var80)[2];
          SysMemForKernel_181065AB (var53, var81, (((var79 << 0x00000001) + var79) << 0x00000003));
          var84 = ((int *) var73)[24];
          var85 = ((int *) sp)[40];
          if (var84 != 0x00000000)
          {
            var158 = ((int *) var85)[3];
            SysMemForKernel_181065AB (var58, var158, (var84 << 0x00000004));
            var86 = ((int *) var73)[0];
          }
          else
          {
            var86 = ((int *) var73)[0];
          }
          var87 = 0x00000000;
          if (!(var86 <= 0))
          {
            ((int *) sp)[46] = var73;
            ((int *) sp)[47] = 0x00000000;
            while (1) {
              var88 = ((int *) sp)[40];
              var89 = ((int *) sp)[47];
              ((int *) var54)[0] = var53;
              var90 = ((int *) var88)[1];
              var91 = ((int *) var54)[2];
              var92 = 0x00000000;
              var93 = ((int *) (var89 + var90))[0];
              if (!(var91 <= 0))
              {
                while (1) {
                  var94 = ((unsigned char *) var53)[2];
                  var95 = ((int *) sp)[42];
                  var96 = ((unsigned char *) var53)[8];
                  ((char *) var53)[2] = (var94 + var95);
                  if (!(var96 == 0x00000000))
                  {
                    var97 = ((int *) sp)[44];
                    ((char *) var53)[8] = (var96 + var97);
                  }
                  var98 = ((int *) var53)[5];
                  if (var98 != 0x00000000)
                  {
                    var152 = ((int *) sp)[36];
                    ((int *) var53)[4] = var152;
                    var153 = ((int *) var93)[4];
                    SysMemForKernel_181065AB (var152, var153, var98);
                    var156 = ((int *) sp)[36];
                    var157 = ((int *) var53)[5];
                    ((int *) sp)[36] = (var156 + var157);
                  }
                  var99 = ((unsigned char *) var53)[4];
                  if (var99 == 0x00000000)
                  {
                    var106 = ((int *) var54)[2];
                  }
                  else
                  {
                    ((int *) var53)[3] = var58;
                    var100 = 0x00000000;
                    var101 = ((int *) var93)[3];
                    if (!(var99 == 0x00000000))
                    {
                      while (1) {
                        var100 = var100 + 0x00000001;
                        if (!(var68 == 0x00000000))
                        {
                          var102 = ((unsigned char *) var58)[2];
                          var103 = ((int *) sp)[43];
                          ((char *) var58)[2] = ((var102 & 0x00000080) | ((var102 & 0x0000000F) + var103));
                        }
                        var104 = ((int *) var58)[3];
                        if (var104 != 0x00000000)
                        {
                          var146 = ((int *) sp)[36];
                          ((int *) var58)[2] = var146;
                          var147 = ((int *) var101)[2];
                          SysMemForKernel_181065AB (var146, var147, var104);
                          var150 = ((int *) sp)[36];
                          var151 = ((int *) var58)[3];
                          ((int *) sp)[36] = (var150 + var151);
                        }
                        var105 = ((unsigned char *) var53)[4];
                        var58 = var58 + 0x00000010;
                        var101 = var101 + 0x00000010;
                        if (((var100 < var105)) != 0x00000000)
                          continue;
                        break;
                      }
                    }
                    var106 = ((int *) var54)[2];
                  }
                  var92 = var92 + 0x00000001;
                  var53 = var53 + 0x00000018;
                  var93 = var93 + 0x00000018;
                  if (((var92 < var106)) != 0x00000000)
                    continue;
                  break;
                }
              }
              var107 = ((int *) sp)[46];
              var108 = ((int *) sp)[47];
              var87 = var87 + 0x00000001;
              var109 = ((int *) var107)[0];
              var54 = var54 + 0x0000000C;
              ((int *) sp)[47] = (var108 + 0x0000000C);
              if (((var87 < var109)) != 0x00000000)
                continue;
              break;
            }
          }
          var110 = ((int *) sp)[41];
          var111 = ((int *) var110)[13];
          if (var111 != 0x00000000)
          {
            var134 = ((int *) sp)[45];
            var135 = ((int *) sp)[37];
            var136 = var134 + sp;
            var137 = ((int *) var136)[0];
            var138 = ((int *) sp)[44];
            var139 = var137 << 0x00000001;
            var140 = var139 + var137;
            var141 = var140 << 0x00000002;
            var144 var145 = (*var111) (var135, var138, (var54 - var141), var111, var141, var140, var139, var137);
            var112 = ((int *) sp)[41];
          }
          else
          {
            var112 = ((int *) sp)[41];
          }
          var113 = ((int *) sp)[45];
          var114 = ((int *) sp)[38];
          var115 = ((int *) var112)[16];
          var116 = var113 + sp;
          ((int *) sp)[41] = var115;
          var68 = var68 + 0x00000001;
          var117 = ((int *) sp)[43];
          var118 = ((int *) sp)[42];
          var119 = ((int *) sp)[44];
          var120 = ((int *) var116)[24];
          var121 = ((int *) (var113 + var114))[0];
          var122 = ((int *) var116)[0];
          var123 = ((int *) sp)[41];
          ((int *) sp)[43] = (var117 + var120);
          ((int *) sp)[42] = (var118 + var122);
          ((int *) sp)[44] = (var119 + var121);
          if (var123 != 0x00000000)
            continue;
          break;
        }
      }
      ((char *) var53)[0] = 0x00000000;
      var124 = ((int *) sp)[32];
      if (var124 != 0x00000000)
      {
        ((char *) var58)[0] = 0x00000000;
      }
      var38 = ((int *) sp)[39];
    }
  }
  ra = ((int *) sp)[57];
  var125 = ((int *) sp)[56];
  var126 = ((int *) sp)[55];
  var127 = ((int *) sp)[54];
  var128 = ((int *) sp)[53];
  var129 = ((int *) sp)[52];
  var130 = ((int *) sp)[51];
  var131 = ((int *) sp)[50];
  var132 = ((int *) sp)[49];
  var133 = ((int *) sp)[48];
  sp = sp + 0x000000F0;
  return var38;
}

/**
 * Subroutine at address 0x00001544
 */
void sub_01544 (int arg1)
{
  sp = sp + 0xFFFFFFC0;
  ((int *) sp)[10] = s6;
  ((int *) sp)[9] = s5;
  ((int *) sp)[8] = s4;
  var1 = arg1;
  ((int *) sp)[7] = s3;
  var2 = 0x00000041;
  ((int *) sp)[4] = s0;
  ((int *) sp)[12] = ra;
  ((int *) sp)[11] = s7;
  ((int *) sp)[6] = s2;
  ((int *) sp)[5] = s1;
  var3 = *((int *) 0x00009904);
  ((char *) var3)[14] = 0x00000000;
  var4 = *((int *) 0x00009904);
  ((short *) var3)[4] = 0x0000054C;
  ((char *) var4)[15] = 0x00000000;
  ((short *) var3)[5] = var1;
  *((int *) 0x00009930) = 0x00000000;
  var7 = sceIdStorage_driver_EB830733 ();
  var8 = sp;
  var9 = var7;
  var12 = sceIdStorage_driver_6FE062D1 (0x00000041, 0x00000000, var8, 0x00000004);
  var13 = ((unsigned short *) sp)[0];
  if (var12 < 0)
  {

  label34:
    ra = ((int *) sp)[12];
  }
  else
  {
    var14 = *((int *) 0x00009904);
    var15 = *((int *) 0x00009924);
    ((short *) var14)[4] = var13;
    var18 = sceIdStorage_driver_6FE062D1 (0x00000041, 0x00000004, var15, 0x00000040);
    if (var18 < 0)
      goto label34;
    var19 = *((int *) 0x00009930);
    var20 = *((int *) 0x00009904);
    var21 = var19 + 0x00000001;
    *((int *) 0x00009930) = var21;
    var22 = sp + 0x00000004;
    ((char *) var20)[14] = var21;
    var25 = sceIdStorage_driver_6FE062D1 (0x00000041, 0x00000044, var22, 0x00000004);
    var26 = ((int *) sp)[1];
    if (var25 < 0)
      goto label34;
    var27 = 0x00000048;
    var28 = 0x00000000;
    if (var26 <= 0)
      goto label34;
    var29 = var9 - 0x00000048;
    while (1) {
      var30 = sp + 0x00000008;
      var31 = !(((var29 < 0x00000045))) ? 0x00000044 : var29;
      var34 = sceIdStorage_driver_6FE062D1 (var2, var27, var30, 0x00000004);
      var28 = var28 + 0x00000001;
      if (var34 < 0)
        break;
      var35 = ((int *) sp)[2];
      if (var35 == var1)
      {
        var45 = *((int *) 0x00009928);
        var48 = sceIdStorage_driver_6FE062D1 (var2, (var27 + 0x00000004), var45, (var31 + 0xFFFFFFFC));
        if (var48 < 0)
          goto label34;
        if (((var31 < 0x00000044)) == 0x00000000)
        {
          var54 = *((int *) 0x00009930);

        label30:
          var55 = *((int *) 0x00009904);
          var56 = var54 + 0x00000001;
          *((int *) 0x00009930) = var56;
          ((char *) var55)[15] = var56;
          goto label34;
        }
        else
        {
          var49 = (var2 + 0x00000001) & 0x0000FFFF;
          ra = ((int *) sp)[12];
          if (!(((var49 < 0x00000043)) == 0x00000000))
          {
            var50 = *((int *) 0x00009928);
            var53 = sceIdStorage_driver_6FE062D1 (var49, 0x00000000, (var50 + var31), (0x00000044 - var31));
            ra = ((int *) sp)[12];
            if (!(var53 < 0))
            {
              var54 = *((int *) 0x00009930);
              goto label30;
            }
          }
        }
      }
      else
      {
        var27 = var27 + var31;
        if (((var31 < 0x00000044)) == 0x00000000)
        {

        label33:
          var36 = ((int *) sp)[1];
          var29 = var9 - var27;
          if (((var28 < var36)) != 0x00000000)
            continue;
          break;
        }
        else
        {
          var2 = (var2 + 0x00000001) & 0x0000FFFF;
          var27 = 0x00000044 - var31;
          if (((var2 < 0x00000043)) == 0x00000000)
            break;
          goto label33;
        }
      }
      goto label35;
    }
    goto label34;
  }

label35:
  var37 = ((int *) sp)[11];
  var38 = ((int *) sp)[10];
  var39 = ((int *) sp)[9];
  var40 = ((int *) sp)[8];
  var41 = ((int *) sp)[7];
  var42 = ((int *) sp)[6];
  var43 = ((int *) sp)[5];
  var44 = ((int *) sp)[4];
  sp = sp + 0x00000040;
  return;
}

/**
 * Subroutine at address 0x00001728
 */
void sub_01728 (int arg1)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[4] = ra;
  if (arg1 != 0x00000000)
  {
    var2 = sp;
    var5 = sceOpenPSID_driver_C69BEBCE (var2);
    if (var5 < 0)
    {
      ((int *) sp)[0] = 0x00000000;
      ((int *) sp)[1] = 0x00000000;
      ((int *) sp)[2] = 0x00000000;
      ((int *) sp)[3] = 0x00000000;
    }
    var6 = *((int *) 0x00009930);
    var7 = 0x00000000;
    var8 = ((int *) ((var6 << 0x00000002) + 0x00009800))[73];
    var9 = var8 + 0x00000002;
    while (1) {
      var10 = sp + var7;
      var11 = ((unsigned char *) var10)[0];
      var12 = var11 & 0x0000000F;
      ((short *) var9)[0] = var12;
      if (((var12 < 0x0000000A)) == 0x00000000)
      {
        ((short *) var9)[0] = (var12 + 0x00000037);
      }
      else
      {
        ((short *) var9)[0] = (var12 + 0x00000030);
      }
      var7 = var7 + 0x00000001;
      var9 = var9 + 0x00000002;
      if (((var7 < 0x00000010)) != 0x00000000)
        continue;
      break;
    }
    ((char *) var8)[1] = 0x00000003;
    ((char *) var8)[0] = 0x00000022;
    var13 = *((int *) 0x00009930);
    var14 = *((int *) 0x00009904);
    var15 = var13 + 0x00000001;
    *((int *) 0x00009930) = var15;
    ((char *) var14)[16] = var15;
  }
  else
  {
    var1 = *((int *) 0x00009904);
    ((char *) var1)[16] = 0x00000000;
  }
  ra = ((int *) sp)[4];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x000017F4
 */
int sub_017F4 ()
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[4] = s0;
  ((int *) sp)[5] = s1;
  ((int *) sp)[6] = ra;
  var1 = *((int *) 0x00009908);
  var2 = *((int *) 0x00009900);
  var3 = ((int *) var1)[0];
  var4 = ((unsigned short *) var3)[1];
  var5 = ((var4 + 0x0000003F) & 0xFFFFFFC0) | (0x00000000 & 0x0000003F);
  var6 = var5 + 0x0000000C;
  if (!(var2 == 0x00000000))
  {
    var7 = ((int *) var2)[0];
    var8 = ((unsigned short *) var7)[1];
    var6 = (var5 + 0x00000018) + (((var8 + 0x0000003F) & 0xFFFFFFC0) | (0x00000000 & 0x0000003F));
  }
  var11 = ThreadManForKernel_C07BB470 ("SceUsbGetDescData", 0x00000001, 0x00000100, var6, 0x00000001, 0x00000000);
  *((int *) 0x00009984) = var11;
  var12 = 0xFFFFFFFF;
  if (!(var11 < 0))
  {
    var13 = sp;
    var16 = ThreadManForKernel_623AE665 (var11, var13);
    var17 = ((int *) sp)[0];
    if (var16 < 0)
    {
      var52 = *((int *) 0x00009984);
      ThreadManForKernel_ED1410E0 (var52);
      var12 = 0xFFFFFFFF;
    }
    else
    {
      var18 = *((int *) 0x00009908);
      var19 = *((int *) 0x00009900);
      var20 = ((int *) var18)[0];
      *((int *) 0x0000991C) = var17;
      var21 = ((unsigned short *) var20)[1];
      var22 = var17 + (((var21 + 0x0000003F) & 0xFFFFFFC0) | (0x00000000 & 0x0000003F));
      ((int *) sp)[0] = var22;
      if (!(var19 == 0x00000000))
      {
        var23 = ((int *) var19)[0];
        *((int *) 0x00009918) = var22;
        var24 = ((unsigned short *) var23)[1];
        ((int *) sp)[0] = (var22 + (((var24 + 0x0000003F) & 0xFFFFFFC0) | (0x00000000 & 0x0000003F)));
      }
      var25 = ((int *) sp)[0];
      var26 = var25 + 0x0000000C;
      *((int *) 0x00009914) = var25;
      ((int *) sp)[0] = var26;
      if (!(var19 == 0x00000000))
      {
        *((int *) 0x00009910) = var26;
        ((int *) sp)[0] = (var25 + 0x00000018);
      }
      var27 = *((int *) 0x00009904);
      var28 = *((int *) 0x00009914);
      sub_01968 (var27, var28);
      var31 = *((int *) 0x00009908);
      var32 = *((int *) 0x0000991C);
      var33 = ((int *) var31)[0];
      sub_019C0 (var33, var32);
      var36 = *((int *) 0x00009900);
      if (var36 != 0x00000000)
      {
        var42 = *((int *) 0x000098FC);
        var43 = *((int *) 0x00009910);
        sub_01968 (var42, var43);
        var46 = *((int *) 0x00009900);
        var47 = *((int *) 0x00009918);
        var48 = ((int *) var46)[0];
        sub_019C0 (var48, var47);
        var51 = *((int *) 0x0000991C);
      }
      else
      {
        var37 = *((int *) 0x0000991C);
      }
      UtilsForKernel_3EE30821 (var37, var6);
      var12 = 0x00000000;
    }
  }
  ra = ((int *) sp)[6];
  var40 = ((int *) sp)[5];
  var41 = ((int *) sp)[4];
  sp = sp + 0x00000020;
  return var12;
}

/**
 * Subroutine at address 0x00001968
 */
void sub_01968 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var1 = arg2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[2] = ra;
  SysMemForKernel_181065AB (var1, arg1, 0x00000008);
  ((char *) var1)[0] = 0x0000000A;
  ((char *) var1)[1] = 0x00000006;
  var4 = ((unsigned char *) arg1)[17];
  ra = ((int *) sp)[2];
  ((char *) var1)[9] = 0x00000000;
  ((char *) var1)[8] = var4;
  var5 = ((int *) sp)[1];
  var6 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000019C0
 */
void sub_019C0 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFD0;
  ((int *) sp)[7] = s7;
  var1 = arg1;
  ((int *) sp)[0] = s0;
  ((int *) sp)[6] = s6;
  var2 = 0x00000000;
  ((int *) sp)[5] = s5;
  ((int *) sp)[1] = s1;
  var3 = arg2 + 0x00000009;
  ((int *) sp)[8] = ra;
  ((int *) sp)[4] = s4;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  SysMemForKernel_181065AB (arg2, var1, 0x00000009);
  var6 = ((unsigned char *) var1)[4];
  var7 = ((int *) var1)[3];
  if (!(var6 == 0x00000000))
  {
    while (1) {
      var8 = ((int *) var7)[2];
      var9 = ((int *) var7)[0];
      var10 = 0x00000000;
      if (!(var8 <= 0))
      {
        while (1) {
          SysMemForKernel_181065AB (var3, var9, 0x00000009);
          var13 = ((int *) var9)[5];
          var3 = var3 + 0x00000009;
          if (var13 != 0x00000000)
          {
            var34 = ((int *) var9)[4];
            SysMemForKernel_181065AB (var3, var34, var13);
            var37 = ((int *) var9)[5];
            var3 = var3 + var37;
          }
          var14 = ((unsigned char *) var9)[4];
          var15 = ((int *) var9)[3];
          var16 = 0x00000000;
          if (!(var14 == 0x00000000))
          {
            while (1) {
              SysMemForKernel_181065AB (var3, var15, 0x00000007);
              var19 = ((int *) var15)[3];
              var3 = var3 + 0x00000007;
              var16 = var16 + 0x00000001;
              if (var19 != 0x00000000)
              {
                var30 = ((int *) var15)[2];
                SysMemForKernel_181065AB (var3, var30, var19);
                var33 = ((int *) var15)[3];
                var3 = var3 + var33;
              }
              var20 = ((unsigned char *) var9)[4];
              var15 = var15 + 0x00000010;
              if (((var16 < var20)) != 0x00000000)
                continue;
              break;
            }
          }
          var21 = ((int *) var7)[2];
          var10 = var10 + 0x00000001;
          var9 = var9 + 0x00000018;
          if (((var10 < var21)) != 0x00000000)
            continue;
          break;
        }
        var6 = ((unsigned char *) var1)[4];
      }
      var2 = var2 + 0x00000001;
      var7 = var7 + 0x0000000C;
      if (((var2 < (var6 & 0x000000FF))) != 0x00000000)
        continue;
      break;
    }
  }
  ra = ((int *) sp)[8];
  var22 = ((int *) sp)[7];
  var23 = ((int *) sp)[6];
  var24 = ((int *) sp)[5];
  var25 = ((int *) sp)[4];
  var26 = ((int *) sp)[3];
  var27 = ((int *) sp)[2];
  var28 = ((int *) sp)[1];
  var29 = ((int *) sp)[0];
  sp = sp + 0x00000030;
  return;
}

/**
 * Subroutine at address 0x00001B0C
 */
int sub_01B0C ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[1] = ra;
  var1 = *((unsigned char *) 0x00009934);
  var2 = var1 & 0x00000060;
  if (var2 == 0x00000020)
  {

  label7:
    var11 = sub_01B90 ();
    if (var11 >= 0)
    {
      var4 = 0x00000000;
    }
    else
    {
      var3 = 0xFFFFFFFF;

    label17:
      var4 = var3;
    }
  }
  else
  {
    if (((var2 < 0x00000021)) == 0x00000000)
    {
      if (!(var2 != 0x00000040))
        goto label7;
      var3 = 0xFFFFFFFF;
      goto label17;
    }
    else
    {
      if (var2 == 0x00000000)
      {
        var8 = sub_03950 (0x00009934);
        var3 = var8;
      }
      else
      {
        var3 = 0xFFFFFFFF;
      }
      goto label17;
    }
  }
  ra = ((int *) sp)[1];
  var5 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return var4;
}

/**
 * Subroutine at address 0x00001B90
 */
int sub_01B90 ()
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[3] = s3;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  ((int *) sp)[5] = ra;
  ((int *) sp)[4] = s4;
  ((int *) sp)[2] = s2;
  var1 = *((unsigned char *) 0x00009934);
  var2 = *((int *) 0x00009800);
  var3 = var1 & 0x0000001F;
  var4 = 0xFFFFFFFF;
  if (var3 == 0x00000001)
  {
    var38 = *((unsigned char *) 0x00009938);
    if (var2 == 0x00000000)
    {

    label68:
      var6 = var4;
    }
    else
    {
      var39 = ((int *) var2)[3];
      while (1) {
        var40 = var3;
        var41 = ((int *) var39)[2];
        var42 = ((int *) var39)[1];
        var43 = var42 + var41;
        var44 = (var38 < var43);
        if (var44 != 0x00000000)
          break;
        var45 = ((int *) var2)[9];
        if (var45 != 0x00000000)
        {
          var48 var49 = (*var45) (var40, 0xFFFFFFFF, 0x00009934, arg4, var44, var43, var41, arg8);
          var2 = ((int *) var2)[16];
        }
        else
        {
          var2 = ((int *) var2)[16];
        }
        if (var2 != 0x00000000)
        {
          var39 = ((int *) var2)[3];
          continue;
        }
        else
        {
          var6 = 0xFFFFFFFF;
        }
        goto label69;
      }
      var50 = ((int *) var2)[9];
      if (var50 != 0x00000000)
      {
        var59 var60 = (*var50) (var40, (var38 - var42), 0x00009934, var50, var44, var43, var41, arg8);
        var4 = var59;
      }
      var51 = ((int *) var2)[16];
      if (var51 == 0x00000000)
        goto label68;
      var52 = ((int *) var51)[9];
      while (1) {
        if (var52 != 0x00000000)
        {
          var55 var56 = (*var52) (var3, 0xFFFFFFFF, 0x00009934, var50, var44, var43, var41, arg8);
          var51 = ((int *) var51)[16];
        }
        else
        {
          var51 = ((int *) var51)[16];
        }
        if (!(var51 != 0x00000000))
          break;
        var52 = ((int *) var51)[9];
        continue;
      }
      var6 = var4;
    }
  }
  else
  {
    if (((var3 < 0x00000002)) != 0x00000000)
    {

    label60:
      if (!(var2 == 0x00000000))
      {
        var5 = ((int *) var2)[9];
        while (1) {
          if (var5 != 0x00000000)
          {
            var14 var15 = (*var5) (var3, 0x00000000, 0x00009934, 0x00000002, arg5, arg6, arg7, arg8);
            var4 = !(((var14 < 0x00000000))) ? var14 : var4;
          }
          var2 = ((int *) var2)[16];
          if (!(var2 != 0x00000000))
            break;
          var5 = ((int *) var2)[9];
          continue;
        }
      }
      goto label68;
    }
    else
    {
      if (!(var3 == 0x00000002))
        goto label60;
      var16 = *((unsigned short *) 0x00009938);
      if (var2 == 0x00000000)
        goto label68;
      var17 = ((int *) var2)[1];
      while (1) {
        var18 = ((int *) var2)[2];
        var19 = 0x00000000;
        if (var17 <= 0)
        {

        label51:
          var21 = ((int *) var2)[9];
          if (var21 != 0x00000000)
          {
            var24 var25 = (*var21) (var3, 0xFFFFFFFF, 0x00009934, 0x00000002, arg5, arg6, arg7, var16);
            var2 = ((int *) var2)[16];
          }
          else
          {
            var2 = ((int *) var2)[16];
          }
          if (var2 != 0x00000000)
          {
            var17 = ((int *) var2)[1];
            continue;
          }
          else
          {
            var6 = 0xFFFFFFFF;
          }
        }
        else
        {
          while (1) {
            var20 = ((int *) var18)[1];
            var19 = var19 + 0x00000001;
            if (var20 == (var16 & 0x0000000F))
              break;
            var18 = var18 + 0x0000000C;
            if (((var19 < var17)) != 0x00000000)
              continue;
            break;
          }
          goto label51;
        }
        goto label69;
      }
      var26 = ((int *) var2)[9];
      if (var26 != 0x00000000)
      {
        var33 = ((int *) var18)[0];
        var36 var37 = (*var26) (var3, var33, 0x00009934, 0x00000002, arg5, arg6, arg7, var16);
        var4 = var36;
      }
      var27 = ((int *) var2)[16];
      if (var27 == 0x00000000)
        goto label68;
      var28 = ((int *) var27)[9];
      while (1) {
        if (var28 != 0x00000000)
        {
          var31 var32 = (*var28) (var3, 0xFFFFFFFF, 0x00009934, 0x00000002, arg5, arg6, arg7, var16);
          var27 = ((int *) var27)[16];
        }
        else
        {
          var27 = ((int *) var27)[16];
        }
        if (!(var27 != 0x00000000))
          break;
        var28 = ((int *) var27)[9];
        continue;
      }
      var6 = var4;
    }
  }

label69:
  ra = ((int *) sp)[5];
  var7 = ((int *) sp)[4];
  var8 = ((int *) sp)[3];
  var9 = ((int *) sp)[2];
  var10 = ((int *) sp)[1];
  var11 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return var6;
}

/**
 * Subroutine at address 0x00001DD0
 */
void sub_01DD0 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[3] = ra;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  var1 = *((int *) 0x000098F0);
  var2 = *((int *) 0x00009800);
  if (var1 == 0x00000002)
  {
    var6 = *((unsigned char *) 0x00009934);
    if (var2 == 0x00000000)
    {

    label13:
      ra = ((int *) sp)[3];
    }
    else
    {
      var7 = ((int *) var2)[9];
      while (1) {
        if (var7 != 0x00000000)
        {
          var10 var11 = (*var7) ((var6 & 0x0000001F), 0xFFFFFFFF, 0x00009934, arg4, arg5, arg6, arg7, arg8);
          var2 = ((int *) var2)[16];
        }
        else
        {
          var2 = ((int *) var2)[16];
        }
        if (!(var2 != 0x00000000))
          break;
        var7 = ((int *) var2)[9];
        continue;
      }
      ra = ((int *) sp)[3];
    }
  }
  else
  goto label13;
  var3 = ((int *) sp)[2];
  var4 = ((int *) sp)[1];
  var5 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00001E5C
 */
int sub_01E5C (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFD0;
  ((int *) sp)[8] = fp;
  ((int *) sp)[7] = s7;
  ((int *) sp)[6] = s6;
  var1 = 0x00000000;
  ((int *) sp)[5] = s5;
  var2 = arg2;
  ((int *) sp)[9] = ra;
  ((int *) sp)[4] = s4;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var3 = ((unsigned char *) arg3)[4];
  var4 = ((int *) arg3)[3];
  if (var3 == 0x00000000)
  {

  label33:
    var8 = 0xFFFFFFFF;
  }
  else
  {
    while (1) {
      var5 = ((int *) var4)[0];
      var6 = ((unsigned char *) var5)[2];
      var7 = var5;
      if (var6 == arg1)
      {
        var18 = 0x00000000;
        if (var2 < 0)
        {
          var19 = ((int *) var4)[2];
          var2 = 0x00000000;
        }
        else
        {
          var19 = ((int *) var4)[2];
          if (!(var19 <= 0))
          {
            var20 = ((int *) var4)[1];
            while (1) {
              var21 = ((unsigned char *) var5)[3];
              var18 = var18 + 0x00000001;
              if (var21 == var20)
              {
                var31 = ((unsigned char *) var5)[4];
                var32 = ((int *) var5)[3];
                var33 = 0x00000000;
                if (!(var31 == 0x00000000))
                {
                  var34 = ((unsigned char *) var32)[2];
                  while (1) {
                    var33 = var33 + 0x00000001;
                    var32 = var32 + 0x00000010;
                    var35 = var34 & 0x0000000F;
                    sub_05DD4 (var35);
                    var40 = sub_026D4 (var35);
                    var43 = sub_03C10 (var35);
                    var44 = ((unsigned char *) var5)[4];
                    if (!(((var33 < var44)) != 0x00000000))
                      break;
                    var34 = ((unsigned char *) var32)[2];
                    continue;
                  }
                  var7 = ((int *) var4)[0];
                  var19 = ((int *) var4)[2];
                }
              }
              else
              {
                var5 = var5 + 0x00000018;
                if (((var18 < var19)) != 0x00000000)
                  continue;
                break;
              }
            }
          }
          var5 = var7;
        }
        var22 = 0x00000000;
        if (var19 <= 0)
        {

        label31:
          var3 = ((unsigned char *) arg3)[4];

        label32:
          var1 = var1 + 0x00000001;
          var4 = var4 + 0x0000000C;
          if (((var1 < (var3 & 0x000000FF))) != 0x00000000)
            continue;
          break;
        }
        else
        {
          while (1) {
            var23 = ((unsigned char *) var5)[3];
            var22 = var22 + 0x00000001;
            if (var23 == var2)
            {
              ((int *) var4)[1] = var2;
              var24 = 0x00000000;
              var25 = ((unsigned char *) var5)[4];
              var26 = ((int *) var5)[3];
              if (var25 == 0x00000000)
              {

              label29:
                var8 = 0x00000000;
              }
              else
              {
                while (1) {
                  var29 = sub_039C4 (var26);
                  var24 = var24 + 0x00000001;
                  var26 = var26 + 0x00000010;
                  var8 = 0xFFFFFFFF;
                  if (var29 < 0)
                    break;
                  var30 = ((unsigned char *) var5)[4];
                  if (((var24 < var30)) != 0x00000000)
                    continue;
                  goto label29;
                }
              }
            }
            else
            {
              var5 = var5 + 0x00000018;
              if (((var22 < var19)) != 0x00000000)
                continue;
              break;
            }
            goto label34;
          }
          goto label31;
        }
      }
      else
      goto label32;
      goto label34;
    }
    goto label33;
  }

label34:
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
 * Subroutine at address 0x00002000
 */
int sub_02000 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[2] = s2;
  var1 = 0xFFFFFFFF;
  ((int *) sp)[0] = s0;
  ((int *) sp)[3] = ra;
  ((int *) sp)[1] = s1;
  var2 = *((unsigned short *) 0x00009936);
  var3 = *((unsigned short *) 0x0000993A);
  var4 = var2 >> 0x00000008;
  var5 = var2 & 0x000000FF;
  if (((var4 < 0x00000008)) == 0x00000000)
  {
  case 0:
  case 4:
  case 5:

  label53:
    var9 = sub_01B90 ();
    ra = ((int *) sp)[3];
  }
  else
  {
    var6 = ((int *) ((var4 << 0x00000002) + 0x00009770))[0];
    switch () {
    goto label53;
    case 1:
      var13 = *((int *) 0x000098E0);
      if (var13 == 0x00000002)
      {
        var14 = *((int *) 0x000098FC);
      }
      else
      {
        var14 = *((int *) 0x00009904);
      }
      *((int *) 0x0000994C) = var14;
      if (!(((var3 < 0x00000013)) != 0x00000000))
      {
        var3 = 0x00000012;
      }

    label46:

    label47:
      *((int *) 0x00009950) = var3;
      var17 = sceUsbBus_driver_23E51D8F (0x00009948);
      var1 = var17;

    label50:
      sub_01DD0 ();
      var9 = var1;
      ra = ((int *) sp)[3];
      goto label56;
    case 2:

    label33:
      var20 = *((int *) 0x000098E0);
      if (var20 == 0x00000002)
      {
        var21 = *((int *) 0x00009918);
      }
      else
      {
        var21 = *((int *) 0x0000991C);
      }
      *((int *) 0x0000994C) = var21;
      var22 = *((int *) 0x0000994C);
      ((char *) var22)[1] = 0x00000002;

    label37:
      if (!(((var5 < 0x00000002)) == 0x00000000))
      {
        var23 = ((unsigned short *) var22)[1];
        var24 = *((int *) 0x0000994C);
        var3 = (((var23 < var3))) ? var23 : var3;
        UtilsForKernel_3EE30821 (var24, 0x00000040);
        goto label47;
      }
      goto label50;
    case 3:
      if (var5 == 0x000000EE)
        goto label53;
      var27 = *((int *) 0x00009920);
      if (!(var27 == 0x00000000))
      {
        if (var5 != 0x00000000)
        {
          var31 = *((int *) 0x00009930);
          if (((var31 < var5)) != 0x00000000)
          {
            var28 = *((int *) 0x0000990C);
            if (!(var28 == 0x00000000))
            {
              var32 = (var5 - var31) + 0xFFFFFFFF;
              var33 = 0x00000000;
              if (var32 <= 0)
              {

              label26:
                var35 = ((unsigned char *) var28)[0];
                var30 = var35 & 0x000000FF;
                if (var35 != 0x00000000)
                {

                label31:
                  var3 = (((var30 < var3))) ? var30 : var3;
                  *((int *) 0x0000994C) = var28;
                  goto label46;
                }
                else
                {
                }
              }
              else
              {
                while (1) {
                  var34 = ((unsigned char *) var28)[0];
                  var33 = var33 + 0x00000001;
                  if (var34 == 0x00000000)
                    break;
                  var28 = var28 + 0x00000040;
                  if (((var33 < var32)) != 0x00000000)
                    continue;
                  goto label26;
                }
              }
            }
          }
          else
          {
            var28 = ((int *) ((var5 << 0x00000002) + 0x00009800))[72];

          label30:
            var29 = ((unsigned char *) var28)[0];
            var30 = var29 & 0x000000FF;
            goto label31;
          }
        }
        else
        {
          var28 = var27;
          goto label30;
        }
      }
      goto label50;
    goto label53;
    goto label53;
    case 6:
      var36 = *((int *) 0x000098FC);
      if (!(var36 == 0x00000000))
      {
        var37 = *((int *) 0x000098E0);
        if (var37 == 0x00000002)
        {
          var38 = *((int *) 0x00009914);
        }
        else
        {
          var38 = *((int *) 0x00009910);
        }
        *((int *) 0x0000994C) = var38;
        if (!(((var3 < 0x0000000B)) != 0x00000000))
        {
          var3 = 0x0000000A;
        }
        goto label46;
      }
      goto label50;
    case 7:
      var39 = *((int *) 0x00009900);
      if (!(var39 == 0x00000000))
      {
        var40 = *((int *) 0x000098E0);
        if (var40 == 0x00000002)
        {
          var41 = *((int *) 0x0000991C);
        }
        else
        {
          var41 = *((int *) 0x00009918);
        }
        *((int *) 0x0000994C) = var41;
        var22 = *((int *) 0x0000994C);
        ((char *) var22)[1] = 0x00000007;
        if (!(var22 != 0x00000000))
        {
          goto label33;
        }
        goto label37;
      }
      goto label50;
    }
  }

label56:
  var10 = ((int *) sp)[2];
  var11 = ((int *) sp)[1];
  var12 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return var9;
}

/**
 * Subroutine at address 0x00002234
 */
void sub_02234 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[1] = s1;
  var1 = *((int *) 0x00009994);
  ((int *) sp)[2] = ra;
  if (var1 == 0x00000001)
  {
    scePower_driver_72D1B53A ();
    var2 = *((int *) 0x00009800);
  }
  else
  {
    var2 = *((int *) 0x00009800);
  }
  if (var2 == 0x00000000)
  {
    ra = ((int *) sp)[2];
  }
  else
  {
    var3 = ((int *) var2)[11];
    while (1) {
      if (var3 != 0x00000000)
      {
        var6 = *((int *) 0x000098E0);
        var9 var10 = (*var3) (var6, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
        var2 = ((int *) var2)[16];
      }
      else
      {
        var2 = ((int *) var2)[16];
      }
      if (!(var2 != 0x00000000))
        break;
      var3 = ((int *) var2)[11];
      continue;
    }
    ra = ((int *) sp)[2];
  }
  var4 = ((int *) sp)[1];
  var5 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000022B0
 */
void sub_022B0 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[1] = ra;
  var1 = *((int *) 0x00009994);
  if (var1 == 0x00000001)
  {
    scePower_driver_7EAA4247 ();
    var2 = *((int *) 0x00009800);
  }
  else
  {
    var2 = *((int *) 0x00009800);
  }
  ra = ((int *) sp)[1];
  if (!(var2 == 0x00000000))
  {
    var3 = ((int *) var2)[12];
    while (1) {
      if (var3 != 0x00000000)
      {
        var7 var8 = (*var3) (0x00009800, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
        var2 = ((int *) var2)[16];
      }
      else
      {
        var2 = ((int *) var2)[16];
      }
      if (!(var2 != 0x00000000))
        break;
      var3 = ((int *) var2)[12];
      continue;
    }
    ra = ((int *) sp)[1];
  }
  var4 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002328
 */
int sceUsbBus_driver_23E51D8F (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var1 = arg1;
  ((int *) sp)[3] = ra;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  var4 = InterruptManagerForKernel_092968F4 ();
  var7 = sub_03304 (var1);
  if (!(var7 < 0))
  {
    var8 = ((int *) var1)[0];
    var9 = ((int *) var8)[1];
    var10 = (((var9 << 0x00000001) + var9) << 0x00000003) + 0x00009804;
    var11 = ((int *) var10)[1];
    if (var11 != 0x00000000)
    {
      var12 = ((int *) var1)[1];
    }
    else
    {
      ((int *) var1)[3] = 0x00000001;
      var12 = ((int *) var1)[1];
    }
    var13 = ((int *) var10)[5];
    ((int *) var1)[6] = 0x00000001;
    ((int *) var1)[9] = (((((var12 >> 0x0000001F) ^ 0x00000001) << 0x0000001E) & 0xE0000000) | (var12 & 0x1FFFFFFF));
    ((int *) var1)[5] = 0x00000000;
    if (var13 == 0x00000000)
    {
      ((int *) var10)[4] = var1;
    }
    else
    {
      ((int *) var13)[7] = var1;
    }
    var14 = ((int *) var1)[7];
    if (!(var14 == 0x00000000))
    {
      while (1) {
        var15 = ((int *) var10)[1];
        var1 = var14;
        if (!(var15 != 0x00000000))
        {
          ((int *) var14)[3] = 0x00000001;
        }
        var16 = ((int *) var1)[1];
        var17 = ((int *) var1)[7];
        ((int *) var1)[5] = 0x00000000;
        ((int *) var1)[9] = (((((var16 >> 0x0000001F) ^ 0x00000001) << 0x0000001E) & 0xE0000000) | (var16 & 0x1FFFFFFF));
        var14 = var17;
        ((int *) var1)[6] = 0x00000001;
        if (var17 != 0x00000000)
          continue;
        break;
      }
    }
    ((int *) var10)[5] = var1;
    sub_040B8 (var9);
  }
  InterruptManagerForKernel_5F10D406 (var4);
  ra = ((int *) sp)[3];
  var22 = ((int *) sp)[2];
  var23 = ((int *) sp)[1];
  var24 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return var7;
}

/**
 * Subroutine at address 0x00002444
 */
void sceUsbBus_driver_913EC15D (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var1 = arg1;
  ((int *) sp)[3] = ra;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  var4 = InterruptManagerForKernel_092968F4 ();
  var7 = sub_03304 (var1);
  if (!(var7 < 0))
  {
    var8 = ((int *) var1)[0];
    var9 = ((int *) var8)[1];
    var10 = (((var9 << 0x00000001) + var9) << 0x00000003) + 0x00009804;
    var11 = ((int *) var10)[1];
    if (var11 != 0x00000000)
    {
      var12 = ((int *) var1)[1];
    }
    else
    {
      ((int *) var1)[3] = 0x00000001;
      var12 = ((int *) var1)[1];
    }
    var13 = ((int *) var10)[5];
    ((int *) var1)[6] = 0x00000002;
    ((int *) var1)[9] = (((((var12 >> 0x0000001F) ^ 0x00000001) << 0x0000001E) & 0xE0000000) | (var12 & 0x1FFFFFFF));
    ((int *) var1)[5] = 0x00000000;
    if (var13 == 0x00000000)
    {
      ((int *) var10)[4] = var1;
    }
    else
    {
      ((int *) var13)[7] = var1;
    }
    var14 = ((int *) var1)[7];
    if (!(var14 == 0x00000000))
    {
      while (1) {
        var15 = ((int *) var10)[1];
        var1 = var14;
        if (!(var15 != 0x00000000))
        {
          ((int *) var14)[3] = 0x00000001;
        }
        var16 = ((int *) var1)[1];
        var17 = ((int *) var1)[7];
        ((int *) var1)[5] = 0x00000000;
        ((int *) var1)[9] = (((((var16 >> 0x0000001F) ^ 0x00000001) << 0x0000001E) & 0xE0000000) | (var16 & 0x1FFFFFFF));
        var14 = var17;
        ((int *) var1)[6] = 0x00000002;
        if (var17 != 0x00000000)
          continue;
        break;
      }
    }
    ((int *) var10)[5] = var1;
    sub_04328 (var9);
  }
  InterruptManagerForKernel_5F10D406 (var4);
  ra = ((int *) sp)[3];
  var22 = ((int *) sp)[2];
  var23 = ((int *) sp)[1];
  var24 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002564
 */
int sceUsbBus_driver_CC57EC9D (int arg1)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[0] = s0;
  var1 = 0x00000000;
  ((int *) sp)[4] = ra;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  if (!(arg1 == 0x00000000))
  {
    var2 = ((int *) arg1)[0];
    var1 = 0x80243002;
    if (!(var2 == 0x00000000))
    {
      var3 = ((int *) var2)[1];
      var4 = (((var3 << 0x00000001) + var3) << 0x00000003) + 0x00009804;
      var7 = InterruptManagerForKernel_092968F4 ();
      var8 = ((int *) var4)[4];
      var9 = var7;
      var10 = var8;
      var11 = var8;
      if (var8 == 0x00000000)
      {

      label33:
        InterruptManagerForKernel_5F10D406 (var9);
        var1 = 0x00000000;
      }
      else
      {
        while (1) {
          if (var8 == arg1)
          {
            if (var8 == 0x00000000)
              goto label33;
            if (var10 == var8)
            {
              var27 = *((int *) 0x000098E8);
              if (var27 == 0x00000200)
              {
                var31 = *((int *) 0x000098EC);
                if (var31 != 0x00000020)
                {

                label22:
                  if (var10 == 0x00000000)
                  {
                  }
                  else
                  {
                    var28 = var4;

                  label25:
                    sub_027F4 (var28, 0xFFFFFFFF);
                  }
                  goto label33;
                }
                else
                {
                  var32 = *((int *) 0x000098F0);
                  if (var32 == 0x00000004)
                    goto label22;
                  var33 = *((int *) 0x000098E4);
                  if (var33 == var31)
                    goto label22;
                  var36 = sub_0472C (var3, 0xFFFFFFFF);
                  if (var36 == 0x00000000)
                  {
                    var28 = var4;
                    goto label25;
                  }
                  else
                  {
                    InterruptManagerForKernel_5F10D406 (var9);
                    var1 = 0x80243006;
                  }
                }
              }
              else
              goto label22;
            }
            else
            {
              ((int *) var8)[6] = 0xFFFFFFFF;
              var18 = ((int *) var8)[0];
              var19 = ((int *) var8)[5];
              var20 = ((int *) var8)[7];
              var21 = ((int *) var18)[2];
              var22 = ((int *) var8)[4];
              ((int *) var11)[7] = var20;
              ((int *) var18)[2] = (var21 + var19);
              ((int *) var8)[7] = 0x00000000;
              if (!(var22 == 0x00000000))
              {
                var25 var26 = (*var22) (var8);
              }
              goto label33;
            }
          }
          else
          {
            var11 = var8;
            var8 = ((int *) var8)[7];
            if (var8 != 0x00000000)
              continue;
            break;
          }
          goto label36;
        }
        goto label33;
      }
    }
  }

label36:
  ra = ((int *) sp)[4];
  var14 = ((int *) sp)[3];
  var15 = ((int *) sp)[2];
  var16 = ((int *) sp)[1];
  var17 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return var1;
}

/**
 * Subroutine at address 0x000026D4
 */
int sub_026D4 (int arg1)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[2] = s2;
  ((int *) sp)[0] = s0;
  ((int *) sp)[3] = s3;
  ((int *) sp)[1] = s1;
  var1 = (((arg1 << 0x00000001) + arg1) << 0x00000003) + 0x00009804;
  ((int *) sp)[4] = ra;
  var4 = InterruptManagerForKernel_092968F4 ();
  var5 = var4;
  var6 = *((int *) 0x000098E8);
  if (var6 == 0x00000200)
  {
    var19 = *((int *) 0x000098EC);
    if (var19 != 0x00000020)
    {
      var7 = ((int *) var1)[4];

    label25:
      var8 = var1;
      if (var7 != 0x00000000)
      {
        while (1) {
          sub_027F4 (var8, 0xFFFFFFFE);
          var18 = ((int *) var1)[4];
          var8 = var1;
          if (var18 != 0x00000000)
            continue;
          break;
        }
      }

    label30:
      InterruptManagerForKernel_5F10D406 (var5);
      var11 = 0x00000000;
    }
    else
    {
      var20 = *((int *) 0x000098F0);
      if (var20 == 0x00000004)
      {
        var7 = ((int *) var1)[4];
        goto label25;
      }
      else
      {
        var21 = *((int *) 0x000098E4);
        if (var21 == var19)
        {
          var7 = ((int *) var1)[4];
          goto label25;
        }
        else
        {
          var22 = ((int *) var1)[4];
          if (var22 == 0x00000000)
            goto label30;
          var25 = sub_0472C (arg1, 0xFFFFFFFE);
          if (var25 != 0x00000000)
          {
            InterruptManagerForKernel_5F10D406 (var5);
            var11 = 0x80243006;
          }
          else
          {
            var26 = ((int *) var1)[4];
            var27 = var1;
            if (!(var26 == 0x00000000))
            {
              while (1) {
                sub_027F4 (var27, 0xFFFFFFFE);
                var30 = ((int *) var1)[4];
                var27 = var1;
                if (var30 != 0x00000000)
                  continue;
                break;
              }
            }
            goto label30;
          }
        }
      }
    }
  }
  else
  {
    var7 = ((int *) var1)[4];
    goto label25;
  }
  ra = ((int *) sp)[4];
  var12 = ((int *) sp)[3];
  var13 = ((int *) sp)[2];
  var14 = ((int *) sp)[1];
  var15 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return var11;
}

/**
 * Subroutine at address 0x000027F4
 */
void sub_027F4 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[2] = ra;
  ((int *) sp)[0] = s0;
  var1 = ((int *) arg1)[4];
  var2 = arg2;
  if (var1 == 0x00000000)
  {

  label34:
    ra = ((int *) sp)[2];
  }
  else
  {
    var3 = ((int *) var1)[7];
    if (var3 != 0x00000000)
    {
      var25 = *((int *) 0x000098E8);
      ((int *) arg1)[4] = var3;
      if (var25 != 0x00000200)
      {

      label29:
        ((int *) var1)[6] = var2;
      }
      else
      {
        var26 = *((int *) 0x000098E4);
        if (var26 == 0x00000020)
          goto label29;
        if (var2 == 0xFFFFFFFE)
          goto label29;
        var27 = ((int *) var3)[6];
        if (var27 == 0x00000002)
        {
          var32 = ((int *) var1)[0];
          var33 = ((int *) var32)[1];
          sub_04328 (var33);
          ((int *) var1)[6] = var2;
        }
        else
        {
          var28 = ((int *) var1)[0];
          var29 = ((int *) var28)[1];
          sub_040B8 (var29);
          ((int *) var1)[6] = var2;
        }
      }
    }
    else
    {
      var4 = *((int *) 0x000098E8);
      ((int *) arg1)[5] = 0x00000000;
      ((int *) arg1)[4] = 0x00000000;
      if (var4 == 0x00000200)
      {
        var15 = *((int *) 0x000098E4);
        if (var15 == 0x00000020)
        {
        }
        else
        {
          var16 = ((int *) arg1)[2];
          if (var16 != 0x00000000)
          {
            var21 = ((int *) var1)[0];
            var22 = ((int *) var21)[1];
            sub_04278 (var22);
          }
          else
          {
            var17 = ((int *) var1)[0];
            var18 = ((int *) var17)[1];
            sub_04424 (var18);
          }
        }
      }
      else
      {
      }
      if (var2 == 0xFFFFFFFE)
      {
        var2 = 0xFFFFFFFD;
      }
      goto label29;
    }
    var5 = ((int *) var1)[0];
    var6 = ((int *) var1)[5];
    var7 = ((int *) var1)[4];
    var8 = ((int *) var5)[2];
    ((int *) var1)[7] = 0x00000000;
    ((int *) var5)[2] = (var8 + var6);
    if (!(var7 != 0x00000000))
      goto label34;
    var13 var14 = (*var7) (var1, var7, var8, var6, arg5, arg6, arg7, arg8);
    ra = ((int *) sp)[2];
  }
  var9 = ((int *) sp)[1];
  var10 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002928
 */
void sceUsb_driver_46EA407B ()
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[5] = ra;
  ((int *) sp)[4] = s4;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var3 = InterruptManagerForKernel_FE28C6D9 ();
  var4 = 0x80020064;
  if (!(var3 != 0x00000000))
  {
    var5 = *((int *) 0x00009970);
    var8 = ThreadManForKernel_4E3A1105 (var5, 0x00000001, 0x00000000);
    var9 = var8;
    var4 = var8;
    if (!(var8 < 0))
    {
      var10 = *((int *) 0x00009990);
      if (var10 == 0x00000001)
      {
        var9 = 0x80243001;

      label35:
      }
      else
      {
        var11 = *((int *) 0x000098DC);
        *((int *) 0x00009990) = 0x00000001;
        if (!(var11 == 0x00000001))
          goto label35;
        var20 = *((int *) 0x000098E8);
        if (var20 == 0x00000200)
        {
          *((int *) 0x000098E8) = 0x00000100;
        }
        var23 = sub_05A98 ();
        var9 = var23;
        if (var23 < 0)
        {
          *((int *) 0x000098E8) = var20;
          sub_0079C ();
          *((int *) 0x00009990) = 0x00000000;
          goto label35;
        }
        else
        {
          if (!(var20 != 0x00000200))
          {
            var26 = InterruptManagerForKernel_092968F4 ();
            sub_0353C ();
            *((int *) 0x000098E8) = var20;
            sub_0079C ();
            var31 = *((int *) 0x000098EC);
            if (var31 == 0x00000020)
            {
              var34 = *((int *) 0x000098E4);
              if (!(var34 != 0x00000010))
              {
                sub_05D88 ();
              }
            }
            InterruptManagerForKernel_5F10D406 (var26);
          }
        }
      }
      var12 = *((int *) 0x00009970);
      ThreadManForKernel_3F53E640 (var12, 0x00000001);
      var4 = var9;
    }
  }
  ra = ((int *) sp)[5];
  var15 = ((int *) sp)[4];
  var16 = ((int *) sp)[3];
  var17 = ((int *) sp)[2];
  var18 = ((int *) sp)[1];
  var19 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00002A68
 */
void sceUsb_driver_1582F0A2 ()
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[6] = ra;
  ((int *) sp)[5] = s5;
  ((int *) sp)[4] = s4;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var3 = InterruptManagerForKernel_FE28C6D9 ();
  var4 = 0x80020064;
  if (!(var3 != 0x00000000))
  {
    var5 = *((int *) 0x00009970);
    var8 = ThreadManForKernel_4E3A1105 (var5, 0x00000001, 0x00000000);
    var9 = var8;
    var4 = var8;
    if (!(var8 < 0))
    {
      var10 = *((int *) 0x00009990);
      if (var10 != 0x00000000)
      {
        var20 = *((int *) 0x000098E8);
        if (var20 == 0x00000200)
        {
          var29 = InterruptManagerForKernel_092968F4 ();
          var30 = *((int *) 0x000098E4);
          *((int *) 0x000098E8) = 0x00000100;
          if (var30 == 0x00000010)
          {
            var37 = *((int *) 0x000098EC);
            if (var37 == 0x00000020)
            {
              sub_038BC ();
              var38 = *((int *) 0x000098F0);
            }
            else
            {
              var38 = *((int *) 0x000098F0);
            }
            if (!(var38 != 0x00000002))
            {
              var39 = 0x00000000;
              sub_022B0 ();
              var42 = *((int *) 0x000098F8);
              if (!(var42 <= 0))
              {
                while (1) {
                  var45 = sub_026D4 (var39);
                  var46 = *((int *) 0x000098F8);
                  var39 = var39 + 0x00000001;
                  if (((var39 < var46)) != 0x00000000)
                    continue;
                  break;
                }
              }
            }
          }
          sub_035C4 ();
          *((int *) 0x000098F0) = 0x00000001;
          *((int *) 0x000098E8) = 0x00000200;
          sub_0079C ();
          *((int *) 0x000098E8) = 0x00000100;
          InterruptManagerForKernel_5F10D406 (var29);
        }
        else
        {
        }
        var21 = *((int *) 0x000098DC);
        if (var21 == 0x00000001)
        {
          var26 = sub_05CB4 ();
        }
        *((int *) 0x000098E8) = var20;
        sub_0079C ();
        *((int *) 0x00009990) = 0x00000000;
      }
      else
      {
        var9 = 0x80243001;
      }
      var11 = *((int *) 0x00009970);
      ThreadManForKernel_3F53E640 (var11, 0x00000001);
      var4 = var9;
    }
  }
  ra = ((int *) sp)[6];
  var14 = ((int *) sp)[5];
  var15 = ((int *) sp)[4];
  var16 = ((int *) sp)[3];
  var17 = ((int *) sp)[2];
  var18 = ((int *) sp)[1];
  var19 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00002C08
 */
void sub_02C08 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[2] = ra;
  ((int *) sp)[1] = s1;
  *((int *) 0x00009800) = 0x00000000;
  *((int *) 0x000098E0) = 0xFFFFFFFF;
  *((int *) 0x000098E8) = 0x00000100;
  *((int *) 0x000098EC) = 0x00000010;
  *((int *) 0x000098F0) = 0x00000001;
  *((int *) 0x00009804) = 0x0000993C;
  *((int *) 0x0000980C) = 0x000000FF;
  *((int *) 0x000098F4) = 0x00000000;
  *((int *) 0x000098F8) = 0x00000001;
  *((int *) 0x00009920) = 0x00000000;
  *((int *) 0x00009930) = 0x00000000;
  *((int *) 0x00009940) = 0x00000000;
  *((int *) 0x0000993C) = 0x00000000;
  *((int *) 0x00009944) = 0x00000000;
  *((int *) 0x00009808) = 0x00000000;
  *((int *) 0x00009818) = 0x00000000;
  *((int *) 0x00009814) = 0x00000000;
  var3 = ThreadManForKernel_55C20A00 ("SceUsb", 0x00000201, 0x00000000, 0x00000000);
  ra = ((int *) sp)[2];
  if (!(var3 < 0))
  {
    *((int *) 0x00009974) = var3;
    sub_0079C ();
    var8 = sub_0598C ();
    var9 = var8;
    if (var9 < 0)
    {
      var12 = *((int *) 0x00009974);
      ThreadManForKernel_EF9E4C70 (var12);
    }
    ra = ((int *) sp)[2];
  }
  var10 = ((int *) sp)[1];
  var11 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002CDC
 */
void sub_02CDC ()
{
  var1 = *((int *) 0x00009800);
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var2 = 0x80243006;
  ((int *) sp)[1] = ra;
  if (!(var1 != 0x00000000))
  {
    sub_05E8C ();
    var5 = *((int *) 0x00009974);
    ThreadManForKernel_EF9E4C70 (var5);
    *((int *) 0x000098F0) = 0x00000001;
    var2 = 0x00000000;
    *((int *) 0x000098E4) = 0x00000020;
    *((int *) 0x000098E8) = 0x00000100;
    *((int *) 0x000098EC) = 0x00000010;
  }
  ra = ((int *) sp)[1];
  var8 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002D48
 */
void module_start ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = ThreadManForKernel_D6DA4BA1 ("SceUsb", 0x00000001, 0x00000001, 0x00000001, 0x00000000);
  var4 = var3;
  if (!(var4 < 0))
  {
    *((int *) 0x00009970) = var4;
    *((int *) 0x00009998) = 0xFFFFFFFF;
    *((int *) 0x00009990) = 0x00000001;
    sub_05EB0 ();
    sub_0873C ();
  }
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002DB0
 */
void module_stop ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var1 = *((int *) 0x00009970);
  ((int *) sp)[1] = ra;
  var4 = ThreadManForKernel_4E3A1105 (var1, 0x00000001, 0x00000000);
  var5 = 0x00000001;
  if (!(var4 < 0))
  {
    var6 = *((int *) 0x000098DC);
    if (var6 == 0x00000001)
    {
      var15 = *((int *) 0x00009970);
      ThreadManForKernel_3F53E640 (var15, 0x00000001);
      var5 = 0x00000001;
    }
    else
    {
      sub_0874C ();
      sub_05EB8 ();
      var11 = *((int *) 0x00009970);
      ThreadManForKernel_28B6489C (var11);
      *((int *) 0x00009970) = 0x00000000;
      var5 = 0x00000000;
    }
  }
  ra = ((int *) sp)[1];
  var14 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002E30
 */
void module_reboot_phase (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  if (arg1 == 0x00000001)
  {
    var5 = *((int *) 0x00009970);
    ThreadManForKernel_3F53E640 (var5, 0x00000001);
    ra = ((int *) sp)[0];
  }
  else
  {
    if (arg1 == 0x00000002)
    {
      var1 = *((int *) 0x00009970);
      var4 = ThreadManForKernel_4E3A1105 (var1, 0x00000001, 0x00000000);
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
 * Subroutine at address 0x00002E88
 */
void module_reboot_before ()
{
  sp = sp + 0xFFFFFFC0;
  ((int *) sp)[12] = s0;
  ((int *) sp)[13] = ra;
  var1 = *((int *) 0x000098DC);
  if (var1 == 0x00000001)
  {
    var6 = *((int *) 0x000098E8);
    if (var6 == 0x00000200)
    {
      sceUsb_driver_C572A9C8 ();
    }
    else
    {
    }
    ((int *) sp)[0] = 0x00000030;
    while (1) {
      var7 = sp;
      var10 = sceUsb_driver_4E537366 (0x00000001, var7, 0x00000001);
      var11 = sp + 0x00000004;
      if (var10 <= 0)
        break;
      var14 = sceUsb_driver_C2464FA0 (var11, 0x00000000, 0x00000000);
      if (var14 >= 0)
        continue;
      break;
    }
    var17 = sceUsb_driver_C2464FA0 ("USBBusDriver", 0x00000000, 0x00000000);
  }
  else
  {
  }
  var2 = *((int *) 0x00009970);
  ThreadManForKernel_28B6489C (var2);
  *((int *) 0x00009970) = 0x00000000;
  ra = ((int *) sp)[13];
  var5 = ((int *) sp)[12];
  sp = sp + 0x00000040;
  return;
}

/**
 * Subroutine at address 0x00002F40
 */
void sceUsbBus_driver_C21645A4 ()
{
  var1 = *((int *) 0x000098EC);
  var2 = *((int *) 0x000098E8);
  var3 = *((int *) 0x000098F0);
  return;
}

/**
 * Subroutine at address 0x00002F60
 */
void sceUsb_driver_586DB82C (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var1 = k1;
  ((int *) sp)[1] = ra;
  k1 = k1 << 0x0000000B;
  sub_00078 (arg1, 0x00000000);
  k1 = var1;
  ra = ((int *) sp)[1];
  var4 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002F90
 */
void sceUsb_driver_5BE0E002 (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sub_03150 (arg1, arg2, arg3, 0x00000000);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002FAC
 */
void sceUsb_driver_616F2B61 (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sub_03150 (arg1, arg2, arg3, 0x00000001);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002FC8
 */
void sceUsb_driver_1C360735 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[1] = ra;
  var1 = k1;
  var2 = *((int *) 0x000098DC);
  if (!(var2 == 0x00000000))
  {
    var3 = *((int *) 0x000098E8);
    var4 = *((int *) 0x000098EC);
    var5 = *((int *) 0x000098F0);
    var6 = *((int *) 0x00009974);
    k1 = k1 << 0x0000000B;
    ThreadManForKernel_CD203292 (var6, ((var3 | var4) | var5), 0x00000000);
    k1 = var1;
  }
  ra = ((int *) sp)[1];
  var9 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x0000302C
 */
void sub_0302C (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  var1 = 0x00000000;
  ((int *) sp)[0] = s0;
  ((int *) sp)[2] = ra;
  var2 = ((unsigned char *) arg1)[4];
  var3 = arg1;
  if (var2 == 0x00000000)
  {

  label8:
    var8 = 0x00000000;
  }
  else
  {
    var4 = 0x00000000;
    while (1) {
      var7 = sub_01E5C (var4, 0xFFFFFFFF, var3);
      var1 = var1 + 0x00000001;
      var8 = 0xFFFFFFFF;
      if (var7 < 0)
        break;
      var9 = ((unsigned char *) var3)[4];
      var4 = var1;
      if (((var1 < var9)) != 0x00000000)
        continue;
      goto label8;
    }
  }
  ra = ((int *) sp)[2];
  var10 = ((int *) sp)[1];
  var11 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00003094
 */
void sceUsbBus_driver_C5E53685 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var1 = 0x80243002;
  if (!(arg1 == 0x00000000))
  {
    var2 = ((int *) arg1)[1];
    var1 = 0x80243002;
    if (!(var2 == 0x00000000))
    {
      var5 = sub_026D4 (var2);
      var1 = var5;
    }
  }
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000030D8
 */
void sub_030D8 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[2] = ra;
  var1 = (((arg1 << 0x00000001) + arg1) << 0x00000003) + 0x00009804;
  var4 = InterruptManagerForKernel_092968F4 ();
  var5 = ((int *) var1)[4];
  if (var5 != 0x00000000)
  {
    var10 = var1;
    while (1) {
      sub_027F4 (var10, 0xFFFFFFFE);
      var13 = ((int *) var1)[4];
      var10 = var1;
      if (var13 != 0x00000000)
        continue;
      break;
    }
  }
  InterruptManagerForKernel_5F10D406 (var4);
  ra = ((int *) sp)[2];
  var8 = ((int *) sp)[1];
  var9 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00003150
 */
void sub_03150 (int arg1, int arg2, int arg3, int arg4)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[5] = s5;
  ((int *) sp)[4] = s4;
  ((int *) sp)[2] = s2;
  var1 = arg2;
  ((int *) sp)[1] = s1;
  var2 = arg1;
  ((int *) sp)[0] = s0;
  ((int *) sp)[6] = ra;
  ((int *) sp)[3] = s3;
  var3 = *((int *) 0x000098DC);
  var4 = arg3;
  if (!(var3 == 0x00000000))
  {
    var5 = k1;
    k1 = k1 << 0x0000000B;
    var8 = InterruptManagerForKernel_FE28C6D9 ();
    if (var8 != 0x00000000)
    {
      k1 = var5;
    }
    else
    {
      var9 = ((var4 + 0x00000004) | var4) & k1;
      if (var9 < 0)
      {
        k1 = var5;
      }
      else
      {
        var10 = 0x00000000;
        if (var1 != 0x00000000)
        {

        label20:
          if (arg4 == 0x00000000)
          {
            var28 = *((int *) 0x00009974);
            var17 = ThreadManForKernel_402FCF22 (var28, var2, var1, 0x00000000, var4);
          }
          else
          {
            var14 = *((int *) 0x00009974);
            var17 = ThreadManForKernel_328C546A (var14, var2, var1, 0x00000000, var4);
          }
          if (var17 < 0)
          {
            if (var17 == 0x800201A8)
            {
              var27 = 0x80243008;
            }
            else
            {
              var27 = !((var17 ^ 0x800201A9)) ? 0x80243009 : var17;
            }
            k1 = var5;
          }
          else
          {
            var18 = *((int *) 0x000098E8);
            var19 = *((int *) 0x000098EC);
            var20 = *((int *) 0x000098F0);
            k1 = var5;
          }
        }
        else
        {
          var11 = var2;
          while (1) {
            var13 = 0x00000003;
            while (1) {
              var13 = var13 + 0xFFFFFFFF;
              var12 = var12 + (var11 & 0x00000001);
              var11 = var11 >> 0x00000001;
              if (var13 >= 0)
                continue;
              break;
            }
            var10 = var10 + 0x00000001;
            if (((var12 < 0x00000002)) == 0x00000000)
              break;
            if (((var10 < 0x00000004)) != 0x00000000)
            {
              continue;
            }
            else
            {
              if ((var2 & 0x00000100) == 0x00000000)
                goto label20;
              if ((var2 & 0x00000006) != 0x00000000)
                goto label19;
              goto label20;
            }
            goto label33;
          }

        label19:
          k1 = var5;
        }
      }
    }
  }

label33:
  ra = ((int *) sp)[6];
  var21 = ((int *) sp)[5];
  var22 = ((int *) sp)[4];
  var23 = ((int *) sp)[3];
  var24 = ((int *) sp)[2];
  var25 = ((int *) sp)[1];
  var26 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00003304
 */
int sub_03304 (int arg1)
{
  var1 = *((int *) 0x000098E8);
  if (var1 != 0x00000200)
  {

  label21:
    var3 = 0x80243007;
  }
  else
  {
    var2 = *((int *) 0x000098EC);
    if (var2 == 0x00000020)
    {
      var4 = *((int *) 0x000098F0);
      if (var4 == 0x00000004)
      {
        goto label21;
      }
      else
      {
        var5 = *((int *) 0x000098E4);
        if (var5 == var2)
        {
          goto label21;
        }
        else
        {
          var3 = 0x80243002;
          if (!(arg1 == 0x00000000))
          {
            var6 = ((int *) arg1)[1];
            var3 = 0x80243002;
            if (!(((0x00220202 >> ((var6 >> 27) & 0x0000001F)) & 0x00000001) == 0x00000000))
            {
              var7 = ((int *) arg1)[0];
              var8 = ((int *) var7)[1];
              while (1) {
                var9 = ((int *) var7)[1];
                var3 = 0x80243002;
                if (var8 != var9)
                  break;
                var10 = ((int *) arg1)[6];
                var3 = 0x80243001;
                if (var10 > 0)
                  break;
                var11 = ((int *) arg1)[2];
                var3 = 0x80243002;
                if (var11 != 0x00000000)
                {

                label17:
                  arg1 = ((int *) arg1)[7];
                  if (arg1 == 0x00000000)
                  {
                    var3 = 0x00000000;
                  }
                  else
                  {
                    var7 = ((int *) arg1)[0];
                    continue;
                  }
                }
                else
                {
                  var12 = ((int *) arg1)[3];
                  if (var12 == 0x00000000)
                    break;
                  goto label17;
                }
              }
            }
          }
        }
      }
    }
    else
    {
      goto label21;
    }
  }
  return var3;
}

/**
 * Subroutine at address 0x000033DC
 */
int sub_033DC ()
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[5] = s1;
  ((int *) sp)[6] = ra;
  var1 = 0x00009A64;
  var2 = 0x00000001;
  ((int *) sp)[4] = s0;
  var3 = 0x00000007;
  var4 = *((int *) 0x00009BBC);
  var5 = ((var4 + 0x0000003F) & 0xFFFFFFC0) | (0x00000000 & 0x0000003F);
  while (1) {
    var6 = ((int *) var1)[91];
    var3 = var3 + 0xFFFFFFFF;
    if (!(var6 == 0x00000000))
    {
      var7 = var6 << 0x00000004;
      var8 = (((!(((var7 < 0x00000CC1))) ? 0x00000CC0 : var7) + 0x0000003F) & 0xFFFFFFC0) | (0x00000000 & 0x0000003F);
      ((int *) var1)[91] = var8;
      var5 = var5 + var8;
      var2 = var2 + 0x00000010;
    }
    var1 = var1 + 0x00000014;
    if (var3 >= 0)
      continue;
    break;
  }
  var11 = ThreadManForKernel_C07BB470 ("SceUsbSoftwareFIFO", 0x00000001, 0x00000100, (var5 + (var2 << 0x00000003)), 0x00000001, 0x00000000);
  *((int *) 0x00009C74) = var11;
  var12 = 0x80243004;
  if (!(var11 < 0))
  {
    var13 = sp;
    var16 = ThreadManForKernel_623AE665 (var11, var13);
    var17 = ((int *) sp)[0];
    if (var16 < 0)
    {
      var33 = *((int *) 0x00009C74);
      ThreadManForKernel_ED1410E0 (var33);
      var12 = 0x80243004;
    }
    else
    {
      var18 = 0x00009A50;
      var19 = 0x00000008;
      while (1) {
        var20 = ((int *) var18)[91];
        var19 = var19 + 0xFFFFFFFF;
        if (!(var20 == 0x00000000))
        {
          ((int *) var18)[90] = var17;
          var17 = var17 + var20;
        }
        var18 = var18 + 0x00000014;
        if (var19 >= 0)
          continue;
        break;
      }
      var21 = var17 + 0x00000008;
      ((int *) sp)[0] = var21;
      var22 = 0x00009A64;
      *((int *) 0x00009BC8) = var17;
      var23 = 0x00000007;
      var24 = var21;
      while (1) {
        var25 = ((int *) var22)[91];
        var23 = var23 + 0xFFFFFFFF;
        if (!(var25 == 0x00000000))
        {
          ((int *) var22)[94] = var24;
          var24 = var24 + 0x00000080;
        }
        var22 = var22 + 0x00000014;
        if (var23 >= 0)
          continue;
        break;
      }
      ((int *) sp)[0] = var24;
      sub_0353C ();
      var30 = sub_08A9C ();
      var12 = 0x00000000;
      if (!(var30 == 0x00000000))
      {
        *((int *) 0x00009C7C) = 0x00000BB8;
      }
    }
  }
  ra = ((int *) sp)[6];
  var31 = ((int *) sp)[5];
  var32 = ((int *) sp)[4];
  sp = sp + 0x00000020;
  return var12;
}

/**
 * Subroutine at address 0x0000353C
 */
void sub_0353C ()
{
  var1 = *((int *) 0x00009990);
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  if (var1 != 0x00000000)
  {
    var4 = sceSyscon_driver_FD5C58CB ();
    if ((((((var4 >> 16) & 0x000000FF) + 0xFFFFFFD0) < 0x00000002)) != 0x00000000)
    {
      var13 = sceGpio_driver_317D9D2C (0x00000002, 0x00000000);
      sceGpio_driver_310F0CCF (0x00000004);
      var16 = *((int *) 0xBC1000B8);
      *((int *) 0xBC1000B8) = ((var16 & 0xFFFFFFFE) | (0x00000000 & 0x00000001));
    }
    sub_058D8 (0x00000001);
    sub_08A68 ();
    sub_08AA8 ();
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
 * Subroutine at address 0x000035C4
 */
void sub_035C4 ()
{
  var1 = *((int *) 0x00009990);
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  if (var1 != 0x00000000)
  {
    sub_08AFC ();
    sub_058D8 (0x00000000);
    var8 = sceSyscon_driver_FD5C58CB ();
    if ((((((var8 >> 16) & 0x000000FF) + 0xFFFFFFD0) < 0x00000002)) == 0x00000000)
    {

    label15:
      ra = ((int *) sp)[0];
    }
    else
    {
      var9 = *((int *) 0xBC1000B8);
      *((int *) 0xBC1000B8) = (var9 | 0x00000001);
      sceGpio_driver_103C3EB2 (0x00000004);
      var14 = sceGpio_driver_317D9D2C (0x00000002, 0x00000002);
      ra = ((int *) sp)[0];
    }
  }
  else
  goto label15;
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x0000363C
 */
int sub_0363C ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = ra;
  var1 = 0x00009BBC;
  ((int *) sp)[0] = s0;
  var2 = 0x00000008;
  while (1) {
    var2 = var2 + 0xFFFFFFFF;
    ((int *) var1)[0] = 0x00000000;
    var1 = var1 + 0x00000014;
    if (var2 >= 0)
      continue;
    break;
  }
  var3 = *((int *) 0x00009800);
  var4 = 0x00000000;
  if (!(var3 == 0x00000000))
  {
    var5 = ((int *) var3)[4];
    while (1) {
      if (var5 == 0x00000000)
      {

      label10:
        var10 = ((int *) var3)[6];
        var11 = ((int *) var3)[7];
        var14 = sub_036D4 (var3, var10, var11);
        var4 = 0xFFFFFFFF;
        if (var14 < 0)
          break;
        var3 = ((int *) var3)[16];
        if (var3 != 0x00000000)
        {
          var5 = ((int *) var3)[4];
          continue;
        }
        else
        {
          var4 = 0x00000000;
        }
      }
      else
      {
        var6 = ((int *) var3)[5];
        var9 = sub_036D4 (var3, var5, var6);
        var4 = 0xFFFFFFFF;
        if (var9 < 0)
          break;
        goto label10;
      }
    }
  }
  ra = ((int *) sp)[1];
  var15 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return var4;
}

/**
 * Subroutine at address 0x000036D4
 */
int sub_036D4 (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFC0;
  ((int *) sp)[11] = s7;
  ((int *) sp)[12] = fp;
  var1 = arg1;
  ((int *) sp)[10] = s6;
  ((int *) sp)[9] = s5;
  ((int *) sp)[8] = s4;
  ((int *) sp)[7] = s3;
  ((int *) sp)[6] = s2;
  ((int *) sp)[5] = s1;
  ((int *) sp)[4] = s0;
  var2 = ((unsigned char *) arg2)[7];
  var3 = *((int *) 0x00009BBC);
  var4 = var2;
  if (!(((var3 < var2)) == 0x00000000))
  {
    *((int *) 0x00009BBC) = var2;
  }
  var5 = ((int *) arg3)[0];
  ((int *) sp)[0] = 0x00000000;
  var6 = ((unsigned char *) var5)[4];
  var7 = ((int *) var5)[3];
  if (!(var6 == 0x00000000))
  {
    while (1) {
      var8 = ((int *) var7)[2];
      var9 = ((int *) var7)[0];
      var10 = 0x00000000;
      var11 = 0x00000000;
      var12 = 0x00000000;
      var13 = 0x00000000;
      var14 = 0x00000000;
      if (!(var8 <= 0))
      {
        while (1) {
          var15 = ((unsigned char *) var9)[4];
          var16 = ((int *) var9)[3];
          var17 = 0x00000000;
          if (!(var15 == 0x00000000))
          {
            while (1) {
              var18 = ((unsigned char *) var16)[2];
              var19 = var18 & 0x0000000F;
              if (((char) var18) < 0)
              {
                var41 = ((unsigned char *) var16)[3];
                if ((var41 & 0x00000003) == 0x00000001)
                {
                  var43 = ((unsigned short *) var16)[2];
                  var42 = var43 << 0x00000001;
                }
                else
                {
                  var42 = ((unsigned short *) var16)[2];
                }
                var12 = var12 + var42;

              label23:
                var17 = var17 + 0x00000001;
              }
              else
              {
                var20 = ((unsigned short *) var16)[2];
                var21 = ((int *) var1)[1];
                var10 = var10 + (var20 & 0x0000FFFF);
                var22 = 0x00000000;
                if (!(var21 <= 0))
                {
                  var23 = ((int *) var1)[2];
                  var24 = var23;
                  while (1) {
                    var25 = ((int *) var23)[0];
                    var22 = var22 + 0x00000001;
                    var23 = var23 + 0x0000000C;
                    if (var25 == var19)
                    {
                      var19 = ((int *) var24)[1];
                    }
                    else
                    {
                      var24 = var24 + 0x0000000C;
                      if (((var22 < var21)) != 0x00000000)
                        continue;
                      break;
                    }
                  }
                }
                var26 = (((var19 << 0x00000002) + var19) << 0x00000002) + 0x00009A50;
                var27 = ((int *) var26)[91];
                var28 = var20 & 0x0000FFFF;
                if (((var27 < var28)) == 0x00000000)
                {
                  var17 = var17 + 0x00000001;
                }
                else
                {
                  ((int *) var26)[91] = var28;
                  var15 = ((unsigned char *) var9)[4];
                  goto label23;
                }
              }
              var16 = var16 + 0x00000010;
              if (((var17 < (var15 & 0x000000FF))) != 0x00000000)
                continue;
              break;
            }
            var8 = ((int *) var7)[2];
          }
          var14 = var14 + 0x00000001;
          var11 = (((var11 < var10))) ? var10 : var11;
          var13 = (((var13 < var12))) ? var12 : var13;
          var9 = var9 + 0x00000018;
          if (((var14 < var8)) != 0x00000000)
            continue;
          break;
        }
        var6 = ((unsigned char *) var5)[4];
      }
      var29 = ((int *) sp)[0];
      var4 = var4 + var11;
      ((int *) sp)[0] = (var29 + 0x00000001);
      var2 = var2 + var13;
      var30 = ((int *) sp)[0];
      var7 = var7 + 0x0000000C;
      if (((var30 < (var6 & 0x000000FF))) != 0x00000000)
        continue;
      break;
    }
  }
  var31 = 0xFFFFFFFF;
  if (!(((var4 < 0x00000CC1)) == 0x00000000))
  {
    var31 = (((var2 < 0x00000CC1))) ? 0x00000000 : 0xFFFFFFFF;
  }
  var32 = ((int *) sp)[12];
  var33 = ((int *) sp)[11];
  var34 = ((int *) sp)[10];
  var35 = ((int *) sp)[9];
  var36 = ((int *) sp)[8];
  var37 = ((int *) sp)[7];
  var38 = ((int *) sp)[6];
  var39 = ((int *) sp)[5];
  var40 = ((int *) sp)[4];
  sp = sp + 0x00000040;
  return var31;
}

/**
 * Subroutine at address 0x000038BC
 */
void sub_038BC ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var1 = *((int *) 0x00009C78);
  ((int *) sp)[1] = ra;
  if (!(var1 <= 0))
  {
    ThreadManForKernel_7E65B999 (var1);
    *((int *) 0x00009C78) = 0xFFFFFFFF;
  }
  InterruptManagerForKernel_D774BA45 (0x0000001A);
  InterruptManagerForKernel_D774BA45 (0x00000039);
  InterruptManagerForKernel_D774BA45 (0x00000038);
  var10 = *((int *) 0x000098EC);
  if (var10 == 0x00000020)
  {
    var16 = *((int *) 0xBD800404);
    *((int *) 0xBD800404) = (var16 | 0x00000400);
  }
  sceSysreg_driver_9275DD37 ();
  sceSysreg_driver_30C0A141 ();
  ra = ((int *) sp)[1];
  var15 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00003950
 */
int sub_03950 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var1 = ((unsigned char *) arg1)[1];
  if (((var1 < 0x0000000D)) == 0x00000000)
  {
  case 0:
  case 1:
  case 2:
  case 3:
  case 4:
  case 5:
  case 7:
  case 8:
  case 9:
  case 10:
  case 11:
  case 12:

  label12:
    sub_01DD0 ();
    var5 = 0xFFFFFFFF;
  }
  else
  {
    var2 = ((int *) ((var1 << 0x00000002) + 0x00009790))[0];
    switch () {
    goto label12;
    goto label12;
    goto label12;
    goto label12;
    goto label12;
    goto label12;
    case 6:
      var8 = sceUsbBus_driver_8A3EB5D2 ();
      if (var8 == 0x00000000)
      {
        sub_08AFC ();
      }
      var5 = sub_02000 ();
      goto label15;
    goto label12;
    goto label12;
    goto label12;
    goto label12;
    goto label12;
    goto label12;
    }
  }

label15:
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return var5;
}

/**
 * Subroutine at address 0x000039C4
 */
int sub_039C4 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[2] = s2;
  var1 = arg1;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  ((int *) sp)[3] = ra;
  var2 = ((unsigned char *) arg1)[2];
  var3 = var2 & 0x0000000F;
  var4 = (((var3 << 0x00000001) + var3) << 0x00000003) + 0x00009804;
  var7 = sub_026D4 (var3);
  var8 = ((unsigned char *) var1)[3];
  ((int *) var4)[1] = (var8 & 0x00000003);
  var9 = ((unsigned char *) var1)[2];
  var10 = (((var3 << 0x00000002) + var3) << 0x00000002) + 0x00009A50;
  var11 = ((unsigned short *) var1)[2];
  var12 = ((int *) var10)[94];
  ((int *) var4)[2] = (var9 & 0x00000080);
  ((int *) var4)[3] = var11;
  ((int *) var4)[5] = 0x00000000;
  ((int *) var4)[4] = 0x00000000;
  if (!(var12 == 0x00000000))
  {
    var13 = ((int *) var10)[90];
    ((int *) var12)[0] = var13;
  }
  var14 = ((int *) var4)[2];
  var15 = var3 << 0x00000003;
  if (var14 == 0x00000080)
  {
    var17 = ((int *) var4)[1];
    if (var17 == 0x00000001)
    {
      var38 = ((int *) var4)[3];
      var37 = ((var15 + var3) << 0x00000002) + 0x00009A50;
      var36 = var38 << 0x00000001;
    }
    else
    {
      var36 = ((int *) var4)[3];
      var37 = ((var15 + var3) << 0x00000002) + 0x00009A50;
    }
    ((int *) var37)[1] = var36;
  }
  else
  {
    var16 = ((int *) var4)[3];
    ((int *) (((var15 + var3) << 0x00000002) + 0x00009A50))[1] = var16;
    var17 = ((int *) var4)[1];
  }
  if (var14 == 0x00000080)
  {
    if (var17 == 0x00000001)
    {
      var35 = ((unsigned char *) var1)[6];
      ((int *) (((var15 + var3) << 0x00000002) + 0x00009A50))[7] = (var17 << (var35 + 0xFFFFFFFF));
    }
    var28 = var3 << 0x00000005;
    ((int *) (var28 + 0xBD800000))[0] = ((var17 << 0x00000004) | 0x00000102);
    var29 = ((var15 + var3) << 0x00000002) + 0x00009A50;
    var30 = ((int *) var29)[2];
    var31 = ((int *) var29)[1];
    ((int *) var29)[2] = (var30 | 0x00000008);
    ((int *) (var28 + 0xBD800008))[0] = (var31 >> 0x00000002);
    var32 = ((int *) var4)[3];
    var33 = var28 + 0xBD800004;
    ((int *) (var28 + 0xBD80000C))[0] = var32;
    var34 = ((int *) var33)[0];
    ((int *) var33)[0] = var34;
    ra = ((int *) sp)[3];
  }
  else
  {
    var18 = var3 << 0x00000005;
    ((int *) (var18 + 0xBD800200))[0] = ((var17 << 0x00000004) | 0x00000080);
    var19 = ((var15 + var3) << 0x00000002) + 0x00009A50;
    var20 = ((int *) var19)[2];
    var21 = ((int *) var4)[3];
    ((int *) var19)[2] = ((var20 & 0xFFFFFFF7) | (0x00000000 & 0x00000001));
    ((int *) (var18 + 0xBD80020C))[0] = var21;
    var22 = var18 + 0xBD800204;
    var23 = ((int *) var22)[0];
    ((int *) var22)[0] = var23;
    __asm__ ("sync;");
    var24 = *((int *) 0xBD800418);
    *((int *) 0xBD800418) = (var24 & (!(0x00000001 << (var3 + 0x00000010))));
    ra = ((int *) sp)[3];
  }
  var25 = ((int *) sp)[2];
  var26 = ((int *) sp)[1];
  var27 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return 0x00000000;
}

/**
 * Subroutine at address 0x00003C10
 */
int sub_03C10 (int arg1)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var1 = arg1;
  ((int *) sp)[4] = ra;
  ((int *) sp)[3] = s3;
  var2 = *((int *) 0x000098E8);
  var3 = (((arg1 << 0x00000003) + arg1) << 0x00000002) + 0x00009A50;
  if (var2 != 0x00000200)
  {

  label39:

  label40:
    var5 = 0x80243007;
  }
  else
  {
    var4 = *((int *) 0x000098EC);
    if (!(var4 == 0x00000020))
      goto label39;
    var10 = *((int *) 0x000098F0);
    if (var10 == 0x00000004)
      goto label40;
    var11 = *((unsigned short *) 0x00009C6C);
    var5 = 0x00000000;
    if (!(((var11 >> var1) & 0x00000001) != 0x00000000))
    {
      var12 = ((int *) var3)[2];
      ((int *) var3)[2] = (var12 | 0x00000040);
      if (!(var1 != 0x00000000))
      {
        var13 = *((int *) 0x00009B9C);
        *((int *) 0x00009B9C) = (var13 | 0x00000040);
      }
      var16 = InterruptManagerForKernel_092968F4 ();
      var17 = ((int *) var3)[0];
      var18 = ((int *) var17)[4];
      var21 = sceUsbBus_driver_CC57EC9D (var18);
      if (!(var21 < 0))
      {
        var22 = ((int *) var3)[0];
        var23 = ((int *) var22)[2];
        if (var23 == 0x00000080)
        {
          var45 = ((int *) var3)[2];
          ((int *) var3)[2] = ((var45 & 0xFFFFFFBF) | (0x00000000 & 0x00000001));
          var46 = (var1 << 0x00000005) + 0xBD800000;
          var47 = ((int *) var46)[0];
          var48 = ((int *) var22)[4];
          ((int *) var46)[0] = (var47 | 0x00000002);
          if (!(var48 == 0x00000000))
          {

          label34:
            sub_040B8 (var1);
          }
        }
        else
        {
          var24 = ((int *) var3)[2];
          var25 = ((var1 << 0x00000002) + var1) << 0x00000002;
          var26 = var25 + 0x00009BB8;
          ((int *) var3)[2] = ((var24 & 0xFFFFFFEF) | (0x00000000 & 0x00000001));
          ((int *) var26)[2] = 0x00000000;
          ((int *) var26)[3] = 0x00000000;
          var27 = *((int *) 0xBD800408);
          if ((var27 & 0x00008000) == 0x00000000)
          {
            var41 = *((unsigned short *) 0x00009C6C);
            var42 = ((int *) (var25 + 0x00009A50))[94];
            *((short *) 0x00009C6C) = (var41 | (0x00000001 << var1));
            ((int *) var3)[3] = 0x00000010;
            if (!(var42 == 0x00000000))
            {
              sub_04A88 (var3, 0x00000001);
            }
          }
          else
          {
            if (var1 != 0x00000000)
            {
              var29 = ((int *) var22)[2];
            }
            else
            {
              var28 = ((int *) var3)[2];
              ((int *) var3)[2] = ((var28 & 0xFFFFFFBF) | (0x00000000 & 0x00000001));
              var3 = 0x00009B94;
              var22 = *((int *) 0x00009B94);
              var29 = ((int *) var22)[2];
            }
            if (var29 == 0x000000FF)
            {
              var39 = (var1 << 0x00000005) + 0xBD800000;
              var40 = ((int *) var39)[0];
              ((int *) var39)[0] = (var40 | 0x00000002);
              var30 = ((int *) var3)[2];
            }
            else
            {
              var30 = ((int *) var3)[2];
            }
            ((int *) var3)[2] = ((var30 & 0xFFFFFFBF) | (0x00000000 & 0x00000001));
            var31 = ((int *) var22)[4];
            if (!(var31 == 0x00000000))
            {
              var32 = ((int *) var31)[6];
              if (!(var32 == 0x00000002))
                goto label34;
              sub_04328 (var1);
            }
          }
        }
      }
      InterruptManagerForKernel_5F10D406 (var16);
      var5 = 0x00000000;
    }
  }
  ra = ((int *) sp)[4];
  var6 = ((int *) sp)[3];
  var7 = ((int *) sp)[2];
  var8 = ((int *) sp)[1];
  var9 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return var5;
}

/**
 * Subroutine at address 0x00003E34
 */
int sub_03E34 (int arg1)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var1 = arg1;
  ((int *) sp)[4] = ra;
  ((int *) sp)[3] = s3;
  var2 = *((int *) 0x000098E8);
  var3 = (((arg1 << 0x00000003) + arg1) << 0x00000002) + 0x00009A50;
  if (var2 != 0x00000200)
  {

  label41:

  label42:
    var5 = 0x80243007;
  }
  else
  {
    var4 = *((int *) 0x000098EC);
    if (!(var4 == 0x00000020))
      goto label41;
    var10 = *((int *) 0x000098F0);
    if (var10 == 0x00000004)
      goto label42;
    var11 = *((unsigned short *) 0x00009C6E);
    var5 = 0x00000000;
    if (!(((var11 >> var1) & 0x00000001) != 0x00000000))
    {
      var12 = ((int *) var3)[2];
      ((int *) var3)[2] = (var12 | 0x00000080);
      if (!(var1 != 0x00000000))
      {
        var13 = *((int *) 0x00009B9C);
        *((int *) 0x00009B9C) = (var13 | 0x00000080);
      }
      var16 = InterruptManagerForKernel_092968F4 ();
      var17 = ((int *) var3)[0];
      var18 = ((int *) var17)[4];
      var21 = sceUsbBus_driver_CC57EC9D (var18);
      if (!(var21 < 0))
      {
        sub_0405C ();
        var24 = ((int *) var3)[0];
        var25 = ((int *) var24)[2];
        if (!(var25 == 0x00000080))
        {
          var26 = ((int *) var3)[2];
          var27 = (((var1 << 0x00000002) + var1) << 0x00000002) + 0x00009BB8;
          ((int *) var3)[2] = ((var26 & 0xFFFFFFEF) | (0x00000000 & 0x00000001));
          ((int *) var27)[2] = 0x00000000;
          ((int *) var27)[3] = 0x00000000;
        }
        var28 = *((int *) 0xBD800408);
        if ((var28 & 0x00008000) == 0x00000000)
        {
          var46 = *((unsigned short *) 0x00009C6E);
          var47 = ((int *) ((((var1 << 0x00000002) + var1) << 0x00000002) + 0x00009A50))[94];
          *((short *) 0x00009C6E) = (var46 | (0x00000001 << var1));
          if (!(var47 == 0x00000000))
          {
            sub_04A88 (var3, 0x00000001);
          }
        }
        else
        {
          var29 = ((int *) var24)[2];
          if (!(var29 == 0x00000080))
          {
            var30 = ((int *) var3)[2];
            ((int *) var3)[2] = ((var30 & 0xFFFFFF7F) | (0x00000000 & 0x00000001));
            var31 = (var1 << 0x00000005) + 0xBD800200;
            var32 = ((int *) var31)[0];
            ((int *) var31)[0] = (var32 | 0x00000001);
          }
          if (var1 != 0x00000000)
          {
            var33 = ((int *) var24)[2];
          }
          else
          {
            var24 = *((int *) 0x00009B94);
            var3 = 0x00009B94;
            var33 = ((int *) var24)[2];
          }
          if (var33 == 0x00000000)
          {
            var38 = ((int *) var24)[4];
          }
          else
          {
            var34 = ((int *) var3)[2];
            ((int *) var3)[2] = ((var34 & 0xFFFFFF7F) | (0x00000000 & 0x00000001));
            var35 = (var1 << 0x00000005) + 0xBD800000;
            var36 = ((int *) var35)[0];
            ((int *) var35)[0] = (var36 | 0x00000002);
            var37 = ((int *) var35)[0];
            ((int *) var35)[0] = (var37 | 0x00000001);
            var38 = ((int *) var24)[4];
          }
          if (!(var38 == 0x00000000))
          {
            var39 = ((int *) var38)[6];
            if (var39 == 0x00000002)
            {
              sub_04328 (var1);
            }
            else
            {
              sub_040B8 (var1);
            }
          }
        }
      }
      InterruptManagerForKernel_5F10D406 (var16);
      var5 = 0x00000000;
    }
  }
  ra = ((int *) sp)[4];
  var6 = ((int *) sp)[3];
  var7 = ((int *) sp)[2];
  var8 = ((int *) sp)[1];
  var9 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return var5;
}

/**
 * Subroutine at address 0x0000405C
 */
void sub_0405C ()
{
  var1 = *((int *) 0x000098F8);
  var2 = 0x00000000;
  if (!(var1 <= 0))
  {
    var3 = 0xBD800200;
    var4 = 0x0000980C;
    while (1) {
      var5 = ((int *) var4)[0];
      var2 = var2 + 0x00000001;
      var4 = var4 + 0x00000018;
      if (!(var5 == 0x00000080))
      {
        var6 = ((int *) var3)[0];
        ((int *) var3)[0] = (var6 | 0x00000080);
      }
      var7 = *((int *) 0x000098F8);
      var3 = var3 + 0x00000020;
      if (((var2 < var7)) != 0x00000000)
        continue;
      break;
    }
  }
  return;
}

/**
 * Subroutine at address 0x000040B8
 */
void sub_040B8 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  var1 = 0x00009B94;
  ((int *) sp)[0] = s0;
  var2 = arg1;
  ((int *) sp)[2] = ra;
  if (!(arg1 == 0x00000000))
  {
    var1 = (((arg1 << 0x00000003) + arg1) << 0x00000002) + 0x00009A50;
  }
  var3 = ((int *) var1)[2];
  if ((var3 & 0x000000C0) != 0x00000000)
  {
    sub_04278 (var2);
    var25 = ((int *) var1)[0];
    var26 = ((int *) var25)[2];
    if (var26 != 0x000000FF)
    {
      ra = ((int *) sp)[2];
    }
    else
    {
      sub_04424 (var2);
      ra = ((int *) sp)[2];
    }
  }
  else
  {
    if ((var3 & 0x00000001) != 0x00000000)
    {
      ra = ((int *) sp)[2];
    }
    else
    {
      if (var2 != 0x00000000)
      {
        var18 = 0x00000001 << var2;
        *((int *) 0xBD800414) = var18;
        var19 = (var2 << 0x00000005) + 0xBD800000;
        var20 = ((int *) var19)[0];
        if (!((var20 & 0x00000040) == 0x00000000))
        {
          var21 = ((int *) var19)[0];
          ((int *) var19)[0] = (var21 | 0x00000100);
        }
        __asm__ ("sync;");
        var22 = *((int *) 0xBD800418);
        var8 = var22 & (!var18);

      label26:
        *((int *) 0xBD800418) = var8;
      }
      else
      {
        ((int *) var1)[2] = (var3 | 0x00000008);
        var4 = *((int *) 0xBD800000);
        if (!((var4 & 0x00000040) == 0x00000000))
        {
          var5 = *((int *) 0xBD800000);
          *((int *) 0xBD800000) = (var5 | 0x00000100);
        }
        var6 = *((int *) 0xBD800000);
        if ((var6 & 0x00000040) != 0x00000000)
        {
          sub_0405C ();
          *((short *) 0x00009C70) = 0x00000001;
        }
        else
        {
          *((int *) 0xBD800414) = 0x00000001;
          __asm__ ("sync;");
          var7 = *((int *) 0xBD800418);
          var8 = (var7 & 0xFFFFFFFE) | (0x00000000 & 0x00000001);
          goto label26;
        }
      }
      var9 = ((int *) var1)[0];
      var10 = ((int *) var9)[1];
      if (var10 == 0x00000001)
      {
        *((int *) 0xBD80040C) = 0x00000020;
        __asm__ ("sync;");
        var14 = *((int *) 0xBD800410);
        var15 = *((unsigned short *) 0x00009C72);
        *((short *) 0x00009C72) = (var15 | (var10 << var2));
        *((int *) 0xBD800410) = ((var14 & 0xFFFFFFDF) | (0x00000000 & 0x00000001));
        var11 = ((int *) var1)[2];
      }
      else
      {
        var11 = ((int *) var1)[2];
      }
      ((int *) var1)[2] = (var11 | 0x00000001);
      ra = ((int *) sp)[2];
    }
  }
  var12 = ((int *) sp)[1];
  var13 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00004278
 */
void sub_04278 (int arg1)
{
  var1 = 0x00000001 << arg1;
  var2 = 0x00009B94;
  if (!(arg1 == 0x00000000))
  {
    var2 = (((arg1 << 0x00000003) + arg1) << 0x00000002) + 0x00009A50;
  }
  var3 = ((int *) var2)[2];
  if (!((var3 & 0x00000001) == 0x00000000))
  {
    ((int *) var2)[2] = ((var3 & 0xFFFFFFFE) | (0x00000000 & 0x00000001));
    var4 = *((int *) 0xBD800418);
    *((int *) 0xBD800418) = (var4 | var1);
    if (arg1 != 0x00000000)
    {
      var5 = ((int *) var2)[0];
    }
    else
    {
      *((short *) 0x00009C70) = 0x00000000;
      var5 = ((int *) var2)[0];
    }
    var6 = ((int *) var5)[1];
    if (var6 == 0x00000001)
    {
      var7 = *((unsigned short *) 0x00009C72);
      var8 = var7 & (!var1);
      *((short *) 0x00009C72) = var8;
      if (!((var8 & 0x0000FFFF) != 0x00000000))
      {
        var9 = *((int *) 0xBD800410);
        *((int *) 0xBD800410) = (var9 | 0x00000020);
      }
    }
  }
  return;
}

/**
 * Subroutine at address 0x00004328
 */
void sub_04328 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var1 = (((arg1 << 0x00000003) + arg1) << 0x00000002) + 0x00009A50;
  ((int *) sp)[3] = ra;
  var2 = ((int *) var1)[2];
  if (((var2 >> 5) & 0x00000001) != 0x00000000)
  {

  label23:
    ra = ((int *) sp)[3];

  label24:
    var15 = ((int *) sp)[2];
  }
  else
  {
    if ((var2 & 0x000000C0) != 0x00000000)
    {
      sub_04424 (arg1);
      ra = ((int *) sp)[3];
      goto label24;
    }
    else
    {
      ra = ((int *) sp)[3];
      if (((var2 >> 10) & 0x00000001) != 0x00000000)
        goto label24;
      if (((var2 >> 4) & 0x00000001) == 0x00000000)
      {

      label12:
        var8 = sub_04930 (var1);
        ra = ((int *) sp)[3];
        if (var8 < 0)
          goto label24;
        var9 = ((int *) var1)[2];
        if ((var9 & 0x00000001) != 0x00000000)
        {
          var15 = ((int *) sp)[2];
        }
        else
        {
          ((int *) var1)[2] = (var9 | 0x00000008);
          var10 = *((unsigned short *) 0x00009C6E);
          if (var10 != 0x00000000)
          {
            var14 = ((int *) var1)[2];
          }
          else
          {
            var11 = *((unsigned short *) 0x00009C70);
            if (var11 != 0x00000000)
            {
              var14 = ((int *) var1)[2];
            }
            else
            {
              var12 = (arg1 << 0x00000005) + 0xBD800200;
              var13 = ((int *) var12)[0];
              ((int *) var12)[0] = (var13 | 0x00000100);
              var14 = ((int *) var1)[2];
            }
          }
          ((int *) var1)[2] = (var14 | 0x00000001);
          goto label23;
        }
      }
      else
      {
        var5 = sub_04480 (arg1);
        ra = ((int *) sp)[3];
        if (var5 == 0x00000000)
          goto label24;
        goto label12;
      }
    }
  }
  var16 = ((int *) sp)[1];
  var17 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00004424
 */
void sub_04424 (int arg1)
{
  var1 = (((arg1 << 0x00000003) + arg1) << 0x00000002) + 0x00009A50;
  var2 = (arg1 << 0x00000005) + 0xBD800200;
  var3 = ((int *) var1)[2];
  if (!((var3 & 0x00000001) == 0x00000000))
  {
    ((int *) var1)[2] = ((var3 & 0xFFFFFFF7) | (0x00000000 & 0x00000001));
    var4 = ((int *) var2)[0];
    ((int *) var2)[0] = (var4 | 0x00000080);
    var5 = ((int *) var1)[2];
    ((int *) var1)[2] = ((var5 & 0xFFFFFFFE) | (0x00000000 & 0x00000001));
  }
  return;
}

/**
 * Subroutine at address 0x00004480
 */
int sub_04480 (int arg1)
{
  sp = sp + 0xFFFFFFC0;
  ((int *) sp)[12] = fp;
  var1 = arg1;
  ((int *) sp)[11] = s7;
  ((int *) sp)[7] = s3;
  ((int *) sp)[13] = ra;
  ((int *) sp)[10] = s6;
  var2 = (((arg1 << 0x00000002) + var1) << 0x00000002) + 0x00009BB8;
  var3 = (((arg1 << 0x00000003) + var1) << 0x00000002) + 0x00009A50;
  ((int *) sp)[9] = s5;
  ((int *) sp)[8] = s4;
  ((int *) sp)[6] = s2;
  ((int *) sp)[5] = s1;
  ((int *) sp)[4] = s0;
  var4 = ((int *) var3)[0];
  var5 = ((int *) var2)[2];
  var6 = ((int *) var2)[3];
  var7 = ((int *) var4)[4];
  ((int *) sp)[0] = 0x00000000;
  if (var5 == var6)
  {
    ((int *) var2)[2] = 0x00000000;
    var45 = 0xFFFFFFFF;
    ((int *) var2)[3] = 0x00000000;
    var62 = ((int *) var3)[2];
    var46 = (var62 & 0xFFFFFFEF) | (0x00000000 & 0x00000001);
  }
  else
  {
    var8 = ((int *) var3)[2];
    ((int *) var3)[2] = (var8 | 0x00000020);
    if (var7 == 0x00000000)
    {

    label43:
      var44 = ((int *) var3)[2];
    }
    else
    {
      var9 = ((int *) var2)[3];
      while (1) {
        var10 = ((int *) var2)[4];
        var11 = ((int *) var7)[1];
        var12 = var10 + (var9 << 0x00000003);
        var13 = ((int *) var7)[5];
        var14 = ((int *) var12)[1];
        var15 = var11 + var13;
        if (!(var14 == 0x00000000))
        {
          var16 = ((int *) var7)[2];
          var17 = ((int *) var4)[3];
          var18 = var14;
          var19 = var16 - var13;
          var20 = ((int *) var12)[0];
          if (!(((((var14 ^ var17) < 0x00000001)) & ((var14 < var19))) == 0x00000000))
          {
            var21 = ((int *) var2)[2];
            var22 = var9 + 0x00000001;
            var23 = var12 + 0x0000000C;
            if (!(var21 == var22))
            {
              var24 = var22;
              ((int *) var2)[3] = var24;
              while (1) {
                var24 = var24 + 0x00000001;
                var14 = ((int *) var23)[0];
                var25 = ((int *) var4)[3];
                var18 = var18 + var14;
                var23 = var23 + 0x00000008;
                if (((((var14 ^ var25) < 0x00000001)) & ((var18 < var19))) == 0x00000000)
                  break;
                if (!(var21 != var24))
                  break;
                ((int *) var2)[3] = var24;
                continue;
              }
            }
          }
          var26 = (var20 & 0xFFFFFFC0) | (0x00000000 & 0x0000003F);
          UtilsForKernel_BFA98062 (var26, (((((var20 + var18) + 0xFFFFFFFF) | 0x0000003F) + 0x00000001) - var26));
          SysMemForKernel_181065AB (var15, var20, var18);
          if (((0x000000D3 >> ((var15 >> 29) & 0x00000007)) & 0x00000001) != 0x00000000)
          {
            UtilsForKernel_3EE30821 (var15, var18);
            var31 = ((int *) var7)[5];
          }
          else
          {
            var31 = ((int *) var7)[5];
          }
          var32 = var31 + var18;
          ((int *) var7)[5] = var32;
          var13 = var32;
        }
        var33 = ((int *) var7)[2];
        var34 = var4;
        if (((var13 < var33)) == 0x00000000)
        {

        label27:
          sub_027F4 (var34, 0x00000000);
          if (var1 != 0x00000000)
          {
            var7 = ((int *) var4)[4];
          }
          else
          {
            var38 = ((int *) var3)[2];
            ((int *) var3)[2] = (var38 | 0x00000008);
            var39 = *((int *) 0xBD800000);
            *((int *) 0xBD800000) = (var39 | 0x00000100);
            var40 = *((int *) 0xBD800000);
            if ((var40 & 0x00000040) != 0x00000000)
            {
              sub_0405C ();
              *((short *) 0x00009C70) = 0x00000002;
            }
            var7 = ((int *) var4)[4];
          }
          var41 = ((int *) var2)[3];
        }
        else
        {
          var35 = ((int *) var4)[3];
          if (((var14 < var35)) == 0x00000000)
          {
            var41 = ((int *) var2)[3];
          }
          else
          {
            var34 = var4;
            goto label27;
          }
        }
        var42 = ((int *) var2)[2];
        var43 = var41 + 0x00000001;
        ((int *) var2)[3] = var43;
        if (var42 == var43)
        {
          ((int *) var2)[2] = 0x00000000;
          ((int *) var2)[3] = 0x00000000;
          var56 = ((int *) var3)[2];
          ((int *) var3)[2] = ((var56 & 0xFFFFFFEF) | (0x00000000 & 0x00000001));
          var57 = ((int *) var4)[4];
          if (var57 == 0x00000000)
          {
            var44 = ((int *) var3)[2];
          }
          else
          {
            ((int *) sp)[0] = 0x00000001;
            goto label43;
          }
        }
        else
        {
          if (!(var7 != 0x00000000))
            break;
          var9 = ((int *) var2)[3];
          continue;
        }
        goto label44;
      }
      goto label43;
    }

  label44:
    var45 = ((int *) sp)[0];
    var46 = (var44 & 0xFFFFFFDF) | (0x00000000 & 0x00000001);
  }
  ((int *) var3)[2] = var46;
  ra = ((int *) sp)[13];
  var47 = ((int *) sp)[12];
  var48 = ((int *) sp)[11];
  var49 = ((int *) sp)[10];
  var50 = ((int *) sp)[9];
  var51 = ((int *) sp)[8];
  var52 = ((int *) sp)[7];
  var53 = ((int *) sp)[6];
  var54 = ((int *) sp)[5];
  var55 = ((int *) sp)[4];
  sp = sp + 0x00000040;
  return var45;
}

/**
 * Subroutine at address 0x0000472C
 */
int sub_0472C (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[4] = s4;
  ((int *) sp)[2] = s2;
  var1 = arg1;
  ((int *) sp)[0] = s0;
  var2 = (((arg1 << 0x00000003) + arg1) << 0x00000002) + 0x00009A50;
  ((int *) sp)[6] = ra;
  ((int *) sp)[5] = s5;
  ((int *) sp)[3] = s3;
  ((int *) sp)[1] = s1;
  var3 = ((int *) var2)[2];
  var4 = arg2;
  if ((var3 & 0x00000300) != 0x00000000)
  {
    var44 = var3 | 0x00000100;
    if (!(var4 == 0xFFFFFFFF))
    {
      var44 = var3 | 0x00000200;
    }
    ((int *) var2)[2] = var44;
    var22 = 0xFFFFFFFF;
  }
  else
  {
    var5 = ((int *) var2)[0];
    var6 = ((int *) var5)[2];
    var7 = 0x00000000;
    if (!(var6 == 0x00000080))
    {
      var8 = ((int *) var2)[6];
      var9 = ((int *) ((var8 << 0x00000002) + var2))[4];
      var10 = (var8 < 0x00000001);
      var13 = InterruptManagerForKernel_092968F4 ();
      var14 = ((int *) var9)[0];
      var15 = var14 >> 0x0000001E;
      if (var15 == 0x00000000)
      {
        ((int *) var9)[0] = (var14 | 0xC0000000);
        var42 = ((int *) var2)[2];
        ((int *) var2)[2] = ((var42 & 0xFFFFFBFF) | (0x00000000 & 0x00000001));
        var43 = ((int *) ((var10 << 0x00000002) + var2))[4];
        ((int *) ((var1 << 0x00000005) + 0xBD800214))[0] = ((var43 >> 0) & 0x1FFFFFFF);
        ((int *) var2)[6] = var10;
        var7 = 0x00000000;
      }
      else
      {
        var7 = 0x00000000;
        if (!(var15 == 0x00000003))
        {
          var7 = 0xFFFFFFFF;
        }
      }
      InterruptManagerForKernel_3B84732D (var13);
      if (var7 == 0x00000000)
      {
        var41 = ((int *) var2)[2];
        var19 = (var41 & 0xFFFFFCFF) | (0x00000000 & 0x00000003);
      }
      else
      {
        if (var4 == 0xFFFFFFFF)
        {
          var40 = ((int *) var2)[2];
          var19 = var40 | 0x00000100;
        }
        else
        {
          var18 = ((int *) var2)[2];
          var19 = var18 | 0x00000200;
        }
      }
      ((int *) var2)[2] = var19;
    }
    if (var1 != 0x00000000)
    {
      var20 = ((int *) var2)[0];
    }
    else
    {
      var2 = 0x00009B94;
      var20 = *((int *) 0x00009B94);
    }
    var21 = ((int *) var20)[2];
    var22 = 0x00000000 | var7;
    if (!(var21 == 0x00000000))
    {
      var23 = (var1 << 0x00000005) + 0xBD800000;
      var24 = ((int *) var23)[0];
      var25 = ((int *) var2)[4];
      ((int *) var23)[0] = ((var24 & 0xFFFFFFF7) | (0x00000000 & 0x00000001));
      var26 = ((int *) var25)[0];
      var27 = var26 >> 0x0000001E;
      if (var27 == 0x00000000)
      {
        ((int *) var25)[0] = (var26 | 0xC0000000);
        var39 = ((int *) var2)[2];
        ((int *) var2)[2] = ((var39 & 0xFFFFFBFF) | (0x00000000 & 0x00000001));
        var38 = ((int *) var2)[2];

      label33:
        var28 = 0x00000000;
        var30 = (var38 & 0xFFFFFCFF) | (0x00000000 & 0x00000003);
      }
      else
      {
        if (var27 == 0x00000003)
        {
          var38 = ((int *) var2)[2];
          goto label33;
        }
        else
        {
          var28 = 0xFFFFFFFF;
          if (var4 == 0xFFFFFFFF)
          {
            var37 = ((int *) var2)[2];
            var30 = var37 | 0x00000100;
          }
          else
          {
            var29 = ((int *) var2)[2];
            var30 = var29 | 0x00000200;
          }
        }
      }
      ((int *) var2)[2] = var30;
      var22 = var28 | var7;
    }
  }
  ra = ((int *) sp)[6];
  var31 = ((int *) sp)[5];
  var32 = ((int *) sp)[4];
  var33 = ((int *) sp)[3];
  var34 = ((int *) sp)[2];
  var35 = ((int *) sp)[1];
  var36 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return var22;
}

/**
 * Subroutine at address 0x00004930
 */
int sub_04930 (int arg1)
{
  var1 = ((int *) arg1)[0];
  var2 = ((int *) arg1)[6];
  var3 = arg1;
  var4 = ((int *) var1)[0];
  var5 = ((int *) var4)[1];
  var6 = ((int *) var1)[3];
  var7 = ((int *) ((var2 << 0x00000002) + var3))[4];
  var8 = ((int *) var1)[4];
  if (var5 != 0x00000000)
  {
    var9 = ((int *) var3)[2];
    var15 = (var9 >> 10) & 0x00000001;

  label7:
    var11 = 0xFFFFFFFF;
    if (!(var15 != 0x00000000))
    {
      if (var8 == 0x00000000)
      {
        ((int *) var3)[2] = ((var9 & 0xFFFFFFF7) | (0x00000000 & 0x00000001));
        var25 = (var5 << 0x00000005) + 0xBD800200;
        var26 = ((int *) var25)[0];
        ((int *) var25)[0] = (var26 | 0x00000080);
      }
      else
      {
        var16 = ((int *) var8)[5];
        var17 = ((int *) var8)[2];
        var18 = ((int *) var8)[9];
        var19 = var17 - var16;
        var11 = (((var6 < var19))) ? var6 : var19;
        if (var11 != 0x00000000)
        {

        label13:
          var21 = ((int *) var7)[0];
          ((int *) var7)[0] = ((((var21 & 0x3FFFFFFF) | (var15 & 0x00000003)) & 0xCFFFFFFF) | (var15 & 0x00000003));
          ((short *) var7)[0] = 0x00000000;
          var22 = ((int *) var7)[0];
          ((int *) var7)[2] = (var18 + var16);
          ((int *) var7)[0] = (var22 | 0x08000000);
          var23 = ((int *) var7)[2];
          ((int *) ((var5 << 0x00000005) + 0xBD800214))[0] = ((var7 >> 0) & 0x1FFFFFFF);
          var24 = ((int *) var3)[2];
          ((int *) var3)[2] = (var24 | 0x00000400);
        }
        else
        {
          var20 = ((int *) var8)[3];
          if (!(var20 != 0x00000001))
            goto label13;
        }
      }
    }
  }
  else
  {
    var9 = ((int *) var3)[2];
    if (((var9 >> 2) & 0x00000001) == 0x00000000)
    {
      var15 = (var9 >> 10) & 0x00000001;
      goto label7;
    }
    else
    {
      ((int *) var3)[2] = (var9 | 0x00000400);
      var10 = ((int *) var7)[0];
      ((int *) var7)[0] = ((((var10 & 0x3FFFFFFF) | (var5 & 0x00000003)) & 0xCFFFFFFF) | (var5 & 0x00000003));
      var11 = 0x00000000;
      ((short *) var7)[0] = 0x00000000;
      var12 = ((int *) var7)[0];
      ((int *) var7)[0] = (var12 | 0x08000000);
      var13 = *((int *) 0x00009BB8);
      ((int *) var7)[2] = ((var13 >> 0) & 0x1FFFFFFF);
      var14 = ((int *) var7)[2];
      *((int *) 0xBD800214) = ((var7 >> 0) & 0x1FFFFFFF);
    }
  }
  return var11;
}

/**
 * Subroutine at address 0x00004A88
 */
void sub_04A88 (int arg1, int arg2)
{
  var1 = arg1;
  var2 = ((int *) arg1)[0];
  var3 = ((int *) var1)[6];
  var4 = ((int *) var2)[0];
  var5 = ((int *) var4)[1];
  var6 = (((var5 << 0x00000002) + var5) << 0x00000002) + 0x00009BB8;
  var7 = ((int *) ((var3 << 0x00000002) + var1))[4];
  if (arg2 == 0x00000000)
  {
    if (var5 != 0x00000000)
    {
      var14 = ((int *) var6)[2];
    }
    else
    {
      ((int *) var6)[2] = 0x00000000;
      ((int *) var6)[3] = 0x00000000;
      var14 = ((int *) var6)[2];
    }
    if (((var14 < 0x00000010)) != 0x00000000)
    {
      var15 = ((int *) var6)[4];
    }
    else
    {
      ((int *) var6)[3] = 0x00000000;
      var14 = 0x00000000;
      ((int *) var6)[2] = 0x00000000;
      var15 = ((int *) var6)[4];
    }
    var8 = var15 + (var14 << 0x00000003);
  }
  else
  {
    var8 = ((int *) var6)[4];
  }
  var9 = ((int *) var7)[0];
  ((int *) var7)[0] = ((var9 >> 0) & 0x0FFFFFFF);
  ((short *) var7)[0] = 0x00000000;
  var10 = ((int *) var7)[0];
  ((int *) var7)[0] = (var10 | 0x08000000);
  var11 = ((int *) var8)[0];
  ((int *) var7)[2] = ((var11 >> 0) & 0x1FFFFFFF);
  var12 = ((int *) var7)[2];
  ((int *) ((var5 << 0x00000005) + 0xBD800214))[0] = ((var7 >> 0) & 0x1FFFFFFF);
  var13 = ((int *) var1)[2];
  ((int *) var1)[2] = (var13 | 0x00000400);
  return;
}

/**
 * Subroutine at address 0x00004B60
 */
void sub_04B60 ()
{
  sp = sp + 0xFFFFFFC0;
  ((int *) sp)[13] = ra;
  ((int *) sp)[12] = fp;
  ((int *) sp)[11] = s7;
  ((int *) sp)[10] = s6;
  ((int *) sp)[9] = s5;
  ((int *) sp)[8] = s4;
  ((int *) sp)[7] = s3;
  ((int *) sp)[6] = s2;
  ((int *) sp)[5] = s1;
  ((int *) sp)[4] = s0;
  var1 = *((int *) 0xBD800414);
  var2 = *((int *) 0xBD800418);
  ra = ((int *) sp)[13];
  if (var1 != 0x00000000)
  {
    var12 = 0x00000000;
    var15 = InterruptManagerForKernel_092968F4 ();
    var16 = *((int *) 0x000098F8);
    ((int *) sp)[0] = var15;
    *((int *) 0xBD800414) = var1;
    if (!(var16 <= 0))
    {
      var17 = 0x00000000;
      while (1) {
        var18 = var12 << 0x00000005;
        var19 = 0x00000001 << var12;
        var20 = ((int *) (var18 + 0xBD800004))[0];
        var21 = (var12) ? (var17 + 0x00009A50) : 0x00009B94;
        if ((var1 & var19) == 0x00000000)
        {
          if ((var2 & var19) != 0x00000000)
          {
            var26 = *((int *) 0x000098F8);
          }
          else
          {
            var86 = ((int *) (var18 + 0xBD800000))[0];
            if ((var20 & 0x00000680) == 0x00000000)
            {
              var26 = *((int *) 0x000098F8);
            }
            else
            {
              var87 = ((int *) var21)[4];
              var88 = ((int *) var87)[0];
              if ((var88 >> 0x0000001E) == 0x00000002)
              {
                if ((var86 & 0x00000008) != 0x00000000)
                {

                label18:
                  var91 = ThreadManForKernel_6652B8CA (0x000001F4, 0x00004FEC, var21);
                  ((int *) var21)[8] = var91;

                label35:
                  var26 = *((int *) 0x000098F8);
                }
                else
                {
                  var92 = *((int *) 0xBD800414);
                  if (((var92 >> var12) & 0x00000001) != 0x00000000)
                  {
                    var26 = *((int *) 0x000098F8);
                  }
                  else
                  {

                  label32:
                    sub_05394 (var12);
                    var26 = *((int *) 0x000098F8);
                  }
                }
              }
              else
              {
                goto label18;
              }
            }
          }
        }
        else
        {
          if ((var20 & 0x00000040) != 0x00000000)
            goto label32;
          if ((var20 & 0x00000680) == 0x00000000)
          {
            var26 = *((int *) 0x000098F8);
          }
          else
          {
            var22 = ((int *) var21)[4];
            var23 = ((int *) var22)[0];
            var24 = var23 >> 0x0000001E;
            if (var24 == 0x00000002)
              goto label32;
            var25 = ((int *) (var18 + 0xBD800000))[0];
            if ((var25 & 0x00000008) != 0x00000000)
            {
              var26 = *((int *) 0x000098F8);
            }
            else
            {
              if (!(var24 == 0x00000001))
                goto label35;
              sceDdr_driver_87D86769 (0x00000001);
              var82 = ((int *) var21)[4];
              var83 = ((int *) var82)[0];
              if (!((var83 >> 0x0000001E) != 0x00000002))
                goto label32;
              var26 = *((int *) 0x000098F8);
            }
          }
        }
        var12 = var12 + 0x00000001;
        var17 = var17 + 0x00000024;
        if (((var12 < var26)) != 0x00000000)
          continue;
        break;
      }
    }
    var27 = (var1 & 0xFFFF0000) | (0x00000000 & 0x0000FFFF);
    if (var27 == 0x00000000)
    {
      var57 = *((int *) 0x000098F8);
      var58 = 0x00000000;
      if (!(var57 <= 0))
      {
        var59 = 0x00000000;
        var60 = 0xBD800204;
        while (1) {
          var61 = var58 + 0x00000010;
          if ((var2 & (0x00000001 << var61)) != 0x00000000)
          {
            var76 = *((int *) 0x000098F8);
          }
          else
          {
            var62 = ((int *) var60)[0];
            var63 = *((int *) 0xBD800404);
            if ((var62 & 0x000002B0) == 0x00000000)
            {
              var76 = *((int *) 0x000098F8);
            }
            else
            {
              var64 = var59 + 0x00009A50;
              var65 = ((int *) var64)[6];
              var66 = ((int *) ((var65 << 0x00000002) + var64))[4];
              var67 = ((int *) var66)[0];
              if ((var67 >> 0x0000001E) == 0x00000002)
              {
                var70 = var63 & 0x00000004;

              label50:
                if (var70 != 0x00000000)
                {

                label58:
                  var75 = ThreadManForKernel_6652B8CA (0x000001F4, 0x00005094, var64);
                  ((int *) var64)[8] = var75;

                label61:
                  var76 = *((int *) 0x000098F8);
                }
                else
                {
                  var77 = *((int *) 0xBD800414);
                  if (((var77 >> var61) & 0x00000001) != 0x00000000)
                  {
                    var76 = *((int *) 0x000098F8);
                  }
                  else
                  {
                    sub_054DC (var58);
                    var1 = var1 | (0x00000001 << var61);
                    goto label61;
                  }
                }
              }
              else
              {
                if (var58 != 0x00000000)
                {

                label49:
                  var71 = ((int *) (var64 + ((var65) ? 0x00000010 : 0x00000014)))[0];
                  var72 = ((int *) var71)[0];
                  var70 = var63 & 0x00000004;
                  if ((var72 >> 0x0000001E) == 0x00000002)
                    goto label50;
                  goto label58;
                }
                else
                {
                  var68 = *((int *) 0x00009C80);
                  var69 = ((int *) var68)[0];
                  var70 = var63 & 0x00000004;
                  if ((var69 >> 0x0000001E) == 0x00000002)
                    goto label50;
                  goto label49;
                }
              }
            }
          }
          var58 = var58 + 0x00000001;
          var60 = var60 + 0x00000020;
          var59 = var59 + 0x00000024;
          if (((var58 < var76)) != 0x00000000)
            continue;
          break;
        }
        var27 = (var1 & 0xFFFF0000) | (0x00000000 & 0x0000FFFF);
      }
    }
    else
    {
      var28 = *((int *) 0x000098F8);
      var29 = 0x00000000;
      if (!(var28 <= 0))
      {
        var30 = 0x00000000;
        while (1) {
          if ((var1 & (0x00000001 << (var29 + 0x00000010))) == 0x00000000)
          {
            var40 = *((int *) 0x000098F8);
          }
          else
          {
            var31 = var30 + 0x00009A50;
            var32 = ((int *) var31)[6];
            var33 = ((int *) ((var32 << 0x00000002) + var31))[4];
            var34 = ((int *) var33)[0];
            if ((var34 >> 0x0000001E) == 0x00000002)
            {

            label82:
              sub_054DC (var29);
              var40 = *((int *) 0x000098F8);
            }
            else
            {
              if (var29 != 0x00000000)
              {

              label71:
                var37 = ((int *) (var31 + ((var32) ? 0x00000010 : 0x00000014)))[0];
                var38 = ((int *) var37)[0];
                if ((var38 >> 0x0000001E) == 0x00000002)
                  goto label82;
                var39 = *((int *) 0xBD800404);
                if ((var39 & 0x00000004) == 0x00000000)
                {
                  sceDdr_driver_87D86769 (0x00000001);
                  var49 = ((int *) var31)[4];
                  var50 = ((int *) var49)[0];
                  if ((var50 >> 0x0000001E) == 0x00000002)
                    goto label82;
                  if (var29 != 0x00000000)
                  {
                    var53 = ((int *) var31)[5];

                  label80:
                    var54 = ((int *) var53)[0];
                    if (!((var54 >> 0x0000001E) != 0x00000002))
                      goto label82;
                    var40 = *((int *) 0x000098F8);
                  }
                  else
                  {
                    var51 = *((int *) 0x00009C80);
                    var52 = ((int *) var51)[0];
                    if ((var52 >> 0x0000001E) == 0x00000002)
                      goto label82;
                    var53 = ((int *) var31)[5];
                    goto label80;
                  }
                }
                else
                {
                  var40 = *((int *) 0x000098F8);
                }
              }
              else
              {
                var35 = *((int *) 0x00009C80);
                var36 = ((int *) var35)[0];
                if ((var36 >> 0x0000001E) == 0x00000002)
                  goto label82;
                goto label71;
              }
            }
          }
          var29 = var29 + 0x00000001;
          var30 = var30 + 0x00000024;
          if (((var29 < var40)) != 0x00000000)
            continue;
          break;
        }
      }
    }
    var41 = ((int *) sp)[0];
    InterruptManagerForKernel_5F10D406 (var41);
    if (var27 == 0x00000000)
    {
      ra = ((int *) sp)[13];
    }
    else
    {
      var44 = *((int *) 0xBD800404);
      *((int *) 0xBD800404) = (var44 | 0x00000004);
      __asm__ ("sync;");
      sub_06530 ();
      ra = ((int *) sp)[13];
    }
  }
  var3 = ((int *) sp)[12];
  var4 = ((int *) sp)[11];
  var5 = ((int *) sp)[10];
  var6 = ((int *) sp)[9];
  var7 = ((int *) sp)[8];
  var8 = ((int *) sp)[7];
  var9 = ((int *) sp)[6];
  var10 = ((int *) sp)[5];
  var11 = ((int *) sp)[4];
  sp = sp + 0x00000040;
  return;
}

/**
 * Subroutine at address 0x00004FEC
 */
void sub_04FEC (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var1 = ((int *) arg1)[0];
  var2 = arg1;
  var3 = ((int *) var1)[0];
  var4 = ((int *) var3)[1];
  var5 = 0x00000000;
  var6 = var4 << 0x00000005;
  var7 = ((int *) (var6 + 0xBD800004))[0];
  var8 = ((int *) (var6 + 0xBD800000))[0];
  if ((var7 & 0x00000680) == 0x00000000)
  {
    ((int *) var2)[8] = 0x00000000;

  label11:
    ra = ((int *) sp)[0];
  }
  else
  {
    var9 = ((int *) var2)[4];
    var10 = ((int *) var9)[0];
    var5 = 0x000001F4;
    if ((var10 >> 0x0000001E) != 0x00000002)
      goto label11;
    ra = ((int *) sp)[0];
    if (!((var8 & 0x00000008) != 0x00000000))
    {
      var11 = *((int *) 0xBD800414);
      if (((var11 >> var4) & 0x00000001) == 0x00000000)
      {
        ((int *) var2)[8] = 0x00000000;
        sub_05394 (var4);
        var5 = 0x00000000;
      }
      else
      {
        var5 = 0x00000000;
      }
      goto label11;
    }
  }
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00005094
 */
void sub_05094 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var1 = ((int *) arg1)[0];
  var2 = arg1;
  var3 = ((int *) var1)[0];
  var4 = ((int *) var3)[1];
  var5 = ((int *) ((var4 << 0x00000005) + 0xBD800204))[0];
  var6 = *((int *) 0xBD800404);
  if ((var5 & 0x000002B0) == 0x00000000)
  {
    ((int *) var2)[8] = 0x00000000;
  }
  else
  {
    var7 = ((int *) var2)[6];
    var8 = ((int *) ((var7 << 0x00000002) + var2))[4];
    var9 = ((int *) var8)[0];
    if ((var9 >> 0x0000001E) == 0x00000002)
    {
      var14 = var6 & 0x00000004;

    label12:
      if (!(var14 != 0x00000000))
      {
        var15 = *((int *) 0xBD800414);
        if (((var15 >> (var4 + 0x00000010)) & 0x00000001) == 0x00000000)
        {
          ((int *) var2)[8] = 0x00000000;
          sub_054DC (var4);
          var18 = *((int *) 0xBD800404);
          *((int *) 0xBD800404) = (var18 | 0x00000004);
          __asm__ ("sync;");
          sub_06530 ();
        }
        else
        {
        }
      }
    }
    else
    {
      if (var4 != 0x00000000)
      {

      label10:
        var12 = ((int *) (var2 + ((var7) ? 0x00000010 : 0x00000014)))[0];
        var13 = ((int *) var12)[0];
        if ((var13 >> 0x0000001E) == 0x00000002)
        {
          var14 = var6 & 0x00000004;
          goto label12;
        }
        else
        {
        }
      }
      else
      {
        var10 = *((int *) 0x00009C80);
        var11 = ((int *) var10)[0];
        if (!((var11 >> 0x0000001E) == 0x00000002))
          goto label10;
        var14 = var6 & 0x00000004;
        goto label12;
      }
    }
  }
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000051AC
 */
void sub_051AC ()
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[5] = s5;
  ((int *) sp)[7] = ra;
  ((int *) sp)[6] = s6;
  ((int *) sp)[4] = s4;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var1 = *((int *) 0x000098EC);
  if (!(var1 == 0x00000010))
  {
    *((int *) 0x000098E0) = 0xFFFFFFFF;
    var2 = 0x00009A50;
    *((short *) 0x00009C72) = 0x00000000;
    *((short *) 0x00009C6C) = 0x00000000;
    var3 = 0x00000009;
    *((short *) 0x00009C6E) = 0x00000000;
    *((short *) 0x00009C70) = 0x00000000;
    while (1) {
      var4 = var2;
      var5 = 0x00000001;
      while (1) {
        var6 = ((int *) var4)[4];
        var5 = var5 + 0xFFFFFFFF;
        var7 = ((int *) var6)[0];
        ((int *) var6)[0] = ((var7 & 0x3FFFFFFF) | (0x00000003 & 0x00000003));
        var8 = ((int *) var4)[4];
        var4 = var4 + 0x00000004;
        var9 = ((int *) var8)[0];
        ((int *) var8)[0] = (var9 | 0x08000000);
        if (var5 >= 0)
          continue;
        break;
      }
      var10 = ((int *) var2)[0];
      ((int *) var2)[6] = 0x00000000;
      ((int *) var2)[2] = 0x00000000;
      ((int *) var10)[2] = 0x000000FF;
      var11 = ((int *) var2)[8];
      ((int *) var2)[3] = 0x00000000;
      if (!(var11 <= 0))
      {
        ThreadManForKernel_7E65B999 (var11);
        ((int *) var2)[8] = 0x00000000;
      }
      var3 = var3 + 0xFFFFFFFF;
      var2 = var2 + 0x00000024;
      if (var3 >= 0)
        continue;
      break;
    }
    var14 = *((int *) 0x00009994);
    var15 = *((int *) 0x000098FC);
    var16 = ((var14 ^ 0x00000001)) ? 0x000000A8 : 0x000000A0;
    *((int *) 0xBD800400) = (!(var15) ? (var16 | 0x00000001) : var16);
    *((int *) 0xBD800404) = 0x00000610;
    *((int *) 0xBD80041C) = 0x00000000;
    var17 = *((int *) 0xBD80040C);
    *((int *) 0xBD80040C) = var17;
    var18 = *((int *) 0xBD800414);
    *((int *) 0xBD800414) = var18;
    *((int *) 0xBD800410) = 0xFFFFFFB7;
    *((int *) 0xBD800418) = 0xFFFFFFFF;
    __asm__ ("sync;");
    InterruptManagerForKernel_4D6E7305 (0x0000001A);
    var23 = sceSysreg_driver_9A6E7BB8 ();
    if ((var23 & 0x00000008) != 0x00000000)
    {
      sceSysreg_driver_EC03F6E2 (0x00000008);
    }
    __asm__ ("sync;");
    InterruptManagerForKernel_4D6E7305 (0x00000038);
    sceSysreg_driver_1561BCD2 ();
    var28 = *((int *) 0x000098FC);
    *((int *) 0xBD800404) = 0x00000210;
    if (var28 == 0x00000000)
    {
      sub_05EC0 (0x00000001);
    }
    else
    {
    }
    *((int *) 0x00009C78) = 0xFFFFFFFF;
  }
  ra = ((int *) sp)[7];
  var29 = ((int *) sp)[6];
  var30 = ((int *) sp)[5];
  var31 = ((int *) sp)[4];
  var32 = ((int *) sp)[3];
  var33 = ((int *) sp)[2];
  var34 = ((int *) sp)[1];
  var35 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00005394
 */
void sub_05394 (int arg1)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  var1 = arg1 << 0x00000005;
  ((int *) sp)[4] = ra;
  ((int *) sp)[0] = s0;
  var2 = ((int *) (var1 + 0xBD800004))[0];
  var3 = 0x00009B94;
  var4 = var2 & 0xFFFFF93F;
  if (!(arg1 == 0x00000000))
  {
    var3 = (((arg1 << 0x00000003) + arg1) << 0x00000002) + 0x00009A50;
  }
  if ((var2 & 0x000006C0) == 0x00000000)
  {

  label20:
    var11 = ((int *) var3)[8];
  }
  else
  {
    var5 = var2 & 0x00000080;
    if (!((var2 & 0x00000200) == 0x00000000))
    {
      ((int *) (var1 + 0xBD800004))[0] = (var4 | 0x00000200);
      var5 = var2 & 0x00000080;
    }
    var6 = var2 & 0x00000400;
    if (!(var5 == 0x00000000))
    {
      ((int *) (var1 + 0xBD800004))[0] = (var4 | 0x00000080);
      var6 = var2 & 0x00000400;
    }
    if (var6 != 0x00000000)
    {
      var18 = var1 + 0xBD800004;
      ((int *) var18)[0] = (var4 | 0x00000400);
      sub_0671C (var3);
      ((int *) var18)[0] = (var4 | 0x00000040);
      var2 = 0x00000000;
    }
    if ((var2 & 0x00000040) == 0x00000000)
    {
      var11 = ((int *) var3)[8];
    }
    else
    {
      var7 = ((int *) var3)[0];
      var8 = ((int *) var7)[1];
      if (!(var8 == 0x00000001))
      {
        sub_065F8 (var3);
      }
      ((int *) (var1 + 0xBD800004))[0] = (var4 | 0x00000040);
      goto label20;
    }
  }
  ra = ((int *) sp)[4];
  if (!(var11 <= 0))
  {
    ThreadManForKernel_7E65B999 (var11);
    ((int *) var3)[8] = 0x00000000;
    ra = ((int *) sp)[4];
  }
  var14 = ((int *) sp)[3];
  var15 = ((int *) sp)[2];
  var16 = ((int *) sp)[1];
  var17 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x000054DC
 */
void sub_054DC (int arg1)
{
  sp = sp + 0xFFFFFFD0;
  ((int *) sp)[8] = fp;
  ((int *) sp)[5] = s5;
  ((int *) sp)[4] = s4;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  var1 = arg1;
  ((int *) sp)[9] = ra;
  var2 = var1 << 0x00000005;
  ((int *) sp)[7] = s7;
  var3 = var2 + 0xBD800204;
  var4 = var1 << 0x00000003;
  ((int *) sp)[6] = s6;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var5 = ((int *) var3)[0];
  var6 = var5 & 0xFFFFFD4F;
  if ((var5 & 0x000002B0) == 0x00000000)
  {

  label51:
    var15 = var4 + var1;
  }
  else
  {
    var7 = var5 & 0x00000080;
    if (!((var5 & 0x00000200) == 0x00000000))
    {
      ((int *) var3)[0] = (var6 | 0x00000200);
      var7 = var5 & 0x00000080;
    }
    var8 = var5 & 0x00000010;
    if (!(var7 == 0x00000000))
    {
      ((int *) var3)[0] = (var6 | 0x00000080);
      var8 = var5 & 0x00000010;
    }
    var4 = var1 << 0x00000003;
    if (var8 == 0x00000000)
    {

    label15:
      var14 = var5 & 0x00000020;
    }
    else
    {
      ((int *) var3)[0] = (var6 | 0x00000010);

    label9:
      sub_06900 ((((var4 + var1) << 0x00000002) + 0x00009A50));
      var11 = *((unsigned short *) 0x00009C6C);
      var12 = *((unsigned short *) 0x00009C6E);
      var13 = *((unsigned short *) 0x00009C70);
      if (!(((var13 | (var11 | var12)) & 0x0000FFFF) != 0x00000000))
        goto label15;
      sub_061E8 ();
      var14 = var5 & 0x00000020;
    }
    var15 = var4 + var1;
    if (!(var14 == 0x00000000))
    {
      var16 = *((int *) 0x00009C80);
      var17 = ((int *) var16)[0];
      if ((var17 >> 0x0000001E) == 0x00000002)
      {

      label19:
        ((int *) (var2 + 0xBD800204))[0] = (var6 | 0x00000020);
        *((short *) 0x00009C70) = 0x00000000;
        var24 = sub_026D4 (var1);
        var25 = var2 + 0xBD800000;
        var26 = ((int *) var25)[0];
        ((int *) var25)[0] = (var26 | 0x00000002);
        var27 = (((var1 << 0x00000002) + var1) << 0x00000002) + 0x00009A50;
        var28 = *((int *) 0x00009A58);
        var29 = *((int *) 0x00009B9C);
        *((int *) 0x00009A58) = ((((var28 & 0xFFFFFFFE) | (0x00000000 & 0x00000001)) & 0xFFFFFFFB) | (0x00000000 & 0x00000001));
        *((int *) 0x00009B9C) = ((var29 & 0xFFFFFFFE) | (0x00000000 & 0x00000001));
        ((int *) var27)[93] = 0x00000000;
        ((int *) var27)[92] = 0x00000000;
        var30 = *((int *) 0x00009A58);
        if ((var30 & 0x000000C0) == 0x00000080)
        {
          var70 = *((unsigned short *) 0x00009C6E);
          *((short *) 0x00009C6E) = (var70 & (!(0x00000001 << var1)));
          var71 = *((int *) 0x00009B9C);
          *((int *) 0x00009A58) = ((var30 & 0xFFFFFF7F) | (0x00000000 & 0x00000001));
          *((int *) 0x00009B9C) = ((var71 & 0xFFFFFF7F) | (0x00000000 & 0x00000001));
        }
        var33 = sub_06148 ();
        if (!(var33 < 0))
        {
          var36 = sub_01B0C ();
          if (var36 < 0)
          {
            var69 = sub_03E34 (var1);
          }
          else
          {
            var37 = *((unsigned short *) 0x0000993A);
            if (var37 != 0x00000000)
            {
              var62 = *((char *) 0x00009934);
              if (var62 >= 0)
              {
              }
              else
              {
                var63 = *((int *) 0x00009A58);
                *((int *) 0x00009A58) = (var63 | 0x00000004);
                var66 = sub_04930 (0x00009A50);
              }
            }
            else
            {
              var38 = *((int *) 0x00009B9C);
              *((int *) 0x00009B9C) = (var38 | 0x00000008);
              var39 = ((int *) var25)[0];
              ((int *) var25)[0] = (var39 | 0x00000100);
              var40 = ((int *) var25)[0];
              if ((var40 & 0x00000040) != 0x00000000)
              {
                sub_0405C ();
                *((short *) 0x00009C70) = 0x00000002;
              }
            }
          }
        }
        var41 = *((unsigned short *) 0x00009C6C);
        var42 = *((unsigned short *) 0x00009C6E);
        var43 = *((unsigned short *) 0x00009C70);
        if (((var43 | (var41 | var42)) & 0x0000FFFF) != 0x00000000)
        {
          sub_061E8 ();
          var44 = *((int *) 0x00009A58);
        }
        else
        {
          var44 = *((int *) 0x00009A58);
        }
        *((int *) 0x00009A58) = (var44 | 0x00000008);
        goto label51;
      }
      else
      {
        var18 = ((var4 + var1) << 0x00000002) + 0x00009A50;
        var19 = ((int *) var18)[6];
        var20 = ((int *) ((var19 << 0x00000002) + var18))[4];
        var21 = ((int *) var20)[0];
        var5 = (var5 & 0xFFFFFFDF) | (0x00000000 & 0x00000001);
        if ((var21 >> 0x0000001E) == 0x00000002)
          goto label9;
        goto label19;
      }
    }
  }
  var45 = (var15 << 0x00000002) + 0x00009A50;
  var46 = ((int *) var45)[8];
  ra = ((int *) sp)[9];
  if (!(var46 <= 0))
  {
    ThreadManForKernel_7E65B999 (var46);
    ((int *) var45)[8] = 0x00000000;
    ra = ((int *) sp)[9];
  }
  var49 = ((int *) sp)[8];
  var50 = ((int *) sp)[7];
  var51 = ((int *) sp)[6];
  var52 = ((int *) sp)[5];
  var53 = ((int *) sp)[4];
  var54 = ((int *) sp)[3];
  var55 = ((int *) sp)[2];
  var56 = ((int *) sp)[1];
  var57 = ((int *) sp)[0];
  sp = sp + 0x00000030;
  return;
}

/**
 * Subroutine at address 0x000057FC
 */
void sub_057FC (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[3] = ra;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var3 = sceSyscon_driver_FD5C58CB ();
  var4 = var3;
  var7 = InterruptManagerForKernel_092968F4 ();
  if (arg1 == 0x00000000)
  {
    sceSysreg_driver_87B61303 ();
    var23 = sceSysreg_driver_E2A5D1EE ();
    if (!(((var23 & 0xFFE00000) | (0x00000000 & 0x001FFFFF)) != 0x00800000))
    {
      if (!((((((var4 >> 16) & 0x000000FF) + 0xFFFFFFCE) < 0x0000000E)) != 0x00000000))
      {
        var24 = *((int *) 0xBC1000C4);
        *((int *) 0xBC1000C4) = ((var24 & 0xFFFFFFFE) | (0x00000000 & 0x00000001));
      }
    }
  }
  else
  {
    var10 = sceSysreg_driver_E2A5D1EE ();
    if (((var10 & 0xFFE00000) | (0x00000000 & 0x001FFFFF)) == 0x00800000)
    {
      if (!((((((var4 >> 16) & 0x000000FF) + 0xFFFFFFCE) < 0x0000000E)) != 0x00000000))
      {
        var18 = *((int *) 0xBC1000C4);
        *((int *) 0xBC1000C4) = (var18 | 0x00000001);
      }
    }
    sceSysreg_driver_6F3B6D7D ();
  }
  InterruptManagerForKernel_5F10D406 (var7);
  ra = ((int *) sp)[3];
  var15 = ((int *) sp)[2];
  var16 = ((int *) sp)[1];
  var17 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000058D8
 */
void sub_058D8 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  var1 = arg1;
  ((int *) sp)[0] = s0;
  ((int *) sp)[2] = ra;
  var2 = 0x00000009;
  var5 = sceSysreg_driver_E2A5D1EE ();
  if (((var5 & 0xFFE00000) | (0x00000000 & 0x001FFFFF)) == 0x00800000)
  {
    var18 = InterruptManagerForKernel_092968F4 ();
    if (var1 == 0x00000000)
    {
      var23 = *((int *) 0xBC1000F0);
      var20 = (var23 & 0xFFFFFFBF) | (0x00000000 & 0x00000001);
    }
    else
    {
      var19 = *((int *) 0xBC1000F0);
      var20 = var19 | 0x00000040;
    }
    *((int *) 0xBC1000F0) = var20;
    var2 = 0x00000001;
    InterruptManagerForKernel_5F10D406 (var18);
  }
  if (var1 == 0x00000000)
  {
    sceSysreg_driver_1D233EF9 ();
    sceSysreg_driver_6C0EE043 (var2);
    ra = ((int *) sp)[2];
  }
  else
  {
    sceSysreg_driver_D7AD9705 ();
    sceSysreg_driver_84A279A4 (var2);
    ra = ((int *) sp)[2];
  }
  var10 = ((int *) sp)[1];
  var11 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x0000598C
 */
int sub_0598C ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var1 = 0x00009A50;
  *((int *) 0x00009C80) = ((0xA0000000 & 0xE0000000) | (0x00009CC0 & 0x1FFFFFFF));
  var2 = 0x00000000;
  while (1) {
    var3 = (var2 << 0x00000005) + 0x00009CD0;
    var4 = var1;
    var5 = 0x00000001;
    while (1) {
      var6 = (0xA0000000 & 0xE0000000) | (var3 & 0x1FFFFFFF);
      ((int *) var4)[4] = var6;
      var5 = var5 + 0xFFFFFFFF;
      var3 = var3 + 0x00000010;
      var7 = ((int *) var6)[0];
      ((int *) var6)[0] = ((var7 & 0x3FFFFFFF) | (0x00000003 & 0x00000003));
      var8 = ((int *) var4)[4];
      var9 = ((int *) var8)[0];
      ((int *) var8)[0] = (var9 | 0x08000000);
      var10 = ((int *) var4)[4];
      var4 = var4 + 0x00000004;
      ((int *) var10)[3] = ((var10 >> 0) & 0x1FFFFFFF);
      if (var5 >= 0)
        continue;
      break;
    }
    var2 = var2 + 0x00000001;
    ((int *) var1)[6] = 0x00000000;
    var1 = var1 + 0x00000024;
    if (((var2 < 0x0000000A)) != 0x00000000)
      continue;
    break;
  }
  var11 = 0x00009804;
  var12 = 0x00009A50;
  var13 = 0x00000008;
  while (1) {
    var13 = var13 + 0xFFFFFFFF;
    ((int *) var12)[0] = var11;
    var11 = var11 + 0x00000018;
    ((int *) var12)[8] = 0x00000000;
    var12 = var12 + 0x00000024;
    if (var13 >= 0)
      continue;
    break;
  }
  *((int *) 0x00009C7C) = 0x0003D090;
  *((int *) 0x00009B94) = 0x00009804;
  *((int *) 0x00009C78) = 0xFFFFFFFF;
  var16 = sub_05A98 ();
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return (MIN (var16, 0x00000000));
}

/**
 * Subroutine at address 0x00005A98
 */
int sub_05A98 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[2] = s2;
  var1 = 0x00000000;
  var2 = *((int *) 0x00009990);
  ((int *) sp)[3] = ra;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  if (var2 != 0x00000000)
  {
    sub_089CC ();
    var10 = InterruptManagerForKernel_58DD8978 (0x0000001A, 0x00000002, 0x00006CF0, 0x00009A50, 0x00000000);
    var11 = var10;
    if (var10 < 0)
    {

    label48:
      var1 = var11;
    }
    else
    {
      var14 = InterruptManagerForKernel_58DD8978 (0x0000003A, 0x00000002, 0x000071B4, 0x00009A50, 0x00000000);
      var11 = var14;
      if (var14 < 0)
      {

      label46:
        InterruptManagerForKernel_F987B1F0 (0x0000001A);
        goto label48;
      }
      else
      {
        var17 = InterruptManagerForKernel_58DD8978 (0x0000003B, 0x00000002, 0x00007254, 0x00009A50, 0x00000000);
        var11 = var17;
        if (var17 < 0)
        {

        label44:
          InterruptManagerForKernel_F987B1F0 (0x0000003A);
          goto label46;
        }
        else
        {
          var20 = InterruptManagerForKernel_58DD8978 (0x00000039, 0x00000002, 0x0000736C, 0x00009A50, 0x00000000);
          var11 = var20;
          if (var20 < 0)
          {

          label42:
            InterruptManagerForKernel_F987B1F0 (0x0000003B);
            goto label44;
          }
          else
          {
            var23 = InterruptManagerForKernel_58DD8978 (0x00000038, 0x00000002, 0x000073F4, 0x00009A50, 0x00000000);
            var11 = var23;
            if (var23 < 0)
            {

            label40:
              InterruptManagerForKernel_F987B1F0 (0x00000039);
              goto label42;
            }
            else
            {
              var26 = sceSysreg_driver_9A6E7BB8 ();
              var27 = var26;
              if ((var26 & 0x00000001) != 0x00000000)
              {
                sceSysreg_driver_EC03F6E2 (0x00000001);
                var28 = var27 & 0x00000002;
              }
              else
              {
                var28 = var27 & 0x00000002;
              }
              if (var28 != 0x00000000)
              {
                sceSysreg_driver_EC03F6E2 (0x00000002);
              }
              __asm__ ("sync;");
              sceSuspendForKernel_EADB1BD7 (0x00000000);
              var33 = sub_07564 ();
              var11 = var33;
              if (var33 < 0)
              {
                sceSuspendForKernel_3AEE7261 (0x00000000);
                InterruptManagerForKernel_F987B1F0 (0x00000038);
                goto label40;
              }
              else
              {
                var36 = InterruptManagerForKernel_092968F4 ();
                var37 = *((int *) 0xBC000050);
                *((int *) 0xBC000050) = (var37 | 0x00020000);
                InterruptManagerForKernel_5F10D406 (var36);
                sub_057FC (0x00000001);
                var44 = sceSysreg_driver_9A6E7BB8 ();
                sceSysreg_driver_EC03F6E2 (var44);
                __asm__ ("sync;");
                *((int *) 0x000098E4) = 0x00000010;
                var49 = sceSysreg_driver_72C1CA96 ();
                if (!(var49 == 0x00000000))
                {
                  *((int *) 0x000098EC) = 0x00000020;
                }
                sub_0079C ();
                InterruptManagerForKernel_4D6E7305 (0x0000003A);
                InterruptManagerForKernel_4D6E7305 (0x0000003B);
                sceSuspendForKernel_3AEE7261 (0x00000000);
                var1 = 0x00000000;
              }
            }
          }
        }
      }
    }
  }
  ra = ((int *) sp)[3];
  var3 = ((int *) sp)[2];
  var4 = ((int *) sp)[1];
  var5 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return var1;
}

/**
 * Subroutine at address 0x00005CB4
 */
int sub_05CB4 ()
{
  var1 = *((int *) 0x00009990);
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  if (var1 != 0x00000000)
  {
    sceSuspendForKernel_EADB1BD7 (0x00000000);
    InterruptManagerForKernel_D774BA45 (0x0000003B);
    InterruptManagerForKernel_D774BA45 (0x0000003A);
    sub_057FC (0x00000000);
    sub_058D8 (0x00000000);
    sub_07584 ();
    sceSuspendForKernel_3AEE7261 (0x00000000);
    InterruptManagerForKernel_F987B1F0 (0x00000038);
    InterruptManagerForKernel_F987B1F0 (0x00000039);
    InterruptManagerForKernel_F987B1F0 (0x0000003B);
    InterruptManagerForKernel_F987B1F0 (0x0000003A);
    InterruptManagerForKernel_F987B1F0 (0x0000001A);
    sub_08B74 ();
    ra = ((int *) sp)[0];
  }
  else
  {
    ra = ((int *) sp)[0];
  }
  sp = sp + 0x00000010;
  return 0x00000000;
}

/**
 * Subroutine at address 0x00005D4C
 */
void sub_05D4C ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[1] = ra;
  *((int *) 0x00009C7C) = 0x0003D090;
  sub_035C4 ();
  var3 = *((int *) 0x00009C74);
  ThreadManForKernel_ED1410E0 (var3);
  ra = ((int *) sp)[1];
  var6 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00005D88
 */
void sub_05D88 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sceSysreg_driver_9306F27B ();
  var5 = sceSysreg_driver_9A6E7BB8 ();
  if ((var5 & 0x00000004) != 0x00000000)
  {
    sceSysreg_driver_EC03F6E2 (0x00000004);
  }
  __asm__ ("sync;");
  InterruptManagerForKernel_4D6E7305 (0x00000039);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00005DD4
 */
void sub_05DD4 (int arg1)
{
  var1 = (((arg1 << 0x00000003) + arg1) << 0x00000002) + 0x00009A50;
  var2 = ((int *) var1)[0];
  ((int *) var1)[2] = 0x00000000;
  ((int *) var2)[2] = 0x000000FF;
  ((int *) var1)[3] = 0x00000000;
  return;
}

/**
 * Subroutine at address 0x00005E04
 */
void sceUsbBus_driver_951A24CC (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var1 = 0x80243002;
  if (!(arg1 == 0x00000000))
  {
    var2 = ((int *) arg1)[1];
    var1 = 0x80243002;
    if (!(var2 == 0x00000000))
    {
      var5 = sub_03C10 (var2);
      var1 = var5;
    }
  }
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00005E48
 */
void sceUsbBus_driver_E65441C1 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var1 = 0x80243002;
  if (!(arg1 == 0x00000000))
  {
    var2 = ((int *) arg1)[1];
    var1 = 0x80243002;
    if (!(var2 == 0x00000000))
    {
      var5 = sub_03E34 (var2);
      var1 = var5;
    }
  }
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00005E8C
 */
void sub_05E8C ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = sub_05CB4 ();
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00005EB0
 */
void sub_05EB0 ()
{
  return;
}

/**
 * Subroutine at address 0x00005EB8
 */
void sub_05EB8 ()
{
  return;
}

/**
 * Subroutine at address 0x00005EC0
 */
void sub_05EC0 (int arg1)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[4] = s4;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  *((int *) 0x000098E0) = arg1;
  if (arg1 == 0x00000002)
  {
    var1 = *((int *) 0x00009900);
    var2 = *((int *) 0x000098FC);
  }
  else
  {
    var1 = *((int *) 0x00009908);
    var2 = *((int *) 0x00009904);
  }
  var3 = *((int *) 0x00009BC8);
  if (var3 == 0x00000000)
  {
    var5 = ((unsigned char *) var2)[7];
  }
  else
  {
    var4 = *((int *) 0x00009BB8);
    ((int *) var3)[0] = var4;
    var5 = ((unsigned char *) var2)[7];
  }
  var6 = *((int *) 0x00009804);
  *((int *) 0xBD800504) = (var5 << 0x00000013);
  var7 = 0x00000000;
  var8 = 0x00000001;
  ((int *) var6)[2] = 0x00000000;
  var9 = 0x00000000;
  *((int *) 0xBD800000) = 0x00000002;
  var10 = ((int *) var1)[0];
  *((int *) 0x00009810) = var5;
  *((int *) 0xBD800008) = (var5 >> 0x00000002);
  *((int *) 0x00009B98) = var5;
  *((int *) 0xBD80000C) = var5;
  *((int *) 0x00009A54) = var5;
  *((int *) 0xBD800200) = 0x00000000;
  *((int *) 0xBD80020C) = var5;
  var11 = ((unsigned char *) var10)[4];
  var12 = ((int *) var1)[3];
  var13 = ((int *) var1)[1];
  var14 = ((int *) var1)[2];
  if (!(var11 == 0x00000000))
  {
    while (1) {
      var15 = ((int *) var13)[2];
      var16 = 0x00000000;
      var17 = 0x00000000;
      if (!(var15 <= 0))
      {
        while (1) {
          var18 = ((unsigned char *) var14)[4];
          var19 = 0x00000000;
          if (!(var18 == 0x00000000))
          {
            var20 = (var8 << 0x00000002) + 0xBD800504;
            while (1) {
              var21 = ((unsigned char *) var12)[2];
              var22 = ((unsigned char *) var12)[3];
              var23 = ((unsigned short *) var12)[2];
              var24 = var22 & 0x00000003;
              ((int *) var20)[0] = ((((((((var21 & 0x0000000F) | (((var21 >> 7) & 0x00000001) << 0x00000004)) | (var24 << 0x00000005)) | 0x00000080) | (var7 << 0x0000000B)) | (var16 << 0x0000000F)) | (var23 << 0x00000013)) | ((((var24 ^ 0x00000001) < 0x00000001)) << 0x0000001E));
              var19 = var19 + 0x00000001;
              var12 = var12 + 0x00000010;
              var25 = ((unsigned char *) var14)[4];
              var8 = var8 + 0x00000001;
              var20 = var20 + 0x00000004;
              if (((var19 < var25)) != 0x00000000)
                continue;
              break;
            }
            var15 = ((int *) var13)[2];
          }
          var17 = var17 + 0x00000001;
          var14 = var14 + 0x00000018;
          var16 = var16 + 0x00000001;
          if (((var17 < var15)) != 0x00000000)
            continue;
          break;
        }
        var11 = ((unsigned char *) var10)[4];
      }
      var9 = var9 + 0x00000001;
      var13 = var13 + 0x0000000C;
      var7 = var7 + 0x00000001;
      if (((var9 < (var11 & 0x000000FF))) != 0x00000000)
        continue;
      break;
    }
  }
  var26 = *((int *) 0xBD800004);
  *((int *) 0xBD800004) = var26;
  var27 = *((int *) 0xBD800204);
  *((int *) 0xBD800204) = var27;
  __asm__ ("sync;");
  *((int *) 0xBD800410) = 0xFFFFFFA4;
  *((int *) 0xBD800418) = 0xFFFEFFFF;
  var28 = *((int *) 0x00009C80);
  var29 = ((int *) sp)[0];
  var30 = ((int *) var28)[0];
  ((int *) var28)[0] = ((var30 & 0x3FFFFFFF) | (0x00000000 & 0x00000003));
  var31 = *((int *) 0x00009C80);
  var32 = ((int *) var31)[0];
  ((int *) var31)[0] = ((var32 & 0xCFFFFFFF) | (0x00000000 & 0x00000003));
  var33 = *((int *) 0x00009C80);
  *((int *) 0xBD800210) = ((var33 >> 0) & 0x1FFFFFFF);
  var34 = *((int *) 0xBD800404);
  *((int *) 0xBD800404) = (var34 | 0x0000000C);
  var35 = *((int *) 0x00009A58);
  var36 = *((int *) 0x00009B9C);
  *((int *) 0x00009A58) = (var35 | 0x00000008);
  *((int *) 0x00009B9C) = ((var36 & 0xFFFFFFF7) | (0x00000000 & 0x00000001));
  var37 = *((int *) 0xBD800200);
  var38 = ((int *) sp)[4];
  var39 = ((int *) sp)[3];
  var40 = ((int *) sp)[2];
  var41 = ((int *) sp)[1];
  *((int *) 0xBD800200) = (var37 | 0x00000100);
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00006148
 */
int sub_06148 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  ((int *) sp)[2] = ra;
  var1 = *((int *) 0x00009C80);
  var2 = ((int *) var1)[0];
  var3 = 0x00000000;
  if (((var2 & 0xF0000000) | (0x00000000 & 0x0FFFFFFF)) == 0x80000000)
  {
    var10 = *((unsigned short *) 0x00009C6C);
    if ((var10 & 0x00000001) != 0x00000000)
    {

    label7:
      var3 = 0xFFFFFFFF;
    }
    else
    {
      SysMemForKernel_181065AB (0x00009934, (var1 + 0x00000008), 0x00000008);
    }
  }
  else
  goto label7;
  var4 = *((int *) 0x00009C80);
  var5 = ((int *) var4)[0];
  ((int *) var4)[0] = ((var5 & 0x3FFFFFFF) | (0x00000000 & 0x00000003));
  var6 = *((int *) 0x00009C80);
  ra = ((int *) sp)[2];
  var7 = ((int *) sp)[1];
  var8 = ((int *) sp)[0];
  var9 = ((int *) var6)[0];
  ((int *) var6)[0] = ((var9 & 0xCFFFFFFF) | (0x00000000 & 0x00000003));
  sp = sp + 0x00000010;
  return var3;
}

/**
 * Subroutine at address 0x000061E8
 */
void sub_061E8 ()
{
  sp = sp + 0xFFFFFFD0;
  ((int *) sp)[9] = ra;
  ((int *) sp)[8] = fp;
  ((int *) sp)[7] = s7;
  ((int *) sp)[6] = s6;
  ((int *) sp)[5] = s5;
  ((int *) sp)[4] = s4;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var1 = *((int *) 0xBD800408);
  if ((var1 & 0x00008000) == 0x00000000)
  {
    var43 = *((int *) 0x000098F8);
    var44 = 0x00000000;
    if (var43 <= 0)
    {

    label57:
      ra = ((int *) sp)[9];
    }
    else
    {
      var45 = 0xBD800000;
      var46 = 0x00000000;
      while (1) {
        var47 = var46 + 0x00009A50;
        var48 = ((int *) var47)[2];
        if (((var48 >> 6) & 0x00000001) == 0x00000000)
        {
          var64 = *((int *) 0x000098F8);
        }
        else
        {
          var49 = ((int *) var47)[3];
          var50 = var49 + 0xFFFFFFFF;
          ((int *) var47)[3] = var50;
          if (var50 != 0x00000000)
          {

          label22:
            var64 = *((int *) 0x000098F8);
          }
          else
          {
            var51 = ((int *) var47)[6];
            var52 = *((unsigned short *) 0x00009C6C);
            *((short *) 0x00009C6C) = (var52 & (!(0x00000001 << var44)));
            var53 = ((int *) ((var51 << 0x00000002) + var47))[4];
            var54 = ((int *) var53)[0];
            ((int *) var53)[0] = ((var54 & 0x3FFFFFFF) | (0x00000003 & 0x00000003));
            var55 = ((int *) var47)[2];
            var56 = (var55 & 0xFFFFFBFF) | (0x00000000 & 0x00000001);
            ((int *) var47)[2] = var56;
            if (!(var44 != 0x00000000))
            {
              ((int *) var47)[2] = ((var56 & 0xFFFFFFBF) | (0x00000000 & 0x00000001));
              var47 = 0x00009B94;
            }
            var57 = ((int *) var47)[0];
            var58 = ((int *) var57)[2];
            if (var58 == 0x000000FF)
            {
              var67 = ((int *) var45)[0];
              ((int *) var45)[0] = (var67 | 0x00000002);
              var59 = ((int *) var47)[2];
            }
            else
            {
              var59 = ((int *) var47)[2];
            }
            ((int *) var47)[2] = ((var59 & 0xFFFFFFBF) | (0x00000000 & 0x00000001));
            var60 = ((int *) var57)[4];
            if (var60 == 0x00000000)
            {
              var64 = *((int *) 0x000098F8);
            }
            else
            {
              var61 = ((int *) var60)[6];
              if (var61 == 0x00000002)
              {
                sub_04328 (var44);
                var64 = *((int *) 0x000098F8);
              }
              else
              {
                sub_040B8 (var44);
                goto label22;
              }
            }
          }
        }
        var44 = var44 + 0x00000001;
        var46 = var46 + 0x00000024;
        var45 = var45 + 0x00000020;
        if (((var44 < var64)) != 0x00000000)
          continue;
        break;
      }
      ra = ((int *) sp)[9];
    }
  }
  else
  {
    var2 = *((unsigned short *) 0x00009C70);
    *((short *) 0x00009C6C) = 0x00000000;
    *((short *) 0x00009C6E) = 0x00000000;
    if (!(var2 == 0x00000000))
    {
      var3 = *((int *) 0xBD800000);
      *((int *) 0xBD800000) = (var3 | 0x00000100);
      if (var2 == 0x00000001)
      {
        *((int *) 0xBD800414) = var2;
        __asm__ ("sync;");
        var42 = *((int *) 0xBD800418);
        *((int *) 0xBD800418) = ((var42 & 0xFFFFFFFE) | (0x00000000 & 0x00000001));
        var4 = *((int *) 0x00009B9C);
      }
      else
      {
        var4 = *((int *) 0x00009B9C);
      }
      *((short *) 0x00009C70) = 0x00000000;
      *((int *) 0x00009B9C) = (var4 | 0x00000008);
    }
    var5 = *((int *) 0x000098F8);
    var6 = 0x00000000;
    if (!(var5 <= 0))
    {
      var7 = 0xBD800000;
      var8 = 0xBD800200;
      var9 = 0x00000000;
      while (1) {
        var10 = var9 + 0x00009A50;
        var11 = ((int *) var10)[2];
        if ((var11 & 0x000000C0) == 0x00000000)
        {
          var30 = *((int *) 0x000098F8);
        }
        else
        {
          var12 = ((int *) var10)[0];
          var13 = ((int *) var12)[2];
          if (!(var13 == 0x00000080))
          {
            if (((var11 >> 7) & 0x00000001) == 0x00000000)
            {
              var15 = ((int *) var10)[6];
            }
            else
            {
              var14 = ((int *) var8)[0];
              ((int *) var8)[0] = (var14 | 0x00000001);
              var15 = ((int *) var10)[6];
            }
            var16 = ((int *) ((var15 << 0x00000002) + var10))[4];
            var17 = ((int *) var16)[0];
            ((int *) var16)[0] = ((var17 & 0x3FFFFFFF) | (0x00000003 & 0x00000003));
            var18 = ((int *) var10)[2];
            ((int *) var10)[2] = ((var18 & 0xFFFFFBFF) | (0x00000000 & 0x00000001));
          }
          if (var6 != 0x00000000)
          {
            var20 = ((int *) var10)[0];
          }
          else
          {
            var19 = ((int *) var10)[2];
            ((int *) var10)[2] = ((var19 & 0xFFFFFF3F) | (0x00000000 & 0x00000003));
            var10 = 0x00009B94;
            var20 = *((int *) 0x00009B94);
          }
          var21 = ((int *) var20)[2];
          if (var21 == 0x00000000)
          {
            var25 = ((int *) var10)[2];
          }
          else
          {
            var22 = ((int *) var7)[0];
            ((int *) var7)[0] = (var22 | 0x00000002);
            var23 = ((int *) var10)[2];
            if (((var23 >> 7) & 0x00000001) == 0x00000000)
            {
              var25 = ((int *) var10)[2];
            }
            else
            {
              var24 = ((int *) var7)[0];
              ((int *) var7)[0] = (var24 | 0x00000001);
              var25 = ((int *) var10)[2];
            }
          }
          ((int *) var10)[2] = ((var25 & 0xFFFFFF3F) | (0x00000000 & 0x00000003));
          var26 = ((int *) var20)[4];
          if (var26 == 0x00000000)
          {
            var30 = *((int *) 0x000098F8);
          }
          else
          {
            var27 = ((int *) var26)[6];
            if (var27 == 0x00000002)
            {
              sub_04328 (var6);
              var30 = *((int *) 0x000098F8);
            }
            else
            {
              sub_040B8 (var6);
              var30 = *((int *) 0x000098F8);
            }
          }
        }
        var6 = var6 + 0x00000001;
        var9 = var9 + 0x00000024;
        var8 = var8 + 0x00000020;
        var7 = var7 + 0x00000020;
        if (((var6 < var30)) != 0x00000000)
          continue;
        break;
      }
    }
    goto label57;
  }
  var31 = ((int *) sp)[8];
  var32 = ((int *) sp)[7];
  var33 = ((int *) sp)[6];
  var34 = ((int *) sp)[5];
  var35 = ((int *) sp)[4];
  var36 = ((int *) sp)[3];
  var37 = ((int *) sp)[2];
  var38 = ((int *) sp)[1];
  var39 = ((int *) sp)[0];
  sp = sp + 0x00000030;
  return;
}

/**
 * Subroutine at address 0x00006530
 */
void sub_06530 ()
{
  var1 = *((unsigned short *) 0x00009C6E);
  var2 = *((unsigned short *) 0x00009C70);
  var3 = (var1 | var2) & 0x0000FFFF;
  if (var3 != 0x00000000)
  {

  label5:
  }
  else
  {
    var4 = *((int *) 0x00009A58);
    if (!(((var4 >> 3) & 0x00000001) == 0x00000000))
    {
      var5 = *((int *) 0xBD800200);
      *((int *) 0xBD800200) = (var5 | 0x00000100);
      goto label5;
    }
  }
  var6 = *((int *) 0x000098F8);
  var7 = 0x00000001;
  if (!(((0x00000001 < var6)) == 0x00000000))
  {
    var8 = 0x00009A7C;
    var9 = 0xBD800220;
    var10 = 0x00009824;
    while (1) {
      var11 = ((int *) var8)[0];
      var7 = var7 + 0x00000001;
      var8 = var8 + 0x00000024;
      if (((var11 >> 3) & 0x00000001) == 0x00000000)
      {

      label14:
        var14 = *((int *) 0x000098F8);
      }
      else
      {
        var12 = ((int *) var10)[0];
        if (var12 == 0x00000080)
        {
          var14 = *((int *) 0x000098F8);
        }
        else
        {
          if (var3 != 0x00000000)
          {
            var14 = *((int *) 0x000098F8);
          }
          else
          {
            var13 = ((int *) var9)[0];
            ((int *) var9)[0] = (var13 | 0x00000100);
            goto label14;
          }
        }
      }
      var10 = var10 + 0x00000018;
      var9 = var9 + 0x00000020;
      if (((var7 < var14)) != 0x00000000)
        continue;
      break;
    }
  }
  return;
}

/**
 * Subroutine at address 0x000065F8
 */
void sub_065F8 (int arg1)
{
  var1 = ((int *) arg1)[0];
  var2 = arg1;
  var3 = ((int *) arg1)[4];
  var4 = ((int *) var1)[4];
  var5 = ((int *) var1)[0];
  var6 = 0xFFFFFFFF;
  var7 = ((int *) var1)[3];
  var8 = ((int *) var5)[1];
  if (!(var4 == 0x00000000))
  {
    var9 = ((int *) var2)[2];
    var10 = (var9 >> 10) & 0x00000001;
    if (!(var10 != 0x00000000))
    {
      ((int *) var2)[2] = (((var9 | 0x00000400) & 0xFFFFFFFD) | (0x00000000 & 0x00000001));
      var11 = ((int *) var4)[5];
      var12 = ((int *) var4)[2];
      var13 = ((int *) var4)[9];
      var14 = var12 - var11;
      var15 = (((var7 < var14))) ? var7 : var14;
      if (var15 != 0x00000000)
      {

      label6:
        var17 = ((int *) var3)[0];
        ((int *) var3)[0] = (((((var17 & 0x3FFFFFFF) | (var10 & 0x00000003)) & 0xCFFFFFFF) | (var10 & 0x00000003)) | 0x08000000);
        ((short *) var3)[0] = var15;
        var18 = ((int *) var1)[1];
        if (var18 == 0x00000001)
        {
          var24 = *((int *) 0xBD800408);
          var25 = ((int *) var2)[7];
          var26 = ((int *) var3)[0];
          ((int *) var3)[0] = ((var26 & 0xF800FFFF) | ((((((var24 >> 18) & 0x000007FF) + 0x00000001) | (var25 + 0xFFFFFFFF)) & 0x000007FF) & 0x000007FF));
        }
        ((int *) var3)[2] = (var13 + var11);
        var19 = ((int *) var3)[2];
        if (!(var15 != 0x00000000))
        {
          var20 = ((int *) var2)[2];
          ((int *) var2)[2] = (var20 | 0x00000002);
        }
        var21 = var8 << 0x00000005;
        ((int *) (var21 + 0xBD800014))[0] = ((var3 >> 0) & 0x1FFFFFFF);
        __asm__ ("sync;");
        var22 = var21 + 0xBD800000;
        var23 = ((int *) var22)[0];
        ((int *) var22)[0] = (var23 | 0x00000008);
        var6 = var15;
      }
      else
      {
        var16 = ((int *) var4)[3];
        var6 = var15;
        if (var16 == 0x00000001)
          goto label6;
      }
    }
  }
  return;
}

/**
 * Subroutine at address 0x0000671C
 */
void sub_0671C (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var1 = arg1;
  var2 = 0xFFFFFFFF;
  ((int *) sp)[2] = ra;
  ((int *) sp)[1] = s1;
  var3 = ((int *) arg1)[0];
  var4 = ((int *) var1)[2];
  var5 = ((int *) var1)[4];
  var6 = ((int *) var3)[0];
  var7 = ((int *) var3)[4];
  var8 = ((int *) var6)[1];
  ((int *) var1)[2] = ((var4 & 0xFFFFFBFF) | (0x00000000 & 0x00000001));
  if (var7 == 0x00000000)
  {

  label49:
    ra = ((int *) sp)[2];
  }
  else
  {
    var9 = ((int *) var5)[0];
    var10 = (var9 & 0xF0000000) | (0x00000000 & 0x0FFFFFFF);
    var2 = 0x00000000;
    if (var10 == 0x40000000)
      goto label49;
    if (var10 == 0x80000000)
    {
      if (!((var4 & 0x00000300) != 0x00000000))
      {
        var43 = ((unsigned short *) var5)[0];
        var44 = ((int *) var7)[5];
        ((int *) var7)[5] = (var44 + var43);
        var9 = ((int *) var5)[0];
      }
    }
    else
    {
    }
    ((int *) var5)[0] = (var9 | 0xC0000000);
    var11 = ((int *) var1)[2];
    if ((var11 & 0x000000C0) == 0x00000000)
    {
      if (((var11 >> 9) & 0x00000001) != 0x00000000)
      {
        var42 = sub_026D4 (var8);
        var2 = 0x00000000;
        goto label49;
      }
      else
      {
        if (((var11 >> 8) & 0x00000001) != 0x00000000)
        {
          var36 = ((int *) var3)[4];
          var39 = sceUsbBus_driver_CC57EC9D (var36);
          var2 = 0x00000000;
          goto label49;
        }
        else
        {
          var24 = ((int *) var7)[2];
          var25 = ((int *) var7)[5];
          if (((var24 < var25)) != 0x00000000)
          {

          label26:
            if (var8 != 0x00000000)
            {
              sub_027F4 (var3, 0x00000000);
              var2 = 0x00000000;
              goto label49;
            }
            else
            {
              var30 = *((unsigned short *) 0x00009C6E);
              var2 = 0x00000000;
              if (var30 != 0x00000000)
                goto label49;
              var31 = *((unsigned short *) 0x00009C70);
              ra = ((int *) sp)[2];
              if (!(var31 != 0x00000000))
              {
                var32 = *((int *) 0x00009A58);
                var33 = *((int *) 0xBD800200);
                *((int *) 0x00009A58) = (var32 | 0x00000008);
                *((int *) 0xBD800200) = (var33 | 0x00000100);
                var2 = 0x00000000;
                goto label49;
              }
            }
          }
          else
          {
            if (var24 == var25)
            {
              var28 = ((int *) var3)[3];
              if (var28 == 0x00000000)
              {
                __asm__ ("break      0x00007;");
              }
              if ((var24 % var28) != 0x00000000)
                goto label26;
              var29 = ((int *) var7)[3];
              if (var29 == 0x00000000)
                goto label26;
              if (!(((var11 >> 1) & 0x00000001) == 0x00000000))
                goto label26;

            label34:
              sub_065F8 (var1);
              var2 = 0x00000000;
              goto label49;
            }
            else
            goto label34;
          }
        }
      }
    }
    else
    {
      if (((var11 >> 9) & 0x00000001) != 0x00000000)
      {
        var23 = sub_026D4 (var8);
        var12 = ((int *) var1)[2];
      }
      else
      {
        var12 = ((int *) var1)[2];
      }
      if (((var12 >> 6) & 0x00000001) == 0x00000000)
      {
        var20 = sub_03E34 (var8);
        var2 = 0x00000000;
      }
      else
      {
        var15 = sub_03C10 (var8);
        var2 = 0x00000000;
      }
      goto label49;
    }
  }
  var16 = ((int *) sp)[1];
  var17 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00006900
 */
void sub_06900 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[2] = ra;
  ((int *) sp)[1] = s1;
  var1 = ((int *) arg1)[0];
  var2 = ((int *) arg1)[2];
  var3 = ((int *) arg1)[6];
  var4 = ((int *) var1)[0];
  var5 = (var2 & 0xFFFFFBFF) | (0x00000000 & 0x00000001);
  var6 = ((int *) ((var3 << 0x00000002) + arg1))[4];
  var7 = ((int *) var4)[1];
  var8 = ((int *) var1)[4];
  ((int *) arg1)[2] = var5;
  var9 = ((int *) var6)[0];
  var10 = var9 >> 0x0000001E;
  var11 = arg1;
  if (var10 == 0x00000002)
  {
    var20 = (var9 >> 28) & 0x00000003;
    if (var20 != 0x00000000)
    {
      if (var20 == 0x00000001)
      {
        if ((var2 & 0x000000C0) == 0x00000000)
        {
          if (var8 != 0x00000000)
          {

          label12:
            var80 = ((int *) var6)[0];
            ((int *) var6)[0] = ((var80 & 0x3FFFFFFF) | (0x00000003 & 0x00000003));
            var56 = ((int *) var1)[3];

          label29:
            var58 = ((int *) var11)[2];
            if (((var58 >> 9) & 0x00000001) != 0x00000000)
            {

            label54:
              var55 = sub_026D4 (var7);
              var14 = 0x00000000;
            }
            else
            {
              if (((var58 >> 8) & 0x00000001) != 0x00000000)
              {

              label58:
                var49 = ((int *) var1)[4];
                var52 = sceUsbBus_driver_CC57EC9D (var49);
                var14 = 0x00000000;
              }
              else
              {
                var59 = ((int *) var1)[3];
                if (((var56 < var59)) != 0x00000000)
                {
                  var66 = var1;

                label39:
                  sub_027F4 (var66, 0x00000000);
                  var14 = 0x00000000;
                  if (!(var7 != 0x00000000))
                  {
                    var69 = ((int *) var11)[2];
                    ((int *) var11)[2] = (var69 | 0x00000008);
                    var70 = *((int *) 0xBD800000);
                    *((int *) 0xBD800000) = (var70 | 0x00000100);
                    var71 = *((int *) 0xBD800000);
                    if ((var71 & 0x00000040) == 0x00000000)
                    {
                      var14 = 0x00000000;
                    }
                    else
                    {
                      sub_0405C ();
                      *((short *) 0x00009C70) = 0x00000002;

                    label84:
                      var14 = 0x00000000;
                    }
                  }
                }
                else
                {
                  var60 = ((int *) var8)[2];
                  var61 = ((int *) var8)[5];
                  if (((var60 < var61)) != 0x00000000)
                  {
                    var66 = var1;
                    goto label39;
                  }
                  else
                  {
                    if (var60 == var61)
                    {
                      var65 = ((int *) var8)[3];
                      if (var65 != 0x00000000)
                      {

                      label47:
                        var64 = sub_04930 (var11);
                        var14 = 0x00000000;
                      }
                      else
                      {
                        var66 = var1;
                        goto label39;
                      }
                    }
                    else
                    goto label47;
                  }
                }
              }
            }
          }
          else
          {
            ((int *) arg1)[2] = ((var5 & 0xFFFFFFF7) | (0x00000000 & 0x00000001));
            var81 = (var7 << 0x00000005) + 0xBD800200;
            var82 = ((int *) var81)[0];
            ((int *) var81)[0] = (var82 | 0x00000080);
            var83 = ((int *) var1)[1];
            if (var83 == var20)
            {
              var77 = 0x00000001;
            }
            else
            {
              var84 = ((int *) arg1)[2];
              var77 = 0x00000000;
              ((int *) arg1)[2] = (var84 | 0x00000010);
            }

          label15:
            sub_04A88 (arg1, var77);
            var14 = 0x00000000;
          }
        }
        else
        {
          var14 = 0x00000000;
          ((int *) var6)[0] = ((var9 | 0xC0000000) | 0x08000000);
        }
      }
      else
      {
        goto label12;
      }
    }
    else
    {
      ((int *) var6)[0] = (var9 | 0xC0000000);
      var21 = *((unsigned short *) 0x00009C6C);
      var22 = *((unsigned short *) 0x00009C6E);
      if (((((var21 | var22) & 0x0000FFFF) >> var7) & 0x00000001) != 0x00000000)
      {
        var77 = 0x00000001;
        goto label15;
      }
      else
      {
        var23 = ((int *) arg1)[2];
        if ((var23 & 0x000000C0) == 0x00000000)
        {
          if (((var23 >> 4) & 0x00000001) == 0x00000000)
          {
            if (var7 != 0x00000000)
            {

            label26:
              var56 = ((unsigned short *) var6)[0];
              if ((var23 & 0x00000300) != 0x00000000)
                goto label29;
              var14 = 0xFFFFFFFF;
              if (!(var8 == 0x00000000))
              {
                var57 = ((int *) var8)[5];
                ((int *) var8)[5] = (var57 + var56);
                goto label29;
              }
            }
            else
            {
              if (!(((var23 >> 2) & 0x00000001) != 0x00000000))
                goto label26;
              sub_027F4 (var1, 0x00000000);
              var76 = ((int *) var11)[2];
              var14 = 0x00000000;
              ((int *) var11)[2] = ((var76 & 0xFFFFFFFB) | (0x00000000 & 0x00000001));
            }
          }
          else
          {
            var34 = (((var7 << 0x00000002) + var7) << 0x00000002) + 0x00009BB8;
            var35 = ((int *) var34)[2];
            var36 = ((int *) var34)[4];
            var37 = ((unsigned short *) var6)[0];
            var38 = var36 + (var35 << 0x00000003);
            ((int *) var38)[1] = var37;
            var39 = ((int *) var34)[2];
            var40 = var39 + 0x00000001;
            ((int *) var34)[2] = var40;
            if (!(((var40 < 0x00000010)) == 0x00000000))
            {
              var41 = ((int *) var38)[1];
              var42 = ((int *) var38)[0];
              ((int *) var38)[2] = ((var42 + ((var41 + 0xFFFFFFFF) | 0x00000003)) + 0x00000001);
            }
            var14 = 0x00000000;
            if (!(var8 == 0x00000000))
            {
              var43 = ((int *) var11)[2];
              if (((var43 >> 9) & 0x00000001) != 0x00000000)
                goto label54;
              if (((var43 >> 8) & 0x00000001) != 0x00000000)
                goto label58;
              var46 = sub_04480 (var7);
              if (var46 == 0x00000000)
              {
                var14 = 0x00000000;
              }
              else
              {
                sub_04328 (var7);
                var14 = 0x00000000;
              }
            }
          }
        }
        else
        {
          if (((var23 >> 9) & 0x00000001) != 0x00000000)
          {
            var33 = sub_026D4 (var7);
            var24 = ((int *) var11)[2];
          }
          else
          {
            var24 = ((int *) var11)[2];
          }
          if (((var24 >> 6) & 0x00000001) == 0x00000000)
          {
            var30 = sub_03E34 (var7);
            var14 = 0x00000000;
          }
          else
          {
            var27 = sub_03C10 (var7);
            var14 = 0x00000000;
          }
        }
      }
    }
  }
  else
  {
    var12 = ((int *) (arg1 + ((var3) ? 0x00000010 : 0x00000014)))[0];
    var13 = ((int *) var12)[0];
    var14 = 0xFFFFFFFF;
    if ((var13 >> 0x0000001E) == 0x00000002)
    {
      if (var10 != 0x00000000)
      {
        var14 = 0x00000000;
      }
      else
      {
        ((int *) var6)[0] = ((((var9 & 0x3FFFFFFF) | (var10 & 0x00000003)) & 0xCFFFFFFF) | (var10 & 0x00000003));
        ((short *) var6)[0] = 0x00000000;
        var17 = ((int *) var6)[0];
        ((int *) var6)[0] = (var17 | 0x08000000);
        var18 = ((int *) var6)[0];
        ((int *) ((var7 << 0x00000005) + 0xBD800214))[0] = ((var6 >> 0) & 0x1FFFFFFF);
        var19 = ((int *) var11)[2];
        ((int *) var11)[2] = (var19 | 0x00000400);
        goto label84;
      }
    }
  }
  ra = ((int *) sp)[2];
  var15 = ((int *) sp)[1];
  var16 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00006CF0
 */
void sub_06CF0 ()
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[6] = ra;
  ((int *) sp)[5] = s5;
  ((int *) sp)[4] = s4;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var1 = *((int *) 0xBD80040C);
  if (var1 != 0x00000000)
  {
    var12 = InterruptManagerForKernel_092968F4 ();
    if (!((var1 & 0x00000008) == 0x00000000))
    {
      var13 = *((int *) 0x000098F0);
      if (var13 == 0x00000002)
      {
        var110 = 0x00000000;
        sub_022B0 ();
        var113 = *((int *) 0x000098F8);
        if (!(var113 <= 0))
        {
          while (1) {
            sub_030D8 (var110);
            var116 = *((int *) 0x000098F8);
            var110 = var110 + 0x00000001;
            if (((var110 < var116)) != 0x00000000)
              continue;
            break;
          }
        }
        *((int *) 0x000098F0) = 0x00000001;
        sub_0079C ();
      }
      else
      {
        sub_030D8 (0x00000000);
      }
      var16 = 0x00009A50;
      var17 = 0x00000009;
      while (1) {
        var18 = ((int *) var16)[0];
        var17 = var17 + 0xFFFFFFFF;
        ((int *) var16)[2] = 0x00000000;
        ((int *) var18)[2] = 0x000000FF;
        ((int *) var16)[3] = 0x00000000;
        var16 = var16 + 0x00000024;
        if (var17 >= 0)
          continue;
        break;
      }
      var19 = *((int *) 0x000098F8);
      *((short *) 0x00009C70) = 0x00000000;
      var20 = 0x00000000;
      *((short *) 0x00009C72) = 0x00000000;
      *((short *) 0x00009C6C) = 0x00000000;
      *((short *) 0x00009C6E) = 0x00000000;
      if (!(var19 <= 0))
      {
        while (1) {
          var23 = sub_03C10 (var20);
          var24 = *((int *) 0x000098F8);
          var20 = var20 + 0x00000001;
          if (((var20 < var24)) != 0x00000000)
            continue;
          break;
        }
      }
      var25 = *((int *) 0x000098FC);
      if (var25 == 0x00000000)
      {
        sub_05EC0 (0x00000001);
      }
      else
      {
        *((int *) 0xBD800410) = 0xFFFFFFB7;
      }
      *((int *) 0xBD80040C) = 0x00000008;
    }
    var26 = var1 & 0x00000020;
    if (!((var1 & 0x00000040) == 0x00000000))
    {
      *((int *) 0xBD80040C) = 0x00000040;
      var27 = *((int *) 0xBD800408);
      var28 = *((int *) 0x000098E0);
      var29 = ((var27 & 0x00006000)) ? 0x00000001 : 0x00000002;
      if (var28 == var29)
      {
        *((int *) 0xBD800410) = 0xFFFFFFA4;
        var26 = var1 & 0x00000020;
      }
      else
      {
        sub_05EC0 (var29);
        var26 = var1 & 0x00000020;
      }
    }
    var32 = var1 & 0x00000004;
    if (!(var26 == 0x00000000))
    {
      var33 = *((unsigned short *) 0x00009C72);
      if (!(var33 == 0x00000000))
      {
        var34 = *((int *) 0x000098F8);
        var35 = 0x00000001;
        var36 = var33 >> 0x00000001;
        if (!(((0x00000001 < var34)) == 0x00000000))
        {
          var37 = 0x00009A74;
          while (1) {
            var35 = var35 + 0x00000001;
            var36 = var36 >> 0x00000001;
            if ((var36 & 0x00000001) == 0x00000000)
            {

            label47:
              var39 = *((int *) 0x000098F8);
            }
            else
            {
              var38 = ((int *) var37)[2];
              if (!(((var38 >> 10) & 0x00000001) == 0x00000000))
                goto label47;
              sub_065F8 (var37);
              var107 = *((int *) 0xBD800410);
              *((int *) 0xBD800410) = (var107 | 0x00000020);
              var39 = *((int *) 0x000098F8);
            }
            var37 = var37 + 0x00000024;
            if (((var35 < var39)) != 0x00000000)
              continue;
            break;
          }
        }
      }
      *((int *) 0xBD80040C) = 0x00000020;
      var32 = var1 & 0x00000004;
    }
    if (var32 != 0x00000000)
    {
      var102 = *((int *) 0xBD800408);
      sub_0741C ();
      *((int *) 0xBD80040C) = 0x00000004;
      var40 = var1 & 0x00000010;
    }
    else
    {
      var40 = var1 & 0x00000010;
    }
    if (var40 != 0x00000000)
    {
      sub_0741C ();
      *((int *) 0xBD80040C) = 0x00000010;
      var41 = var1 & 0x00000002;
    }
    else
    {
      var41 = var1 & 0x00000002;
    }
    var42 = var1 & 0x00000001;
    if (!(var41 == 0x00000000))
    {
      var43 = *((int *) 0xBD800408);
      var44 = *((int *) 0x000098E0);
      var45 = *((int *) 0xBD800408);
      var46 = (var43 >> 4) & 0x0000000F;
      var47 = (var45 >> 8) & 0x0000000F;
      if (var44 == 0x00000002)
      {
        var48 = *((int *) 0x00009900);
      }
      else
      {
        var48 = *((int *) 0x00009908);
      }
      var49 = ((int *) var48)[0];
      var52 = sub_01E5C (var46, var47, var49);
      var53 = *((int *) 0x00009800);
      if (!(var53 == 0x00000000))
      {
        var54 = ((int *) var53)[3];
        while (1) {
          var55 = ((int *) var54)[2];
          var56 = ((int *) var54)[1];
          var57 = var56 + var55;
          var58 = (var46 < var57);
          if (var58 != 0x00000000)
          {
            var95 = ((int *) var53)[10];
            if (!(var95 == 0x00000000))
            {
              var98 var99 = (*var95) ((var46 - var56), var47);
            }
          }
          else
          {
            var53 = ((int *) var53)[16];
            if (!(var53 != 0x00000000))
              break;
            var54 = ((int *) var53)[3];
            continue;
          }
        }
      }
      sub_01DD0 ();
      *((int *) 0xBD80040C) = 0x00000002;
      var42 = var1 & 0x00000001;
    }
    if (!(var42 == 0x00000000))
    {
      var61 = *((int *) 0xBD800408);
      if ((var61 & 0x0000000F) != 0x00000000)
      {
        var83 = sceUsbBus_driver_8A3EB5D2 ();
        if (var83 == 0x00000000)
        {
          sub_08AFC ();
        }
        else
        {
        }
        var84 = *((int *) 0x000098E0);
        if (var84 == 0x00000002)
        {
          var85 = *((int *) 0x00009900);
        }
        else
        {
          var85 = *((int *) 0x00009908);
        }
        var86 = ((int *) var85)[0];
        sub_0302C (var86);
        *((int *) 0x000098F0) = 0x00000002;
        sub_0079C ();
        sub_02234 ();
      }
      else
      {
        var62 = *((int *) 0x000098F0);
        if (var62 == 0x00000002)
        {
          sub_022B0 ();
          *((int *) 0x000098F0) = 0x00000001;
          var67 = 0x00000009;
          sub_0079C ();
          var70 = 0x00009A50;
          while (1) {
            var71 = ((int *) var70)[0];
            var67 = var67 + 0xFFFFFFFF;
            ((int *) var70)[2] = 0x00000000;
            ((int *) var71)[2] = 0x000000FF;
            ((int *) var70)[3] = 0x00000000;
            var70 = var70 + 0x00000024;
            if (var67 >= 0)
              continue;
            break;
          }
          var72 = *((int *) 0x000098F8);
          *((short *) 0x00009C70) = 0x00000000;
          var73 = 0x00000000;
          *((short *) 0x00009C72) = 0x00000000;
          *((short *) 0x00009C6C) = 0x00000000;
          *((short *) 0x00009C6E) = 0x00000000;
          if (var72 <= 0)
          {

          label115:
          }
          else
          {
            while (1) {
              var76 = sub_026D4 (var73);
              var79 = sub_03C10 (var73);
              var80 = *((int *) 0x000098F8);
              var73 = var73 + 0x00000001;
              if (((var73 < var80)) != 0x00000000)
                continue;
              break;
            }
          }
        }
        else
        goto label115;
      }
      *((int *) 0xBD80040C) = 0x00000001;
    }
    InterruptManagerForKernel_5F10D406 (var12);
  }
  sub_04B60 ();
  ra = ((int *) sp)[6];
  var4 = ((int *) sp)[5];
  var5 = ((int *) sp)[4];
  var6 = ((int *) sp)[3];
  var7 = ((int *) sp)[2];
  var8 = ((int *) sp)[1];
  var9 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x000071B4
 */
void sub_071B4 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = ra;
  ((int *) sp)[0] = s0;
  sceSysreg_driver_EC03F6E2 (0x00000001);
  *((int *) 0x000098EC) = 0x00000020;
  sub_0079C ();
  var5 = *((int *) 0x000098E8);
  if (var5 == 0x00000200)
  {
    var7 = *((int *) 0x000098E4);
    ra = ((int *) sp)[1];
    if (!(var7 != 0x00000010))
    {
      sub_08A68 ();
      sceSysreg_driver_9306F27B ();
      var14 = sceSysreg_driver_9A6E7BB8 ();
      if ((var14 & 0x00000004) != 0x00000000)
      {
        sceSysreg_driver_EC03F6E2 (0x00000004);
      }
      __asm__ ("sync;");
      InterruptManagerForKernel_4D6E7305 (0x00000039);
      ra = ((int *) sp)[1];
    }
  }
  else
  {
    ra = ((int *) sp)[1];
  }
  var6 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00007254
 */
void sub_07254 ()
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  ((int *) sp)[4] = ra;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  sceSysreg_driver_EC03F6E2 (0x00000002);
  var3 = *((int *) 0x000098E8);
  *((int *) 0x000098EC) = 0x00000010;
  if (var3 == 0x00000200)
  {
    var10 = *((int *) 0x000098E4);
    if (!(var10 != 0x00000010))
    {
      sub_038BC ();
      sub_08A68 ();
      sub_08AA8 ();
      var17 = *((int *) 0x000098F0);
      if (!(var17 != 0x00000002))
      {
        var18 = 0x00000009;
        var21 = InterruptManagerForKernel_092968F4 ();
        sub_022B0 ();
        var24 = 0x00009A50;
        while (1) {
          var25 = ((int *) var24)[0];
          var18 = var18 + 0xFFFFFFFF;
          ((int *) var24)[2] = 0x00000000;
          ((int *) var25)[2] = 0x000000FF;
          ((int *) var24)[3] = 0x00000000;
          var24 = var24 + 0x00000024;
          if (var18 >= 0)
            continue;
          break;
        }
        var26 = *((int *) 0x000098F8);
        var27 = 0x00000000;
        if (!(var26 <= 0))
        {
          while (1) {
            var30 = sub_026D4 (var27);
            var31 = *((int *) 0x000098F8);
            var27 = var27 + 0x00000001;
            if (((var27 < var31)) != 0x00000000)
              continue;
            break;
          }
        }
        InterruptManagerForKernel_5F10D406 (var21);
      }
    }
  }
  else
  {
  }
  *((int *) 0x000098F0) = 0x00000001;
  sub_0079C ();
  ra = ((int *) sp)[4];
  var6 = ((int *) sp)[3];
  var7 = ((int *) sp)[2];
  var8 = ((int *) sp)[1];
  var9 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x0000736C
 */
void sub_0736C ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = ra;
  ((int *) sp)[0] = s0;
  sceSysreg_driver_EC03F6E2 (0x00000004);
  var3 = *((int *) 0x000098EC);
  ra = ((int *) sp)[1];
  if (!(var3 == 0x00000010))
  {
    var6 = sceSysreg_driver_E2A5D1EE ();
    if (((0x004FFFFF < var6)) != 0x00000000)
    {
      sub_051AC ();
      ra = ((int *) sp)[1];
    }
    else
    {
      var7 = *((int *) 0x00009C7C);
      var10 = ThreadManForKernel_6652B8CA (var7, 0x000051AC, 0x00009A50);
      *((int *) 0x00009C78) = var10;
      ra = ((int *) sp)[1];
    }
  }
  var11 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000073F4
 */
void sub_073F4 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sceSysreg_driver_EC03F6E2 (0x00000008);
  sub_074C4 ();
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x0000741C
 */
void sub_0741C ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[2] = s2;
  var1 = *((int *) 0x000098F0);
  ((int *) sp)[3] = ra;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  if (!(var1 == 0x00000004))
  {
    var2 = 0x00009A50;
    *((int *) 0x000098F0) = 0x00000004;
    *((int *) 0x00009C84) = var1;
    if (var1 == 0x00000002)
    {
      sub_022B0 ();
    }
    var3 = 0x00000000;
    sub_0079C ();
    var6 = *((int *) 0x000098F8);
    *((short *) 0x00009C6C) = 0x00000000;
    *((short *) 0x00009C6E) = 0x00000000;
    *((short *) 0x00009C70) = 0x00000000;
    if (!(var6 <= 0))
    {
      while (1) {
        ((int *) var2)[2] = 0x00000000;
        var3 = var3 + 0x00000001;
        ((int *) var2)[3] = 0x00000000;
        var9 = sub_026D4 (var3);
        var10 = *((int *) 0x000098F8);
        var2 = var2 + 0x00000024;
        if (((var3 < var10)) != 0x00000000)
          continue;
        break;
      }
    }
  }
  ra = ((int *) sp)[3];
  var11 = ((int *) sp)[2];
  var12 = ((int *) sp)[1];
  var13 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000074C4
 */
void sub_074C4 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[2] = ra;
  ((int *) sp)[1] = s1;
  var1 = *((int *) 0x000098F0);
  if (var1 == 0x00000004)
  {
    var4 = *((int *) 0x00009C84);
    if (var4 == 0x00000002)
    {
      *((int *) 0x000098F0) = var4;
      sub_02234 ();
    }
    else
    {
      *((int *) 0x000098F0) = 0x00000001;
    }
    sub_0079C ();
    var7 = *((int *) 0x000098F8);
    var8 = 0x00000000;
    if (var7 <= 0)
    {

    label16:
      ra = ((int *) sp)[2];
      var2 = ((int *) sp)[1];
    }
    else
    {
      while (1) {
        var11 = sub_03C10 (var8);
        var12 = *((int *) 0x000098F8);
        var8 = var8 + 0x00000001;
        ra = ((int *) sp)[2];
        if (((var8 < var12)) != 0x00000000)
          continue;
        break;
      }
      var2 = ((int *) sp)[1];
    }
  }
  else
  goto label16;
  var3 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00007564
 */
int sub_07564 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = sceSysEventForKernel_CD9E4BB5 (0x000099DC);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return var3;
}

/**
 * Subroutine at address 0x00007584
 */
void sub_07584 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sceSysEventForKernel_D7D3FDCD (0x000099DC);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000075A4
 */
void sub_075A4 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var1 = 0x00000000;
  if (arg1 == 0x0001000E)
  {
    var10 = sub_07788 ();
    var1 = var10;

  label15:
    ra = ((int *) sp)[0];
  }
  else
  {
    if (((0x0001000E < arg1)) != 0x00000000)
    {
      ra = ((int *) sp)[0];
      if (!(arg1 != 0x00100002))
      {
        var7 = sub_08B4C ();
        var1 = var7;
        goto label15;
      }
    }
    else
    {
      if (arg1 == 0x0000400E)
      {
        var4 = sub_07620 ();
        var1 = var4;
      }
      goto label15;
    }
  }
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00007620
 */
int sub_07620 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[2] = s2;
  ((int *) sp)[3] = ra;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var1 = *((int *) 0x000098E4);
  if (!(var1 == 0x00000020))
  {
    var2 = *((int *) 0x000098E8);
    *((int *) 0x000098E4) = 0x00000020;
    if (var2 == 0x00000200)
    {
      var38 = *((int *) 0x000098EC);
      if (var38 != 0x00000020)
      {

      label9:
        var3 = *((int *) 0x000098F0);
      }
      else
      {
        sub_038BC ();
        var3 = *((int *) 0x000098F0);
      }
    }
    else
    {
      goto label9;
    }
    if (var3 == 0x00000002)
    {
      var30 = 0x00000000;
      sub_022B0 ();
      var33 = *((int *) 0x000098F8);
      if (!(var33 <= 0))
      {
        while (1) {
          var36 = sub_026D4 (var30);
          var37 = *((int *) 0x000098F8);
          var30 = var30 + 0x00000001;
          if (((var30 < var37)) != 0x00000000)
            continue;
          break;
        }
      }
      *((int *) 0x000098F0) = 0x00000001;
    }
    var4 = *((int *) 0x000098FC);
    if (!(var4 == 0x00000000))
    {
      *((int *) 0x000098E0) = 0x00000002;
    }
    InterruptManagerForKernel_D774BA45 (0x0000003B);
    InterruptManagerForKernel_D774BA45 (0x0000003A);
    sub_057FC (0x00000000);
    sub_058D8 (0x00000000);
    var13 = *((int *) 0x000098E8);
    if (var13 == 0x00000200)
    {
      var23 = sceSyscon_driver_FD5C58CB ();
      if (!((((((var23 >> 16) & 0x000000FF) + 0xFFFFFFD0) < 0x00000002)) == 0x00000000))
      {
        var24 = *((int *) 0xBC1000B8);
        *((int *) 0xBC1000B8) = (var24 | 0x00000001);
        sceGpio_driver_103C3EB2 (0x00000004);
        var29 = sceGpio_driver_317D9D2C (0x00000002, 0x00000002);
      }
    }
    sub_08B74 ();
    *((int *) 0x000098EC) = 0x00000010;
    sub_0079C ();
  }
  ra = ((int *) sp)[3];
  var18 = ((int *) sp)[2];
  var19 = ((int *) sp)[1];
  var20 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return 0x00000000;
}

/**
 * Subroutine at address 0x00007788
 */
int sub_07788 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  var1 = *((int *) 0x000098E4);
  ((int *) sp)[0] = s0;
  ((int *) sp)[2] = ra;
  if (var1 == 0x00000010)
  {

  label41:
    ra = ((int *) sp)[2];
  }
  else
  {
    var2 = *((int *) 0xBC000050);
    *((int *) 0xBC000050) = (var2 | 0x00020000);
    var5 = sceSysreg_driver_9A6E7BB8 ();
    sceSysreg_driver_EC03F6E2 (var5);
    __asm__ ("sync;");
    sub_089CC ();
    sub_057FC (0x00000001);
    *((int *) 0x000098E4) = 0x00000010;
    var14 = sceSysreg_driver_72C1CA96 ();
    if (!(var14 == 0x00000000))
    {
      *((int *) 0x000098EC) = 0x00000020;
    }
    sub_0079C ();
    InterruptManagerForKernel_4D6E7305 (0x0000003A);
    InterruptManagerForKernel_4D6E7305 (0x0000003B);
    var21 = *((int *) 0x000098E8);
    if (!(var21 == 0x00000200))
      goto label41;
    var26 = sceSyscon_driver_FD5C58CB ();
    if ((((((var26 >> 16) & 0x000000FF) + 0xFFFFFFD0) < 0x00000002)) != 0x00000000)
    {
      var38 = sceGpio_driver_317D9D2C (0x00000002, 0x00000000);
      sceGpio_driver_310F0CCF (0x00000004);
      var41 = *((int *) 0xBC1000B8);
      *((int *) 0xBC1000B8) = ((var41 & 0xFFFFFFFE) | (0x00000000 & 0x00000001));
    }
    sub_058D8 (0x00000001);
    sub_08A68 ();
    sub_08AA8 ();
    var33 = *((int *) 0x000098EC);
    if (var33 != 0x00000020)
    {
      ra = ((int *) sp)[2];
    }
    else
    {
      sub_05D88 ();
      ra = ((int *) sp)[2];
    }
  }
  var22 = ((int *) sp)[1];
  var23 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return 0x00000000;
}

/**
 * Subroutine at address 0x000078B4
 */
void sceUsb_driver_AE5DE6AF (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFC0;
  ((int *) sp)[7] = s3;
  var1 = arg3;
  ((int *) sp)[6] = s2;
  var2 = arg2;
  ((int *) sp)[4] = s0;
  var3 = arg1;
  ((int *) sp)[12] = ra;
  ((int *) sp)[11] = s7;
  ((int *) sp)[10] = s6;
  ((int *) sp)[9] = s5;
  ((int *) sp)[8] = s4;
  ((int *) sp)[5] = s1;
  if (!(arg1 == 0x00000000))
  {
    var4 = k1;
    k1 = k1 << 0x0000000B;
    var7 = InterruptManagerForKernel_FE28C6D9 ();
    if (var7 != 0x00000000)
    {
      k1 = var4;
    }
    else
    {
      var8 = k1 & var3;
      if (var8 < 0)
      {

      label59:
        k1 = var4;
      }
      else
      {
        var11 = SysclibForKernel_52DF196C (var3);
        var12 = k1 & (var3 + var11);
        if (var12 < 0)
          goto label59;
        var13 = k1 & (((var1 + var2) | var1) | var2);
        if (!(var13 >= 0))
          goto label59;
        var22 = *((int *) 0x00009970);
        var25 = ThreadManForKernel_4E3A1105 (var22, 0x00000001, 0x00000000);
        if (var25 < 0)
        {
          k1 = var4;
        }
        else
        {
          var28 = SysclibForKernel_7AB35214 (var3, "USBBusDriver", 0x0000000C);
          if (var28 != 0x00000000)
          {
            var39 = *((int *) 0x000098DC);
            var30 = 0x80243007;
            if (var39 == 0x00000000)
            {

            label55:
            }
            else
            {
              var40 = *((int *) 0x000098E8);
              var30 = 0x80243006;
              if (var40 == 0x00000200)
                goto label55;
              var43 = sub_08DEC (var3);
              var30 = 0x00000000;
              if (var43 == 0x00000000)
                goto label55;
              var44 = *((int *) 0x00009E40);
              var45 = sp;
              var48 = sub_0817C (var44, var45, var43);
              var49 = var48;
              if (var48 == 0x00000000)
              {
                var77 = *((int *) 0x00009800);
                var80 = sub_0811C (var77, var43);
                var30 = !(var80) ? 0x80243005 : 0x80243001;
                goto label55;
              }
              else
              {
                var50 = ((int *) var48)[14];
                var53 var54 = (*var50) (var2, var1);
                var30 = var53;
                if (var53 < 0)
                  goto label55;
                var57 = sub_08440 (var49);
                var58 = ((int *) sp)[0];
                if (var57 < 0)
                {
                  var72 = ((int *) var49)[15];
                  var30 = 0x80243002;
                  var75 var76 = (*var72) (0x00000000, 0x00000000, 0x80240000);
                }
                else
                {
                  if (var58 == 0x00000000)
                  {
                    var71 = ((int *) var49)[16];
                    *((int *) 0x00009E40) = var71;
                  }
                  else
                  {
                    var59 = ((int *) var49)[16];
                    ((int *) var58)[16] = var59;
                  }
                  var60 = *((int *) 0x00009800);
                  var63 = sub_081F0 (var60, var49);
                  var64 = ((int *) var49)[3];
                  var65 = *((int *) 0x00009800);
                  var66 = ((int *) var64)[0];
                  *((int *) 0x00009800) = (!(var63) ? var49 : var65);
                  if (var66 < 0)
                  {
                    ((int *) var64)[0] = 0xFFFFFFFF;
                  }
                  var67 = ((int *) var64)[2];
                  var68 = *((int *) 0x000098F4);
                  var69 = *((int *) 0x000098F8);
                  *((int *) 0x000098F4) = (var68 + var67);
                  var70 = ((int *) var49)[1];
                  *((int *) 0x000098F8) = ((var69 + var70) + 0xFFFFFFFF);

                label54:
                  var30 = 0x00000000;
                  goto label55;
                }
              }
            }
          }
          else
          {
            var29 = *((int *) 0x000098DC);
            var30 = 0x80243001;
            if (!(var29 == 0x00000001))
            {
              var31 = *((int *) 0x00009988);
              var34 var35 = (*var31) (var2, var1);
              var30 = var34;
              if (!(var34 < 0))
              {
                *((int *) 0x000098DC) = 0x00000001;
                goto label54;
              }
            }
            goto label55;
          }
          var36 = *((int *) 0x00009970);
          ThreadManForKernel_3F53E640 (var36, 0x00000001);
          k1 = var4;
        }
      }
    }
  }
  ra = ((int *) sp)[12];
  var14 = ((int *) sp)[11];
  var15 = ((int *) sp)[10];
  var16 = ((int *) sp)[9];
  var17 = ((int *) sp)[8];
  var18 = ((int *) sp)[7];
  var19 = ((int *) sp)[6];
  var20 = ((int *) sp)[5];
  var21 = ((int *) sp)[4];
  sp = sp + 0x00000040;
  return;
}

/**
 * Subroutine at address 0x00007B3C
 */
int sceUsb_driver_C2464FA0 (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFD0;
  ((int *) sp)[7] = s3;
  var1 = 0x80000103;
  var2 = arg3;
  ((int *) sp)[6] = s2;
  var3 = arg2;
  ((int *) sp)[4] = s0;
  var4 = arg1;
  ((int *) sp)[11] = ra;
  ((int *) sp)[10] = s6;
  ((int *) sp)[9] = s5;
  ((int *) sp)[8] = s4;
  ((int *) sp)[5] = s1;
  if (!(arg1 == 0x00000000))
  {
    var5 = k1;
    k1 = k1 << 0x0000000B;
    var8 = InterruptManagerForKernel_FE28C6D9 ();
    if (var8 != 0x00000000)
    {
      k1 = var5;
      var1 = 0x80000030;
    }
    else
    {
      var9 = k1 & var4;
      if (var9 < 0)
      {

      label50:
        k1 = var5;
        var1 = 0x80000103;
      }
      else
      {
        var12 = SysclibForKernel_52DF196C (var4);
        var13 = k1 & (var4 + var12);
        if (var13 < 0)
          goto label50;
        var14 = k1 & (((var2 + var3) | var2) | var3);
        if (!(var14 >= 0))
          goto label50;
        var22 = *((int *) 0x00009970);
        var1 = ThreadManForKernel_4E3A1105 (var22, 0x00000001, 0x00000000);
        if (var1 < 0)
        {
          k1 = var5;
        }
        else
        {
          var25 = *((int *) 0x000098E8);
          var26 = 0x80243006;
          if (!(var25 == 0x00000200))
          {
            var29 = SysclibForKernel_7AB35214 (var4, "USBBusDriver", 0x0000000C);
            if (var29 != 0x00000000)
            {
              var39 = *((int *) 0x000098DC);
              var26 = 0x80243007;
              if (!(var39 == 0x00000000))
              {
                var42 = sub_08DEC (var4);
                var26 = 0x00000000;
                if (!(var42 == 0x00000000))
                {
                  var43 = *((int *) 0x00009800);
                  var44 = sp;
                  var47 = sub_0817C (var43, var44, var42);
                  var48 = var47;
                  if (var47 == 0x00000000)
                  {
                    var67 = *((int *) 0x00009E40);
                    var70 = sub_0811C (var67, var42);
                    var26 = !(var70) ? 0x80243005 : 0x80243001;
                  }
                  else
                  {
                    var49 = ((int *) var47)[15];
                    var52 var53 = (*var49) (var3, var2);
                    var26 = var52;
                    if (!(var52 < 0))
                    {
                      var54 = ((int *) sp)[0];
                      if (var54 == 0x00000000)
                      {
                        var66 = ((int *) var48)[16];
                        *((int *) 0x00009800) = var66;
                      }
                      else
                      {
                        var55 = ((int *) var48)[16];
                        ((int *) var54)[16] = var55;
                      }
                      var56 = *((int *) 0x00009E40);
                      var59 = sub_081F0 (var56, var48);
                      var60 = ((int *) var48)[1];
                      var61 = *((int *) 0x000098F8);
                      var62 = ((int *) var48)[3];
                      var63 = *((int *) 0x00009E40);
                      *((int *) 0x000098F8) = ((var61 - var60) + 0x00000001);
                      var64 = ((int *) var62)[2];
                      var65 = *((int *) 0x000098F4);
                      *((int *) 0x00009E40) = (!(var59) ? var48 : var63);
                      *((int *) 0x000098F4) = (var65 - var64);

                    label46:
                      var26 = 0x00000000;
                    }
                  }
                }
              }
            }
            else
            {
              var30 = *((int *) 0x000098DC);
              var26 = 0x80243001;
              if (!(var30 == 0x00000000))
              {
                var31 = *((int *) 0x0000998C);
                var34 var35 = (*var31) (var3, var2);
                var26 = var34;
                if (!(var34 < 0))
                {
                  *((int *) 0x000098DC) = 0x00000000;
                  goto label46;
                }
              }
            }
          }
          var36 = *((int *) 0x00009970);
          ThreadManForKernel_3F53E640 (var36, 0x00000001);
          k1 = var5;
          var1 = var26;
        }
      }
    }
  }
  ra = ((int *) sp)[11];
  var15 = ((int *) sp)[10];
  var16 = ((int *) sp)[9];
  var17 = ((int *) sp)[8];
  var18 = ((int *) sp)[7];
  var19 = ((int *) sp)[6];
  var20 = ((int *) sp)[5];
  var21 = ((int *) sp)[4];
  sp = sp + 0x00000030;
  return var1;
}

/**
 * Subroutine at address 0x00007D80
 */
int sceUsb_driver_4E537366 (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFD0;
  ((int *) sp)[0] = s0;
  var1 = arg2;
  ((int *) sp)[3] = s3;
  var2 = arg3;
  ((int *) sp)[5] = s5;
  var3 = 0x80000103;
  var4 = arg1;
  ((int *) sp)[9] = ra;
  ((int *) sp)[8] = fp;
  ((int *) sp)[7] = s7;
  ((int *) sp)[6] = s6;
  ((int *) sp)[4] = s4;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  if (!((((0x00000000 < arg3)) & ((var1 < 0x00000001))) != 0x00000000))
  {
    var3 = 0x80000105;
    if (!((arg1 & 0x00000003) == 0x00000000))
    {
      var5 = k1;
      k1 = k1 << 0x0000000B;
      var8 = InterruptManagerForKernel_FE28C6D9 ();
      if (var8 != 0x00000000)
      {
        k1 = var5;
        var3 = 0x80000030;
      }
      else
      {
        var9 = ((var2 << 0x00000001) + var2) << 0x00000004;
        var10 = k1 & (((var1 + var9) | var1) | var9);
        var11 = 0x00000000;
        if (var10 < 0)
        {
          k1 = var5;
          var3 = 0x80000103;
        }
        else
        {
          var12 = var1;
          if (var2 <= 0)
          {

          label16:
            var14 = *((int *) 0x00009970);
            var17 = ThreadManForKernel_4E3A1105 (var14, 0x00000001, 0x00000000);
            if (var17 < 0)
            {
              k1 = var5;
              var3 = var17;
            }
            else
            {
              var18 = var1;
              var19 = 0x00000000;
              if (!((var4 & 0x00000001) == 0x00000000))
              {
                var20 = *((int *) 0x00009800);
                if (!(var20 == 0x00000000))
                {
                  var21 = (0x00000000 < var2);
                  while (1) {
                    var19 = var19 + 0x00000001;
                    if (var21 != 0x00000000)
                    {
                      var46 = ((int *) var20)[0];
                      var49 = SysclibForKernel_52DF196C (var46);
                      var50 = ((int *) var20)[0];
                      var51 = !(((var49 < 0x00000020))) ? 0x0000001F : var49;
                      SysclibForKernel_B49A7697 ((var18 + 0x00000004), var50, var51);
                      ((char *) (var18 + var51))[4] = 0x00000000;
                      ((int *) var18)[9] = 0x00000001;
                      var18 = var18 + 0x00000030;
                    }
                    var20 = ((int *) var20)[16];
                    var21 = (var19 < var2);
                    if (var20 != 0x00000000)
                      continue;
                    break;
                  }
                }
              }
              var22 = (var19 < var2);
              if (!((var4 & 0x00000002) == 0x00000000))
              {
                var23 = *((int *) 0x00009E40);
                var24 = (var19 < var2);
                if (!(var23 == 0x00000000))
                {
                  while (1) {
                    var19 = var19 + 0x00000001;
                    if (var24 != 0x00000000)
                    {
                      var38 = ((int *) var23)[0];
                      var41 = SysclibForKernel_52DF196C (var38);
                      var42 = ((int *) var23)[0];
                      var43 = !(((var41 < 0x00000020))) ? 0x0000001F : var41;
                      SysclibForKernel_B49A7697 ((var18 + 0x00000004), var42, var43);
                      ((char *) (var18 + var43))[4] = 0x00000000;
                      ((int *) var18)[9] = 0x00000002;
                      var18 = var18 + 0x00000030;
                    }
                    var23 = ((int *) var23)[16];
                    var24 = (var19 < var2);
                    if (var23 != 0x00000000)
                      continue;
                    break;
                  }
                  var22 = (var19 < var2);
                }
              }
              if (var22 == 0x00000000)
              {
              }
              else
              {
                var25 = var2 - var19;
                while (1) {
                  var25 = var25 + 0xFFFFFFFF;
                  ((char *) var18)[4] = 0x00000000;
                  ((int *) var18)[9] = 0x00000000;
                  var18 = var18 + 0x00000030;
                  if (var25 != 0x00000000)
                    continue;
                  break;
                }
              }
              var26 = *((int *) 0x00009970);
              ThreadManForKernel_3F53E640 (var26, 0x00000001);
              k1 = var5;
              var3 = var19;
            }
          }
          else
          {
            var13 = ((int *) var12)[0];
            while (1) {
              var11 = var11 + 0x00000001;
              var12 = var12 + 0x00000030;
              if (var13 != 0x00000030)
              {
                k1 = var5;
                var3 = 0x800001FE;
              }
              else
              {
                if (!(((var11 < var2)) != 0x00000000))
                  break;
                var13 = ((int *) var12)[0];
                continue;
              }
              goto label49;
            }
            goto label16;
          }
        }
      }
    }
  }

label49:
  ra = ((int *) sp)[9];
  var29 = ((int *) sp)[8];
  var30 = ((int *) sp)[7];
  var31 = ((int *) sp)[6];
  var32 = ((int *) sp)[5];
  var33 = ((int *) sp)[4];
  var34 = ((int *) sp)[3];
  var35 = ((int *) sp)[2];
  var36 = ((int *) sp)[1];
  var37 = ((int *) sp)[0];
  sp = sp + 0x00000030;
  return var3;
}

/**
 * Subroutine at address 0x00007FE4
 */
void sceUsb_driver_112CC951 (int arg1)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[0] = s0;
  var1 = arg1;
  ((int *) sp)[5] = ra;
  ((int *) sp)[4] = s4;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  if (!(arg1 == 0x00000000))
  {
    var2 = k1;
    k1 = k1 << 0x0000000B;
    var5 = InterruptManagerForKernel_FE28C6D9 ();
    if (var5 != 0x00000000)
    {
      k1 = var2;
    }
    else
    {
      var6 = k1 & var1;
      if (var6 < 0)
      {

      label29:
        k1 = var2;
      }
      else
      {
        var9 = SysclibForKernel_52DF196C (var1);
        var10 = k1 & (var1 + var9);
        if (!(var10 >= 0))
          goto label29;
        var16 = *((int *) 0x00009970);
        var19 = ThreadManForKernel_4E3A1105 (var16, 0x00000001, 0x00000000);
        if (var19 < 0)
        {
          k1 = var2;
        }
        else
        {
          var22 = SysclibForKernel_7AB35214 (var1, "USBBusDriver", 0x0000000C);
          var23 = 0x00000001;
          if (var22 != 0x00000000)
          {
            var28 = *((int *) 0x00009800);
            var31 = sub_0811C (var28, var1);
            if (!(var31 != 0x00000000))
            {
              var32 = *((int *) 0x00009E40);
              var35 = sub_0811C (var32, var1);
              var23 = !(var35) ? 0x80243005 : 0x00000002;

            label25:
            }
          }
          else
          {
            var24 = *((int *) 0x000098DC);
            var23 = ((var24 ^ 0x00000001)) ? 0x00000002 : 0x00000001;
            goto label25;
          }
          var25 = *((int *) 0x00009970);
          ThreadManForKernel_3F53E640 (var25, 0x00000001);
          k1 = var2;
        }
      }
    }
  }
  ra = ((int *) sp)[5];
  var11 = ((int *) sp)[4];
  var12 = ((int *) sp)[3];
  var13 = ((int *) sp)[2];
  var14 = ((int *) sp)[1];
  var15 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x0000811C
 */
int sub_0811C (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var1 = arg1;
  ((int *) sp)[2] = ra;
  if (arg1 == 0x00000000)
  {

  label10:
    var10 = var1;
  }
  else
  {
    while (1) {
      var2 = ((int *) var1)[0];
      var5 = SysclibForKernel_52DF196C (var2);
      var6 = ((int *) var1)[0];
      var9 = SysclibForKernel_7AB35214 (arg2, var6, var5);
      if (var9 == 0x00000000)
      {
        var10 = var1;
      }
      else
      {
        var1 = ((int *) var1)[16];
        if (var1 != 0x00000000)
          continue;
        break;
      }
      goto label11;
    }
    goto label10;
  }

label11:
  ra = ((int *) sp)[2];
  var11 = ((int *) sp)[1];
  var12 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return var10;
}

/**
 * Subroutine at address 0x0000817C
 */
int sub_0817C (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var1 = arg1;
  ((int *) sp)[3] = ra;
  ((int *) arg2)[0] = 0x00000000;
  if (arg1 == 0x00000000)
  {

  label10:
    var10 = var1;
  }
  else
  {
    while (1) {
      var2 = ((int *) var1)[0];
      var5 = SysclibForKernel_52DF196C (var2);
      var6 = ((int *) var1)[0];
      var9 = SysclibForKernel_7AB35214 (arg3, var6, var5);
      if (var9 == 0x00000000)
      {
        var10 = var1;
      }
      else
      {
        ((int *) arg2)[0] = var1;
        var1 = ((int *) var1)[16];
        if (var1 != 0x00000000)
          continue;
        break;
      }
      goto label11;
    }
    goto label10;
  }

label11:
  ra = ((int *) sp)[3];
  var11 = ((int *) sp)[2];
  var12 = ((int *) sp)[1];
  var13 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return var10;
}

/**
 * Subroutine at address 0x000081F0
 */
int sub_081F0 (int arg1, int arg2)
{
  var1 = arg1;
  if (!(arg1 == 0x00000000))
  {
    var2 = ((int *) arg1)[16];
    if (var2 == 0x00000000)
    {
      ((int *) arg1)[16] = arg2;
    }
    else
    {
      while (1) {
        var3 = ((int *) var2)[16];
        var4 = var2;
        var2 = var3;
        if (var3 != 0x00000000)
          continue;
        break;
      }
      ((int *) var4)[16] = arg2;
      var1 = var4;
    }
  }
  ((int *) arg2)[16] = 0x00000000;
  return var1;
}

/**
 * Subroutine at address 0x00008224
 */
void sceUsbBus_driver_B1644BE7 (int arg1)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[0] = s0;
  var1 = 0x80243002;
  var2 = arg1;
  ((int *) sp)[4] = ra;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  if (!(arg1 == 0x00000000))
  {
    var3 = ((int *) arg1)[0];
    var1 = 0x80243002;
    if (!(var3 == 0x00000000))
    {
      var4 = ((int *) var2)[14];
      if (var4 == 0x00000000)
      {

      label30:
        var1 = 0x80243002;
      }
      else
      {
        var5 = ((int *) var2)[15];
        if (var5 != 0x00000000)
        {
          var10 = ((int *) var2)[3];
          var11 = ((int *) var10)[0];
          if (var11 < 0)
          {
            var13 = ((int *) var10)[2];
          }
          else
          {
            var12 = ((int *) var10)[2];
            var13 = var11 + var12;
          }
          if (!(((var13 < 0x00000009)) == 0x00000000))
          {
            var14 = *((int *) 0x00009970);
            var17 = ThreadManForKernel_4E3A1105 (var14, 0x00000001, 0x00000000);
            var1 = var17;
            if (!(var17 < 0))
            {
              var18 = *((int *) 0x00009800);
              var19 = ((int *) var2)[0];
              var22 = sub_0811C (var18, var19);
              if (var22 != 0x00000000)
              {

              label25:
                var28 = 0x80243001;
              }
              else
              {
                var23 = *((int *) 0x00009E40);
                var24 = ((int *) var2)[0];
                var27 = sub_0811C (var23, var24);
                if (!(var27 == 0x00000000))
                  goto label25;
                var32 = *((int *) 0x00009E40);
                var28 = 0x00000000;
                var35 = sub_081F0 (var32, var2);
                var36 = *((int *) 0x00009E40);
                var37 = ((int *) var2)[0];
                *((int *) 0x00009E40) = (!(var35) ? var2 : var36);
                sub_08D60 (var37, 0x00000000);
              }
              var29 = *((int *) 0x00009970);
              ThreadManForKernel_3F53E640 (var29, 0x00000001);
              var1 = var28;
            }
          }
        }
        else
        {
          goto label30;
        }
      }
    }
  }
  ra = ((int *) sp)[4];
  var6 = ((int *) sp)[3];
  var7 = ((int *) sp)[2];
  var8 = ((int *) sp)[1];
  var9 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00008364
 */
void sceUsbBus_driver_C1E2A540 (int arg1)
{
  sp = sp + 0xFFFFFFD0;
  ((int *) sp)[6] = s2;
  ((int *) sp)[5] = s1;
  var1 = arg1;
  ((int *) sp)[8] = ra;
  ((int *) sp)[7] = s3;
  ((int *) sp)[4] = s0;
  if (!(var1 == 0x00000000))
  {
    var2 = *((int *) 0x00009970);
    var5 = ThreadManForKernel_4E3A1105 (var2, 0x00000001, 0x00000000);
    var6 = sp;
    if (!(var5 < 0))
    {
      var7 = ((int *) var1)[0];
      var8 = *((int *) 0x00009E40);
      var11 = sub_0817C (var8, var6, var7);
      var12 = ((int *) sp)[0];
      if (var11 == 0x00000000)
      {
        var26 = ((int *) var1)[0];
        var27 = *((int *) 0x00009800);
        var30 = sub_0811C (var27, var26);
        var15 = !(var30) ? 0x80243005 : 0x80243006;
      }
      else
      {
        if (var12 == 0x00000000)
        {
          var25 = ((int *) var11)[16];
          *((int *) 0x00009E40) = var25;
        }
        else
        {
          var13 = ((int *) var11)[16];
          ((int *) var12)[16] = var13;
        }
        var14 = ((int *) var1)[0];
        var15 = 0x00000000;
        sub_08D60 (var14, 0x00000001);
      }
      var18 = *((int *) 0x00009970);
      ThreadManForKernel_3F53E640 (var18, 0x00000001);
    }
  }
  ra = ((int *) sp)[8];
  var21 = ((int *) sp)[7];
  var22 = ((int *) sp)[6];
  var23 = ((int *) sp)[5];
  var24 = ((int *) sp)[4];
  sp = sp + 0x00000030;
  return;
}

/**
 * Subroutine at address 0x00008440
 */
int sub_08440 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  var1 = 0xFFFFFFFF;
  ((int *) sp)[2] = ra;
  ((int *) sp)[0] = s0;
  var2 = ((int *) arg1)[6];
  var3 = arg1;
  if (var2 == 0x00000000)
  {

  label58:
    ra = ((int *) sp)[2];

  label59:
    var24 = ((int *) sp)[1];
  }
  else
  {
    var4 = ((int *) arg1)[7];
    ra = ((int *) sp)[2];
    if (var4 == 0x00000000)
      goto label59;
    var5 = ((unsigned char *) var2)[7];
    var8 = sub_08668 (0x00000000, 0x00000000, var5, 0x00000001);
    var1 = 0xFFFFFFFF;
    if (var8 != 0x00000000)
      goto label58;
    var9 = ((int *) var3)[7];
    var10 = ((int *) var9)[0];
    ra = ((int *) sp)[2];
    if (var10 == 0x00000000)
      goto label59;
    var11 = ((int *) var9)[1];
    if (var11 == 0x00000000)
    {
      var24 = ((int *) sp)[1];
    }
    else
    {
      var12 = ((unsigned char *) var10)[4];
      var13 = 0x00000000;
      if (var12 == 0x00000000)
      {

      label15:
        var16 = ((int *) var9)[2];
        var1 = 0xFFFFFFFF;
        if (var16 == 0x00000000)
          goto label58;
        var17 = ((int *) var9)[3];
        if (var17 == 0x00000000)
        {
          var20 = ((int *) var3)[4];

        label27:
          if (var20 == 0x00000000)
          {
            var48 = ((int *) var3)[5];
            if (var48 == 0x00000000)
            {
              var1 = 0x00000000;
            }
            else
            {
              var1 = 0xFFFFFFFF;
            }
            goto label58;
          }
          else
          {
            var21 = ((int *) var3)[5];
            if (var21 == 0x00000000)
            {
              var1 = 0xFFFFFFFF;
              goto label58;
            }
            else
            {
              var22 = ((int *) var3)[6];
              var23 = ((unsigned short *) var22)[1];
              var1 = 0x00000000;
              if (!(((var23 < 0x00000200)) == 0x00000000))
                goto label58;
              var26 = ((unsigned char *) var20)[7];
              var29 = sub_08668 (0x00000000, 0x00000000, var26, 0x00000002);
              var1 = 0xFFFFFFFF;
              if (var29 != 0x00000000)
                goto label58;
              var30 = ((int *) var3)[5];
              var31 = ((int *) var30)[0];
              ra = ((int *) sp)[2];
              if (var31 == 0x00000000)
                goto label59;
              var32 = ((int *) var30)[1];
              if (var32 == 0x00000000)
              {
                var24 = ((int *) sp)[1];
              }
              else
              {
                var33 = ((unsigned char *) var31)[4];
                var34 = 0x00000000;
                if (var33 == 0x00000000)
                {

                label46:
                  var37 = ((int *) var30)[2];
                  var1 = 0xFFFFFFFF;
                  if (!(var37 == 0x00000000))
                  {
                    var38 = ((int *) var30)[3];
                    if (var38 == 0x00000000)
                    {
                      var1 = 0x00000000;
                    }
                    else
                    {
                      var39 = ((unsigned char *) var38)[0];
                      var40 = var38;
                      if (var39 != 0x00000000)
                      {
                        var41 = ((unsigned char *) var40)[2];
                        while (1) {
                          var42 = ((unsigned char *) var40)[3];
                          var43 = ((unsigned short *) var40)[2];
                          var46 = sub_08668 ((var41 & 0x0000000F), (var42 & 0x00000003), var43, 0x00000002);
                          var40 = var40 + 0x00000010;
                          var1 = 0xFFFFFFFF;
                          if (var46 != 0x00000000)
                            break;
                          var47 = ((unsigned char *) var40)[0];
                          if (var47 != 0x00000000)
                          {
                            var41 = ((unsigned char *) var40)[2];
                            continue;
                          }
                          else
                          {
                            var1 = 0x00000000;
                          }
                        }
                      }
                      else
                      {
                        var1 = 0x00000000;
                      }
                    }
                  }
                }
                else
                {
                  var35 = var32 + 0x00000008;
                  var36 = ((int *) var35)[0];
                  while (1) {
                    var34 = var34 + 0x00000001;
                    var35 = var35 + 0x0000000C;
                    var1 = 0xFFFFFFFF;
                    if (((var36 < 0x00000003)) == 0x00000000)
                      break;
                    if (!(((var34 < var33)) != 0x00000000))
                      goto label46;
                    var36 = ((int *) var35)[0];
                    continue;
                  }
                }
                goto label58;
              }
            }
          }
        }
        else
        {
          var18 = ((unsigned char *) var17)[0];
          var19 = var17;
          if (var18 != 0x00000000)
          {
            var49 = ((unsigned char *) var19)[2];
            while (1) {
              var50 = ((unsigned char *) var19)[3];
              var51 = ((unsigned short *) var19)[2];
              var54 = sub_08668 ((var49 & 0x0000000F), (var50 & 0x00000003), var51, 0x00000001);
              var19 = var19 + 0x00000010;
              var1 = 0xFFFFFFFF;
              if (var54 != 0x00000000)
                break;
              var55 = ((unsigned char *) var19)[0];
              if (var55 != 0x00000000)
              {
                var49 = ((unsigned char *) var19)[2];
                continue;
              }
              else
              {
                var20 = ((int *) var3)[4];
                goto label27;
              }
              goto label60;
            }
            goto label58;
          }
          else
          {
            var20 = ((int *) var3)[4];
            goto label27;
          }
        }
      }
      else
      {
        var14 = var11 + 0x00000008;
        var15 = ((int *) var14)[0];
        while (1) {
          var13 = var13 + 0x00000001;
          var14 = var14 + 0x0000000C;
          var1 = 0xFFFFFFFF;
          if (((var15 < 0x00000003)) == 0x00000000)
            break;
          if (!(((var13 < var12)) != 0x00000000))
            goto label15;
          var15 = ((int *) var14)[0];
          continue;
        }
        goto label58;
      }
    }
  }

label60:
  var25 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return var1;
}

/**
 * Subroutine at address 0x00008668
 */
int sub_08668 (int arg1, int arg2, int arg3, int arg4)
{
  if (arg2 == 0x00000001)
  {
    var2 = (arg3 < 0x00000400);
    if (!(arg4 != 0x00000002))
    {
      var2 = (arg3 < 0x00000401);
    }

  label29:
    var1 = 0xFFFFFFFF;
    if (!(var2 == 0x00000000))
    {
      var1 = 0x00000000;
    }
  }
  else
  {
    if (((arg2 < 0x00000002)) != 0x00000000)
    {
      var1 = 0xFFFFFFFF;
      if (!(arg2 != 0x00000000))
      {
        var4 = 0x00000040;
        if (arg4 != 0x00000002)
        {

        label19:
          var1 = 0x00000000;
          if (!(arg3 == 0x00000010))
          {
            var3 = 0x00000008;
            if (((arg3 < 0x00000011)) != 0x00000000)
            {

            label23:
              if (arg3 != var3)
              {
                var1 = 0xFFFFFFFF;
              }
              else
              {
                var1 = 0x00000000;
              }
            }
            else
            {
              if (!(arg3 == 0x00000020))
              {
                var3 = 0x00000040;
                goto label23;
              }
            }
          }
        }
        else
        {

        label15:
          if (arg3 == var4)
          {
            var1 = 0x00000000;
          }
          else
          {
          }
        }
      }
    }
    else
    {
      if (arg2 == 0x00000002)
      {
        if (arg4 == 0x00000002)
        {
          var4 = 0x00000200;
          goto label15;
        }
        else
        {
          goto label19;
        }
      }
      else
      {
        if (arg2 == 0x00000003)
        {
          var2 = (arg3 < 0x00000041);
          if (arg4 == 0x00000002)
          {
            var2 = (arg3 < 0x00000401);
          }
          goto label29;
        }
        else
        {
          var1 = 0xFFFFFFFF;
        }
      }
    }
  }
  return var1;
}

/**
 * Subroutine at address 0x0000873C
 */
void sub_0873C ()
{
  *((int *) 0x00009E40) = 0x00000000;
  return;
}

/**
 * Subroutine at address 0x0000874C
 */
void sub_0874C ()
{
  var1 = *((int *) 0x00009E40);
  return;
}

/**
 * Subroutine at address 0x00008760
 */
void sub_08760 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = sceSyscon_driver_DF20C984 ();
  ra = ((int *) sp)[0];
  if (!(var3 != 0x00000000))
  {
    var4 = *((int *) 0x00009EB4);
    if (var4 == 0x00000000)
    {
      var9 = *((int *) 0x00009EB8);
      ra = ((int *) sp)[0];
      if (!(var9 != 0xFFFFFFFF))
      {
        *((int *) 0x00009EB8) = 0x00000001;
      }
    }
    else
    {
      if (var4 <= 0)
      {
        if (var4 != 0xFFFFFFFF)
        {
          ra = ((int *) sp)[0];
        }
        else
        {
          *((int *) 0x00009EB4) = 0x00000001;
          var8 = sub_088D8 (0x00000001);
          ra = ((int *) sp)[0];
        }
      }
      else
      {
        if (var4 == 0x00000001)
        {
          var5 = *((int *) 0x00009EB8);
          ra = ((int *) sp)[0];
          if (!(var5 != 0x00000000))
          {
            *((int *) 0x00009EB8) = 0xFFFFFFFF;
          }
        }
        else
        {
          ra = ((int *) sp)[0];
        }
      }
    }
  }
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000087FC
 */
void sub_087FC ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var1 = *((int *) 0x00009EB4);
  if (var1 == 0x00000000)
  {
    var6 = *((int *) 0x00009EB8);
    ra = ((int *) sp)[0];
    if (!(var6 != 0x00000001))
    {
      *((int *) 0x00009EB8) = 0xFFFFFFFF;
    }
  }
  else
  {
    if (var1 <= 0)
    {
      if (var1 != 0xFFFFFFFF)
      {
        ra = ((int *) sp)[0];
      }
      else
      {
        *((int *) 0x00009EB4) = 0x00000000;
        var5 = sub_088D8 (0x00000000);
        ra = ((int *) sp)[0];
      }
    }
    else
    {
      if (var1 == 0x00000001)
      {
        var2 = *((int *) 0x00009EB8);
        if (var2 == 0xFFFFFFFF)
        {
          *((int *) 0x00009EB8) = 0x00000000;

        label17:
          ra = ((int *) sp)[0];
        }
        else
        {
          ra = ((int *) sp)[0];
        }
      }
      else
      {
        goto label17;
      }
    }
  }
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00008884
 */
void sub_08884 ()
{
  var1 = *((int *) 0x00009EB4);
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  if (var1 == 0xFFFFFFFF)
  {

  label7:
  }
  else
  {
    var4 = sceSyscon_driver_F350F666 (0x00009E54, 0x00000001);
    var5 = var4;
    if (!(var5 < 0))
    {
      if (!(var5 != 0x00000000))
        goto label7;
    }
  }
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000088D8
 */
int sub_088D8 (int arg1)
{
  *((char *) 0x00009E60) = 0x00000055;
  sp = sp + 0xFFFFFFF0;
  *((char *) 0x00009E61) = 0x00000003;
  *((char *) 0x00009E62) = arg1;
  ((int *) sp)[0] = ra;
  var3 = sceSyscon_driver_3AC3D2A4 (0x00009E54, 0x00000000, 0x0000892C, 0x00000000);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return (MIN (var3, 0x00000000));
}

/**
 * Subroutine at address 0x0000892C
 */
void sub_0892C (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = ra;
  ((int *) sp)[0] = s0;
  var1 = ((unsigned char *) arg1)[30];
  if (var1 == 0x00000082)
  {

  label10:
    var3 = *((int *) 0x00009EB8);
    if (var3 == 0xFFFFFFFF)
    {

    label15:
      *((int *) 0x00009EB4) = 0xFFFFFFFF;
    }
    else
    {
      *((int *) 0x00009EB8) = 0xFFFFFFFF;
      *((int *) 0x00009EB4) = var3;
      var6 = sub_088D8 (var3);
      if (var6 < 0)
      {
        goto label15;
      }
    }
    ra = ((int *) sp)[1];
  }
  else
  {
    var2 = ((unsigned char *) arg1)[14];
    if (!(var2 == 0x00000001))
      goto label10;
    var11 = sceSyscon_driver_DF20C984 ();
    if (var11 != 0x00000000)
      goto label10;
    var12 = *((int *) 0x00009EB8);
    var7 = 0x00000002;
    if (var12 != 0xFFFFFFFF)
      goto label10;
    ra = ((int *) sp)[1];
  }
  var8 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000089CC
 */
void sub_089CC ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[1] = ra;
  var1 = *((int *) 0x00009E48);
  if (var1 == 0x00000000)
  {
    var11 = sceSyscon_driver_28F7032E ();
    if (var11 == 0x00000000)
    {
      var12 = 0x00009A1C;
    }
    else
    {
      var12 = 0x00009A30;
    }
    *((int *) 0x00009E48) = var12;
  }
  var2 = *((int *) 0x00009E48);
  var3 = ((int *) var2)[0];
  *((int *) 0x00009E4C) = 0x00000000;
  *((int *) 0x00009E50) = 0x00000000;
  var6 var7 = (*var3) (arg1, var2, 0x00010000, arg4, arg5, arg6, arg7, arg8);
  ra = ((int *) sp)[1];
  var8 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00008A3C
 */
void sceUsbBus_driver_FBA2072B ()
{
  var1 = *((int *) 0x00009E44);
  if (!(var1 == 0x00000000))
  {
    *((int *) 0x00009E50) = 0x00000001;
  }
  return;
}

/**
 * Subroutine at address 0x00008A5C
 */
int sceUsbBus_driver_8A3EB5D2 ()
{
  var1 = *((int *) 0x00009E50);
  return var1;
}

/**
 * Subroutine at address 0x00008A68
 */
void sub_08A68 ()
{
  *((int *) 0x00009E50) = 0x00000000;
  return;
}

/**
 * Subroutine at address 0x00008A74
 */
void sceUsbBus_driver_90B82F55 ()
{
  *((int *) 0x00009E44) = 0x00000001;
  return;
}

/**
 * Subroutine at address 0x00008A84
 */
void sceUsbBus_driver_7B87815D ()
{
  *((int *) 0x00009E44) = 0x00000000;
  return;
}

/**
 * Subroutine at address 0x00008A90
 */
void sceUsbBus_driver_48CCE3C1 ()
{
  var1 = *((int *) 0x00009E4C);
  return;
}

/**
 * Subroutine at address 0x00008A9C
 */
int sub_08A9C ()
{
  var1 = *((int *) 0x00009E44);
  return var1;
}

/**
 * Subroutine at address 0x00008AA8
 */
void sub_08AA8 ()
{
  var1 = *((int *) 0x00009E44);
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[1] = ra;
  if (!(var1 == 0x00000000))
  {
    var2 = *((int *) 0x00009E4C);
    if (var2 == 0x00000000)
    {
      var4 = *((int *) 0x00009E48);
      var5 = ((int *) var4)[2];
      var8 var9 = (*var5) (var2, arg2, var4, 0x00010000, arg5, arg6, arg7, arg8);
      *((int *) 0x00009E4C) = 0x00000001;
    }
  }
  ra = ((int *) sp)[1];
  var3 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00008AFC
 */
void sub_08AFC ()
{
  var1 = *((int *) 0x00009E44);
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[1] = ra;
  if (!(var1 == 0x00000000))
  {
    var2 = *((int *) 0x00009E4C);
    if (var2 != 0x00000000)
    {
      var4 = *((int *) 0x00009E48);
      var5 = ((int *) var4)[3];
      var8 var9 = (*var5) (var2, var4, 0x00010000, arg4, arg5, arg6, arg7, arg8);
      *((int *) 0x00009E4C) = 0x00000000;
    }
  }
  ra = ((int *) sp)[1];
  var3 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00008B4C
 */
int sub_08B4C ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var1 = *((int *) 0x00009E48);
  var2 = ((int *) var1)[4];
  var5 var6 = (*var2) (var1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return var5;
}

/**
 * Subroutine at address 0x00008B74
 */
void sub_08B74 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  var1 = *((int *) 0x00009E4C);
  ((int *) sp)[0] = s0;
  ((int *) sp)[2] = ra;
  if (var1 != 0x00000000)
  {
    var10 = *((int *) 0x00009E48);
    var11 = ((int *) var10)[3];
    var14 var15 = (*var11) (var11, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    *((int *) 0x00009E4C) = 0x00000000;
  }
  var2 = *((int *) 0x00009E48);
  var3 = ((int *) var2)[1];
  var6 var7 = (*var3) (arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
  ra = ((int *) sp)[2];
  var8 = ((int *) sp)[1];
  var9 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00008BD0
 */
void sub_08BD0 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = sceGpio_driver_317D9D2C (0x00000017, 0x00000000);
  var4 = var3;
  if (!(var3 < 0))
  {
    sceGpio_driver_103C3EB2 (0x00800000);
    var4 = 0x00000000;
  }
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00008C0C
 */
void sub_08C0C ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = sceGpio_driver_317D9D2C (0x00000017, 0x00000002);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00008C30
 */
void sub_08C30 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sceGpio_driver_310F0CCF (0x00800000);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00008C4C
 */
void sub_08C4C ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sceGpio_driver_103C3EB2 (0x00800000);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00008C68
 */
void sub_08C68 ()
{
  return;
}

/**
 * Subroutine at address 0x00008C70
 */
void sub_08C70 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  *((int *) 0x00009EB8) = 0xFFFFFFFF;
  *((int *) 0x00009EB4) = 0xFFFFFFFF;
  sceSyscon_driver_6C388E02 (0x00008D1C, 0x00000000);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00008CAC
 */
void sub_08CAC ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[2] = s2;
  ((int *) sp)[3] = ra;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  sceSyscon_driver_6C388E02 (0x00000000, 0x00000000);
  var3 = *((int *) 0x00009EB4);
  if (!(var3 == 0xFFFFFFFF))
  {
    while (1) {
      var6 = sceSyscon_driver_F350F666 (0x00009E54, 0x00000000);
      var7 = *((int *) 0x00009EB4);
      if (var6 < 0)
        break;
      if (var7 != 0xFFFFFFFF)
        continue;
      break;
    }
  }
  ra = ((int *) sp)[3];
  var8 = ((int *) sp)[2];
  var9 = ((int *) sp)[1];
  var10 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00008D1C
 */
void sub_08D1C (int arg1)
{
  var1 = *((int *) 0x00009E4C);
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  if ((((0x00000000 < var1)) & ((arg1 < 0x00000001))) == 0x00000000)
  {
    sub_087FC ();
    ra = ((int *) sp)[0];
  }
  else
  {
    sub_08760 ();
    ra = ((int *) sp)[0];
  }
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00008D60
 */
void sub_08D60 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[1] = s1;
  var1 = *((int *) 0x00009A44);
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  ((int *) sp)[4] = ra;
  var4 = SysclibForKernel_52DF196C (var1);
  var5 = *((int *) 0x00009A44);
  var8 = SysclibForKernel_7AB35214 (arg1, var5, var4);
  ra = ((int *) sp)[4];
  if (!(var8 != 0x00000000))
  {
    if (arg2 != 0x00000000)
    {
      var15 = *((int *) 0x00009EBC);
      var10 = var15 & (!0x00000001);
    }
    else
    {
      var9 = *((int *) 0x00009EBC);
      var10 = var9 | 0x00000001;
    }
    *((int *) 0x00009EBC) = var10;
    ra = ((int *) sp)[4];
  }
  var11 = ((int *) sp)[3];
  var12 = ((int *) sp)[2];
  var13 = ((int *) sp)[1];
  var14 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00008DEC
 */
int sub_08DEC (int arg1)
{
  var1 = *((int *) 0x00009EBC);
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var2 = arg1;
  ((int *) sp)[1] = ra;
  if (var1 == 0x00000000)
  {

  label11:
    var3 = var2;
  }
  else
  {
    if (!((var1 & 0x00000001) != 0x00000000))
      goto label11;
    var7 = SysclibForKernel_7AB35214 (arg1, "USBAccBaseDriver", 0x00000010);
    var3 = 0x00000000;
    if (!(var7 == 0x00000000))
    {
      var10 = SysclibForKernel_7AB35214 (var2, "USBGps_Driver", 0x0000000D);
      var3 = "USBGpsDebug_Driver";
      if (!(var10 == 0x00000000))
      {
        var3 = var2;
      }
    }
  }
  ra = ((int *) sp)[1];
  var4 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return var3;
}

/**
 * Subroutine at address 0x00008E70
 */
int sub_08E70 (int arg1)
{
  var1 = *((int *) 0x00009EBC);
  var2 = 0x00000251;
  if (var1 == 0x00000000)
  {

  label4:
    var2 = arg1;
  }
  else
  {
    if (!((var1 & 0x00000001) != 0x00000000))
      goto label4;
  }
  return var2;
}

