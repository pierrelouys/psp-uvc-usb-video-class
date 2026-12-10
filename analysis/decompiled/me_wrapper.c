#include <pspsdk.h>
#include "me_wrapper.h"

/*
 * Imports from library: sceSysreg_driver
 */
extern void sceSysreg_driver_0AE8E549 ();
extern void sceSysreg_driver_1A27B224 ();
extern void sceSysreg_driver_38527743 ();
extern void sceSysreg_driver_457FEBA9 ();
extern void sceSysreg_driver_48F1C4AD ();
extern void sceSysreg_driver_55FF02E9 ();
extern void sceSysreg_driver_61FAE917 ();
extern void sceSysreg_driver_7AA8A8BE ();
extern void sceSysreg_driver_A5CC6025 ();
extern void sceSysreg_driver_B73D3619 ();
extern void sceSysreg_driver_C4C21CAB ();
extern int sceSysreg_driver_E2A5D1EE ();

/*
 * Imports from library: UtilsForKernel
 */
extern void UtilsForKernel_34B9FA9E (int arg1, int arg2);
extern void UtilsForKernel_6C6887EE ();
extern void UtilsForKernel_920F104A ();
extern void UtilsForKernel_B435DEC5 ();

/*
 * Imports from library: IoFileMgrForKernel
 */
extern int IoFileMgrForKernel_109F50BC (int arg1, int arg2, int arg3);
extern int IoFileMgrForKernel_27EB27B8 (int arg1, int arg2, int arg3, int arg4, int arg5);
extern int IoFileMgrForKernel_6A638D83 (int arg1, int arg2, int arg3);
extern void IoFileMgrForKernel_810C4BC3 (int arg1);

/*
 * Imports from library: sceSysEventForKernel
 */
extern void sceSysEventForKernel_CD9E4BB5 (int arg1);
extern void sceSysEventForKernel_D7D3FDCD (int arg1);

/*
 * Imports from library: SysclibForKernel
 */
extern void SysclibForKernel_81D0D1F7 ();
extern void SysclibForKernel_AB7592FF (int arg1, int arg2, int arg3);

/*
 * Imports from library: SysMemForKernel
 */
extern void SysMemForKernel_22A114DC ();
extern void SysMemForKernel_7158CE7E (int arg1, int arg2, int arg3, int arg4, int arg5);
extern int SysMemForKernel_B4F00CB5 ();
extern int SysMemForKernel_C4EEAF20 (int arg1, int arg2);
extern int SysMemForKernel_D3CA555C ();
extern int SysMemForKernel_FDC97D28 ();

/*
 * Imports from library: InterruptManagerForKernel
 */
extern int InterruptManagerForKernel_092968F4 ();
extern int InterruptManagerForKernel_4D6E7305 (int arg1);
extern int InterruptManagerForKernel_58DD8978 (int arg1, int arg2, int arg3, int arg4, int arg5);
extern void InterruptManagerForKernel_5F10D406 (int arg1);

/*
 * Imports from library: ThreadManForKernel
 */
extern int ThreadManForKernel_0DDCD2C9 (int arg1, int arg2);
extern void ThreadManForKernel_1FB15A32 (int arg1, int arg2);
extern int ThreadManForKernel_3F53E640 (int arg1, int arg2);
extern void ThreadManForKernel_402FCF22 (int arg1, int arg2, int arg3, int arg4, int arg5);
extern int ThreadManForKernel_4E3A1105 (int arg1, int arg2, int arg3);
extern int ThreadManForKernel_55C20A00 (int arg1, int arg2, int arg3, int arg4);
extern void ThreadManForKernel_6B30100F (int arg1, int arg2);
extern void ThreadManForKernel_812346E4 (int arg1, int arg2);
extern int ThreadManForKernel_B011B11F (int arg1, int arg2, int arg3);
extern int ThreadManForKernel_B7D098C6 (int arg1, int arg2, int arg3, int arg4);
extern void ThreadManForKernel_CEADEB47 (int arg1);
extern int ThreadManForKernel_D6DA4BA1 (int arg1, int arg2, int arg3, int arg4, int arg5);

/*
 * Imports from library: sceDdr_driver
 */
extern void sceDdr_driver_87D86769 (int arg1);

/*
 * Imports from library: sceSyscon_driver
 */
extern void sceSyscon_driver_9BC5E33B (int arg1);

/*
 * Imports from library: sceLFatFs_driver
 */
extern void sceLFatFs_driver_933F6E29 ();

/*
 * Imports from library: sceWmd_driver
 */
extern int sceWmd_driver_7A0E484C (int arg1, int arg2, int arg3);

/**
 * Subroutine at address 0x00000000
 */
void sub_00000 ()
{
  var1 = *((int *) 0xBC100000);
  if (var1 == 0x00000000)
  {
    *((int *) 0xBC100040) = 0x00000000;
    *((int *) 0xBC100050) = 0x00000007;
    *((int *) 0xBC100004) = 0xFFFFFFFF;
    __asm__ ("sync;"
             "mfc0       $k0, Config;"
             "mtc0       $zr, TagLo;"
             "mtc0       $zr, TagHi;"
      : "=r"(k0));
    var3 = (k0 >> 9) & 0x00000007;
    k1 = 0x00000800 << var3;
    while (1) {
      k1 = k1 + 0xFFFFFFC0;
      __asm__ ("cache      0x1, 0($k1);"
        : 
        : "=r"(k1));
      if (k1 != 0x00000000)
        continue;
      break;
    }
    var4 = (k0 >> 6) & 0x00000007;
    k1 = 0x00000800 << var4;
    while (1) {
      k1 = k1 + 0xFFFFFFC0;
      __asm__ ("cache      0x11, 0($k1);"
        : 
        : "=r"(k1));
      if (k1 != 0x00000000)
        continue;
      break;
    }
    __asm__ ("mtc0       $zr, Cause;");
    k0 = 0x20000000;
    __asm__ ("mtc0       $k0, Status;"
      : 
      : "=r"(k0));
    k0 = 0xBCC00000;
    ((int *) k0)[4] = 0x00000001;
    while (1) {
      var5 = ((int *) k0)[4];
      if ((var5 & 0x00000001) == 0x00000001)
        continue;
      break;
    }
    ((int *) k0)[28] = 0x00000001;
    ((int *) k0)[12] = 0x00000008;
    ((int *) k0)[16] = 0x00000002;
    ra = 0x00000000;
    ra = ra + 0x00001FA8;
    sp = 0x88400000;
    __asm__ ("sync;");
  }
  else
  {
    __asm__ ("cfc0       $v0, $9;"
      : "=r"(var2));
  }
  return;
}

/**
 * Subroutine at address 0x000000D4
 */
void sceMeVideo_driver_C441994C (int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[3] = ra;
  var1 = arg2;
  var2 = 0xFFFFFFFE;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  var3 = ((int *) arg2)[0];
  var4 = arg1;
  if (!(((0x05100601 < var3)) != 0x00000000))
  {
    var5 = ((int *) var1)[4];
    var6 = 0x00000000;
    var2 = 0xFFFFFFFF;
    if (!(var5 == 0x00000000))
    {
      if (arg1 == 0x00000000)
      {
        var22 = sceMeCore_driver_635397BB (arg1, var5, var4, var3, arg5, arg6, arg7, arg8);
        ((int *) var1)[6] = var22;
        if (var22 == 0x00000000)
        {
          var6 = 0xFFFFFFFD;
          ((int *) var1)[2] = 0xFFFFFFF8;
          ((int *) var1)[8] = 0x00000000;
        }
        else
        {
          ((int *) var1)[2] = 0x00000001;
          var23 = ((int *) var1)[4];
          var24 = ((int *) var23)[1];
          ((int *) var1)[8] = var24;
        }
      }
      else
      {
        if (var4 == 0x00000001)
        {
          var12 = sceMeCore_driver_FA398D71 (0x00000024, var5, var4, var3, arg5, arg6, arg7, arg8);
          var13 = ((int *) var1)[11];
          var14 = ((int *) var1)[12];
          var15 = ((int *) var1)[13];
          var16 = var12;
          var19 = sceMeCore_driver_FA398D71 (0x00000023, var13, var14, var15);
          ((int *) var1)[6] = var16;
          ((int *) var1)[8] = var19;
          if ((((0x00000000 < var16)) & ((0x00000000 < var19))) == 0x00000000)
          {
            var6 = 0xFFFFFFFD;
            ((int *) var1)[2] = 0x80000000;
          }
          else
          {
            ((int *) var1)[2] = 0x00000000;
          }
        }
        else
        {
          var6 = 0xFFFFFFFF;
        }
      }
      var2 = var6;
    }
  }
  ra = ((int *) sp)[3];
  var7 = ((int *) sp)[2];
  var8 = ((int *) sp)[1];
  var9 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000001DC
 */
void sceMeVideo_driver_E8CD3C75 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  var1 = arg2;
  var2 = arg1;
  ((int *) sp)[5] = ra;
  ((int *) sp)[4] = s4;
  ((int *) sp)[3] = s3;
  ((int *) sp)[0] = s0;
  var3 = ((int *) arg2)[0];
  var4 = 0xFFFFFFFE;
  if (((0x05100601 < var3)) == 0x00000000)
  {
    ((int *) var1)[2] = 0x00000000;
    var12 = InterruptManagerForKernel_092968F4 ();
    var13 = var12;
    var14 = *((int *) 0x00002C40);
    var17 = SysMemForKernel_B4F00CB5 ();
    if (((0x05FFFFFF < var17)) == 0x00000000)
    {
      if (var14 != 0x00000000)
      {

      label12:
        InterruptManagerForKernel_5F10D406 (var13);
        var4 = 0xFFFFFFFC;
      }
      else
      {
        var18 = 0x00000001 << var2;

      label15:
        *((int *) 0x00002C40) = var18;
        InterruptManagerForKernel_5F10D406 (var13);
        if (var2 == 0x00000001)
        {
          var33 = ((int *) var1)[5];
          var34 = ((int *) var1)[6];
          var37 = sceMeCore_driver_635397BB (0x00000025, (var1 + 0x0000000C), var33, var34, 0x00000000);
          if (var37 == 0x00000000)
          {

          label37:
            sceMePower_driver_984E2608 (0x00000001);
            var4 = 0x00000000;
          }
          else
          {
            var40 = sub_01214 (var1, var37);
            var4 = var40;
          }
        }
        else
        {
          if (var2 == 0x00000000)
          {
            var23 = ((int *) var1)[5];
            var24 = ((int *) var1)[7];
            var27 = sceMeCore_driver_635397BB (0x00000001, (var1 + 0x0000000C), var23, var24);
            if (var27 < 0)
            {
              var32 = sub_011E4 (var1, var27);
              var4 = var32;
            }
            else
            {
              sceMePower_driver_B37562AA (0x00000001);
              goto label37;
            }
          }
          else
          {
            if (!(var2 != 0x00000003))
              goto label37;
            var4 = 0xFFFFFFFF;
          }
        }
      }
    }
    else
    {
      if (((var14 >> var2) & 0x00000001) != 0x00000000)
        goto label12;
      var18 = var14 | (0x00000001 << var2);
      if ((var18 & 0x00000003) == 0x00000003)
        goto label12;
      goto label15;
    }
  }
  ra = ((int *) sp)[5];
  var5 = ((int *) sp)[4];
  var6 = ((int *) sp)[3];
  var7 = ((int *) sp)[2];
  var8 = ((int *) sp)[1];
  var9 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x0000034C
 */
void sceMeVideo_driver_8768915D (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[5] = s1;
  var1 = arg2;
  ((int *) sp)[6] = ra;
  ((int *) sp)[4] = s0;
  var2 = ((int *) arg2)[0];
  var3 = 0xFFFFFFFE;
  if (!(((0x05100601 < var2)) != 0x00000000))
  {
    ((int *) var1)[2] = 0x00000000;
    if (arg1 == 0x00000000)
    {
      var21 = ((int *) var1)[15];
      var22 = var21 + 0xFFFFFFFF;
      var3 = 0xFFFFFFFF;
      if (!(((var22 < 0x00000004)) == 0x00000000))
      {
        var23 = ((int *) var1)[14];
        var24 = ((int *) var1)[11];
        if (var23 != 0x00000000)
        {
          var45 = (var22 * 0x00000148) + var23;
          var46 = (var22 * 0x0000002C) + var24;
          while (1) {
            var22 = var22 + 0xFFFFFFFF;
            ((int *) var46)[9] = var45;
            var45 = var45 + 0xFFFFFEB8;
            ((int *) var46)[10] = (var45 + 0x000000A4);
            var46 = var46 + 0xFFFFFFD4;
            if (var22 >= 0)
              continue;
            break;
          }
          var26 = ((int *) var1)[15];
        }
        else
        {
          var25 = (var22 * 0x0000002C) + var24;
          while (1) {
            var22 = var22 + 0xFFFFFFFF;
            ((int *) var25)[9] = 0x00000000;
            ((int *) var25)[10] = 0x00000000;
            var25 = var25 + 0xFFFFFFD4;
            if (var22 >= 0)
              continue;
            break;
          }
          var26 = ((int *) var1)[15];
        }
        var27 = var1 + 0x0000002C;
        UtilsForKernel_34B9FA9E (var24, (var26 * 0x0000002C));
        UtilsForKernel_34B9FA9E (var27, 0x00000030);
        var32 = ((int *) var1)[3];
        var33 = ((int *) var1)[9];
        var34 = ((int *) var1)[10];
        var35 = ((int *) var1)[4];
        var36 = ((int *) var1)[11];
        var37 = ((int *) var1)[12];
        var38 = ((int *) var1)[13];
        ((int *) sp)[0] = var27;
        var41 = sceMeCore_driver_FA398D71 (0x00000002, var32, var33, var34, var35, var36, var37, var38);
        if (var41 >= 0)
        {
          var3 = 0x00000000;
        }
        else
        {
          var44 = sub_011E4 (var1, var41);
          var3 = var44;
        }
      }
    }
    else
    {
      if (arg1 != 0x00000001)
      {
        var3 = 0xFFFFFFFF;
      }
      else
      {
        var4 = ((int *) var1)[4];
        var5 = ((int *) var1)[10];
        var6 = ((int *) var1)[9];
        ((int *) var4)[1] = var5;
        ((int *) var4)[0] = var6;
        var7 = ((int *) var1)[14];
        ((int *) var4)[3] = 0x00000040;
        ((int *) var4)[2] = var7;
        ((int *) var4)[4] = 0x00000000;
        UtilsForKernel_34B9FA9E (var4, 0x00000100);
        var10 = ((int *) var1)[3];
        var11 = ((int *) var1)[7];
        var12 = ((int *) var1)[8];
        var15 = sceMeCore_driver_FA398D71 (0x00000020, var10, var4, var11, var12);
        if (var15 != 0x00000000)
        {
          var20 = sub_01214 (var1, var15);
          var3 = var20;
        }
        else
        {
          var3 = 0x00000000;
        }
      }
    }
  }
  ra = ((int *) sp)[6];
  var16 = ((int *) sp)[5];
  var17 = ((int *) sp)[4];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00000500
 */
void sceMeVideo_driver_4D78330C (int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[1] = ra;
  var1 = arg2;
  var2 = ((int *) arg2)[0];
  var3 = 0xFFFFFFFE;
  if (!(((0x05100601 < var2)) != 0x00000000))
  {
    ((int *) var1)[2] = 0x00000000;
    if (arg1 == 0x00000000)
    {
      var12 = ((int *) var1)[15];
      var13 = var12 + 0xFFFFFFFF;
      var3 = 0xFFFFFFFF;
      if (!(((var13 < 0x00000004)) == 0x00000000))
      {
        var14 = ((int *) var1)[14];
        var15 = ((int *) var1)[11];
        if (var14 != 0x00000000)
        {
          arg8 = (var13 * 0x00000148);
          var26 = arg8 + var14;
          arg7 = (var13 * 0x0000002C);
          var27 = arg7 + var15;
          while (1) {
            var13 = var13 + 0xFFFFFFFF;
            ((int *) var27)[9] = var26;
            var26 = var26 + 0xFFFFFEB8;
            ((int *) var27)[10] = (var26 + 0x000000A4);
            var27 = var27 + 0xFFFFFFD4;
            if (var13 >= 0)
              continue;
            break;
          }
          var17 = ((int *) var1)[3];
        }
        else
        {
          arg6 = 0x0000002C;
          arg5 = (var13 * 0x0000002C);
          var16 = arg5 + var15;
          while (1) {
            var13 = var13 + 0xFFFFFFFF;
            ((int *) var16)[9] = 0x00000000;
            ((int *) var16)[10] = 0x00000000;
            var16 = var16 + 0xFFFFFFD4;
            if (var13 >= 0)
              continue;
            break;
          }
          var17 = ((int *) var1)[3];
        }
        var18 = ((int *) var1)[4];
        var19 = ((int *) var1)[11];
        var22 = sceMeCore_driver_635397BB (0x00000003, var17, var18, var19, arg5, arg6, arg7, arg8);
        if (var22 >= 0)
        {
          var3 = 0x00000000;
        }
        else
        {
          var25 = sub_011E4 (var1, var22);
          var3 = var25;
        }
      }
    }
    else
    {
      var3 = 0xFFFFFFFF;
      if (!(arg1 != 0x00000001))
      {
        var4 = ((int *) var1)[3];
        var7 = sceMeCore_driver_635397BB (0x00000021, var4, 0xFFFFFFFF, var2, arg5, arg6, arg7, arg8);
        if (var7 != 0x00000000)
        {
          var11 = sub_01214 (var1, var7);
          var3 = var11;
        }
        else
        {
          var3 = 0x00000000;
        }
      }
    }
  }
  ra = ((int *) sp)[1];
  var8 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00000630
 */
void sceMeVideo_driver_8DD56014 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  var1 = arg2;
  var2 = arg1;
  ((int *) sp)[4] = ra;
  ((int *) sp)[3] = s3;
  ((int *) sp)[0] = s0;
  var3 = ((int *) arg2)[0];
  var4 = 0xFFFFFFFE;
  if (((0x05100601 < var3)) == 0x00000000)
  {
    var11 = InterruptManagerForKernel_092968F4 ();
    var12 = *((int *) 0x00002C40);
    var13 = var11;
    if (((var12 >> var2) & 0x00000001) == 0x00000000)
    {
      InterruptManagerForKernel_5F10D406 (var13);
      var4 = 0xFFFFFFFC;
    }
    else
    {
      *((int *) 0x00002C40) = (var12 - (0x00000001 << var2));
      InterruptManagerForKernel_5F10D406 (var13);
      ((int *) var1)[2] = 0x00000000;
      if (var2 == 0x00000001)
      {
        var28 = ((int *) var1)[3];
        var31 = sceMeCore_driver_635397BB (0x00000022, var28);
        var16 = *((int *) 0x00002C40);
        if (var31 == 0x00000000)
        {

        label30:
          if (var16 == 0x00000000)
          {
            sceMePower_driver_984E2608 (0x00000000);
            var4 = 0x00000000;
          }
          else
          {
            var4 = 0x00000000;
          }
        }
        else
        {
          var34 = sub_01214 (var1, var31);
          var4 = var34;
        }
      }
      else
      {
        if (var2 == 0x00000000)
        {
          var19 = ((int *) var1)[3];
          var22 = sceMeCore_driver_635397BB (0x00000004, var19);
          if (var22 < 0)
          {
            var27 = sub_011E4 (var1, var22);
            var4 = var27;
          }
          else
          {
            sceMePower_driver_B37562AA (0x00000000);
            var16 = *((int *) 0x00002C40);
            goto label30;
          }
        }
        else
        {
          var4 = 0xFFFFFFFF;
          if (!(var2 != 0x00000003))
          {
            var16 = *((int *) 0x00002C40);
            goto label30;
          }
        }
      }
    }
  }
  ra = ((int *) sp)[4];
  var5 = ((int *) sp)[3];
  var6 = ((int *) sp)[2];
  var7 = ((int *) sp)[1];
  var8 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00000760
 */
void sceMeVideo_driver_6D68B223 (int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var1 = arg3;
  ((int *) sp)[2] = ra;
  ((int *) sp)[1] = s1;
  var2 = ((int *) arg3)[0];
  var3 = 0xFFFFFFFE;
  var4 = arg1;
  if (!(((0x05100601 < var2)) != 0x00000000))
  {
    if (((arg2 < 0x00000008)) == 0x00000000)
    {
    case 0:
    case 4:

    label40:
      var3 = 0xFFFFFFFF;
    }
    else
    {
      var5 = arg2 << 0x00000002;
      var6 = var5 + 0x00002B44;
      var7 = ((int *) var6)[0];
      switch () {
      goto label40;
      case 1:
        var3 = 0xFFFFFFFF;
        if (!(var4 != 0x00000000))
        {
          ((int *) var1)[2] = 0x00000000;
          var10 = ((int *) var1)[3];
          var11 = ((int *) var1)[4];
          var12 = ((int *) var1)[16];
          var13 = ((int *) var1)[17];
          var14 = ((int *) var1)[18];
          var15 = ((int *) var1)[19];
          var18 = sceMeCore_driver_635397BB (0x00000005, var10, var11, var12, var13, var14, var15, arg8);

        label35:
          ((int *) var1)[2] = 0x00000000;
          if (var18 >= 0)
          {

          label36:
            var3 = 0x00000000;
          }
          else
          {
            var21 = sub_011E4 (var1, var18);
            var3 = var21;
          }
        }
      case 2:
        var3 = 0xFFFFFFFF;
        if (!(var4 != 0x00000001))
        {
          var22 = ((int *) var1)[4];
          var23 = ((int *) var1)[9];
          var24 = ((int *) var1)[10];
          var25 = ((int *) var1)[3];
          ((int *) var22)[0] = var23;
          ((int *) var22)[1] = var24;
          var28 = sceMeCore_driver_635397BB (0x00000026, var25, var22, var6, var2, var5, 0x00000000, arg8);
          if (var28 != 0x00000000)
          {
            ((int *) var1)[11] = 0x00000000;
            ((int *) var1)[12] = 0x00000000;
            ((int *) var1)[13] = 0x00000000;
            var34 = sub_01214 (var1, var28);
            var3 = var34;
          }
          else
          {
            ((int *) var1)[2] = 0x00000000;
            var29 = ((int *) var22)[12];
            ((int *) var1)[11] = var29;
            var30 = ((int *) var22)[13];
            ((int *) var1)[12] = var30;
            var31 = ((int *) var22)[14];
            ((int *) var1)[13] = var31;
            goto label36;
          }
        }
      case 3:
        if (var4 == 0x00000000)
        {
          var40 = sceMeCore_driver_635397BB (0x00000006, (var1 + 0x00000004), var4, var6, var2, var5, 0x00000000, 0x00000001);
          var3 = 0x00000000;
        }
        else
        {
          var3 = 0xFFFFFFFF;
          if (!(var4 != 0x00000001))
          {
            var37 = sceMeCore_driver_FA398D71 (0x00000027, var7, var4, var6, var2, var5, 0x00000000, 0x00000001);
            ((int *) var1)[1] = var37;
            goto label36;
          }
        }
      goto label40;
      case 5:
        var3 = 0xFFFFFFFF;
        if (!(var4 != 0x00000000))
        {
          var41 = ((int *) var1)[3];
          var42 = ((int *) var1)[20];
          var43 = 0x00000009;

        label11:
          ((int *) var1)[2] = 0x00000000;

        label12:
          var18 = sceMeCore_driver_635397BB (var43, var41, var42, var6, var2, var5, 0x00000000, arg8);
          goto label35;
        }
      case 6:
        var3 = 0xFFFFFFFF;
        if (!(var4 != 0x00000000))
        {
          var41 = ((int *) var1)[3];
          var42 = ((int *) var1)[21];
          var43 = 0x0000000A;
          goto label11;
        }
      case 7:
        var3 = 0xFFFFFFFF;
        if (!(var4 != 0x00000000))
        {
          ((int *) var1)[2] = 0x00000000;
          var43 = 0x0000000B;
          var41 = ((int *) var1)[3];
          var42 = ((int *) var1)[22];
          goto label12;
        }
      }
    }
  }
  ra = ((int *) sp)[2];
  var8 = ((int *) sp)[1];
  var9 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00000920
 */
void sceMeAudio_driver_81956A0B (int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[2] = ra;
  var1 = arg2;
  ((int *) sp)[1] = s1;
  var2 = ((int *) arg2)[0];
  var3 = 0xFFFFFFFE;
  if (!(((0x05100601 < var2)) != 0x00000000))
  {
    var4 = arg1 + 0xFFFFF000;
    var5 = (var4 < 0x00000006);
    var6 = 0x00000000;
    if (var5 == 0x00000000)
    {
    case 4:

    label6:
      var6 = 0xFFFFFFFF;

    label27:
      var3 = var6;
    }
    else
    {
      var7 = 0x00000000;
      var8 = var4 << 0x00000002;
      var9 = ((int *) (var8 + 0x00002B64))[0];
      switch () {
      case 0:
        var12 = sceMeCore_driver_635397BB (0x00000063, (var1 + 0x00000034), (var1 + 0x0000003C), (var1 + 0x00000040), (var1 + 0x00000028), var8, 0x00000000, arg8);
        var13 = var1 + 0x00000010;
        if (var12 < 0)
        {
          var24 = sub_01240 (0x00001000, var1, var12);
          var6 = var24;
        }
        else
        {
          var14 = ((int *) var1)[15];
          var15 = var1 + 0x00000008;
          var16 = 0x00000066;
          ((int *) var1)[2] = 0x00000000;

        label23:
          var19 = sceMeCore_driver_635397BB (var16, var14, var13, var15, var9, var8, var7, arg8);
          var6 = var19;
          if (!(var19 == 0x00000000))
          {
            var6 = 0xFFFFFFFD;
          }
        }
        goto label27;
      case 1:
        var15 = var1 + 0x00000008;
        var13 = var1 + 0x00000010;
        var16 = 0x00000072;
        var14 = 0x00000002;
        goto label23;
      case 2:
        var27 = sceMeCore_driver_635397BB (0x0000008A, 0x00000002, (var1 + 0x00000010), (var1 + 0x00000008), var9, var8, 0x00000000, arg8);
        var3 = 0xFFFFFFFD;
        if (!(var27 != 0x00000000))
        {
          var3 = var27;
        }
      case 3:
        var28 = 0x00000092;

      label8:
        var31 = sceMeCore_driver_FA398D71 (var28, var5, 0x05100601, var2, var9, var8, 0x00000000, arg8);
        ((int *) var1)[4] = var31;
        ((int *) var1)[2] = 0x00000000;
        goto label27;
      goto label6;
      case 5:
        var28 = 0x000000E2;
        goto label8;
      }
    }
  }
  ra = ((int *) sp)[2];
  var20 = ((int *) sp)[1];
  var21 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00000A54
 */
void sceMeAudio_driver_6AD33F60 (int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var1 = arg2;
  var2 = arg1;
  ((int *) sp)[2] = ra;
  var3 = ((int *) arg2)[0];
  var4 = 0xFFFFFFFE;
  if (!(((0x05100601 < var3)) != 0x00000000))
  {
    var5 = arg1 + 0xFFFFF000;
    ((int *) var1)[2] = 0x00000000;
    if (((var5 < 0x00000006)) == 0x00000000)
    {
    case 4:

    label8:
      var4 = 0xFFFFFFFF;
    }
    else
    {
      var6 = 0x00000000;
      var7 = var5 << 0x00000002;
      var8 = var7 + 0x00002B7C;
      var9 = ((int *) var8)[0];
      switch () {
      case 0:
        var12 = sceMeCore_driver_635397BB (0x00000063, (var1 + 0x00000034), (var1 + 0x0000003C), (var1 + 0x00000040), (var1 + 0x00000028), var7, 0x00000000, arg8);
        var13 = var12;
        if (var12 < 0)
        {

        label59:
          var39 = var2;

        label60:
          var42 = sub_01240 (var39, var1, var13);
          var4 = var42;
        }
        else
        {
          var14 = ((int *) var1)[15];
          var15 = (var14 < 0x00000008);
          ((int *) var1)[2] = 0x00000000;
          if (var15 == 0x00000000)
          {
          case 0:

          label63:
            var4 = 0xFFFFFFFD;
            ((int *) var1)[2] = 0x00000202;
          }
          else
          {
            var16 = ((int *) ((var14 << 0x00000002) + 0x00002B94))[0];
            switch () {
            goto label63;
            case 1:
              var14 = 0x00000002;
            case 2:
            case 3:
            case 4:

            label46:
              var19 = ((int *) var1)[15];
              ((int *) var1)[18] = var14;
              var20 = ((int *) var1)[13];
              var21 = ((int *) var1)[16];
              var22 = ((int *) var1)[3];
              var25 = sceMeCore_driver_635397BB (0x00000067, var20, var19, var21, var14, var22);
              var13 = var25;
              if (var25 < 0)
                goto label59;
              var26 = ((int *) var1)[3];
              var29 = sceMeCore_driver_635397BB (0x00000069, (var1 + 0x0000002C), var26);
              var13 = var29;
              if (var29 < 0)
                goto label59;
              var30 = ((int *) var1)[3];
              var33 = sceMeCore_driver_635397BB (0x00000064, (var1 + 0x00000044), var30);
              var13 = var33;
              if (var33 < 0)
                goto label59;
              var34 = ((int *) var1)[5];
              var35 = ((int *) var1)[3];
              var38 = sceMeCore_driver_FA398D71 (0x00000068, var34, var35);
              var13 = var38;

            label58:
              var4 = var13;
              if (var13 < 0)
                goto label59;
              goto label64;
            case 5:
            case 6:
            case 7:
              var14 = var14 + 0x00000001;
              goto label46;
            }
          }
        }
      case 1:
        var43 = ((int *) var1)[10];
        var44 = (var43 << 0x00000003) + 0x00002AC4;
        var45 = ((int *) var44)[1];
        ((int *) var1)[11] = 0x0000AC44;
        ((int *) var1)[12] = var45;
        var46 = ((int *) var44)[0];
        var47 = ((int *) var1)[3];
        var50 = sceMeCore_driver_635397BB (0x00000073, var46, 0x0000AC44, var45, var47, 0x00002AC4, 0x00000000, arg8);
        var51 = ((int *) var1)[10];
        var13 = var50;
        if (!((((var51 + 0xFFFFFFF2) < 0x00000002)) == 0x00000000))
        {
          t3/* Invalid block 38 4 */ = 0x00000002;
          ((int *) var1)[13] = 0x00000002;
        }
        goto label58;
      case 2:
        var52 = ((int *) var1)[3];
        var55 = sceMeCore_driver_635397BB (0x0000008B, var52, 0x05100601, var3, var8, var7, 0x00000000, arg8);
        var13 = var55;
        goto label58;
      case 3:
        var56 = ((int *) var1)[10];
        if ((((0x00000000 < (var56 ^ 0x00017700))) & ((0x00000000 < (var56 ^ 0x00015888)))) == 0x00000000)
        {

        label19:
          var57 = ((int *) var1)[3];
          var58 = ((int *) var1)[10];
          var61 = sceMeCore_driver_635397BB (0x00000093, var58, var57, 0x00017700, 0x00010000, var7, var6, arg8);
          var13 = var61;
          if (var61 < 0)
            goto label59;
          var62 = ((unsigned short *) var1)[22];
          if (var62 != 0x00000000)
          {
            var68 = ((int *) var1)[3];
            var69 = ((unsigned char *) var1)[44];
            var72 = sceMeCore_driver_635397BB (0x00000095, var69, var68);
            var13 = var72;
            if (var72 >= 0)
            {

            label28:
              var63 = ((unsigned char *) var1)[45];
              if (!(var63 == 0x00000000))
              {
                var64 = ((int *) var1)[3];
                var67 = sceMeCore_driver_635397BB (0x00000097, 0x00000000, 0x00000002, 0x00000000, var64);
                var13 = var67;
              }
              goto label58;
            }
            else
            {
              var39 = var2;
              goto label60;
            }
          }
          else
          goto label28;
        }
        else
        {
          if (var56 == 0x0000FA00)
            goto label19;
          var7 = 0x0000AC44;
          if (var56 == 0x0000BB80)
            goto label19;
          var6 = 0x00007D00;
          if (var56 == 0x0000AC44)
            goto label19;
          arg8 = 0x00005DC0;
          if (var56 == 0x00007D00)
            goto label19;
          if (var56 == 0x00005DC0)
            goto label19;
          if (var56 == 0x00005622)
            goto label19;
          if (var56 == 0x00003E80)
            goto label19;
          if (var56 == 0x00002B11)
            goto label19;
          var4 = 0xFFFFFFFF;
          if (!(var56 != 0x00001F40))
            goto label19;
        }
      goto label8;
      case 5:
        var73 = ((int *) var1)[3];
        var76 = sceMeCore_driver_635397BB (0x000000E3, (var1 + 0x00000028), var73, var3, var8, var7, 0x00000000, arg8);
        var13 = var76;
        goto label58;
      }
    }
  }

label64:
  ra = ((int *) sp)[2];
  var17 = ((int *) sp)[1];
  var18 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00000D24
 */
void sceMeAudio_driver_B57F033A (int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var1 = arg2;
  var2 = arg1;
  ((int *) sp)[2] = ra;
  var3 = ((int *) arg2)[0];
  var4 = 0xFFFFFFFE;
  if (!(((0x05100601 < var3)) != 0x00000000))
  {
    ((int *) var1)[2] = 0x00000000;
    if (var2 == 0x00001000)
    {
      var13 = sceMeCore_driver_635397BB (0x00000063, (var1 + 0x00000034), (var1 + 0x0000003C), (var1 + 0x00000040), (var1 + 0x00000028), arg6, arg7, arg8);
      if (var13 < 0)
      {

      label26:
        var16 = var2;

      label27:
        var19 = sub_01240 (var16, var1, var13);
        var4 = var19;
      }
      else
      {
        var22 = ((int *) var1)[15];
        ((int *) var1)[2] = 0x00000000;
        var4 = 0xFFFFFFFF;
        if (!(var22 != 0x00000001))
        {
          ((int *) var1)[18] = var22;
          var23 = ((int *) var1)[13];
          var24 = ((int *) var1)[16];
          var25 = ((int *) var1)[3];
          var13 = sceMeCore_driver_635397BB (0x00000067, var23, 0x00000001, var24, 0x00000001, var25);
          if (var13 < 0)
            goto label26;
          var28 = ((int *) var1)[3];
          var13 = sceMeCore_driver_635397BB (0x00000069, (var1 + 0x0000002C), var28);
          if (var13 < 0)
            goto label26;
          var31 = ((int *) var1)[3];
          var13 = sceMeCore_driver_635397BB (0x00000064, (var1 + 0x00000044), var31);
          if (var13 < 0)
          {
            var16 = var2;
            goto label27;
          }
          else
          {
            var34 = ((int *) var1)[5];
            var35 = ((int *) var1)[3];
            var13 = sceMeCore_driver_FA398D71 (0x00000068, var34, var35);

          label25:
            var4 = var13;
            if (var13 < 0)
              goto label26;
          }
        }
      }
    }
    else
    {
      var4 = 0xFFFFFFFF;
      if (!(var2 != 0x00001001))
      {
        var5 = ((int *) var1)[10];
        var6 = var5 + 0xFFFFFFF2;
        if (!(((var6 < 0x00000002)) == 0x00000000))
        {
          var7 = (var5 << 0x00000003) + 0x00002AC4;
          var8 = ((int *) var7)[1];
          ((int *) var1)[13] = 0x00000001;
          ((int *) var1)[11] = 0x0000AC44;
          ((int *) var1)[12] = var8;
          var9 = ((int *) var7)[0];
          var10 = ((int *) var1)[3];
          var13 = sceMeCore_driver_635397BB (0x00000073, var9, 0x0000AC44, var8, var10, var6, var7, var8);
          goto label25;
        }
      }
    }
  }
  ra = ((int *) sp)[2];
  var14 = ((int *) sp)[1];
  var15 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00000E8C
 */
void sceMeAudio_driver_9A9E21EE (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFD0;
  ((int *) sp)[7] = s7;
  ((int *) sp)[5] = s5;
  var1 = arg1;
  var2 = 0xFFFFFFFE;
  ((int *) sp)[2] = s2;
  ((int *) sp)[0] = s0;
  var3 = arg2;
  ((int *) sp)[8] = ra;
  ((int *) sp)[6] = s6;
  ((int *) sp)[4] = s4;
  ((int *) sp)[3] = s3;
  ((int *) sp)[1] = s1;
  var4 = ((int *) arg2)[0];
  var5 = ((int *) var3)[3];
  var6 = ((int *) var3)[6];
  var7 = ((int *) var3)[8];
  var8 = ((int *) var3)[15];
  if (!(((0x05100601 < var4)) != 0x00000000))
  {
    var2 = 0x80000103;
    if (!(var5 == 0x00000000))
    {
      ((int *) var3)[9] = 0x00000000;
      ((int *) var3)[2] = 0x00000000;
      UtilsForKernel_34B9FA9E (var3, 0x00000068);
      var11 = var1 + 0xFFFFF000;
      if (((var11 < 0x00000006)) == 0x00000000)
      {
      case 4:

      label11:
        var2 = 0xFFFFFFFF;
      }
      else
      {
        var12 = var11 << 0x00000002;
        var13 = var12 + 0x00002BB4;
        var14 = ((int *) var13)[0];
        switch () {
        case 0:
          var15 = 0x00000060;

        label18:
          var18 = sceMeCore_driver_FA398D71 (var15, var3);

        label20:
          var2 = 0x00000000;
          if (var18 < 0)
          {
            var29 = sub_01240 (var1, var3, var18);
            var2 = var29;
          }
        case 1:
          var15 = 0x00000070;
          goto label18;
        case 2:
          var15 = 0x0000008C;
          goto label18;
        case 3:
          var18 = sceMeCore_driver_FA398D71 (0x00000090, var6, (var3 + 0x0000001C), var7, (var3 + 0x00000024), var5, 0x00002BB4, 0x00000000);
          goto label20;
        goto label11;
        case 5:
          var18 = sceMeCore_driver_FA398D71 (0x000000E5, var6, var8, (var3 + 0x00000040), var7, (var3 + 0x00000024), (var3 + 0x00000044), var5);
          goto label20;
        }
      }
    }
  }
  ra = ((int *) sp)[8];
  var19 = ((int *) sp)[7];
  var20 = ((int *) sp)[6];
  var21 = ((int *) sp)[5];
  var22 = ((int *) sp)[4];
  var23 = ((int *) sp)[3];
  var24 = ((int *) sp)[2];
  var25 = ((int *) sp)[1];
  var26 = ((int *) sp)[0];
  sp = sp + 0x00000030;
  return;
}

/**
 * Subroutine at address 0x00000FF8
 */
void sceMeAudio_driver_C300D466 (int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var1 = arg3;
  var2 = arg1;
  ((int *) sp)[2] = ra;
  var3 = ((int *) arg3)[0];
  var4 = (0x05100601 < var3);
  var5 = 0xFFFFFFFE;
  if (!(var4 != 0x00000000))
  {
    ((int *) var1)[2] = 0x00000000;
    if (arg2 == 0x00000003)
    {
      var24 = var2 + 0xFFFFF000;
      var25 = (var24 < 0x00000006);
      if (var25 == 0x00000000)
      {
      case 4:

      label34:
        var5 = 0xFFFFFFFF;
      }
      else
      {
        var26 = ((int *) ((var24 << 0x00000002) + 0x00002BCC))[0];
        switch () {
        case 0:
          var27 = 0x00000061;

        label11:
          var30 = sceMeCore_driver_FA398D71 (var27, var25, var4, 0x05100601, var3, arg6, arg7, var26);
          var5 = var30;
          ((int *) var1)[1] = var30;
          goto label35;
        case 1:
          var27 = 0x00000074;
          goto label11;
        case 2:
          var27 = 0x00000081;
          goto label11;
        case 3:
          var27 = 0x00000094;
          goto label11;
        goto label34;
        case 5:
          var27 = 0x000000E1;
          goto label11;
        }
      }
    }
    else
    {
      var6 = 0x00000004;
      if (((arg2 < 0x00000004)) == 0x00000000)
      {
        var5 = 0xFFFFFFFF;
        if (!(arg2 != 0x00000004))
        {
          var17 = var1 + 0x00000034;
          if (!(var2 != 0x00001000))
          {
            var19 = var1 + 0x0000003C;
            var20 = var1 + 0x00000040;
            var18 = var1 + 0x00000028;
            var21 = 0x00000063;

          label25:
            var13 = sceMeCore_driver_635397BB (var21, var17, var19, var20, var18, arg6, var6, arg8);

          label28:
            if (var13 < 0)
            {
              var16 = sub_01240 (var2, var1, var13);
              var5 = var16;
            }
            else
            {
              var5 = var13;
            }
          }
        }
      }
      else
      {
        if (!(arg2 == 0x00000002))
          goto label34;
        var5 = 0xFFFFFFFF;
        if (!(var2 != 0x00001002))
        {
          var9 = ((int *) var1)[10];
          var10 = ((int *) var1)[3];
          var13 = sceMeCore_driver_635397BB (0x00000089, var9, var10, 0x05100601, var3, 0x00000002, 0x00000004, arg8);
          if (var13 == 0x00000000)
          {
            var17 = ((int *) var1)[6];
            var18 = ((int *) var1)[3];
            var19 = var1 + 0x0000002C;
            var20 = var1 + 0x00000038;
            var21 = 0x00000082;
            goto label25;
          }
          goto label28;
        }
      }
    }
  }

label35:
  ra = ((int *) sp)[2];
  var7 = ((int *) sp)[1];
  var8 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00001154
 */
void sceMeVideo_driver_21521BE5 (int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = sceMeCore_driver_635397BB (0x00000010, arg1, arg3, arg4, arg5, arg6, arg7, arg8);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00001174
 */
void sceMeMemory_driver_92D3BAA1 (int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = sceMeCore_driver_FA398D71 (0x00000180, arg1, arg3, arg4, arg5, arg6, arg7, arg8);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00001194
 */
void sceMeMemory_driver_C4EDA9F4 (int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = sceMeCore_driver_FA398D71 (0x00000182, arg1, arg2, arg4, arg5, arg6, arg7, arg8);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000011B8
 */
void sceMeMemory_driver_6ED69327 (int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = sceMeCore_driver_FA398D71 (0x00000181, arg1, arg3, arg4, arg5, arg6, arg7, arg8);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000011D8
 */
void sceMeCore_driver_905A7500 ()
{
  var1 = *((int *) 0x00002C40);
  return;
}

/**
 * Subroutine at address 0x000011E4
 */
int sub_011E4 (int arg1, int arg2)
{
  var1 = 0xFFFFFFFF;
  if (!(arg2 == 0x80000003))
  {
    ((int *) arg1)[2] = arg2;
    var1 = ((arg2 ^ 0xFFFFFFF8)) ? 0xFFFFFFFD : 0xFFFFFFFC;
  }
  return var1;
}

/**
 * Subroutine at address 0x00001214
 */
int sub_01214 (int arg1, int arg2)
{
  var1 = 0xFFFFFFFF;
  if (!(arg2 == 0x80000003))
  {
    ((int *) arg1)[2] = arg2;
    var1 = !(((arg2 < 0x00000000))) ? 0xFFFFFFFD : 0xFFFFFFFC;
  }
  return var1;
}

/**
 * Subroutine at address 0x00001240
 */
int sub_01240 (int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8)
{
  sp = sp + 0xFFFFFFF0;
  var1 = arg3;
  ((int *) sp)[0] = s0;
  var2 = 0xFFFFFFFF;
  var3 = arg2;
  ((int *) sp)[2] = ra;
  ((int *) sp)[1] = s1;
  if (!(var1 == 0x80000003))
  {
    var4 = arg1 + 0xFFFFF000;
    if (!(((var4 < 0x00000006)) == 0x00000000))
    {
      var5 = var4 << 0x00000002;
      var6 = ((int *) (var5 + 0x00002BE4))[0];
      switch () {
      case 0:
        var7 = ((int *) var3)[3];
        var8 = var3 + 0x00000008;
        var9 = (var1 < 0x00000100);
        var10 = 0x0000006A;

      label11:
        var1 = 0xFFFFFFFD;
        var11 = (var9) ? 0xFFFFFFFD : 0xFFFFFFFC;

      label12:
        var14 = sceMeCore_driver_635397BB (var10, var8, var7, var1, var5, 0x00000000, arg7, arg8);

      label14:
        if (var11 == 0xFFFFFFFC)
        {
          ((int *) var3)[9] = 0x00000000;
        }
        var2 = var11;
        goto label17;
      case 1:
        var7 = ((int *) var3)[3];
        var8 = var3 + 0x00000008;
        var9 = (var1 < 0x00000100);
        var10 = 0x00000071;
        goto label11;
      case 2:
        var11 = 0xFFFFFFFD;
        ((int *) var3)[2] = var1;
        goto label14;
      case 3:
        var7 = ((int *) var3)[3];
        var8 = var3 + 0x00000008;
        var9 = (var1 < 0x00000100);
        var10 = 0x00000091;
        goto label11;
      case 4:
        var2 = 0xFFFFFFFF;
        goto label17;
      case 5:
        var7 = ((int *) var3)[3];
        arg8 = (var1 < 0x00000000);
        arg7 = 0xFFFFFFFD;
        var8 = var3 + 0x00000008;
        var10 = 0x000000E6;
        var11 = !(arg8) ? 0xFFFFFFFD : 0xFFFFFFFC;
        goto label12;
      }
    }
  }

label17:
  ra = ((int *) sp)[2];
  var15 = ((int *) sp)[1];
  var16 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return var2;
}

/**
 * Subroutine at address 0x00001340
 */
void sceMePower_driver_B37562AA (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var1 = arg1;
  var2 = *((int *) 0x00002C50);
  ((int *) sp)[2] = ra;
  var5 = ThreadManForKernel_4E3A1105 (var2, 0x00000001, 0x00000000);
  var6 = var5;
  if (!(var5 < 0))
  {
    var7 = *((int *) 0xBC100070);
    var8 = var7 & 0x00000004;
    if (var1 == 0x00000000)
    {
      if (!(var8 == 0x00000000))
      {
        sceSysreg_driver_0AE8E549 ();
        var33 = InterruptManagerForKernel_092968F4 ();
        var34 = *((int *) 0xBC100070);
        *((int *) 0xBC100070) = ((var34 & 0xFFFFFFFB) | (0x00000000 & 0x00000001));
        InterruptManagerForKernel_5F10D406 (var33);
        sceSyscon_driver_9BC5E33B (0x00000000);
      }
    }
    else
    {
      if (var8 == 0x00000000)
      {
        sceSyscon_driver_9BC5E33B (var1);
        var20 = InterruptManagerForKernel_092968F4 ();
        var21 = *((int *) 0xBC100070);
        *((int *) 0xBC100070) = (var21 | 0x00000004);
        InterruptManagerForKernel_5F10D406 (var20);
        var26 = sceMeCore_driver_FA398D71 (0x00000008);
        sceSysreg_driver_55FF02E9 ();
      }
    }
    var9 = *((int *) 0xBC100070);
    var10 = *((int *) 0x00002C50);
    *((int *) 0xBFC00718) = (var9 & 0x00000004);
    var13 = ThreadManForKernel_3F53E640 (var10, 0x00000001);
    var6 = var13;
  }
  ra = ((int *) sp)[2];
  var14 = ((int *) sp)[1];
  var15 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x0000144C
 */
void sceMePower_driver_984E2608 (int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var1 = 0x00000183;
  if (!(arg1 != 0x00000000))
  {
    var1 = 0x00000184;
  }
  var4 = sceMeCore_driver_FA398D71 (var1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00001478
 */
void sceMePower_driver_1862B784 (int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = sceMeCore_driver_FA398D71 (0x00000186, arg1, arg2, arg4, arg5, arg6, arg7, arg8);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x0000149C
 */
void sceMePower_driver_E9F69ACF (int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = sceMeCore_driver_FA398D71 (0x00000187, arg1, arg2, arg4, arg5, arg6, arg7, arg8);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000014C0
 */
void sceMePower_driver_0DEFA6A5 (int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = sceMeCore_driver_FA398D71 (0x00000007, arg1, arg3, arg4, arg5, arg6, arg7, arg8);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000014E0
 */
void sub_014E0 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = ra;
  ((int *) sp)[0] = s0;
  var3 = ThreadManForKernel_B7D098C6 ("SceMediaEngineRpc", 0x00000101, 0x00000000, 0x00000000);
  *((int *) 0x00002C44) = var3;
  var4 = var3;
  if (!(var3 < 0))
  {
    var7 = ThreadManForKernel_D6DA4BA1 ("SceMediaEngineAvcPower", 0x00000101, 0x00000001, 0x00000001, 0x00000000);
    *((int *) 0x00002C50) = var7;
    var4 = var7;
    if (!(var7 < 0))
    {
      var10 = ThreadManForKernel_55C20A00 ("SceMediaEngineRpcWait", 0x00000201, 0x00000000, 0x00000000);
      *((int *) 0x00002C48) = var10;
      var4 = var10;
      if (!(var10 < 0))
      {
        sceSysreg_driver_7AA8A8BE ();
        var13 = *((int *) 0x00002C48);
        var16 = InterruptManagerForKernel_58DD8978 (0x0000001F, 0x00000002, 0x00001ACC, var13, 0x00000000);
        var4 = var16;
        if (!(var16 < 0))
        {
          var19 = InterruptManagerForKernel_4D6E7305 (0x0000001F);
          var4 = var19;
        }
      }
    }
  }
  ra = ((int *) sp)[1];
  var20 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000015BC
 */
void sub_015BC ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[2] = ra;
  var1 = 0x00000000;
  ((int *) sp)[0] = s0;
  var2 = *((int *) 0xBFC00700);
  if (var2 == 0x00000000)
  {
    var6 = *((int *) 0x00002C44);
    var9 = ThreadManForKernel_0DDCD2C9 (var6, 0x00000001);
    if (!(var9 < 0))
    {
      var10 = *((int *) 0x00002C44);
      ThreadManForKernel_6B30100F (var10, 0x00000001);
    }
    var1 = var9;
  }
  else
  {
    var3 = *((int *) 0xBFC00700);
    if (!(var3 == 0xFFFFFFFF))
    {
      *((int *) 0xBFC00700) = 0xFFFFFFFE;
    }
  }
  ra = ((int *) sp)[2];
  var4 = ((int *) sp)[1];
  var5 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00001640
 */
void sub_01640 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var1 = arg1;
  var2 = *((int *) 0x00002C44);
  ((int *) sp)[1] = ra;
  var5 = ThreadManForKernel_B011B11F (var2, 0x00000001, 0x00000000);
  var6 = var1 >> 0x00000001;
  var7 = *((int *) 0xBFC00714);
  *((int *) 0xBFC00710) = var1;
  if (((((var6 < 0x00000085)) ^ 0x00000001) & (((var7 ^ 0x00000001) < 0x00000001))) == 0x00000000)
  {
    ra = ((int *) sp)[1];
    if (!(((((var6 < 0x00000094)) ^ 0x00000001) & (((var7 ^ 0x00000003) < 0x00000001))) == 0x00000000))
    {
      var8 = 0x00000002;

    label9:
      *((int *) 0xBFC00600) = 0x00000007;
      *((int *) 0xBFC00608) = var8;
      *((int *) 0xBFC0060C) = 0x00000000;
      *((int *) 0xBFC00610) = 0x00000000;
      *((int *) 0xBFC00614) = 0x00000000;
      *((int *) 0xBFC00618) = 0x00000000;
      *((int *) 0xBFC0061C) = 0x00000000;
      *((int *) 0xBFC00620) = 0x00000000;
      *((int *) 0xBFC00624) = 0x00000000;
      sceDdr_driver_87D86769 (0x00000005);
      sceSysreg_driver_61FAE917 ();
      var13 = *((int *) 0x00002C48);
      ThreadManForKernel_402FCF22 (var13, 0x00000001, 0x00000020, 0x00000000, 0x00000000);
      ra = ((int *) sp)[1];
    }
  }
  else
  {
    var8 = 0x00000000;
    goto label9;
  }
  var16 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x0000172C
 */
int sub_0172C ()
{
  var1 = *((int *) 0x00002C44);
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var4 = ThreadManForKernel_B011B11F (var1, 0x00000001, 0x00000000);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return var4;
}

/**
 * Subroutine at address 0x00001754
 */
void sub_01754 ()
{
  var1 = *((int *) 0x00002C44);
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  ThreadManForKernel_6B30100F (var1, 0x00000001);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00001778
 */
int sceMeCore_driver_FA398D71 (int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8)
{
  sp = sp + 0xFFFFFFD0;
  ((int *) sp)[8] = fp;
  var1 = *((int *) 0x00002C44);
  ((int *) sp)[4] = s4;
  ((int *) sp)[3] = s3;
  ((int *) sp)[7] = s7;
  ((int *) sp)[6] = s6;
  ((int *) sp)[5] = s5;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  ((int *) sp)[9] = ra;
  var4 = ThreadManForKernel_B011B11F (var1, 0x00000001, 0x00000000);
  var5 = var4;
  if (!(var5 < 0))
  {
    *((int *) 0xBFC00600) = arg1;
    *((int *) 0xBFC00608) = arg2;
    *((int *) 0xBFC0060C) = arg3;
    *((int *) 0xBFC00610) = arg4;
    *((int *) 0xBFC00614) = arg5;
    *((int *) 0xBFC00618) = arg6;
    *((int *) 0xBFC0061C) = arg7;
    *((int *) 0xBFC00620) = arg8;
    var6 = ((int *) sp)[12];
    *((int *) 0xBFC00624) = var6;
    sceDdr_driver_87D86769 (0x00000005);
    sceSysreg_driver_61FAE917 ();
    var11 = *((int *) 0x00002C48);
    ThreadManForKernel_402FCF22 (var11, 0x00000001, 0x00000020, 0x00000000, 0x00000000);
    var14 = *((int *) 0x00002C44);
    var5 = *((int *) 0xBFC00628);
    ThreadManForKernel_6B30100F (var14, 0x00000001);
  }
  ra = ((int *) sp)[9];
  var17 = ((int *) sp)[8];
  var18 = ((int *) sp)[7];
  var19 = ((int *) sp)[6];
  var20 = ((int *) sp)[5];
  var21 = ((int *) sp)[4];
  var22 = ((int *) sp)[3];
  var23 = ((int *) sp)[2];
  var24 = ((int *) sp)[1];
  var25 = ((int *) sp)[0];
  sp = sp + 0x00000030;
  return var5;
}

/**
 * Subroutine at address 0x00001890
 */
int sceMeCore_driver_635397BB (int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8)
{
  sp = sp + 0xFFFFFFC0;
  ((int *) sp)[12] = ra;
  ((int *) sp)[11] = s7;
  ((int *) sp)[10] = s6;
  ((int *) sp)[9] = s5;
  ((int *) sp)[8] = s4;
  ((int *) sp)[7] = s3;
  ((int *) sp)[6] = s2;
  ((int *) sp)[5] = s1;
  ((int *) sp)[4] = s0;
  UtilsForKernel_B435DEC5 ();
  var3 = ((int *) sp)[16];
  ((int *) sp)[0] = var3;
  var6 = sceMeCore_driver_FA398D71 (arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
  ra = ((int *) sp)[12];
  var7 = ((int *) sp)[11];
  var8 = ((int *) sp)[10];
  var9 = ((int *) sp)[9];
  var10 = ((int *) sp)[8];
  var11 = ((int *) sp)[7];
  var12 = ((int *) sp)[6];
  var13 = ((int *) sp)[5];
  var14 = ((int *) sp)[4];
  sp = sp + 0x00000040;
  return var6;
}

/**
 * Subroutine at address 0x00001934
 */
void sub_01934 ()
{
  sp = sp + 0xFFFFFFF0;
  *((int *) 0xBFC00700) = 0xFFFFFFFF;
  ((int *) sp)[1] = ra;
  ((int *) sp)[0] = s0;
  var3 = SysMemForKernel_FDC97D28 ();
  var6 = SysMemForKernel_D3CA555C ();
  *((int *) 0xBFC00600) = 0x0000018F;
  *((int *) 0xBFC00608) = var3;
  *((int *) 0xBFC0060C) = var6;
  *((int *) 0xBFC00610) = 0x00000000;
  *((int *) 0xBFC00614) = 0x00000000;
  *((int *) 0xBFC00618) = 0x00000000;
  *((int *) 0xBFC0061C) = 0x00000000;
  *((int *) 0xBFC00620) = 0x00000000;
  *((int *) 0xBFC00624) = 0x00000000;
  sceDdr_driver_87D86769 (0x00000005);
  sceSysreg_driver_61FAE917 ();
  while (1) {
    var11 = *((int *) 0xBFC00700);
    if (var11 != 0xFFFFFFFE)
      continue;
    break;
  }
  sceDdr_driver_87D86769 (0x00000008);
  sceSysreg_driver_457FEBA9 ();
  sceSysreg_driver_C4C21CAB ();
  var18 = *((int *) 0xBC100070);
  var19 = *((int *) 0x00002C48);
  *((int *) 0xBFC00718) = (var18 & 0x00000004);
  ThreadManForKernel_812346E4 (var19, 0x00000000);
  ra = ((int *) sp)[1];
  var22 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00001A00
 */
void sub_01A00 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var1 = *((int *) 0xBFC0070C);
  var2 = *((int *) 0xBFC0070C);
  *((int *) 0xBFC00600) = 0x00000187;
  *((int *) 0xBFC00608) = ((var1 >> 16) & 0x000001FF);
  *((int *) 0xBFC0060C) = (var2 & 0x000001FF);
  *((int *) 0xBFC00610) = 0x00000000;
  *((int *) 0xBFC00614) = 0x00000000;
  *((int *) 0xBFC00618) = 0x00000000;
  *((int *) 0xBFC0061C) = 0x00000000;
  *((int *) 0xBFC00620) = 0x00000000;
  *((int *) 0xBFC00624) = 0x00000000;
  sceDdr_driver_87D86769 (0x00000005);
  sceSysreg_driver_61FAE917 ();
  var7 = *((int *) 0x00002C48);
  ThreadManForKernel_402FCF22 (var7, 0x00000001, 0x00000020, 0x00000000, 0x00000000);
  var10 = *((int *) 0x00002C44);
  ThreadManForKernel_6B30100F (var10, 0x00000001);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00001A9C
 */
void module_reboot_phase (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  if (arg1 == 0x00000001)
  {
    sceMeWrapper_driver_5F6BF6DF ();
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
 * Subroutine at address 0x00001ACC
 */
void sub_01ACC (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  ThreadManForKernel_1FB15A32 (arg2, 0x00000001);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00001AF0
 */
void sub_01AF0 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var1 = *((int *) 0xBFC00718);
  if (var1 != 0x00000000)
  {
    sceSyscon_driver_9BC5E33B (0x00000001);
    var9 = *((int *) 0xBC100070);
    *((int *) 0xBC100070) = (var9 | 0x00000004);
  }
  var4 = SysMemForKernel_FDC97D28 ();
  sub_01C30 (((0x80000000 & 0xE0000000) | (var4 & 0x1FFFFFFF)), 0x00000000);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00001B54
 */
void sub_01B54 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = sub_0172C ();
  var4 = *((int *) 0xBFC00718);
  if (var4 == 0x00000000)
  {
    sceSyscon_driver_9BC5E33B (0x00000000);
  }
  sub_01754 ();
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00001BA0
 */
void sub_01BA0 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  while (1) {
    var1 = *((int *) 0xBFC00700);
    if (var1 != 0xFFFFFFFC)
      continue;
    break;
  }
  var2 = *((int *) 0xBFC00718);
  if (var2 == 0x00000000)
  {
    var3 = *((int *) 0xBC100070);
    *((int *) 0xBC100070) = ((var3 & 0xFFFFFFFB) | (0x00000000 & 0x00000001));
    sceSysreg_driver_0AE8E549 ();
    ra = ((int *) sp)[0];
  }
  else
  {
    ra = ((int *) sp)[0];
  }
  *((int *) 0xBFC00700) = 0x00000000;
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00001C04
 */
void sub_01C04 ()
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[4] = ra;
  var1 = sp;
  var4 = sceWmd_driver_7A0E484C (arg1, arg2, var1);
  var5 = var4;
  var6 = ((int *) sp)[0];
  ra = ((int *) sp)[4];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00001C30
 */
void sub_01C30 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[2] = ra;
  ((int *) sp)[1] = s1;
  var1 = arg2;
  ((int *) sp)[0] = s0;
  var2 = arg1;
  sceSysreg_driver_457FEBA9 ();
  sceSysreg_driver_38527743 ();
  SysclibForKernel_AB7592FF (0xBFC00040, 0x00000000, (0x000000D4 - 0x00000000));
  var9 = *((int *) 0xBC100040);
  var10 = *((int *) 0xBFC00060);
  *((int *) 0xBFC00060) = (var10 | (var9 & 0x00000003));
  var11 = *((int *) 0xBFC00064);
  *((int *) 0xBFC00064) = (var11 | (var2 >> 0x00000010));
  var12 = *((int *) 0xBFC00068);
  *((int *) 0xBFC00068) = (var12 | (var2 & 0x0000FFFF));
  UtilsForKernel_B435DEC5 ();
  sceDdr_driver_87D86769 (0x00000004);
  if (!(var1 == 0x00000000))
  {
    *((int *) 0xBFC0070C) = 0x01FF01FF;
    *((int *) 0xBFC00714) = 0x00000002;
  }
  *((int *) 0xBFC00700) = 0xFFFFFFFD;
  sceSysreg_driver_B73D3619 ();
  sceSysreg_driver_48F1C4AD ();
  if (!(var1 == 0x00000000))
  {
    var21 = *((int *) 0xBFC00700);
    if (var21 == 0xFFFFFFFD)
    {
      while (1) {
        ThreadManForKernel_CEADEB47 (0x000003E8);
        var30 = *((int *) 0xBFC00700);
        if (var30 == 0xFFFFFFFD)
          continue;
        break;
      }
    }
  }
  *((int *) 0xBFC00700) = 0x00000000;
  sceSysreg_driver_55FF02E9 ();
  sceDdr_driver_87D86769 (0x00000008);
  ra = ((int *) sp)[2];
  var26 = ((int *) sp)[1];
  var27 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00001D6C
 */
void sceMeCore_driver_5DFF5C50 (int arg1)
{
  sp = sp + 0xFFFFFFD0;
  ((int *) sp)[2] = s2;
  var1 = arg1;
  ((int *) sp)[8] = ra;
  var2 = 0x80000102;
  ((int *) sp)[7] = s7;
  ((int *) sp)[6] = s6;
  ((int *) sp)[5] = s5;
  ((int *) sp)[4] = s4;
  ((int *) sp)[3] = s3;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  if (!((((arg1 + 0xFFFFFFFF) < 0x00000004)) == 0x00000000))
  {
    var5 = sceSysreg_driver_E2A5D1EE ();
    if (!(((0x004FFFFF < var5)) == 0x00000000))
    {
      var1 = ((var1 ^ 0x00000002)) ? 0x00000003 : var1;
    }
    var6 = *((int *) 0x00002C4C);
    var2 = 0x00000000;
    if (!(var6 == var1))
    {
      var9 = sub_0172C ();
      var2 = var9;
      if (!(var9 < 0))
      {
        var10 = *((int *) 0x00002C4C);
        if (var1 == 0x00000003)
        {
          if (var10 != 0x00000002)
          {

          label15:
            var11 = *((int *) 0x00002C4C);
            if (var1 == 0x00000002)
            {
              if (var11 != 0x00000003)
              {

              label18:
                var14 = sceSysreg_driver_E2A5D1EE ();
                if (!(((0x004FFFFF < var14)) != 0x00000000))
                {
                  if (!(var1 == 0x00000001))
                  {
                    if (!(var1 == 0x00000004))
                    {
                    }
                  }
                }
                var17 = IoFileMgrForKernel_109F50BC ("flash0:/kd/resource/meimg.img", 0x04000001, 0x00000000);
                var18 = var17;
                if (var17 < 0)
                {
                  sub_01754 ();
                  var2 = var18;
                }
                else
                {
                  var21 = IoFileMgrForKernel_27EB27B8 (var17);
                  var22 = var21;
                  var25 = IoFileMgrForKernel_27EB27B8 (var18);
                  if (((0x00063FFF < var22)) != 0x00000000)
                  {
                    IoFileMgrForKernel_810C4BC3 (var18);
                    sub_01754 ();
                    var2 = 0x80000022;
                  }
                  else
                  {
                    sceSysreg_driver_457FEBA9 ();
                    var28 = 0x883FF000 - ((var22 & 0xFFFFFFC0) | (0x00000000 & 0x0000003F));
                    var31 = IoFileMgrForKernel_6A638D83 (var18, var28, var22);
                    var32 = var31;
                    IoFileMgrForKernel_810C4BC3 (var18);
                    if (var32 == var22)
                    {
                      sub_01C04 ();
                      sub_01C30 (var28, 0x00000001);

                    label51:
                      *((int *) 0x00002C4C) = var1;
                      sub_01754 ();
                      var51 = var1 ^ 0x00000002;
                      var54 = sceMeCore_driver_FA398D71 (0x00000185, ((0x00000000 < var51)), var51);
                      var2 = 0x00000000;
                    }
                    else
                    {
                      sub_01754 ();
                      var2 = (((var32 < 0x00000000))) ? var32 : 0x80000022;
                    }
                  }
                }
              }
              else
              {
                goto label51;
              }
            }
            else
            goto label18;
          }
          else
          {
            goto label51;
          }
        }
        else
        {
          goto label15;
        }
      }
    }
  }
  ra = ((int *) sp)[8];
  var37 = ((int *) sp)[7];
  var38 = ((int *) sp)[6];
  var39 = ((int *) sp)[5];
  var40 = ((int *) sp)[4];
  var41 = ((int *) sp)[3];
  var42 = ((int *) sp)[2];
  var43 = ((int *) sp)[1];
  var44 = ((int *) sp)[0];
  sp = sp + 0x00000030;
  return;
}

/**
 * Subroutine at address 0x00001FA8
 */
void sub_01FA8 ()
{
0x00001FA8: 0x3C06003F '?..<' - lui        $a2, 0x003F
0x00001FAC: 0x3C037800 '.x.<' - lui        $v1, 0x7800
0x00001FB0: 0x00834021 '!@..' - addu       $t0, $a0, $v1
0x00001FB4: 0x34C7FFFF '...4' - ori        $a3, $a2, 0xFFFF
0x00001FB8: 0x27BDFFE0 '...'' - addiu      $sp, $sp, -32
0x00001FBC: 0x00E8302B '+0..' - sltu       $a2, $a3, $t0
0x00001FC0: 0xAFBF0010 '....' - sw         $ra, 16($sp)
0x00001FC4: 0x00802821 '!(..' - move       $a1, $a0
0x00001FC8: 0x14C00018 '....' - bnez       $a2, 0x0000202C
0x00001FCC: 0xAFA40000 '....' - sw         $a0, 0($sp)
0x00001FD0: 0x3C020000 '...<' - lui        $v0, 0x0000
0x00001FD4: 0x2409FFFC '...$' - li         $t1, -4
0x00001FD8: 0x24452A9C '.*E$' - addiu      $a1, $v0, 10908
0x00001FDC: 0x24060004 '...$' - li         $a2, 4
0x00001FE0: 0x3C01BFC0 '...<' - lui        $at, 0xBFC0
0x00001FE4: 0x0C0008B7 '....' - jal        0x000022DC
0x00001FE8: 0xAC290700 '..).' - sw         $t1, 1792($at)
0x00001FEC: 0x14400013 '..@.' - bnez       $v0, 0x0000203C
0x00001FF0: 0x8FA40000 '....' - lw         $a0, 0($sp)
0x00001FF4: 0x8FAA0000 '....' - lw         $t2, 0($sp)
0x00001FF8: 0x3C0B77D0 '.w.<' - lui        $t3, 0x77D0
0x00001FFC: 0x3C048830 '0..<' - lui        $a0, 0x8830
0x00002000: 0x014B2821 '!(K.' - addu       $a1, $t2, $t3
0x00002004: 0x25460004 '..F%' - addiu      $a2, $t2, 4
0x00002008: 0x0C0008D5 '....' - jal        0x00002354
0x0000200C: 0x03A03821 '!8..' - move       $a3, $sp
0x00002010: 0x0440000A '..@.' - bltz       $v0, 0x0000203C
0x00002014: 0x8FA40000 '....' - lw         $a0, 0($sp)
0x00002018: 0x0C0008D9 '....' - jal        0x00002364
0x0000201C: 0x00000000 '....' - nop
0x00002020: 0x0C0008D7 '....' - jal        0x0000235C
0x00002024: 0x00000000 '....' - nop
0x00002028: 0x8FA50000 '....' - lw         $a1, 0($sp)
0x0000202C: 0x3C018830 '0..<' - lui        $at, 0x8830
0x00002030: 0x0020F809 '.. .' - jalr       $at
0x00002034: 0x00A02021 '! ..' - move       $a0, $a1
0x00002038: 0x8FA40000 '....' - lw         $a0, 0($sp)
0x0000203C: 0x3C0C8840 '@..<' - lui        $t4, 0x8840
0x00002040: 0x00002821 '!(..' - move       $a1, $zr
0x00002044: 0x0C0008AB '....' - jal        0x000022AC
0x00002048: 0x01843023 '#0..' - subu       $a2, $t4, $a0
0x0000204C: 0x2405FFFB '...$' - li         $a1, -5
0x00002050: 0x2404FFFE '...$' - li         $a0, -2
0x00002054: 0x3C01BFC0 '...<' - lui        $at, 0xBFC0
0x00002058: 0xAC250700 '..%.' - sw         $a1, 1792($at)
0x0000205C: 0x3C01BFC0 '...<' - lui        $at, 0xBFC0
0x00002060: 0xAC240710 '..$.' - sw         $a0, 1808($at)
0x00002064: 0x70000000 '...p' - halt
0x00002068: 0x08000819 '....' - j          0x00002064
0x0000206C: 0x00000000 '....' - nop
}

/**
 * Subroutine at address 0x00002070
 */
void sceMeWrapper_driver_24317CD0 ()
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[4] = ra;
  sub_014E0 ();
  sceLFatFs_driver_933F6E29 ();
  sceMeCore_driver_5DFF5C50 (0x00000002);
  sceSysreg_driver_A5CC6025 ();
  __asm__ ("trunc.w.s  $fpr02, $fpr00;");
  var9 = 0xBFC00000;
  __asm__ ("swc1       $fpr02, 1808($at);"
    : 
    : "=r"(0xBFC00000));
  sceSysEventForKernel_CD9E4BB5 (0x00002C00);
  sceMePower_driver_B37562AA (0x00000000);
  var16 = sceSysreg_driver_E2A5D1EE ();
  var17 = sp;
  if (((0x004FFFFF < var16)) != 0x00000000)
  {
    ((int *) sp)[0] = 0x00000010;
    var20 = SysMemForKernel_C4EEAF20 (0x00000004, var17);
    if (var20 < 0)
    {

    label22:
      SysMemForKernel_7158CE7E (0x00000001, "old ME partition", 0x00000002, 0x00100000, 0x88300000);
      ra = ((int *) sp)[4];
    }
    else
    {
      var21 = ((int *) sp)[1];
      if (!(var21 == 0x88300000))
        goto label22;
      ra = ((int *) sp)[4];
    }
  }
  else
  {
    ra = ((int *) sp)[4];
  }
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00002130
 */
void sceMeWrapper_driver_5F6BF6DF ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sceSysreg_driver_1A27B224 ();
  sceSysreg_driver_0AE8E549 ();
  sceSysEventForKernel_D7D3FDCD (0x00002C00);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002164
 */
void sub_02164 (int arg1, int arg2, int arg3)
{
  var1 = *((int *) 0x00002C4C);
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  if (var1 == 0x00000000)
  {

  label38:
    ra = ((int *) sp)[0];
  }
  else
  {
    if (arg1 == 0x0001000F)
    {
      sub_01BA0 ();
      ra = ((int *) sp)[0];
    }
    else
    {
      if (((0x0001000F < arg1)) != 0x00000000)
      {
        if (arg1 == 0x01000002)
        {
          var12 = ((int *) arg3)[1];
          sub_01640 (var12);
          goto label38;
        }
        else
        {
          if (((0x01000002 < arg1)) != 0x00000000)
          {
            if (arg1 != 0x01000020)
            {
            }
            else
            {
              sub_01A00 ();
            }
            goto label38;
          }
          else
          {
            if (arg1 != 0x00100000)
            {
              goto label38;
            }
            else
            {
              sub_01B54 ();
              ra = ((int *) sp)[0];
            }
          }
        }
      }
      else
      {
        if (arg1 == 0x00004005)
        {
          sub_01934 ();
          ra = ((int *) sp)[0];
        }
        else
        {
          if (((arg1 < 0x00004006)) == 0x00000000)
          {
            if (arg1 != 0x00010005)
            {
              goto label38;
            }
            else
            {
              sub_01AF0 ();
              ra = ((int *) sp)[0];
            }
          }
          else
          {
            if (arg1 == 0x00000402)
            {
              sub_015BC ();
              ra = ((int *) sp)[0];
            }
            else
            {
              goto label38;
            }
          }
        }
      }
    }
  }
  sp = sp + 0x00000010;
  return;
}

