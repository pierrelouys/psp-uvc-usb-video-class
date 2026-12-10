#include <pspsdk.h>
#include "power_01g.h"

/*
 * Imports from library: SysMemForKernel
 */
extern int SysMemForKernel_07C586A1 ();
extern void SysMemForKernel_83B5226D (int arg1, int arg2, int arg3);
extern int SysMemForKernel_B4F00CB5 ();
extern void SysMemForKernel_C4EEAF20 (int arg1, int arg2);
extern int SysMemForKernel_C90B0992 (int arg1, int arg2);
extern void SysMemForKernel_EF29061C ();

/*
 * Imports from library: sceSuspendForKernel
 */
extern void sceSuspendForKernel_0AB0C6F3 ();
extern void sceSuspendForKernel_67B59042 ();
extern void sceSuspendForKernel_8F58B1EC ();
extern void sceSuspendForKernel_B2C9640B ();
extern int sceSuspendForKernel_BDE686CD (int arg1);

/*
 * Imports from library: sceSysEventForKernel
 */
extern int sceSysEventForKernel_36331294 (int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7);
extern void sceSysEventForKernel_CD9E4BB5 (int arg1);
extern void sceSysEventForKernel_D7D3FDCD (int arg1);

/*
 * Imports from library: InterruptManagerForKernel
 */
extern int InterruptManagerForKernel_092968F4 ();
extern void InterruptManagerForKernel_3B84732D (int arg1);
extern void InterruptManagerForKernel_5F10D406 (int arg1);
extern void InterruptManagerForKernel_D61E6961 (int arg1, int arg2);
extern void InterruptManagerForKernel_FB8E22EC (int arg1, int arg2);
extern void InterruptManagerForKernel_FFA8B183 (int arg1, int arg2, int arg3, int arg4);

/*
 * Imports from library: SysclibForKernel
 */
extern void SysclibForKernel_10F3BB61 (int arg1, int arg2, int arg3);

/*
 * Imports from library: ThreadManForKernel
 */
extern void ThreadManForKernel_1FB15A32 (int arg1, int arg2);
extern void ThreadManForKernel_278C0DF5 (int arg1, int arg2);
extern void ThreadManForKernel_28B6489C (int arg1);
extern int ThreadManForKernel_2A3D44FF (int arg1);
extern int ThreadManForKernel_30FD48F0 (int arg1, int arg2, int arg3, int arg4);
extern int ThreadManForKernel_3F53E640 (int arg1, int arg2);
extern int ThreadManForKernel_402FCF22 (int arg1, int arg2, int arg3, int arg4, int arg5);
extern int ThreadManForKernel_446D8DE6 (int arg1, int arg2, int arg3, int arg4, int arg5, int arg6);
extern int ThreadManForKernel_4E3A1105 (int arg1, int arg2, int arg3);
extern int ThreadManForKernel_55C20A00 (int arg1, int arg2, int arg3, int arg4);
extern int ThreadManForKernel_57CF62DD (int arg1);
extern int ThreadManForKernel_58B1F937 (int arg1, int arg2);
extern int ThreadManForKernel_6652B8CA (int arg1, int arg2, int arg3);
extern void ThreadManForKernel_6B30100F (int arg1, int arg2);
extern void ThreadManForKernel_7E65B999 (int arg1);
extern void ThreadManForKernel_812346E4 (int arg1, int arg2);
extern int ThreadManForKernel_82BC5777 ();
extern void ThreadManForKernel_9FA03CD3 (int arg1);
extern int ThreadManForKernel_B011B11F (int arg1, int arg2, int arg3);
extern int ThreadManForKernel_B7D098C6 (int arg1, int arg2, int arg3, int arg4);
extern void ThreadManForKernel_C11BA8C4 (int arg1, int arg2);
extern void ThreadManForKernel_CEADEB47 (int arg1);
extern int ThreadManForKernel_D6DA4BA1 (int arg1, int arg2, int arg3, int arg4, int arg5);
extern void ThreadManForKernel_EF9E4C70 (int arg1);
extern void ThreadManForKernel_F475845D (int arg1, int arg2, int arg3);
extern int ThreadManForKernel_F6427665 ();
extern void ThreadManForKernel_F8170FBE (int arg1);

/*
 * Imports from library: UtilsForKernel
 */
extern void UtilsForKernel_34B9FA9E (int arg1, int arg2);
extern void UtilsForKernel_39FFB756 ();
extern void UtilsForKernel_79D1C3FA ();
extern void UtilsForKernel_840259F1 ();
extern void UtilsForKernel_A6B0A6B8 ();

/*
 * Imports from library: InitForKernel
 */
extern int InitForKernel_7233B5BC ();
extern void InitForKernel_9F9AE99C (int arg1, int arg2, int arg3);
extern void InitForKernel_D83A9BD7 ();

/*
 * Imports from library: KDebugForKernel
 */
extern void KDebugForKernel_84F370BC ();
extern int KDebugForKernel_86010FCB (int arg1);
extern int KDebugForKernel_E892D9A1 ();

/*
 * Imports from library: LoadExecForKernel
 */

/*
 * Imports from library: sceSysreg_driver
 */
extern void sceSysreg_driver_15DC34BC (int arg1);
extern int sceSysreg_driver_187F651D ();
extern void sceSysreg_driver_2458B6AC (int arg1, int arg2);
extern void sceSysreg_driver_3F6F2CC7 (int arg1, int arg2);
extern void sceSysreg_driver_4F46EEDE ();
extern void sceSysreg_driver_63E1EE9C (int arg1, int arg2);
extern void sceSysreg_driver_73EBC752 ();
extern void sceSysreg_driver_7CF05E81 (int arg1, int arg2);
extern int sceSysreg_driver_85B74FDA ();
extern int sceSysreg_driver_8F4F4E96 ();
extern void sceSysreg_driver_96D74557 ();
extern void sceSysreg_driver_A16E55F4 (int arg1);
extern void sceSysreg_driver_A5CC6025 ();
extern void sceSysreg_driver_B413B041 ();
extern void sceSysreg_driver_BB823481 (int arg1);
extern int sceSysreg_driver_E2A5D1EE ();

/*
 * Imports from library: sceGpio_driver
 */
extern void sceGpio_driver_103C3EB2 (int arg1);

/*
 * Imports from library: sceDdr_driver
 */
extern void sceDdr_driver_00E36648 ();
extern void sceDdr_driver_0BAAE4C5 ();
extern void sceDdr_driver_CF07B9E2 (int arg1);
extern void sceDdr_driver_E0A39D3E ();

/*
 * Imports from library: sceGe_driver
 */
extern int sceGe_driver_2539D845 (int arg1, int arg2, int arg3, int arg4);

/*
 * Imports from library: sceSyscon_driver
 */
extern int sceSyscon_driver_08234E6D (int arg1, int arg2);
extern void sceSyscon_driver_0E4FC766 ();
extern void sceSyscon_driver_1088ABA8 ();
extern void sceSyscon_driver_12518439 ();
extern int sceSyscon_driver_1605847F ();
extern void sceSyscon_driver_17E7753D ();
extern void sceSyscon_driver_18BFBE65 ();
extern int sceSyscon_driver_204F23FF ();
extern int sceSyscon_driver_22240B41 (int arg1);
extern void sceSyscon_driver_27F94EE6 ();
extern int sceSyscon_driver_28F7032E ();
extern void sceSyscon_driver_2BE8EBC2 (int arg1);
extern void sceSyscon_driver_2EE82492 ();
extern int sceSyscon_driver_38DA2411 (int arg1);
extern void sceSyscon_driver_399708EB (int arg1, int arg2);
extern int sceSyscon_driver_3AC3D2A4 (int arg1, int arg2);
extern int sceSyscon_driver_483088B0 (int arg1);
extern int sceSyscon_driver_4C871BEA (int arg1);
extern int sceSyscon_driver_4D5A19BB (int arg1);
extern void sceSyscon_driver_599EB8A0 (int arg1, int arg2);
extern void sceSyscon_driver_5EDEDED6 ();
extern void sceSyscon_driver_657DCEF7 (int arg1, int arg2);
extern void sceSyscon_driver_65EB6096 ();
extern int sceSyscon_driver_68AF19F1 (int arg1);
extern void sceSyscon_driver_82D9F1BB ();
extern int sceSyscon_driver_85F5F601 (int arg1, int arg2);
extern void sceSyscon_driver_8CBC7987 ();
extern int sceSyscon_driver_992C22C2 (int arg1, int arg2);
extern int sceSyscon_driver_A3406117 ();
extern int sceSyscon_driver_A7DB34BB (int arg1);
extern void sceSyscon_driver_B72DDFD2 ();
extern int sceSyscon_driver_CE8B6633 (int arg1);
extern void sceSyscon_driver_D76A105E (int arg1, int arg2);
extern int sceSyscon_driver_D8471760 (int arg1, int arg2);
extern void sceSyscon_driver_E6B74CB9 ();
extern void sceSyscon_driver_EB277C88 ();
extern void sceSyscon_driver_F436BB12 ();
extern void sceSyscon_driver_F7BCD2A6 (int arg1);
extern int sceSyscon_driver_FD5C58CB ();

/*
 * Imports from library: sceCtrl_driver
 */
extern void sceCtrl_driver_F0074903 ();

/*
 * Imports from library: sceDisplay_driver
 */
extern void sceDisplay_driver_572D7804 ();
extern void sceDisplay_driver_B0942511 ();
extern void sceDisplay_driver_CE8A328E ();
extern void sceDisplay_driver_D81A8FF9 ();
extern void sceDisplay_driver_EC80D435 ();
extern void sceDisplay_driver_F84D16CC ();

/*
 * Imports from library: sceIdStorage_driver
 */
extern int sceIdStorage_driver_6FE062D1 (int arg1, int arg2, int arg3, int arg4);

/**
 * Subroutine at address 0x00000000
 */
void scePower_driver_9CE06934 ()
{
  sp = sp + 0xFFFFFBD0;
  ((int *) sp)[265] = ra;
  ((int *) sp)[261] = s5;
  ((int *) sp)[256] = s0;
  ((int *) sp)[264] = fp;
  ((int *) sp)[263] = s7;
  ((int *) sp)[262] = s6;
  ((int *) sp)[260] = s4;
  ((int *) sp)[259] = s3;
  ((int *) sp)[258] = s2;
  ((int *) sp)[257] = s1;
  sub_011A4 ();
  sub_0353C ();
  var7 = sceSyscon_driver_FD5C58CB ();
  *((int *) 0x00007280) = var7;
  var8 = sp;
  var11 = sceIdStorage_driver_6FE062D1 (0x00000004, 0x00000000, var8, 0x00000200);
  var12 = ((unsigned char *) sp)[52];
  if (var11 < 0)
  {
    var135 = sp;
    SysclibForKernel_10F3BB61 (var135, 0x00000000, 0x00000200);
    *((char *) 0x00007291) = 0x00000001;
    var18 = 0x00000048;
    *((char *) 0x0000728E) = 0x00000000;
    var19 = 0x000000D8;
    *((char *) 0x0000728F) = 0x00000000;
    *((char *) 0x00007290) = 0x00000000;
    *((char *) 0x00007292) = 0x00000000;
    sub_01A94 (0x000000D8);
  }
  else
  {
    var13 = ((unsigned char *) sp)[24];
    var14 = ((unsigned char *) sp)[31];
    var15 = ((unsigned char *) sp)[25];
    var16 = ((unsigned char *) sp)[30];
    *((char *) 0x00007292) = var14;
    var17 = var12 & 0x0000007F;
    *((char *) 0x0000728E) = (var13 & 0x0000007F);
    *((char *) 0x0000728F) = var15;
    *((char *) 0x00007290) = var16;
    var18 = ((unsigned short *) sp)[13];
    var19 = ((unsigned short *) sp)[14];
    if (!(((char) var12) < 0))
    {
      var17 = 0x00000001;
    }
    *((char *) 0x00007291) = var17;
  }
  var22 = InitForKernel_7233B5BC ();
  if (var22 == 0x00000200)
  {
    *((char *) 0x00007291) = 0x00000001;
    scePower_driver_13D7CCE4 (0x0000003C);
  }
  else
  {
  }
  var23 = *((unsigned short *) 0x00007282);
  var24 = var23 & 0x000000FF;
  if ((var23 & 0x000000F0) == 0x00000020)
  {
    if (((var24 < 0x00000022)) != 0x00000000)
    {

    label33:
      var25 = *((unsigned short *) 0x00007282);

    label34:
      var26 = var25 & 0x000000FF;
      if ((var25 & 0x000000F0) == 0x00000020)
      {
        if (((var26 < 0x00000026)) != 0x00000000)
        {

        label41:
          var27 = *((unsigned short *) 0x00007282);

        label42:
          var28 = var27 & 0x000000FF;
          if ((var27 & 0x000000F0) == 0x00000020)
          {
            if (((var28 < 0x0000002C)) != 0x00000000)
            {

            label49:
              var29 = *((unsigned short *) 0x00007282);

            label50:
              var30 = var29 & 0x000000FF;
              if ((var29 & 0x000000F0) == 0x00000020)
              {
                if (((var30 < 0x0000002E)) != 0x00000000)
                {

                label57:
                  var31 = *((unsigned char *) 0x00007282);

                label58:
                  if ((((var31 + 0xFFFFFFD0) < 0x00000010)) == 0x00000000)
                  {

                  label61:
                    var34 = *((unsigned short *) 0x00007282);
                    if ((var34 & 0x000000F0) == 0x00000040)
                    {
                      var128 = ((unsigned char *) sp)[53];
                      var33 = 0x00000001;
                      if (!((var128 & 0x00000002) != 0x00000000))
                      {
                        var33 = 0x00000000;
                      }
                    }
                    else
                    {
                      var33 = 0x00000000;
                    }
                  }
                  else
                  {
                    var32 = ((unsigned char *) sp)[53];
                    var33 = 0x00000001;
                    if (!((var32 & 0x00000004) != 0x00000000))
                    {
                      goto label61;
                    }
                  }
                }
                else
                {
                  if (((var30 < 0x00000030)) == 0x00000000)
                  {
                    var31 = *((unsigned char *) 0x00007282);
                    goto label58;
                  }
                  else
                  {
                    var129 = ((unsigned char *) sp)[53];
                    var33 = 0x00000001;
                    if (!((var129 & 0x00000002) != 0x00000000))
                    {
                      var31 = *((unsigned char *) 0x00007282);
                      goto label58;
                    }
                  }
                }
              }
              else
              {
                goto label57;
              }
            }
            else
            {
              if (((var28 < 0x0000002E)) == 0x00000000)
              {
                var29 = *((unsigned short *) 0x00007282);
                goto label50;
              }
              else
              {
                var130 = ((unsigned char *) sp)[53];
                var33 = 0x00000001;
                if (!((var130 & 0x00000002) != 0x00000000))
                {
                  var29 = *((unsigned short *) 0x00007282);
                  goto label50;
                }
              }
            }
          }
          else
          {
            goto label49;
          }
        }
        else
        {
          if (((var26 < 0x00000029)) == 0x00000000)
          {
            var27 = *((unsigned short *) 0x00007282);
            goto label42;
          }
          else
          {
            var131 = ((unsigned char *) sp)[53];
            var33 = 0x00000001;
            if (!((var131 & 0x00000002) != 0x00000000))
            {
              var27 = *((unsigned short *) 0x00007282);
              goto label42;
            }
          }
        }
      }
      else
      {
        goto label41;
      }
    }
    else
    {
      if (((var24 < 0x00000026)) == 0x00000000)
      {
        var25 = *((unsigned short *) 0x00007282);
        goto label34;
      }
      else
      {
        var132 = ((unsigned char *) sp)[53];
        var33 = 0x00000001;
        if (!((var132 & 0x00000002) != 0x00000000))
        {
          var25 = *((unsigned short *) 0x00007282);
          goto label34;
        }
      }
    }
  }
  else
  {
    goto label33;
  }
  var35 = ((unsigned char *) sp)[32];
  var36 = 0xFFFFFFFF;
  var37 = 0xFFFFFFFF;
  if (((char) var35) < 0)
  {
    var36 = (var35 & 0x0000007F) << 0x00000008;
  }
  var38 = ((unsigned char *) sp)[33];
  if (((char) var38) < 0)
  {
    var37 = (var38 & 0x0000007F) << 0x00000008;
  }
  scePower_driver_12F8302D (var36, var37);
  var41 = ((short *) sp)[17];
  var42 = ((short *) sp)[18];
  var43 = ((short *) sp)[20];
  var44 = ((short *) sp)[21];
  var45 = ((short *) sp)[23];
  var46 = ((short *) sp)[24];
  var47 = !(var41) ? 0xFFFFFFFF : var41;
  var48 = !(var43) ? 0xFFFFFFFF : var43;
  var49 = (var45) ? var45 : 0xFFFFFFFF;
  scePower_driver_DF904CDE (var47, (!(var42) ? 0xFFFFFFFF : var42));
  scePower_driver_EEFB2ACF (var48, (!(var44) ? 0xFFFFFFFF : var44));
  scePower_driver_B7000C75 (var49, ((var46) ? var46 : 0xFFFFFFFF));
  var56 = ((unsigned short *) sp)[19];
  *((short *) 0x00007298) = 0x0000006F;
  *((short *) 0x0000729A) = 0x000000DE;
  *((short *) 0x00007296) = 0x000000DE;
  if (!(var56 == 0x00000000))
  {
    *((short *) 0x00007296) = var56;
  }
  var57 = ((unsigned short *) sp)[22];
  if (var57 != 0x00000000)
  {
    *((short *) 0x00007298) = var57;
  }
  var58 = ((unsigned short *) sp)[25];
  if (var58 != 0x00000000)
  {
    *((short *) 0x0000729A) = var58;
  }
  if (((var49 < 0x0000010B)) == 0x00000000)
  {
    *((char *) 0x00007291) = 0x00000000;
  }
  else
  {
    var59 = *((short *) 0x0000729A);
    if (((var59 < 0x0000010B)) != 0x00000000)
    {
      if (((var49 < 0x000000DF)) == 0x00000000)
      {

      label89:
        *((char *) 0x00007291) = 0x00000001;
      }
      else
      {
        if (!(((var59 < 0x000000DF)) != 0x00000000))
          goto label89;
      }
    }
    else
    {
      *((char *) 0x00007291) = 0x00000000;
    }
  }
  var62 = KDebugForKernel_86010FCB (0x00000031);
  if (var62 == 0x00000001)
  {
    *((short *) 0x00007298) = 0x000000A6;
    *((short *) 0x0000729A) = 0x0000014D;
    *((char *) 0x00007291) = 0x00000000;
    *((short *) 0x00007296) = 0x0000014D;
    scePower_driver_DF904CDE (var47, 0x0000014D);
    scePower_driver_EEFB2ACF (var48, 0x000000A6);
    scePower_driver_B7000C75 (var49, 0x0000014D);
    var63 = sp + 0x00000200;
  }
  else
  {
    var63 = sp + 0x00000200;
  }
  var66 = sceIdStorage_driver_6FE062D1 (0x00000006, 0x00000000, var63, 0x00000200);
  var67 = 0xFFFFFFFF;
  var68 = 0xFFFFFFFF;
  var69 = 0xFFFFFFFF;
  var70 = 0xFFFFFFFF;
  if (var66 < 0)
  {
    SysclibForKernel_10F3BB61 (var63, 0x00000000, 0x00000200);
  }
  else
  {
  }
  var71 = *((unsigned short *) 0x00007282);
  var72 = var71 & 0x000000F0;
  if (var72 == 0x00000010)
  {
    var116 = ((unsigned char *) sp)[532];
    if (((char) var116) < 0)
    {
      var67 = (var116 & 0x0000007F) << 0x00000008;
    }
    var117 = ((unsigned char *) sp)[531];
    if (((char) var117) < 0)
    {
      var68 = (var117 & 0x0000007F) << 0x00000008;
    }
    var118 = ((unsigned char *) sp)[534];
    var119 = ((unsigned char *) sp)[533];
    var69 = (((((char) var118) < 0x00000000))) ? (var118 & 0x0000007F) : 0xFFFFFFFF;
    if (!(((char) var119) >= 0))
    {
      var70 = var119 & 0x0000007F;
    }
  }
  else
  {
    if (var72 == 0x00000020)
    {
      var112 = ((unsigned char *) sp)[536];

    label122:
      if (((char) var112) < 0)
      {
        var67 = (var112 & 0x0000007F) << 0x00000008;
      }
      var113 = ((unsigned char *) sp)[535];
      if (((char) var113) < 0)
      {
        var68 = (var113 & 0x0000007F) << 0x00000008;
      }
      var114 = ((unsigned char *) sp)[538];
      var115 = ((unsigned char *) sp)[537];
      var69 = (((((char) var114) < 0x00000000))) ? (var114 & 0x0000007F) : 0xFFFFFFFF;
      var70 = (((((char) var115) < 0x00000000))) ? (var115 & 0x0000007F) : 0xFFFFFFFF;
    }
    else
    {
      if (((((var71 & 0x000000FF) + 0xFFFFFFD0) < 0x00000010)) != 0x00000000)
      {
        var112 = ((unsigned char *) sp)[536];
        goto label122;
      }
      else
      {
        if (var72 == 0x00000040)
        {
          var112 = ((unsigned char *) sp)[536];
          goto label122;
        }
        else
        {
          var73 = ((unsigned char *) sp)[536];
        }
      }
    }
  }
  scePower_driver_018AB235 (var67, var68);
  scePower_driver_D13377F7 (var69, var70);
  var78 = *((unsigned short *) 0x00007282);
  var79 = var78 & 0x000000F0;
  if (var79 == 0x00000029)
  {

  label136:
    var80 = 0x00000001;
  }
  else
  {
    var80 = 0x00000001;
    if (!((var78 & 0x000000FF) == 0x0000002A))
    {
      if (var79 == 0x00000030)
        goto label136;
      var80 = 0x00000000;
      if (var79 == 0x00000040)
        goto label136;
    }
  }
  sub_05B1C (var33, var80);
  sub_05BF0 (var18, var19);
  var87 = sceSyscon_driver_1605847F ();
  *((char *) 0x0000728C) = var87;
  if ((var87 & 0x000000FF) == 0x00000001)
  {
    var111 = *((int *) 0x00007284);
    *((int *) 0x00007284) = (var111 | 0x00000100);
  }
  var90 = sceSyscon_driver_A3406117 ();
  if (!(var90 == 0x00000000))
  {
    var91 = *((int *) 0x00007284);
    *((int *) 0x00007284) = (var91 | 0x00001000);
  }
  *((int *) 0x00007288) = 0xFFFFFFFF;
  sub_033C4 ();
  sceSyscon_driver_657DCEF7 (0x00000650, 0x00000000);
  sceSyscon_driver_599EB8A0 (0x000006C4, 0x00000000);
  sceSysEventForKernel_CD9E4BB5 (0x00007040);
  InitForKernel_9F9AE99C (0x0000114C, 0x00000002, 0x00000000);
  ra = ((int *) sp)[265];
  var102 = ((int *) sp)[264];
  var103 = ((int *) sp)[263];
  var104 = ((int *) sp)[262];
  var105 = ((int *) sp)[261];
  var106 = ((int *) sp)[260];
  var107 = ((int *) sp)[259];
  var108 = ((int *) sp)[258];
  var109 = ((int *) sp)[257];
  var110 = ((int *) sp)[256];
  sp = sp + 0x00000430;
  return;
}

/**
 * Subroutine at address 0x00000650
 */
void sub_00650 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var1 = arg1;
  var2 = 0x00001000;
  ((int *) sp)[1] = ra;
  var3 = 0x00000000;
  if (!(var1 != 0x00000000))
  {
    var3 = 0x00001000;
    var2 = 0x00000000;
  }
  sub_00BE0 (var3, var2, 0x00000000);
  var6 = *((unsigned short *) 0x00007282);
  if ((var6 & 0x000000F0) == 0x00000020)
  {
    sub_0544C (var1);
  }
  scePower_driver_0DA940D2 ();
  ra = ((int *) sp)[1];
  var9 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000006C4
 */
void sub_006C4 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var1 = *((unsigned char *) 0x0000728C);
  var2 = arg1;
  if (!(var1 == arg1))
  {
    var3 = 0x00000000;
    var4 = 0x00000100;
    *((char *) 0x0000728C) = var2;
    if (!(var2 != 0x00000000))
    {
      var3 = 0x00000100;
      var4 = 0x00000000;
    }
    sub_00BE0 (var3, var4, 0x00000000);
    scePower_driver_0DA940D2 ();
  }
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x0000071C
 */
void sub_0071C (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[3] = ra;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  if (arg1 == 0x00000402)
  {
    var33 = sub_05C08 ();
    var1 = 0x80000021;
    if (var33 == 0x00000000)
    {

    label38:

    label39:
      ra = ((int *) sp)[3];
    }
    else
    {
      ra = ((int *) sp)[3];
    }
  }
  else
  {
    if (((arg1 < 0x00000403)) == 0x00000000)
    {
      if (arg1 == 0x00010009)
      {
        var9 = *((unsigned short *) 0x00007282);
        var10 = var9 & 0x000000F0;
        var11 = ((int *) arg3)[1];
        if ((((var10 < 0x00000001)) | (((var10 ^ 0x00000010) < 0x00000001))) == 0x00000000)
        {
          var30 = ((int *) var11)[9];
          var13 = var30 & 0x00000010;
        }
        else
        {
          var12 = ((int *) var11)[6];
          var13 = var12 & 0x00000020;
        }
        if (var13 == 0x00000000)
        {
          var29 = *((int *) 0x00007284);
          var15 = (var29 & 0xFFFFFEFF) | (0x00000000 & 0x00000001);
        }
        else
        {
          var14 = *((int *) 0x00007284);
          var15 = var14 | 0x00000100;
        }
        *((int *) 0x00007284) = var15;
        var16 = ((int *) var11)[6];
        if ((var16 & 0x00000001) == 0x00000000)
        {
          var28 = *((int *) 0x00007284);
          var18 = (var28 & 0xFFFFEFFF) | (0x00000000 & 0x00000001);
        }
        else
        {
          var17 = *((int *) 0x00007284);
          var18 = var17 | 0x00001000;
        }
        *((int *) 0x00007284) = var18;
        var19 = *((int *) 0x00007284);
        *((int *) 0x00007284) = ((var19 & 0xBFFFFFFF) | (0x00000000 & 0x00000001));
        var22 = SysMemForKernel_B4F00CB5 ();
        if (((0x06000000 < var22)) != 0x00000000)
        {

        label25:
          var25 = *((int *) 0x00007284);
        }
        else
        {
          var23 = ((int *) var11)[8];
          if ((var23 & 0x00002000) != 0x00000000)
          {
            var25 = *((int *) 0x00007284);
          }
          else
          {
            var24 = *((int *) 0x00007284);
            *((int *) 0x00007284) = (var24 | 0x40000000);
            goto label25;
          }
        }
        *((int *) 0x00007284) = ((var25 & 0x7FFFFFFF) | (0x00000000 & 0x00000001));
        sub_0461C (var11, 0x00007284);
      }
      else
      {
        if (arg1 != 0x00100000)
        {
        }
        else
        {
          sub_05C18 ();
        }
      }
    }
    else
    {
      if (!(arg1 == 0x00000400))
        goto label38;
      sub_04570 ();
    }
    goto label39;
  }
  var2 = ((int *) sp)[2];
  var3 = ((int *) sp)[1];
  var4 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000008A8
 */
void scePower_driver_766CD857 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFD0;
  ((int *) sp)[4] = s0;
  var1 = arg1;
  ((int *) sp)[6] = s2;
  var2 = k1;
  k1 = k1 << 0x0000000B;
  ((int *) sp)[5] = s1;
  var3 = arg2;
  ((int *) sp)[8] = ra;
  ((int *) sp)[7] = s3;
  if ((((arg1 + 0x00000001) < 0x00000021)) == 0x00000000)
  {
    k1 = var2;
  }
  else
  {
    if (k1 >= 0)
    {

    label6:
      var6 = ThreadManForKernel_57CF62DD (var3);
      if (var6 != 0x00000008)
      {
        k1 = var2;
      }
      else
      {
        var7 = sp;
        var10 = SysMemForKernel_C90B0992 (var3, var7);
        if (var10 != 0x00000000)
        {

        label13:
          k1 = var2;

        label16:
        }
        else
        {
          var11 = ((int *) sp)[0];
          var12 = k1 >> 0x0000001F;
          var13 = ((unsigned short *) var11)[11];
          if (((var12) ? (var13 & 0x00000002) : 0x00000002) == 0x00000000)
          {
            k1 = var2;
            goto label16;
          }
          else
          {
            var16 = InterruptManagerForKernel_092968F4 ();
            if (var1 == 0xFFFFFFFF)
            {
              var19 = 0x80000004;
              if (!(k1 >= 0))
              {
                var31 = 0x00007080;
                var19 = 0x80000022;
                var32 = 0x00000000;
                var33 = 0x00007080;
                while (1) {
                  var34 = ((int *) var31)[0];
                  var31 = var31 + 0x00000010;
                  if (var34 < 0)
                    break;
                  var32 = var32 + 0x00000001;
                  var33 = var33 + 0x00000010;
                  if (((var32 < 0x00000010)) != 0x00000000)
                    continue;
                  goto label31;
                }
                ((int *) var33)[0] = var3;
                var19 = var32;
                ((int *) var33)[1] = 0x00000000;
                var35 = *((int *) 0x00007284);
                ((int *) var33)[3] = 0x00000000;
                ((int *) var33)[2] = var35;
                var27 = *((int *) 0x00007288);
                var28 = *((int *) 0x00007284);

              label28:
                ThreadManForKernel_C11BA8C4 (var3, (var28 & var27));
              }
            }
            else
            {
              var17 = (var1 << 0x00000004) + 0x00007080;
              var18 = ((int *) var17)[0];
              var19 = 0x80000020;
              if (var18 < 0)
              {
                ((int *) var17)[0] = var3;
                var19 = 0x00000000;
                ((int *) var17)[1] = 0x00000000;
                var26 = *((int *) 0x00007284);
                ((int *) var17)[3] = 0x00000000;
                ((int *) var17)[2] = var26;
                var27 = *((int *) 0x00007288);
                var28 = *((int *) 0x00007284);
                goto label28;
              }
            }

          label31:
            InterruptManagerForKernel_5F10D406 (var16);
            k1 = var2;
          }
        }
      }
    }
    else
    {
      if (((var1 < 0x00000010)) == 0x00000000)
        goto label13;
      goto label6;
    }
  }
  ra = ((int *) sp)[8];
  var22 = ((int *) sp)[7];
  var23 = ((int *) sp)[6];
  var24 = ((int *) sp)[5];
  var25 = ((int *) sp)[4];
  sp = sp + 0x00000030;
  return;
}

/**
 * Subroutine at address 0x00000A64
 */
void scePower_driver_315B8CB6 (int arg1)
{
  var1 = k1;
  var2 = 0x80000102;
  k1 = k1 << 0x0000000B;
  if (((arg1 < 0x00000020)) == 0x00000000)
  {
    k1 = var1;
  }
  else
  {
    var3 = (arg1 << 0x00000004) + 0x00007080;
    if (k1 >= 0)
    {

    label6:
      var4 = ((int *) var3)[0];
      k1 = var1;
      var5 = 0x80000025;
      if (!(var4 < 0))
      {
        ((int *) var3)[0] = 0xFFFFFFFF;
        var5 = 0x00000000;
      }
      var2 = var5;
    }
    else
    {
      var2 = 0x80000023;
      k1 = var1;
      if (!(((arg1 < 0x00000010)) == 0x00000000))
        goto label6;
    }
  }
  return;
}

/**
 * Subroutine at address 0x00000AD8
 */
void scePower_driver_29E23416 (int arg1, int arg2)
{
  var1 = k1;
  var2 = 0x80000102;
  k1 = k1 << 0x0000000B;
  if (((arg1 < 0x00000020)) == 0x00000000)
  {
    k1 = var1;
  }
  else
  {
    var3 = (arg1 << 0x00000004) + 0x00007080;
    if (k1 >= 0)
    {

    label6:
      var4 = ((int *) var3)[0];
      k1 = var1;
      var5 = 0x80000025;
      if (!(var4 < 0))
      {
        ((int *) var3)[3] = arg2;
        var5 = 0x00000000;
      }
      var2 = var5;
    }
    else
    {
      var2 = 0x80000023;
      k1 = var1;
      if (!(((arg1 < 0x00000010)) == 0x00000000))
        goto label6;
    }
  }
  return;
}

/**
 * Subroutine at address 0x00000B48
 */
void scePower_driver_17EEA285 (int arg1, int arg2)
{
  var1 = k1 << 0x0000000B;
  var2 = k1;
  k1 = var1;
  if ((var1 & arg2) < 0)
  {
    k1 = var2;
    var3 = 0x80000023;
  }
  else
  {
    if (((arg1 < 0x00000020)) == 0x00000000)
    {
      k1 = var2;
      var3 = 0x80000102;
    }
    else
    {
      if (var1 >= 0)
      {

      label10:
        var4 = (arg1 << 0x00000004) + 0x00007080;
        var5 = ((int *) var4)[0];
        var6 = 0x80000025;
        if (!(var5 < 0))
        {
          var6 = 0x00000000;
          if (!(arg2 == 0x00000000))
          {
            var7 = ((int *) var4)[3];
            ((int *) arg2)[0] = var7;
          }
        }
        k1 = var2;
        var3 = var6;
      }
      else
      {
        k1 = var2;
        var3 = 0x80000023;
        if (!(((arg1 < 0x00000010)) == 0x00000000))
        {
          goto label10;
        }
      }
    }
  }
  return;
}

/**
 * Subroutine at address 0x00000BE0
 */
void sub_00BE0 (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[7] = ra;
  ((int *) sp)[6] = s6;
  ((int *) sp)[5] = s5;
  ((int *) sp)[4] = s4;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var3 = InterruptManagerForKernel_092968F4 ();
  var4 = *((int *) 0x00007284);
  var5 = 0x00007080;
  var6 = (var4 & (!arg1)) | arg2;
  var9 = SysMemForKernel_B4F00CB5 ();
  *((int *) 0x00007284) = var6;
  var10 = 0x0000001F;
  while (1) {
    var11 = ((int *) var5)[0];
    var10 = var10 + 0xFFFFFFFF;
    if (!(var11 < 0))
    {
      var14 = ThreadManForKernel_2A3D44FF (var11);
      if (!(var14 < 0))
      {
        if (var14 == 0x00000000)
        {
          ((int *) var5)[1] = 0x00000000;
        }
        var15 = ((int *) var5)[1];
        var16 = var15 | arg3;
        var17 = var6 | var16;
        ((int *) var5)[1] = var16;
        ((int *) var5)[2] = var17;
        var18 = *((int *) 0x00007288);
        ThreadManForKernel_C11BA8C4 (var11, (var17 & var18));
      }
    }
    var5 = var5 + 0x00000010;
    if (var10 >= 0)
      continue;
    break;
  }
  InterruptManagerForKernel_5F10D406 (var3);
  ra = ((int *) sp)[7];
  var23 = ((int *) sp)[6];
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
 * Subroutine at address 0x00000CC4
 */
void sub_00CC4 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[5] = s5;
  var1 = arg2;
  ((int *) sp)[4] = s4;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  var2 = 0x00000000;
  ((int *) sp)[1] = s1;
  ((int *) sp)[6] = ra;
  ((int *) sp)[0] = s0;
  var5 = InterruptManagerForKernel_092968F4 ();
  var6 = var5;
  var7 = 0x00007080;
  while (1) {
    var8 = ((int *) var7)[0];
    var2 = var2 + 0x00000001;
    if (var8 < 0)
    {

    label17:
      var10 = (var2 < 0x00000020);

    label18:
      var7 = var7 + 0x00000010;
      if (var10 != 0x00000000)
        continue;
      InterruptManagerForKernel_5F10D406 (var6);
    }
    else
    {
      var9 = ((int *) var7)[2];
      if (!((var9 & arg1) != 0x00000000))
        goto label17;
      var19 = ((int *) var7)[3];
      if (var19 == 0x00000000)
        goto label17;
      var22 = ThreadManForKernel_2A3D44FF (var8);
      var10 = (var2 < 0x00000020);
      if (var22 <= 0)
        goto label18;
      break;
    }
    goto label22;
  }
  if (var1 != 0x00000000)
  {
    ((int *) var1)[0] = var8;
  }
  InterruptManagerForKernel_5F10D406 (var6);

label22:
  ra = ((int *) sp)[6];
  var13 = ((int *) sp)[5];
  var14 = ((int *) sp)[4];
  var15 = ((int *) sp)[3];
  var16 = ((int *) sp)[2];
  var17 = ((int *) sp)[1];
  var18 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00000D88
 */
void scePower_driver_2638EF48 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[2] = ra;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  sub_03FEC ();
  var5 = scePower_driver_67BD889B ();
  var6 = var5;
  scePower_driver_FDB5BFE9 ();
  scePower_driver_04711DFB ();
  var11 = *((unsigned char *) 0x00007291);
  if (((((var11 ^ 0x00000001) < 0x00000001)) & (((var6 < 0x000000DF)) ^ 0x00000001)) != 0x00000000)
  {

  label19:
    sub_04014 ();
  }
  else
  {
    if (!(((((var11 ^ 0x00000002) < 0x00000001)) & (((var6 < 0x0000010B)) ^ 0x00000001)) == 0x00000000))
      goto label19;
    *((char *) 0x0000728D) = 0x00000001;
    sub_04014 ();
    var18 = *((unsigned char *) 0x0000728F);
    if (var18 != 0x00000000)
    {
      scePower_driver_10CE273F ();
    }
    else
    {
    }
  }
  ra = ((int *) sp)[2];
  var14 = ((int *) sp)[1];
  var15 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00000E44
 */
void scePower_driver_2509FF3B ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = scePower_driver_872F4ECE ();
  var4 = *((unsigned char *) 0x00007290);
  var5 = !(var3) ? 0x00000003 : 0x00000004;
  if (!(var4 == 0x00000000))
  {
    var6 = *((unsigned char *) 0x0000728D);
    var5 = (var6) ? (MIN (var5, var4)) : var5;
  }
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00000E8C
 */
void module_start ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var1 = 0x00007080;
  ((int *) sp)[1] = ra;
  SysclibForKernel_10F3BB61 (0x00007080, 0x00000000, 0x0000021C);
  var4 = 0x0000001F;
  while (1) {
    var4 = var4 + 0xFFFFFFFF;
    ((int *) var1)[0] = 0xFFFFFFFF;
    var1 = var1 + 0x00000010;
    if (var4 >= 0)
      continue;
    break;
  }
  scePower_driver_9CE06934 ();
  ra = ((int *) sp)[1];
  var7 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00000EE4
 */
void module_reboot_phase (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[1] = ra;
  sub_04038 (arg1);
  if (arg1 == 0x00000001)
  {
    sub_03898 (0x0000014D, 0x0000014D, 0x000000A6);
    ra = ((int *) sp)[1];
  }
  else
  {
    ra = ((int *) sp)[1];
  }
  var3 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00000F30
 */
void module_reboot_before (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = ra;
  ((int *) sp)[0] = s0;
  var1 = ((int *) arg1)[11];
  if (var1 != 0x00000000)
  {
    var19 = scePower_driver_071160B1 ();
    ((int *) var1)[5] = var19;
    scePower_driver_BADA8332 ((var1 + 0x00000018), (var1 + 0x0000001C));
    scePower_driver_16F965C9 ((var1 + 0x00000020), (var1 + 0x00000024));
  }
  else
  {
  }
  sceSysEventForKernel_D7D3FDCD (0x00007040);
  sceSyscon_driver_657DCEF7 (0x00000000, 0x00000000);
  sceSyscon_driver_599EB8A0 (0x00000000, 0x00000000);
  sub_03438 ();
  sub_03FC4 ();
  sub_04498 ();
  sub_02AA4 ();
  ra = ((int *) sp)[1];
  var16 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00000FCC
 */
void scePower_driver_AD5BB433 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sceSysEventForKernel_D7D3FDCD (0x00007040);
  sceSyscon_driver_657DCEF7 (0x00000000, 0x00000000);
  sceSyscon_driver_599EB8A0 (0x00000000, 0x00000000);
  sub_03438 ();
  sub_03FC4 ();
  sub_04498 ();
  sub_02AA4 ();
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00001028
 */
void scePower_driver_23BDDD8B ()
{
  var1 = *((int *) 0x00007288);
  *((int *) 0x00007288) = ((var1 & 0xBFFFFFFF) | (0x00000000 & 0x00000001));
  return;
}

/**
 * Subroutine at address 0x00001044
 */
void scePower_driver_693F6CF0 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = SysMemForKernel_07C586A1 ();
  if (var3 == 0x00000000)
  {
    var7 = KDebugForKernel_86010FCB (0x0000000B);
    var4 = 0x00000000;
    if (!(var7 != 0x00000001))
    {
      var4 = 0x00000001;
    }
  }
  else
  {
    var4 = 0x00000001;
  }
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x0000108C
 */
void scePower_driver_114B75AB (int arg1)
{
  *((char *) 0x00007291) = arg1;
  return;
}

/**
 * Subroutine at address 0x0000109C
 */
int scePower_driver_E52B4362 (int arg1)
{
  var1 = *((unsigned char *) 0x00007291);
  var2 = 0x00000000;
  if (((((var1 ^ 0x00000001) < 0x00000001)) & (((arg1 < 0x000000DF)) ^ 0x00000001)) != 0x00000000)
  {

  label4:
    var2 = 0x802B0300;
  }
  else
  {
    if (!(((((var1 ^ 0x00000002) < 0x00000001)) & (((arg1 < 0x0000010B)) ^ 0x00000001)) == 0x00000000))
      goto label4;
  }
  return var2;
}

/**
 * Subroutine at address 0x000010EC
 */
void scePower_driver_8C6BEFD9 ()
{
  var1 = *((unsigned char *) 0x0000728F);
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  *((char *) 0x0000728D) = 0x00000000;
  if (var1 != 0x00000000)
  {
    scePower_driver_EF751B4A ();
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
 * Subroutine at address 0x00001128
 */
void scePower_driver_4E32E9B8 ()
{
  var1 = *((unsigned char *) 0x0000728E);
  return;
}

/**
 * Subroutine at address 0x00001134
 */
int scePower_driver_CE2032CD ()
{
  var1 = *((unsigned char *) 0x0000728D);
  return var1;
}

/**
 * Subroutine at address 0x00001140
 */
void scePower_driver_C463E7F2 ()
{
  var1 = *((unsigned char *) 0x00007292);
  return;
}

/**
 * Subroutine at address 0x0000114C
 */
void sub_0114C ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = InitForKernel_7233B5BC ();
  if ((((0x00000000 < (var3 ^ 0x00000100))) & ((0x00000000 < (var3 ^ 0x00000300)))) != 0x00000000)
  {
    var4 = *((short *) 0x00007298);
    var5 = *((short *) 0x0000729A);
    var6 = *((short *) 0x00007296);
    sub_03898 (var5, var6, var4);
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
 * Subroutine at address 0x000011A4
 */
void sub_011A4 ()
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[5] = s1;
  ((int *) sp)[4] = s0;
  ((int *) sp)[6] = ra;
  SysclibForKernel_10F3BB61 (0x0000729C, 0x00000000, 0x00000044);
  *((int *) 0x000072A8) = 0x00000002;
  *((int *) 0x000072D8) = 0x00000008;
  var5 = ThreadManForKernel_55C20A00 ("ScePowerSw", 0x00000201, 0x00050000, 0x00000000);
  *((int *) 0x0000729C) = var5;
  var8 = ThreadManForKernel_D6DA4BA1 ("ScePowerVmem", 0x00000001, 0x00000000, 0x00000001, 0x00000000);
  *((int *) 0x000072A0) = var8;
  var11 = ThreadManForKernel_446D8DE6 ("ScePowerMain", 0x000017F0, 0x00000004, 0x00000800, 0x00100001, 0x00000000);
  *((int *) 0x000072A4) = var11;
  ThreadManForKernel_F475845D (var11, 0x00000000, 0x00000000);
  sceSyscon_driver_D76A105E (0x00002EE0, 0x00000000);
  sceSyscon_driver_399708EB (0x00002F58, 0x00000000);
  var18 = sp;
  ((int *) sp)[0] = 0x00000010;
  SysMemForKernel_C4EEAF20 (0x00000005, var18);
  var21 = ((int *) sp)[2];
  var22 = ((int *) sp)[1];
  *((int *) 0x000072BC) = var21;
  *((int *) 0x000072B8) = var22;
  var25 = InterruptManagerForKernel_092968F4 ();
  scePower_driver_6CF50928 (0x00000000);
  var30 = sceSuspendForKernel_BDE686CD (0x00006F48);
  var31 = *((int *) 0x000072B4);
  *((int *) 0x000072B4) = (var31 + var30);
  InterruptManagerForKernel_5F10D406 (var25);
  ra = ((int *) sp)[6];
  var34 = ((int *) sp)[5];
  var35 = ((int *) sp)[4];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x000012E0
 */
void scePower_driver_70F42744 (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[1] = s1;
  var1 = arg3;
  ((int *) sp)[0] = s0;
  var2 = arg2;
  ((int *) sp)[6] = ra;
  ((int *) sp)[5] = s5;
  ((int *) sp)[4] = s4;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  if (!(arg1 != 0x00000000))
  {
    var3 = k1 << 0x0000000B;
    var4 = k1;
    k1 = var3;
    if ((var3 & arg2) < 0)
    {

    label23:
      k1 = var4;
    }
    else
    {
      if (!((var3 & arg3) >= 0))
        goto label23;
      var11 = *((int *) 0x000072A0);
      var14 = ThreadManForKernel_4E3A1105 (var11, 0x00000001, 0x00000000);
      if (!(var2 == 0x00000000))
      {
        var15 = *((int *) 0x000072B8);
        ((int *) var2)[0] = var15;
      }
      if (!(var1 == 0x00000000))
      {
        var16 = *((int *) 0x000072BC);
        ((int *) var1)[0] = var16;
      }
      var19 = InterruptManagerForKernel_092968F4 ();
      var20 = *((int *) 0x000072B8);
      if (((var20 >> 23) & 0x0000003F) == 0x00000010)
      {
        if (((0x00000035 >> ((var20 >> 29) & 0x00000007)) & 0x00000001) == 0x00000000)
        {
        }
        else
        {
          var23 = *((int *) 0x000072BC);
          SysMemForKernel_83B5226D (var20, var23, 0x0000000F);
        }
      }
      else
      {
      }
      *((int *) 0x000072C0) = 0x00000001;
      InterruptManagerForKernel_3B84732D (var19);
      k1 = var4;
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
 * Subroutine at address 0x00001400
 */
void scePower_driver_A882AEB7 (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[1] = s1;
  var1 = arg3;
  ((int *) sp)[0] = s0;
  var2 = arg2;
  ((int *) sp)[6] = ra;
  ((int *) sp)[5] = s5;
  ((int *) sp)[4] = s4;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  if (!(arg1 != 0x00000000))
  {
    var3 = k1 << 0x0000000B;
    var4 = k1;
    k1 = var3;
    if ((var3 & arg2) < 0)
    {

    label25:
      k1 = var4;
    }
    else
    {
      if (!((var3 & arg3) >= 0))
        goto label25;
      var11 = *((int *) 0x000072A0);
      var14 = ThreadManForKernel_58B1F937 (var11, 0x00000001);
      var15 = var14;
      if (var14 != 0x00000000)
      {
        var15 = !((var14 ^ 0x800201AD)) ? 0x802B0200 : var15;
      }
      else
      {
        if (!(var2 == 0x00000000))
        {
          var16 = *((int *) 0x000072B8);
          ((int *) var2)[0] = var16;
        }
        if (!(var1 == 0x00000000))
        {
          var17 = *((int *) 0x000072BC);
          ((int *) var1)[0] = var17;
        }
        var20 = InterruptManagerForKernel_092968F4 ();
        var21 = *((int *) 0x000072B8);
        if (((var21 >> 23) & 0x0000003F) == 0x00000010)
        {
          if (((0x00000035 >> ((var21 >> 29) & 0x00000007)) & 0x00000001) == 0x00000000)
          {
          }
          else
          {
            var24 = *((int *) 0x000072BC);
            SysMemForKernel_83B5226D (var21, var24, 0x0000000F);
          }
        }
        else
        {
        }
        *((int *) 0x000072C0) = 0x00000001;
        InterruptManagerForKernel_3B84732D (var20);
      }
      k1 = var4;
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
 * Subroutine at address 0x00001540
 */
void scePower_driver_5978B1C2 (int arg1)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  var1 = k1;
  ((int *) sp)[4] = ra;
  ((int *) sp)[1] = s1;
  if (!(arg1 != 0x00000000))
  {
    var2 = *((int *) 0x000072B8);
    var3 = *((int *) 0x000072BC);
    k1 = k1 << 0x0000000B;
    UtilsForKernel_34B9FA9E (var2, var3);
    var8 = InterruptManagerForKernel_092968F4 ();
    var9 = *((int *) 0x000072B8);
    if (((var9 >> 23) & 0x0000003F) == 0x00000010)
    {
      if (((0x00000035 >> ((var9 >> 29) & 0x00000007)) & 0x00000001) == 0x00000000)
      {

      label12:
        var10 = *((int *) 0x000072A0);
      }
      else
      {
        var20 = *((int *) 0x000072BC);
        SysMemForKernel_83B5226D (var9, var20, 0x00000000);
        var23 = *((int *) 0x000072A0);
      }
    }
    else
    goto label12;
    var13 = ThreadManForKernel_3F53E640 (var10, 0x00000001);
    *((int *) 0x000072C0) = 0x00000000;
    InterruptManagerForKernel_3B84732D (var8);
    k1 = var1;
  }
  ra = ((int *) sp)[4];
  var16 = ((int *) sp)[3];
  var17 = ((int *) sp)[2];
  var18 = ((int *) sp)[1];
  var19 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00001608
 */
void scePower_driver_6CF50928 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sub_01624 (arg1, 0x00000000);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00001624
 */
void sub_01624 (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[1] = s1;
  var1 = 0x80000107;
  ((int *) sp)[4] = ra;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  ((int *) sp)[0] = s0;
  if (!(arg1 != 0x00000000))
  {
    var2 = *((int *) 0x000072CC);
    var1 = 0x00000000;
    if (var2 == 0x00000000)
    {
      var9 = InterruptManagerForKernel_092968F4 ();
      var10 = *((int *) 0x000072B0);
      var11 = var9;
      if (!(var10 != 0x00000000))
      {
        var12 = *((int *) 0x000072B4);
        var13 = *((int *) 0x0000729C);
        if (var12 == 0x00000000)
        {
          ThreadManForKernel_812346E4 (var13, 0xFFFEFFFF);
        }
      }
      if (arg2 == 0x00000000)
      {
        var22 = *((int *) 0x000072B4);
        *((int *) 0x000072B4) = (var22 + 0x00000001);
        InterruptManagerForKernel_5F10D406 (var11);
        var1 = 0x00000000;
      }
      else
      {
        var14 = *((int *) 0x000072B0);
        *((int *) 0x000072B0) = (var14 + 0x00000001);
        InterruptManagerForKernel_5F10D406 (var11);
        var17 = *((int *) 0x000072AC);
        var1 = 0x00000000;
        if (!(var17 == 0x00000000))
        {
          var18 = *((int *) 0x0000729C);
          var21 = ThreadManForKernel_402FCF22 (var18, 0x00040000, 0x00000001, 0x00000000, 0x00000000);
          var1 = var21;
        }
      }
    }
  }
  ra = ((int *) sp)[4];
  var3 = ((int *) sp)[3];
  var4 = ((int *) sp)[2];
  var5 = ((int *) sp)[1];
  var6 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x0000171C
 */
void scePower_driver_3300D85A ()
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[5] = s1;
  var1 = *((int *) 0x0000729C);
  ((int *) sp)[4] = s0;
  var2 = k1;
  var3 = sp;
  ((int *) sp)[6] = ra;
  k1 = k1 << 0x0000000B;
  var6 = ThreadManForKernel_30FD48F0 (var1, 0xFFFFFFFF, 0x00000001, var3);
  var7 = var6;
  if (((var6 >> 0x0000001F) & ((0x00000000 < (var6 ^ 0x800201AF)))) != 0x00000000)
  {

  label10:
    k1 = var2;
  }
  else
  {
    var8 = ((int *) sp)[0];
    var7 = 0x00000000;
    if ((var8 & 0x000001F0) == 0x00000000)
      goto label10;
    var9 = sp;
    if ((var8 & 0x00020000) != 0x00000000)
    {

    label11:
      var14 = *((int *) 0x0000729C);
      var15 = sp;
      var18 = ThreadManForKernel_402FCF22 (var14, 0x00040000, 0x00000001, var15, 0x00000000);
      var7 = var18;
      k1 = var2;
      if (!(var18 < 0))
      {
        var7 = 0x00000000;
      }
    }
    else
    {
      var10 = *((int *) 0x0000729C);
      var13 = ThreadManForKernel_402FCF22 (var10, 0x00020000, 0x00000001, var9, 0x00000000);
      var7 = var13;
      if (var13 < 0)
        goto label10;
      goto label11;
    }
  }
  ra = ((int *) sp)[6];
  var19 = ((int *) sp)[5];
  var20 = ((int *) sp)[4];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x000017F0
 */
void sub_017F0 ()
{
  sp = sp + 0xFFFFFFC0;
  ((int *) sp)[12] = ra;
  ((int *) sp)[5] = s1;
  ((int *) sp)[4] = s0;
  ((int *) sp)[6] = s2;
  ((int *) sp)[11] = s7;
  ((int *) sp)[10] = s6;
  ((int *) sp)[9] = s5;
  ((int *) sp)[8] = s4;
  ((int *) sp)[7] = s3;
  var1 = *((int *) 0x0000729C);
  while (1) {
    var2 = sp;
    var5 = ThreadManForKernel_402FCF22 (var1, 0x800001F1, 0x00000001, var2, 0x00000000);
    var6 = ((int *) sp)[0];
    if (var6 < 0)
      break;
    if ((var6 & 0x00000001) != 0x00000000)
    {
      var55 = *((int *) 0x0000729C);
      var56 = sp;
      var57 = sp + 0x00000004;
      ((int *) sp)[1] = 0x001E8480;
      var60 = ThreadManForKernel_402FCF22 (var55, 0x800001F2, 0x00000001, var56, var57);
      var6 = ((int *) sp)[0];
      if (var6 < 0)
        break;
      var61 = *((int *) 0x000072A8);
      if (!((var61 & 0x00000001) == 0x00000000))
      {
        var62 = 0x20000000;
        if (!((var6 & 0x00000002) != 0x00000000))
        {
          var62 = 0x10000000;
        }
        sub_00BE0 (0x00000000, 0x00000000, var62);
        var6 = ((int *) sp)[0];
      }
      var65 = *((int *) 0x000072A8);
      var8 = var6 & 0x00000010;
      if (!((var65 & 0x00000002) == 0x00000000))
      {
        if ((var6 & 0x00000002) == 0x00000000)
        {
          if (var60 == 0x800201A8)
          {
            *((int *) 0x000072C4) = 0x00000001;

          label24:
            var8 = var6 & 0x00000010;
          }
          else
          {
            var8 = var6 & 0x00000010;
          }
        }
        else
        {
          *((int *) 0x000072C4) = 0x00000002;
          var8 = var6 & 0x00000010;
        }
      }
      if (var8 == 0x00000000)
      {
        if ((var6 & 0x00000020) == 0x00000000)
        {
          if ((var6 & 0x00000040) == 0x00000000)
          {
            if ((var6 & 0x00000080) == 0x00000000)
            {
              var53 = *((int *) 0x000072C4);
              var54 = *((int *) 0x0000729C);
              if (var53 == 0x00000000)
                continue;

            label36:
              var10 = sp;
              var13 = ThreadManForKernel_402FCF22 (var9, 0x80010000, 0x00000001, var10, 0x00000000);
              var14 = ((int *) sp)[0];
              if (var14 < 0)
                break;
              if ((var14 & 0x00000080) != 0x00000000)
              {
                *((int *) 0x000072C8) = 0x00000004;
              }
              var15 = *((int *) 0x0000729C);
              ThreadManForKernel_812346E4 (var15, 0xFFFBFFFF);
              var18 = *((int *) 0x0000729C);
              ThreadManForKernel_1FB15A32 (var18, 0x00020000);
              var21 = *((int *) 0x000072CC);
              var22 = *((int *) 0x0000729C);
              if (!(var21 != 0x00000000))
              {
                var23 = *((int *) 0x000072C4);
                if (var23 == 0x00000001)
                {

                label60:
                  sub_01AE8 ();
                  var38 = *((int *) 0x0000729C);
                }
                else
                {
                  var24 = *((int *) 0x000072C8);
                  if (var24 == 0x00000001)
                    goto label60;
                  var25 = *((int *) 0x000072C4);
                  if (var25 == 0x00000002)
                  {

                  label55:
                    sub_01AE8 ();
                    *((int *) 0x000072C4) = 0x00000000;
                    *((int *) 0x000072C8) = 0x00000000;
                    var41 = *((int *) 0x0000729C);
                  }
                  else
                  {
                    var26 = *((int *) 0x000072C8);
                    if (var26 == 0x00000002)
                    {
                      goto label55;
                    }
                    else
                    {
                      var27 = *((int *) 0x000072C8);
                      if (var27 == 0x00000003)
                        goto label55;
                      var28 = *((int *) 0x000072C8);
                      if (var28 == 0x00000004)
                      {
                        goto label60;
                      }
                      else
                      {
                        var29 = *((int *) 0x0000729C);
                      }
                    }
                  }
                }
              }
              ThreadManForKernel_812346E4 (var29, 0xFFFDFFFF);
              var32 = *((int *) 0x0000729C);
              ThreadManForKernel_1FB15A32 (var32, 0x00040000);
              var35 = *((int *) 0x0000729C);
              continue;
            }
            else
            {
              *((int *) 0x000072C8) = 0x00000004;
              var52 = *((int *) 0x0000729C);

            label35:
              goto label36;
            }
          }
          else
          {
            *((int *) 0x000072C8) = 0x00000003;
            var51 = *((int *) 0x0000729C);
            goto label35;
          }
        }
        else
        {
          *((int *) 0x000072C8) = 0x00000002;
          var50 = *((int *) 0x0000729C);
          goto label35;
        }
      }
      else
      {
        *((int *) 0x000072C8) = 0x00000001;
        var9 = *((int *) 0x0000729C);
        goto label35;
      }
    }
    else
    {
      var7 = *((int *) 0x0000729C);
      goto label24;
    }
  }
  ra = ((int *) sp)[12];
  var42 = ((int *) sp)[11];
  var43 = ((int *) sp)[10];
  var44 = ((int *) sp)[9];
  var45 = ((int *) sp)[8];
  var46 = ((int *) sp)[7];
  var47 = ((int *) sp)[6];
  var48 = ((int *) sp)[5];
  var49 = ((int *) sp)[4];
  sp = sp + 0x00000040;
  return;
}

/**
 * Subroutine at address 0x00001A94
 */
void sub_01A94 (int arg1)
{
  sp = sp + 0xFFFFFFE0;
  var1 = sp;
  ((int *) sp)[4] = s0;
  ((int *) sp)[5] = ra;
  var2 = arg1 & 0x0000FFFF;
  var5 = sceSyscon_driver_08234E6D (0x00000000, var1);
  var6 = sp;
  if (!(var5 < 0))
  {
    ((char *) sp)[1] = (var2 >> 0x00000008);
    ((char *) sp)[0] = var2;
    var9 = sceSyscon_driver_992C22C2 (0x00000000, var6);
  }
  ra = ((int *) sp)[5];
  var10 = ((int *) sp)[4];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00001AE8
 */
void sub_01AE8 ()
{
0x00001AE8: 0x27BDFE70 'p..'' - addiu      $sp, $sp, -400
0x00001AEC: 0xAFA40158 'X...' - sw         $a0, 344($sp)
0x00001AF0: 0x00002821 '!(..' - move       $a1, $zr
0x00001AF4: 0x03A02021 '! ..' - move       $a0, $sp
0x00001AF8: 0x24060040 '@..$' - li         $a2, 64
0x00001AFC: 0xAFBF0184 '....' - sw         $ra, 388($sp)
0x00001B00: 0xAFB50174 't...' - sw         $s5, 372($sp)
0x00001B04: 0x24150001 '...$' - li         $s5, 1
0x00001B08: 0xAFB3016C 'l...' - sw         $s3, 364($sp)
0x00001B0C: 0xAFBE0180 '....' - sw         $fp, 384($sp)
0x00001B10: 0xAFB7017C '|...' - sw         $s7, 380($sp)
0x00001B14: 0xAFB60178 'x...' - sw         $s6, 376($sp)
0x00001B18: 0xAFB40170 'p...' - sw         $s4, 368($sp)
0x00001B1C: 0xAFB20168 'h...' - sw         $s2, 360($sp)
0x00001B20: 0xAFB10164 'd...' - sw         $s1, 356($sp)
0x00001B24: 0x0C0017DF '....' - jal        0x00005F7C
0x00001B28: 0xAFB00160 '`...' - sw         $s0, 352($sp)
0x00001B2C: 0x00002821 '!(..' - move       $a1, $zr
0x00001B30: 0x24060080 '...$' - li         $a2, 128
0x00001B34: 0x27A40080 '...'' - addiu      $a0, $sp, 128
0x00001B38: 0xAFA00040 '@...' - sw         $zr, 64($sp)
0x00001B3C: 0xAFA00044 'D...' - sw         $zr, 68($sp)
0x00001B40: 0xAFA00048 'H...' - sw         $zr, 72($sp)
0x00001B44: 0xAFA0004C 'L...' - sw         $zr, 76($sp)
0x00001B48: 0xAFA00050 'P...' - sw         $zr, 80($sp)
0x00001B4C: 0xAFA00054 'T...' - sw         $zr, 84($sp)
0x00001B50: 0xAFA00058 'X...' - sw         $zr, 88($sp)
0x00001B54: 0xAFA0005C '\...' - sw         $zr, 92($sp)
0x00001B58: 0xAFA00060 '`...' - sw         $zr, 96($sp)
0x00001B5C: 0xAFA00064 'd...' - sw         $zr, 100($sp)
0x00001B60: 0xAFA00068 'h...' - sw         $zr, 104($sp)
0x00001B64: 0xAFA0006C 'l...' - sw         $zr, 108($sp)
0x00001B68: 0xAFA00070 'p...' - sw         $zr, 112($sp)
0x00001B6C: 0x0C0017DF '....' - jal        0x00005F7C
0x00001B70: 0xAFA00074 't...' - sw         $zr, 116($sp)
0x00001B74: 0x3C0E0606 '...<' - lui        $t6, 0x0606
0x00001B78: 0x35CA0110 '...5' - ori        $t2, $t6, 0x0110
0x00001B7C: 0x240D0040 '@..$' - li         $t5, 64
0x00001B80: 0x240C0038 '8..$' - li         $t4, 56
0x00001B84: 0x240B0080 '...$' - li         $t3, 128
0x00001B88: 0xAFAD0000 '....' - sw         $t5, 0($sp)
0x00001B8C: 0xAFAC0040 '@...' - sw         $t4, 64($sp)
0x00001B90: 0xAFAB0080 '....' - sw         $t3, 128($sp)
0x00001B94: 0x0C0017DD '....' - jal        0x00005F74
0x00001B98: 0xAFAA0084 '....' - sw         $t2, 132($sp)
0x00001B9C: 0x27A400C8 '...'' - addiu      $a0, $sp, 200
0x00001BA0: 0x0C0017BF '....' - jal        0x00005EFC
0x00001BA4: 0xAFA200B4 '....' - sw         $v0, 180($sp)
0x00001BA8: 0x3C090000 '...<' - lui        $t1, 0x0000
0x00001BAC: 0x2528729C '.r(%' - addiu      $t0, $t1, 29340
0x00001BB0: 0x8D07003C '<...' - lw         $a3, 60($t0)
0x00001BB4: 0x27A50130 '0..'' - addiu      $a1, $sp, 304
0x00001BB8: 0x27A60080 '...'' - addiu      $a2, $sp, 128
0x00001BBC: 0xAFA50010 '....' - sw         $a1, 16($sp)
0x00001BC0: 0xAFA60014 '....' - sw         $a2, 20($sp)
0x00001BC4: 0xAFA200C4 '....' - sw         $v0, 196($sp)
0x00001BC8: 0x0C000450 'P...' - jal        0x00001140
0x00001BCC: 0xAFA70130 '0...' - sw         $a3, 304($sp)
0x00001BD0: 0x00409821 '!.@.' - move       $s3, $v0
0x00001BD4: 0x8FA40158 'X...' - lw         $a0, 344($sp)
0x00001BD8: 0x24030003 '...$' - li         $v1, 3
0x00001BDC: 0x3085000F '...0' - andi       $a1, $a0, 0x000F
0x00001BE0: 0x28A60004 '...(' - slti       $a2, $a1, 4
0x00001BE4: 0x10C002FD '....' - beqz       $a2, 0x000027DC
0x00001BE8: 0x0062980A '..b.' - movz       $s3, $v1, $v0
0x00001BEC: 0x28AF0002 '...(' - slti       $t7, $a1, 2
0x00001BF0: 0x15E002F5 '....' - bnez       $t7, 0x000027C8
0x00001BF4: 0x00000000 '....' - nop
0x00001BF8: 0xAFA00004 '....' - sw         $zr, 4($sp)
0x00001BFC: 0x2415000F '...$' - li         $s5, 15
0x00001C00: 0x3C110000 '...<' - lui        $s1, 0x0000
0x00001C04: 0x0C0017C1 '....' - jal        0x00005F04
0x00001C08: 0x26306E54 'Tn0&' - addiu      $s0, $s1, 28244
0x00001C0C: 0x3404FF00 '...4' - li         $a0, 0xFF00
0x00001C10: 0x24050100 '...$' - li         $a1, 256
0x00001C14: 0x02003021 '!0..' - move       $a2, $s0
0x00001C18: 0x03A03821 '!8..' - move       $a3, $sp
0x00001C1C: 0x27A80134 '4..'' - addiu      $t0, $sp, 308
0x00001C20: 0x24090001 '...$' - li         $t1, 1
0x00001C24: 0x27AA0138 '8..'' - addiu      $t2, $sp, 312
0x00001C28: 0x0040A021 '!.@.' - move       $s4, $v0
0x00001C2C: 0xAFA00138 '8...' - sw         $zr, 312($sp)
0x00001C30: 0x0C001847 'G...' - jal        0x0000611C
0x00001C34: 0xAFA00134 '4...' - sw         $zr, 308($sp)
0x00001C38: 0x044002D7 '..@.' - bltz       $v0, 0x00002798
0x00001C3C: 0x00408821 '!.@.' - move       $s1, $v0
0x00001C40: 0x02003021 '!0..' - move       $a2, $s0
0x00001C44: 0x24050102 '...$' - li         $a1, 258
0x00001C48: 0x03A03821 '!8..' - move       $a3, $sp
0x00001C4C: 0x00004021 '!@..' - move       $t0, $zr
0x00001C50: 0x00004821 '!H..' - move       $t1, $zr
0x00001C54: 0x00005021 '!P..' - move       $t2, $zr
0x00001C58: 0x0C001847 'G...' - jal        0x0000611C
0x00001C5C: 0x3404FF00 '...4' - li         $a0, 0xFF00
0x00001C60: 0x3C100000 '...<' - lui        $s0, 0x0000
0x00001C64: 0x0C0017C5 '....' - jal        0x00005F14
0x00001C68: 0x02802021 '! ..' - move       $a0, $s4
0x00001C6C: 0x3404FF00 '...4' - li         $a0, 0xFF00
0x00001C70: 0x24050210 '...$' - li         $a1, 528
0x00001C74: 0x26066E5C '\n.&' - addiu      $a2, $s0, 28252
0x00001C78: 0x03A03821 '!8..' - move       $a3, $sp
0x00001C7C: 0x00004021 '!@..' - move       $t0, $zr
0x00001C80: 0x00004821 '!H..' - move       $t1, $zr
0x00001C84: 0x0C001847 'G...' - jal        0x0000611C
0x00001C88: 0x00005021 '!P..' - move       $t2, $zr
0x00001C8C: 0x8FB40004 '....' - lw         $s4, 4($sp)
0x00001C90: 0x24120001 '...$' - li         $s2, 1
0x00001C94: 0x00002021 '! ..' - move       $a0, $zr
0x00001C98: 0x12920003 '....' - beq        $s4, $s2, 0x00001CA8
0x00001C9C: 0x3C050008 '...<' - lui        $a1, 0x0008
0x00001CA0: 0x00002021 '! ..' - move       $a0, $zr
0x00001CA4: 0x3C050001 '...<' - lui        $a1, 0x0001
0x00001CA8: 0x0C0002F8 '....' - jal        0x00000BE0
0x00001CAC: 0x00003021 '!0..' - move       $a2, $zr
0x00001CB0: 0x3C180000 '...<' - lui        $t8, 0x0000
0x00001CB4: 0x2716729C '.r.'' - addiu      $s6, $t8, 29340
0x00001CB8: 0x24170001 '...$' - li         $s7, 1
0x00001CBC: 0xAED70010 '....' - sw         $s7, 16($s6)
0x00001CC0: 0x2411000F '...$' - li         $s1, 15
0x00001CC4: 0x26250200 '..%&' - addiu      $a1, $s1, 512
0x00001CC8: 0x3404FF00 '...4' - li         $a0, 0xFF00
0x00001CCC: 0x2631FFFF '..1&' - addiu      $s1, $s1, -1
0x00001CD0: 0x26066E5C '\n.&' - addiu      $a2, $s0, 28252
0x00001CD4: 0x03A03821 '!8..' - move       $a3, $sp
0x00001CD8: 0x00004021 '!@..' - move       $t0, $zr
0x00001CDC: 0x00004821 '!H..' - move       $t1, $zr
0x00001CE0: 0x0C001847 'G...' - jal        0x0000611C
0x00001CE4: 0x00005021 '!P..' - move       $t2, $zr
0x00001CE8: 0x0621FFF7 '..!.' - bgez       $s1, 0x00001CC8
0x00001CEC: 0x26250200 '..%&' - addiu      $a1, $s1, 512
0x00001CF0: 0x24190001 '...$' - li         $t9, 1
0x00001CF4: 0x527902A4 '..yR' - beql       $s3, $t9, 0x00002788
0x00001CF8: 0x24040002 '...$' - li         $a0, 2
0x00001CFC: 0x0C001749 'I...' - jal        0x00005D24
0x00001D00: 0x3C1E51EB '.Q.<' - lui        $fp, 0x51EB
0x00001D04: 0x3046FFFF '..F0' - andi       $a2, $v0, 0xFFFF
0x00001D08: 0x0C0006A5 '....' - jal        0x00001A94
0x00001D0C: 0x00C02021 '! ..' - move       $a0, $a2
0x00001D10: 0x0C001895 '....' - jal        0x00006254
0x00001D14: 0x27A4013C '<..'' - addiu      $a0, $sp, 316
0x00001D18: 0x3C030000 '...<' - lui        $v1, 0x0000
0x00001D1C: 0x0C0017C1 '....' - jal        0x00005F04
0x00001D20: 0x24716E64 'dnq$' - addiu      $s1, $v1, 28260
0x00001D24: 0x3404FF00 '...4' - li         $a0, 0xFF00
0x00001D28: 0x24050400 '...$' - li         $a1, 1024
0x00001D2C: 0x02203021 '!0 .' - move       $a2, $s1
0x00001D30: 0x03A03821 '!8..' - move       $a3, $sp
0x00001D34: 0x00004021 '!@..' - move       $t0, $zr
0x00001D38: 0x00004821 '!H..' - move       $t1, $zr
0x00001D3C: 0x00005021 '!P..' - move       $t2, $zr
0x00001D40: 0x0C001847 'G...' - jal        0x0000611C
0x00001D44: 0x0040A021 '!.@.' - move       $s4, $v0
0x00001D48: 0xAFA0015C '\...' - sw         $zr, 348($sp)
0x00001D4C: 0x37D6851F '...7' - ori        $s6, $fp, 0x851F
0x00001D50: 0x0220B821 '!. .' - move       $s7, $s1
0x00001D54: 0x00009021 '!...' - move       $s2, $zr
0x00001D58: 0x00008021 '!...' - move       $s0, $zr
0x00001D5C: 0x241E01F4 '...$' - li         $fp, 500
0x00001D60: 0x02802021 '! ..' - move       $a0, $s4
0x00001D64: 0xAFA00144 'D...' - sw         $zr, 324($sp)
0x00001D68: 0x0C0017C5 '....' - jal        0x00005F14
0x00001D6C: 0xAFA00140 '@...' - sw         $zr, 320($sp)
0x00001D70: 0x0C00180B '....' - jal        0x0000602C
0x00001D74: 0x24042710 '.'.$' - li         $a0, 10000
0x00001D78: 0x06000023 '#...' - bltz       $s0, 0x00001E08
0x00001D7C: 0x24020003 '...$' - li         $v0, 3
0x00001D80: 0x0C00044A 'J...' - jal        0x00001128
0x00001D84: 0x26100001 '...&' - addiu      $s0, $s0, 1
0x00001D88: 0x00408821 '!.@.' - move       $s1, $v0
0x00001D8C: 0x1040000A '..@.' - beqz       $v0, 0x00001DB8
0x00001D90: 0x00101FC3 '....' - sra        $v1, $s0, 31
0x00001D94: 0x02160018 '....' - mult       $s0, $s6
0x00001D98: 0x00004010 '.@..' - mfhi       $t0
0x00001D9C: 0x00083943 'C9..' - sra        $a3, $t0, 5
0x00001DA0: 0x00E32823 '#(..' - subu       $a1, $a3, $v1
0x00001DA4: 0x0045202A '* E.' - slt        $a0, $v0, $a1
0x00001DA8: 0x1480000B '....' - bnez       $a0, 0x00001DD8
0x00001DAC: 0x240D0003 '...$' - li         $t5, 3
0x00001DB0: 0x14400015 '..@.' - bnez       $v0, 0x00001E08
0x00001DB4: 0x24020003 '...$' - li         $v0, 3
0x00001DB8: 0x02160018 '....' - mult       $s0, $s6
0x00001DBC: 0x00006010 '.`..' - mfhi       $t4
0x00001DC0: 0x000C5943 'CY..' - sra        $t3, $t4, 5
0x00001DC4: 0x01635023 '#Pc.' - subu       $t2, $t3, $v1
0x00001DC8: 0x29490015 '..I)' - slti       $t1, $t2, 21
0x00001DCC: 0x1520000E '.. .' - bnez       $t1, 0x00001E08
0x00001DD0: 0x24020003 '...$' - li         $v0, 3
0x00001DD4: 0x240D0003 '...$' - li         $t5, 3
0x00001DD8: 0x126D0267 'g.m.' - beq        $s3, $t5, 0x00002778
0x00001DDC: 0x24040002 '...$' - li         $a0, 2
0x00001DE0: 0x16200261 'a. .' - bnez       $s1, 0x00002768
0x00001DE4: 0x00000000 '....' - nop
0x00001DE8: 0x0C001889 '....' - jal        0x00006224
0x00001DEC: 0x24040001 '...$' - li         $a0, 1
0x00001DF0: 0x0C001821 '!...' - jal        0x00006084
0x00001DF4: 0x00002021 '! ..' - move       $a0, $zr
0x00001DF8: 0x0C001891 '....' - jal        0x00006244
0x00001DFC: 0x24130002 '...$' - li         $s3, 2
0x00001E00: 0x2410FFFF '...$' - li         $s0, -1
0x00001E04: 0x24020003 '...$' - li         $v0, 3
0x00001E08: 0x5262024A 'J.bR' - beql       $s3, $v0, 0x00002734
0x00001E0C: 0x0215001A '....' - div        $s0, $s5
0x00001E10: 0x3404FF00 '...4' - li         $a0, 0xFF00
0x00001E14: 0x24050401 '...$' - li         $a1, 1025
0x00001E18: 0x02E03021 '!0..' - move       $a2, $s7
0x00001E1C: 0x03A03821 '!8..' - move       $a3, $sp
0x00001E20: 0x00004021 '!@..' - move       $t0, $zr
0x00001E24: 0x00004821 '!H..' - move       $t1, $zr
0x00001E28: 0x0C001847 'G...' - jal        0x0000611C
0x00001E2C: 0x00005021 '!P..' - move       $t2, $zr
0x00001E30: 0x0C0017C1 '....' - jal        0x00005F04
0x00001E34: 0x00000000 '....' - nop
0x00001E38: 0x3404FF00 '...4' - li         $a0, 0xFF00
0x00001E3C: 0x24050402 '...$' - li         $a1, 1026
0x00001E40: 0x02E03021 '!0..' - move       $a2, $s7
0x00001E44: 0x03A03821 '!8..' - move       $a3, $sp
0x00001E48: 0x27A80140 '@..'' - addiu      $t0, $sp, 320
0x00001E4C: 0x24090001 '...$' - li         $t1, 1
0x00001E50: 0x27AA0144 'D..'' - addiu      $t2, $sp, 324
0x00001E54: 0x0C001847 'G...' - jal        0x0000611C
0x00001E58: 0x0040A021 '!.@.' - move       $s4, $v0
0x00001E5C: 0x04400228 '(.@.' - bltz       $v0, 0x00002700
0x00001E60: 0x00408821 '!.@.' - move       $s1, $v0
0x00001E64: 0x3C060000 '...<' - lui        $a2, 0x0000
0x00001E68: 0x24C3729C '.r.$' - addiu      $v1, $a2, 29340
0x00001E6C: 0x8C790018 '..y.' - lw         $t9, 24($v1)
0x00001E70: 0x1320000A '.. .' - beqz       $t9, 0x00001E9C
0x00001E74: 0x00000000 '....' - nop
0x00001E78: 0x26520001 '..R&' - addiu      $s2, $s2, 1
0x00001E7C: 0x565EFFB9 '..^V' - bnel       $s2, $fp, 0x00001D64
0x00001E80: 0x02802021 '! ..' - move       $a0, $s4
0x00001E84: 0x3C120000 '...<' - lui        $s2, 0x0000
0x00001E88: 0x26446E6C 'lnD&' - addiu      $a0, $s2, 28268
0x00001E8C: 0x0C0017CD '....' - jal        0x00005F34
0x00001E90: 0x00009021 '!...' - move       $s2, $zr
0x00001E94: 0x08000759 'Y...' - j          0x00001D64
0x00001E98: 0x02802021 '! ..' - move       $a0, $s4
0x00001E9C: 0x8C640024 '$.d.' - lw         $a0, 36($v1)
0x00001EA0: 0x50800007 '...P' - beqzl      $a0, 0x00001EC0
0x00001EA4: 0x3C040009 '...<' - lui        $a0, 0x0009
0x00001EA8: 0x26520001 '..R&' - addiu      $s2, $s2, 1
0x00001EAC: 0x565EFFAD '..^V' - bnel       $s2, $fp, 0x00001D64
0x00001EB0: 0x02802021 '! ..' - move       $a0, $s4
0x00001EB4: 0x3C110000 '...<' - lui        $s1, 0x0000
0x00001EB8: 0x080007A3 '....' - j          0x00001E8C
0x00001EBC: 0x26246E80 '.n$&' - addiu      $a0, $s1, 28288
0x00001EC0: 0x0C000331 '1...' - jal        0x00000CC4
0x00001EC4: 0x27A50148 'H..'' - addiu      $a1, $sp, 328
0x00001EC8: 0x10400005 '..@.' - beqz       $v0, 0x00001EE0
0x00001ECC: 0x00000000 '....' - nop
0x00001ED0: 0x26520001 '..R&' - addiu      $s2, $s2, 1
0x00001ED4: 0x125E0204 '..^.' - beq        $s2, $fp, 0x000026E8
0x00001ED8: 0x8FA50148 'H...' - lw         $a1, 328($sp)
0x00001EDC: 0x2411FFFF '...$' - li         $s1, -1
0x00001EE0: 0x0620FFA0 '.. .' - bltz       $s1, 0x00001D64
0x00001EE4: 0x02802021 '! ..' - move       $a0, $s4
0x00001EE8: 0x0C00182F '/...' - jal        0x000060BC
0x00001EEC: 0x3C170000 '...<' - lui        $s7, 0x0000
0x00001EF0: 0x0C001835 '5...' - jal        0x000060D4
0x00001EF4: 0x0040A821 '!.@.' - move       $s5, $v0
0x00001EF8: 0x0040B021 '!.@.' - move       $s6, $v0
0x00001EFC: 0x0C001801 '....' - jal        0x00006004
0x00001F00: 0x24100003 '...$' - li         $s0, 3
0x00001F04: 0x26E66E98 '.n.&' - addiu      $a2, $s7, 28312
0x00001F08: 0x3404FF00 '...4' - li         $a0, 0xFF00
0x00001F0C: 0x24051000 '...$' - li         $a1, 4096
0x00001F10: 0x03A03821 '!8..' - move       $a3, $sp
0x00001F14: 0x00004021 '!@..' - move       $t0, $zr
0x00001F18: 0x00004821 '!H..' - move       $t1, $zr
0x00001F1C: 0xAFA200A0 '....' - sw         $v0, 160($sp)
0x00001F20: 0xAFA300A4 '....' - sw         $v1, 164($sp)
0x00001F24: 0xAFA20008 '....' - sw         $v0, 8($sp)
0x00001F28: 0xAFA3000C '....' - sw         $v1, 12($sp)
0x00001F2C: 0x0C001847 'G...' - jal        0x0000611C
0x00001F30: 0x00005021 '!P..' - move       $t2, $zr
0x00001F34: 0x127001E5 '..p.' - beq        $s3, $s0, 0x000026CC
0x00001F38: 0x00000000 '....' - nop
0x00001F3C: 0x00002021 '! ..' - move       $a0, $zr
0x00001F40: 0x00002821 '!(..' - move       $a1, $zr
0x00001F44: 0x0C000500 '....' - jal        0x00001400
0x00001F48: 0x00003021 '!0..' - move       $a2, $zr
0x00001F4C: 0x044001DD '..@.' - bltz       $v0, 0x000026C4
0x00001F50: 0x00000000 '....' - nop
0x00001F54: 0x0C000A6E 'n...' - jal        0x000029B8
0x00001F58: 0x2411000F '...$' - li         $s1, 15
0x00001F5C: 0x3C170000 '...<' - lui        $s7, 0x0000
0x00001F60: 0x26254000 '.@%&' - addiu      $a1, $s1, 16384
0x00001F64: 0x3404FF00 '...4' - li         $a0, 0xFF00
0x00001F68: 0x2631FFFF '..1&' - addiu      $s1, $s1, -1
0x00001F6C: 0x26E66EA0 '.n.&' - addiu      $a2, $s7, 28320
0x00001F70: 0x03A03821 '!8..' - move       $a3, $sp
0x00001F74: 0x00004021 '!@..' - move       $t0, $zr
0x00001F78: 0x00004821 '!H..' - move       $t1, $zr
0x00001F7C: 0x0C001847 'G...' - jal        0x0000611C
0x00001F80: 0x00005021 '!P..' - move       $t2, $zr
0x00001F84: 0x0621FFF7 '..!.' - bgez       $s1, 0x00001F64
0x00001F88: 0x26254000 '.@%&' - addiu      $a1, $s1, 16384
0x00001F8C: 0x0C00181B '....' - jal        0x0000606C
0x00001F90: 0x27B10100 '...'' - addiu      $s1, $sp, 256
0x00001F94: 0x27B20110 '...'' - addiu      $s2, $sp, 272
0x00001F98: 0x02202821 '!( .' - move       $a1, $s1
0x00001F9C: 0x24040010 '...$' - li         $a0, 16
0x00001FA0: 0x0C001893 '....' - jal        0x0000624C
0x00001FA4: 0x24060008 '...$' - li         $a2, 8
0x00001FA8: 0x02202021 '!  .' - move       $a0, $s1
0x00001FAC: 0x02403021 '!0@.' - move       $a2, $s2
0x00001FB0: 0x24050008 '...$' - li         $a1, 8
0x00001FB4: 0x0C00181D '....' - jal        0x00006074
0x00001FB8: 0xA3A00105 '....' - sb         $zr, 261($sp)
0x00001FBC: 0x0C0018A3 '....' - jal        0x0000628C
0x00001FC0: 0x00000000 '....' - nop
0x00001FC4: 0x8FBE0110 '....' - lw         $fp, 272($sp)
0x00001FC8: 0x8FB30114 '....' - lw         $s3, 276($sp)
0x00001FCC: 0x02402021 '! @.' - move       $a0, $s2
0x00001FD0: 0x03C28026 '&...' - xor        $s0, $fp, $v0
0x00001FD4: 0x02638826 '&.c.' - xor        $s1, $s3, $v1
0x00001FD8: 0x02403021 '!0@.' - move       $a2, $s2
0x00001FDC: 0x24050014 '...$' - li         $a1, 20
0x00001FE0: 0xAFB00110 '....' - sw         $s0, 272($sp)
0x00001FE4: 0x3C130000 '...<' - lui        $s3, 0x0000
0x00001FE8: 0x26707300 '.sp&' - addiu      $s0, $s3, 29440
0x00001FEC: 0x0C00181D '....' - jal        0x00006074
0x00001FF0: 0xAFB10114 '....' - sw         $s1, 276($sp)
0x00001FF4: 0x27A40080 '...'' - addiu      $a0, $sp, 128
0x00001FF8: 0x8FB20110 '....' - lw         $s2, 272($sp)
0x00001FFC: 0x8FA20114 '....' - lw         $v0, 276($sp)
0x00002000: 0x8FA60118 '....' - lw         $a2, 280($sp)
0x00002004: 0x8FB8011C '....' - lw         $t8, 284($sp)
0x00002008: 0x0242C826 '&.B.' - xor        $t9, $s2, $v0
0x0000200C: 0x8FAE0120 ' ...' - lw         $t6, 288($sp)
0x00002010: 0x03267826 '&x&.' - xor        $t7, $t9, $a2
0x00002014: 0x01F86826 '&h..' - xor        $t5, $t7, $t8
0x00002018: 0x348B0001 '...4' - ori        $t3, $a0, 0x0001
0x0000201C: 0x01AE6026 '&`..' - xor        $t4, $t5, $t6
0x00002020: 0x3C0A0000 '...<' - lui        $t2, 0x0000
0x00002024: 0x016C4026 '&@l.' - xor        $t0, $t3, $t4
0x00002028: 0x27A5014C 'L..'' - addiu      $a1, $sp, 332
0x0000202C: 0x24060004 '...$' - li         $a2, 4
0x00002030: 0x2549280C '.(I%' - addiu      $t1, $t2, 10252
0x00002034: 0x2404000C '...$' - li         $a0, 12
0x00002038: 0xAFA900B0 '....' - sw         $t1, 176($sp)
0x0000203C: 0x321E0003 '...2' - andi       $fp, $s0, 0x0003
0x00002040: 0x0C001879 'y...' - jal        0x000061E4
0x00002044: 0xAFA8014C 'L...' - sw         $t0, 332($sp)
0x00002048: 0x0C00189D '....' - jal        0x00006274
0x0000204C: 0x00000000 '....' - nop
0x00002050: 0x0C001823 '#...' - jal        0x0000608C
0x00002054: 0xAE025000 '.P..' - sw         $v0, 20480($s0)
0x00002058: 0xAE025004 '.P..' - sw         $v0, 20484($s0)
0x0000205C: 0x8E075000 '.P..' - lw         $a3, 20480($s0)
0x00002060: 0xAFA200AC '....' - sw         $v0, 172($sp)
0x00002064: 0x0C001024 '$...' - jal        0x00004090
0x00002068: 0xAFA700A8 '....' - sw         $a3, 168($sp)
0x0000206C: 0x3C05A001 '...<' - lui        $a1, 0xA001
0x00002070: 0x3C06A001 '...<' - lui        $a2, 0xA001
0x00002074: 0x13C00186 '....' - beqz       $fp, 0x00002690
0x00002078: 0x34A74000 '.@.4' - ori        $a3, $a1, 0x4000
0x0000207C: 0x00E01021 '!...' - move       $v0, $a3
0x00002080: 0x88C30003 '....' - lwl        $v1, 3($a2)
0x00002084: 0x98C30000 '....' - lwr        $v1, 0($a2)
0x00002088: 0x88C40007 '....' - lwl        $a0, 7($a2)
0x0000208C: 0x98C40004 '....' - lwr        $a0, 4($a2)
0x00002090: 0x88C5000B '....' - lwl        $a1, 11($a2)
0x00002094: 0x98C50008 '....' - lwr        $a1, 8($a2)
0x00002098: 0x88C7000F '....' - lwl        $a3, 15($a2)
0x0000209C: 0x98C7000C '....' - lwr        $a3, 12($a2)
0x000020A0: 0xAA030003 '....' - swl        $v1, 3($s0)
0x000020A4: 0xBA030000 '....' - swr        $v1, 0($s0)
0x000020A8: 0xAA040007 '....' - swl        $a0, 7($s0)
0x000020AC: 0xBA040004 '....' - swr        $a0, 4($s0)
0x000020B0: 0xAA05000B '....' - swl        $a1, 11($s0)
0x000020B4: 0xBA050008 '....' - swr        $a1, 8($s0)
0x000020B8: 0xAA07000F '....' - swl        $a3, 15($s0)
0x000020BC: 0xBA07000C '....' - swr        $a3, 12($s0)
0x000020C0: 0x24C60010 '...$' - addiu      $a2, $a2, 16
0x000020C4: 0x14C2FFEE '....' - bne        $a2, $v0, 0x00002080
0x000020C8: 0x26100010 '...&' - addiu      $s0, $s0, 16
0x000020CC: 0x3C0C0001 '...<' - lui        $t4, 0x0001
0x000020D0: 0x2587B300 '...%' - addiu      $a3, $t4, -19712
0x000020D4: 0x3C0BBFC0 '...<' - lui        $t3, 0xBFC0
0x000020D8: 0x30EA0003 '...0' - andi       $t2, $a3, 0x0003
0x000020DC: 0x3C06BFC0 '...<' - lui        $a2, 0xBFC0
0x000020E0: 0x1140015E '^.@.' - beqz       $t2, 0x0000265C
0x000020E4: 0x35681000 '..h5' - ori        $t0, $t3, 0x1000
0x000020E8: 0x01001021 '!...' - move       $v0, $t0
0x000020EC: 0x88C80003 '....' - lwl        $t0, 3($a2)
0x000020F0: 0x98C80000 '....' - lwr        $t0, 0($a2)
0x000020F4: 0x88C30007 '....' - lwl        $v1, 7($a2)
0x000020F8: 0x98C30004 '....' - lwr        $v1, 4($a2)
0x000020FC: 0x88C4000B '....' - lwl        $a0, 11($a2)
0x00002100: 0x98C40008 '....' - lwr        $a0, 8($a2)
0x00002104: 0x88C5000F '....' - lwl        $a1, 15($a2)
0x00002108: 0x98C5000C '....' - lwr        $a1, 12($a2)
0x0000210C: 0xA8E80003 '....' - swl        $t0, 3($a3)
0x00002110: 0xB8E80000 '....' - swr        $t0, 0($a3)
0x00002114: 0xA8E30007 '....' - swl        $v1, 7($a3)
0x00002118: 0xB8E30004 '....' - swr        $v1, 4($a3)
0x0000211C: 0xA8E4000B '....' - swl        $a0, 11($a3)
0x00002120: 0xB8E40008 '....' - swr        $a0, 8($a3)
0x00002124: 0xA8E5000F '....' - swl        $a1, 15($a3)
0x00002128: 0xB8E5000C '....' - swr        $a1, 12($a3)
0x0000212C: 0x24C60010 '...$' - addiu      $a2, $a2, 16
0x00002130: 0x14C2FFEE '....' - bne        $a2, $v0, 0x000020EC
0x00002134: 0x24E70010 '...$' - addiu      $a3, $a3, 16
0x00002138: 0x3C100001 '...<' - lui        $s0, 0x0001
0x0000213C: 0x2612B500 '...&' - addiu      $s2, $s0, -19200
0x00002140: 0xAE00B500 '....' - sw         $zr, -19200($s0)
0x00002144: 0x00002021 '! ..' - move       $a0, $zr
0x00002148: 0xAE400004 '..@.' - sw         $zr, 4($s2)
0x0000214C: 0xAE400008 '..@.' - sw         $zr, 8($s2)
0x00002150: 0xAE40000C '..@.' - sw         $zr, 12($s2)
0x00002154: 0xAE400010 '..@.' - sw         $zr, 16($s2)
0x00002158: 0xAE400014 '..@.' - sw         $zr, 20($s2)
0x0000215C: 0xAE400018 '..@.' - sw         $zr, 24($s2)
0x00002160: 0x0C001841 'A...' - jal        0x00006104
0x00002164: 0xAE40001C '..@.' - sw         $zr, 28($s2)
0x00002168: 0x8FA60158 'X...' - lw         $a2, 344($sp)
0x0000216C: 0x3C190000 '...<' - lui        $t9, 0x0000
0x00002170: 0x2723729C '.r#'' - addiu      $v1, $t9, 29340
0x00002174: 0x30C40F00 '...0' - andi       $a0, $a2, 0x0F00
0x00002178: 0x24070200 '...$' - li         $a3, 512
0x0000217C: 0xAC600010 '..`.' - sw         $zr, 16($v1)
0x00002180: 0x10870129 ')...' - beq        $a0, $a3, 0x00002628
0x00002184: 0x289E0201 '...(' - slti       $fp, $a0, 513
0x00002188: 0x53C000D2 '...S' - beqzl      $fp, 0x000024D4
0x0000218C: 0x24110300 '...$' - li         $s1, 768
0x00002190: 0x24120100 '...$' - li         $s2, 256
0x00002194: 0x109200CB '....' - beq        $a0, $s2, 0x000024C4
0x00002198: 0x00000000 '....' - nop
0x0000219C: 0x0C00183D '=...' - jal        0x000060F4
0x000021A0: 0x00002021 '! ..' - move       $a0, $zr
0x000021A4: 0x26667300 '.sf&' - addiu      $a2, $s3, 29440
0x000021A8: 0x30D80003 '...0' - andi       $t8, $a2, 0x0003
0x000021AC: 0x3C07A001 '...<' - lui        $a3, 0xA001
0x000021B0: 0x130000B7 '....' - beqz       $t8, 0x00002490
0x000021B4: 0x24C84000 '.@.$' - addiu      $t0, $a2, 16384
0x000021B8: 0x01001021 '!...' - move       $v0, $t0
0x000021BC: 0x88C30003 '....' - lwl        $v1, 3($a2)
0x000021C0: 0x98C30000 '....' - lwr        $v1, 0($a2)
0x000021C4: 0x88C40007 '....' - lwl        $a0, 7($a2)
0x000021C8: 0x98C40004 '....' - lwr        $a0, 4($a2)
0x000021CC: 0x88C5000B '....' - lwl        $a1, 11($a2)
0x000021D0: 0x98C50008 '....' - lwr        $a1, 8($a2)
0x000021D4: 0x88C8000F '....' - lwl        $t0, 15($a2)
0x000021D8: 0x98C8000C '....' - lwr        $t0, 12($a2)
0x000021DC: 0xA8E30003 '....' - swl        $v1, 3($a3)
0x000021E0: 0xB8E30000 '....' - swr        $v1, 0($a3)
0x000021E4: 0xA8E40007 '....' - swl        $a0, 7($a3)
0x000021E8: 0xB8E40004 '....' - swr        $a0, 4($a3)
0x000021EC: 0xA8E5000B '....' - swl        $a1, 11($a3)
0x000021F0: 0xB8E50008 '....' - swr        $a1, 8($a3)
0x000021F4: 0xA8E8000F '....' - swl        $t0, 15($a3)
0x000021F8: 0xB8E8000C '....' - swr        $t0, 12($a3)
0x000021FC: 0x24C60010 '...$' - addiu      $a2, $a2, 16
0x00002200: 0x14C2FFEE '....' - bne        $a2, $v0, 0x000021BC
0x00002204: 0x24E70010 '...$' - addiu      $a3, $a3, 16
0x00002208: 0x267E7300 '.s~&' - addiu      $fp, $s3, 29440
0x0000220C: 0x0C001039 '9...' - jal        0x000040E4
0x00002210: 0x00002021 '! ..' - move       $a0, $zr
0x00002214: 0x8FC45004 '.P..' - lw         $a0, 20484($fp)
0x00002218: 0x00008821 '!...' - move       $s1, $zr
0x0000221C: 0x0C001829 ')...' - jal        0x000060A4
0x00002220: 0x27B30040 '@..'' - addiu      $s3, $sp, 64
0x00002224: 0x8FC95024 '$P..' - lw         $t1, 20516($fp)
0x00002228: 0x8FA4013C '<...' - lw         $a0, 316($sp)
0x0000222C: 0x3C0A0007 '...<' - lui        $t2, 0x0007
0x00002230: 0x3547A120 ' .G5' - ori        $a3, $t2, 0xA120
0x00002234: 0x01242823 '#($.' - subu       $a1, $t1, $a0
0x00002238: 0x00A70019 '....' - multu      $a1, $a3
0x0000223C: 0x8FA80008 '....' - lw         $t0, 8($sp)
0x00002240: 0x8FA9000C '....' - lw         $t1, 12($sp)
0x00002244: 0x27C25008 '.P.'' - addiu      $v0, $fp, 20488
0x00002248: 0xAFA20044 'D...' - sw         $v0, 68($sp)
0x0000224C: 0x3C100001 '...<' - lui        $s0, 0x0001
0x00002250: 0x00003810 '.8..' - mfhi       $a3
0x00002254: 0x00003012 '.0..' - mflo       $a2
0x00002258: 0xAFA80048 'H...' - sw         $t0, 72($sp)
0x0000225C: 0xAFA9004C 'L...' - sw         $t1, 76($sp)
0x00002260: 0xAFA60050 'P...' - sw         $a2, 80($sp)
0x00002264: 0xAFA70054 'T...' - sw         $a3, 84($sp)
0x00002268: 0x02302821 '!(0.' - addu       $a1, $s1, $s0
0x0000226C: 0x3C0400FF '...<' - lui        $a0, 0x00FF
0x00002270: 0x26E66EA0 '.n.&' - addiu      $a2, $s7, 28320
0x00002274: 0x02603821 '!8`.' - move       $a3, $s3
0x00002278: 0x00004021 '!@..' - move       $t0, $zr
0x0000227C: 0x00004821 '!H..' - move       $t1, $zr
0x00002280: 0x00005021 '!P..' - move       $t2, $zr
0x00002284: 0x0C001847 'G...' - jal        0x0000611C
0x00002288: 0x26310001 '..1&' - addiu      $s1, $s1, 1
0x0000228C: 0x2A2B0010 '..+*' - slti       $t3, $s1, 16
0x00002290: 0x1560FFF6 '..`.' - bnez       $t3, 0x0000226C
0x00002294: 0x02302821 '!(0.' - addu       $a1, $s1, $s0
0x00002298: 0x0C001039 '9...' - jal        0x000040E4
0x0000229C: 0x24040001 '...$' - li         $a0, 1
0x000022A0: 0x3C110000 '...<' - lui        $s1, 0x0000
0x000022A4: 0x0C000550 'P...' - jal        0x00001540
0x000022A8: 0x00002021 '! ..' - move       $a0, $zr
0x000022AC: 0x8E24729C '.r$.' - lw         $a0, 29340($s1)
0x000022B0: 0x0C0017FF '....' - jal        0x00005FFC
0x000022B4: 0x2405FE0C '...$' - li         $a1, -500
0x000022B8: 0x3C050002 '...<' - lui        $a1, 0x0002
0x000022BC: 0x00003021 '!0..' - move       $a2, $zr
0x000022C0: 0x0C0002F8 '....' - jal        0x00000BE0
0x000022C4: 0x3C040001 '...<' - lui        $a0, 0x0001
0x000022C8: 0x0C000BE5 '....' - jal        0x00002F94
0x000022CC: 0x00002021 '! ..' - move       $a0, $zr
0x000022D0: 0x0C001889 '....' - jal        0x00006224
0x000022D4: 0x00002021 '! ..' - move       $a0, $zr
0x000022D8: 0x0C001821 '!...' - jal        0x00006084
0x000022DC: 0x24040001 '...$' - li         $a0, 1
0x000022E0: 0x0C00182B '+...' - jal        0x000060AC
0x000022E4: 0x00000000 '....' - nop
0x000022E8: 0x1040FFFD '..@.' - beqz       $v0, 0x000022E0
0x000022EC: 0x00000000 '....' - nop
0x000022F0: 0x0C00182B '+...' - jal        0x000060AC
0x000022F4: 0x00000000 '....' - nop
0x000022F8: 0x1440FFFD '..@.' - bnez       $v0, 0x000022F0
0x000022FC: 0x00000000 '....' - nop
0x00002300: 0x0C001833 '3...' - jal        0x000060CC
0x00002304: 0x00000000 '....' - nop
0x00002308: 0x0055B82A '*.U.' - slt        $s7, $v0, $s5
0x0000230C: 0x16E0FFFC '....' - bnez       $s7, 0x00002300
0x00002310: 0x00000000 '....' - nop
0x00002314: 0x0C001831 '1...' - jal        0x000060C4
0x00002318: 0x02C02021 '! ..' - move       $a0, $s6
0x0000231C: 0x3C030000 '...<' - lui        $v1, 0x0000
0x00002320: 0x24666EA8 '.nf$' - addiu      $a2, $v1, 28328
0x00002324: 0x3C050004 '...<' - lui        $a1, 0x0004
0x00002328: 0x02603821 '!8`.' - move       $a3, $s3
0x0000232C: 0x00004021 '!@..' - move       $t0, $zr
0x00002330: 0x00004821 '!H..' - move       $t1, $zr
0x00002334: 0x00005021 '!P..' - move       $t2, $zr
0x00002338: 0x0C001847 'G...' - jal        0x0000611C
0x0000233C: 0x3C0400FF '...<' - lui        $a0, 0x00FF
0x00002340: 0x0C0017C5 '....' - jal        0x00005F14
0x00002344: 0x02802021 '! ..' - move       $a0, $s4
0x00002348: 0x0C00174C 'L...' - jal        0x00005D30
0x0000234C: 0x3C150000 '...<' - lui        $s5, 0x0000
0x00002350: 0x3056FFFF '..V0' - andi       $s6, $v0, 0xFFFF
0x00002354: 0x02C02021 '! ..' - move       $a0, $s6
0x00002358: 0x0C0006A5 '....' - jal        0x00001A94
0x0000235C: 0x26B06E64 'dn.&' - addiu      $s0, $s5, 28260
0x00002360: 0x3C0400FF '...<' - lui        $a0, 0x00FF
0x00002364: 0x3C050010 '...<' - lui        $a1, 0x0010
0x00002368: 0x02003021 '!0..' - move       $a2, $s0
0x0000236C: 0x02603821 '!8`.' - move       $a3, $s3
0x00002370: 0x00004021 '!@..' - move       $t0, $zr
0x00002374: 0x00004821 '!H..' - move       $t1, $zr
0x00002378: 0x0C001847 'G...' - jal        0x0000611C
0x0000237C: 0x00005021 '!P..' - move       $t2, $zr
0x00002380: 0x00009021 '!...' - move       $s2, $zr
0x00002384: 0x241401F4 '...$' - li         $s4, 500
0x00002388: 0x3C150000 '...<' - lui        $s5, 0x0000
0x0000238C: 0x3C0D0010 '...<' - lui        $t5, 0x0010
0x00002390: 0x35A50001 '...5' - ori        $a1, $t5, 0x0001
0x00002394: 0x3C0400FF '...<' - lui        $a0, 0x00FF
0x00002398: 0x02003021 '!0..' - move       $a2, $s0
0x0000239C: 0x02603821 '!8`.' - move       $a3, $s3
0x000023A0: 0x00004021 '!@..' - move       $t0, $zr
0x000023A4: 0x00004821 '!H..' - move       $t1, $zr
0x000023A8: 0x00005021 '!P..' - move       $t2, $zr
0x000023AC: 0xAFA00154 'T...' - sw         $zr, 340($sp)
0x000023B0: 0x26520001 '..R&' - addiu      $s2, $s2, 1
0x000023B4: 0x0C001847 'G...' - jal        0x0000611C
0x000023B8: 0xAFA00150 'P...' - sw         $zr, 336($sp)
0x000023BC: 0x3C0C0010 '...<' - lui        $t4, 0x0010
0x000023C0: 0x3C0400FF '...<' - lui        $a0, 0x00FF
0x000023C4: 0x35850002 '...5' - ori        $a1, $t4, 0x0002
0x000023C8: 0x02003021 '!0..' - move       $a2, $s0
0x000023CC: 0x02603821 '!8`.' - move       $a3, $s3
0x000023D0: 0x27A80150 'P..'' - addiu      $t0, $sp, 336
0x000023D4: 0x24090001 '...$' - li         $t1, 1
0x000023D8: 0x0C001847 'G...' - jal        0x0000611C
0x000023DC: 0x27AA0154 'T..'' - addiu      $t2, $sp, 340
0x000023E0: 0x04410007 '..A.' - bgez       $v0, 0x00002400
0x000023E4: 0x00408821 '!.@.' - move       $s1, $v0
0x000023E8: 0x1254001F '..T.' - beq        $s2, $s4, 0x00002468
0x000023EC: 0x8FA20154 'T...' - lw         $v0, 340($sp)
0x000023F0: 0x0C00180B '....' - jal        0x0000602C
0x000023F4: 0x24041388 '...$' - li         $a0, 5000
0x000023F8: 0x0620FFE5 '.. .' - bltz       $s1, 0x00002390
0x000023FC: 0x3C0D0010 '...<' - lui        $t5, 0x0010
0x00002400: 0x3C140000 '...<' - lui        $s4, 0x0000
0x00002404: 0x26866ED0 '.n.&' - addiu      $a2, $s4, 28368
0x00002408: 0x02603821 '!8`.' - move       $a3, $s3
0x0000240C: 0x3C0400FF '...<' - lui        $a0, 0x00FF
0x00002410: 0x3C050040 '@..<' - lui        $a1, 0x0040
0x00002414: 0x00004021 '!@..' - move       $t0, $zr
0x00002418: 0x00004821 '!H..' - move       $t1, $zr
0x0000241C: 0x0C001847 'G...' - jal        0x0000611C
0x00002420: 0x00005021 '!P..' - move       $t2, $zr
0x00002424: 0x3C040002 '...<' - lui        $a0, 0x0002
0x00002428: 0x00002821 '!(..' - move       $a1, $zr
0x0000242C: 0x0C0002F8 '....' - jal        0x00000BE0
0x00002430: 0x3C060004 '...<' - lui        $a2, 0x0004
0x00002434: 0x00001021 '!...' - move       $v0, $zr
0x00002438: 0x8FBF0184 '....' - lw         $ra, 388($sp)
0x0000243C: 0x8FBE0180 '....' - lw         $fp, 384($sp)
0x00002440: 0x8FB7017C '|...' - lw         $s7, 380($sp)
0x00002444: 0x8FB60178 'x...' - lw         $s6, 376($sp)
0x00002448: 0x8FB50174 't...' - lw         $s5, 372($sp)
0x0000244C: 0x8FB40170 'p...' - lw         $s4, 368($sp)
0x00002450: 0x8FB3016C 'l...' - lw         $s3, 364($sp)
0x00002454: 0x8FB20168 'h...' - lw         $s2, 360($sp)
0x00002458: 0x8FB10164 'd...' - lw         $s1, 356($sp)
0x0000245C: 0x8FB00160 '`...' - lw         $s0, 352($sp)
0x00002460: 0x03E00008 '....' - jr         $ra
0x00002464: 0x27BD0190 '...'' - addiu      $sp, $sp, 400
0x00002468: 0x26A46EB0 '.n.&' - addiu      $a0, $s5, 28336
0x0000246C: 0x02203021 '!0 .' - move       $a2, $s1
0x00002470: 0x00009021 '!...' - move       $s2, $zr
0x00002474: 0x1040FFDE '..@.' - beqz       $v0, 0x000023F0
0x00002478: 0x00403821 '!8@.' - move       $a3, $v0
0x0000247C: 0x8C450004 '..E.' - lw         $a1, 4($v0)
0x00002480: 0x0C0017CD '....' - jal        0x00005F34
0x00002484: 0x8FA80150 'P...' - lw         $t0, 336($sp)
0x00002488: 0x080008FC '....' - j          0x000023F0
0x0000248C: 0x00000000 '....' - nop
0x00002490: 0x8CD20000 '....' - lw         $s2, 0($a2)
0x00002494: 0x8CDE0004 '....' - lw         $fp, 4($a2)
0x00002498: 0x8CD00008 '....' - lw         $s0, 8($a2)
0x0000249C: 0x8CD9000C '....' - lw         $t9, 12($a2)
0x000024A0: 0xACF20000 '....' - sw         $s2, 0($a3)
0x000024A4: 0x24C60010 '...$' - addiu      $a2, $a2, 16
0x000024A8: 0x24E70010 '...$' - addiu      $a3, $a3, 16
0x000024AC: 0xACFEFFF4 '....' - sw         $fp, -12($a3)
0x000024B0: 0xACF0FFF8 '....' - sw         $s0, -8($a3)
0x000024B4: 0x14C8FFF6 '....' - bne        $a2, $t0, 0x00002490
0x000024B8: 0xACF9FFFC '....' - sw         $t9, -4($a3)
0x000024BC: 0x08000883 '....' - j          0x0000220C
0x000024C0: 0x267E7300 '.s~&' - addiu      $fp, $s3, 29440
0x000024C4: 0x0C001853 'S...' - jal        0x0000614C
0x000024C8: 0x8FA40130 '0...' - lw         $a0, 304($sp)
0x000024CC: 0x08000933 '3...' - j          0x000024CC
0x000024D0: 0x00000000 '....' - nop
0x000024D4: 0x10910016 '....' - beq        $a0, $s1, 0x00002530
0x000024D8: 0x24080400 '...$' - li         $t0, 1024
0x000024DC: 0x1488FF2F '/...' - bne        $a0, $t0, 0x0000219C
0x000024E0: 0x00000000 '....' - nop
0x000024E4: 0x8C6E0034 '4.n.' - lw         $t6, 52($v1)
0x000024E8: 0x15C00005 '....' - bnez       $t6, 0x00002500
0x000024EC: 0x24040001 '...$' - li         $a0, 1
0x000024F0: 0x0C001881 '....' - jal        0x00006204
0x000024F4: 0x24050001 '...$' - li         $a1, 1
0x000024F8: 0x0800093E '>...' - j          0x000024F8
0x000024FC: 0x00000000 '....' - nop
0x00002500: 0x0C001851 'Q...' - jal        0x00006144
0x00002504: 0x24040001 '...$' - li         $a0, 1
0x00002508: 0x3C0F000F '...<' - lui        $t7, 0x000F
0x0000250C: 0x35E24240 '@B.5' - ori        $v0, $t7, 0x4240
0x00002510: 0x2442FFFF '..B$' - addiu      $v0, $v0, -1
0x00002514: 0x1440FFFF '..@.' - bnez       $v0, 0x00002514
0x00002518: 0x2442FFFF '..B$' - addiu      $v0, $v0, -1
0x0000251C: 0x24040001 '...$' - li         $a0, 1
0x00002520: 0x0C001881 '....' - jal        0x00006204
0x00002524: 0x24050002 '...$' - li         $a1, 2
0x00002528: 0x0800093E '>...' - j          0x000024F8
0x0000252C: 0x00000000 '....' - nop
0x00002530: 0x0C00181F '....' - jal        0x0000607C
0x00002534: 0x00000000 '....' - nop
0x00002538: 0x00002021 '! ..' - move       $a0, $zr
0x0000253C: 0x0C001819 '....' - jal        0x00006064
0x00002540: 0x00408021 '!.@.' - move       $s0, $v0
0x00002544: 0x0C00183F '?...' - jal        0x000060FC
0x00002548: 0x00002021 '! ..' - move       $a0, $zr
0x0000254C: 0x10400005 '..@.' - beqz       $v0, 0x00002564
0x00002550: 0x240600D4 '...$' - li         $a2, 212
0x00002554: 0x0C001819 '....' - jal        0x00006064
0x00002558: 0x02002021 '! ..' - move       $a0, $s0
0x0000255C: 0x08000867 'g...' - j          0x0000219C
0x00002560: 0x00000000 '....' - nop
0x00002564: 0x26440E08 '..D&' - addiu      $a0, $s2, 3592
0x00002568: 0x0C0017DF '....' - jal        0x00005F7C
0x0000256C: 0x00002821 '!(..' - move       $a1, $zr
0x00002570: 0x8FB4013C '<...' - lw         $s4, 316($sp)
0x00002574: 0x2647FE00 '..G&' - addiu      $a3, $s2, -512
0x00002578: 0x2656BE00 '..V&' - addiu      $s6, $s2, -16896
0x0000257C: 0x30F50003 '...0' - andi       $s5, $a3, 0x0003
0x00002580: 0xAED45024 '$P..' - sw         $s4, 20516($s6)
0x00002584: 0x3C06BFC0 '...<' - lui        $a2, 0xBFC0
0x00002588: 0x26480E00 '..H&' - addiu      $t0, $s2, 3584
0x0000258C: 0xAEC05018 '.P..' - sw         $zr, 20504($s6)
0x00002590: 0xAEC0500C '.P..' - sw         $zr, 20492($s6)
0x00002594: 0x12A00017 '....' - beqz       $s5, 0x000025F4
0x00002598: 0xAEC05010 '.P..' - sw         $zr, 20496($s6)
0x0000259C: 0x01001021 '!...' - move       $v0, $t0
0x000025A0: 0x88E30003 '....' - lwl        $v1, 3($a3)
0x000025A4: 0x98E30000 '....' - lwr        $v1, 0($a3)
0x000025A8: 0x88E40007 '....' - lwl        $a0, 7($a3)
0x000025AC: 0x98E40004 '....' - lwr        $a0, 4($a3)
0x000025B0: 0x88E5000B '....' - lwl        $a1, 11($a3)
0x000025B4: 0x98E50008 '....' - lwr        $a1, 8($a3)
0x000025B8: 0x88E8000F '....' - lwl        $t0, 15($a3)
0x000025BC: 0x98E8000C '....' - lwr        $t0, 12($a3)
0x000025C0: 0xA8C30003 '....' - swl        $v1, 3($a2)
0x000025C4: 0xB8C30000 '....' - swr        $v1, 0($a2)
0x000025C8: 0xA8C40007 '....' - swl        $a0, 7($a2)
0x000025CC: 0xB8C40004 '....' - swr        $a0, 4($a2)
0x000025D0: 0xA8C5000B '....' - swl        $a1, 11($a2)
0x000025D4: 0xB8C50008 '....' - swr        $a1, 8($a2)
0x000025D8: 0xA8C8000F '....' - swl        $t0, 15($a2)
0x000025DC: 0xB8C8000C '....' - swr        $t0, 12($a2)
0x000025E0: 0x24E70010 '...$' - addiu      $a3, $a3, 16
0x000025E4: 0x14E2FFEE '....' - bne        $a3, $v0, 0x000025A0
0x000025E8: 0x24C60010 '...$' - addiu      $a2, $a2, 16
0x000025EC: 0x080009FD '....' - j          0x000027F4
0x000025F0: 0x3C0D0000 '...<' - lui        $t5, 0x0000
0x000025F4: 0x8CE30000 '....' - lw         $v1, 0($a3)
0x000025F8: 0x8CE90004 '....' - lw         $t1, 4($a3)
0x000025FC: 0x8CF30008 '....' - lw         $s3, 8($a3)
0x00002600: 0x8CF7000C '....' - lw         $s7, 12($a3)
0x00002604: 0xACC30000 '....' - sw         $v1, 0($a2)
0x00002608: 0x24E70010 '...$' - addiu      $a3, $a3, 16
0x0000260C: 0x24C60010 '...$' - addiu      $a2, $a2, 16
0x00002610: 0xACC9FFF4 '....' - sw         $t1, -12($a2)
0x00002614: 0xACD3FFF8 '....' - sw         $s3, -8($a2)
0x00002618: 0x14E8FFF6 '....' - bne        $a3, $t0, 0x000025F4
0x0000261C: 0xACD7FFFC '....' - sw         $s7, -4($a2)
0x00002620: 0x080009FD '....' - j          0x000027F4
0x00002624: 0x3C0D0000 '...<' - lui        $t5, 0x0000
0x00002628: 0x0C00181F '....' - jal        0x0000607C
0x0000262C: 0x00000000 '....' - nop
0x00002630: 0x00002021 '! ..' - move       $a0, $zr
0x00002634: 0x0C001819 '....' - jal        0x00006064
0x00002638: 0x00408021 '!.@.' - move       $s0, $v0
0x0000263C: 0x0C00183F '?...' - jal        0x000060FC
0x00002640: 0x00002021 '! ..' - move       $a0, $zr
0x00002644: 0x1440FFC3 '..@.' - bnez       $v0, 0x00002554
0x00002648: 0x8FA40130 '0...' - lw         $a0, 304($sp)
0x0000264C: 0x0C001857 'W...' - jal        0x0000615C
0x00002650: 0x00002821 '!(..' - move       $a1, $zr
0x00002654: 0x08000995 '....' - j          0x00002654
0x00002658: 0x00000000 '....' - nop
0x0000265C: 0x8CD80000 '....' - lw         $t8, 0($a2)
0x00002660: 0x8CCF0004 '....' - lw         $t7, 4($a2)
0x00002664: 0x8CCE0008 '....' - lw         $t6, 8($a2)
0x00002668: 0x8CCD000C '....' - lw         $t5, 12($a2)
0x0000266C: 0xACF80000 '....' - sw         $t8, 0($a3)
0x00002670: 0x24C60010 '...$' - addiu      $a2, $a2, 16
0x00002674: 0x24E70010 '...$' - addiu      $a3, $a3, 16
0x00002678: 0xACEFFFF4 '....' - sw         $t7, -12($a3)
0x0000267C: 0xACEEFFF8 '....' - sw         $t6, -8($a3)
0x00002680: 0x14C8FFF6 '....' - bne        $a2, $t0, 0x0000265C
0x00002684: 0xACEDFFFC '....' - sw         $t5, -4($a3)
0x00002688: 0x0800084F 'O...' - j          0x0000213C
0x0000268C: 0x3C100001 '...<' - lui        $s0, 0x0001
0x00002690: 0x8CC30000 '....' - lw         $v1, 0($a2)
0x00002694: 0x8CC90004 '....' - lw         $t1, 4($a2)
0x00002698: 0x8CC50008 '....' - lw         $a1, 8($a2)
0x0000269C: 0x8CC8000C '....' - lw         $t0, 12($a2)
0x000026A0: 0xAE030000 '....' - sw         $v1, 0($s0)
0x000026A4: 0x24C60010 '...$' - addiu      $a2, $a2, 16
0x000026A8: 0x26100010 '...&' - addiu      $s0, $s0, 16
0x000026AC: 0xAE09FFF4 '....' - sw         $t1, -12($s0)
0x000026B0: 0xAE05FFF8 '....' - sw         $a1, -8($s0)
0x000026B4: 0x14C7FFF6 '....' - bne        $a2, $a3, 0x00002690
0x000026B8: 0xAE08FFFC '....' - sw         $t0, -4($s0)
0x000026BC: 0x08000834 '4...' - j          0x000020D0
0x000026C0: 0x3C0C0001 '...<' - lui        $t4, 0x0001
0x000026C4: 0x080009B1 '....' - j          0x000026C4
0x000026C8: 0x00000000 '....' - nop
0x000026CC: 0x0C00184F 'O...' - jal        0x0000613C
0x000026D0: 0x24040001 '...$' - li         $a0, 1
0x000026D4: 0x24040002 '...$' - li         $a0, 2
0x000026D8: 0x0C001859 'Y...' - jal        0x00006164
0x000026DC: 0x24050001 '...$' - li         $a1, 1
0x000026E0: 0x080007D0 '....' - j          0x00001F40
0x000026E4: 0x00002021 '! ..' - move       $a0, $zr
0x000026E8: 0x3C030000 '...<' - lui        $v1, 0x0000
0x000026EC: 0x24646EDC '.nd$' - addiu      $a0, $v1, 28380
0x000026F0: 0x0C0017CD '....' - jal        0x00005F34
0x000026F4: 0x00009021 '!...' - move       $s2, $zr
0x000026F8: 0x080007B8 '....' - j          0x00001EE0
0x000026FC: 0x2411FFFF '...$' - li         $s1, -1
0x00002700: 0x26520001 '..R&' - addiu      $s2, $s2, 1
0x00002704: 0x165EFDF6 '..^.' - bne        $s2, $fp, 0x00001EE0
0x00002708: 0x8FA70144 'D...' - lw         $a3, 324($sp)
0x0000270C: 0x10E0FDF4 '....' - beqz       $a3, 0x00001EE0
0x00002710: 0x00009021 '!...' - move       $s2, $zr
0x00002714: 0x8CE50004 '....' - lw         $a1, 4($a3)
0x00002718: 0x8FA80140 '@...' - lw         $t0, 320($sp)
0x0000271C: 0x3C180000 '...<' - lui        $t8, 0x0000
0x00002720: 0x27046EB0 '.n.'' - addiu      $a0, $t8, 28336
0x00002724: 0x0C0017CD '....' - jal        0x00005F34
0x00002728: 0x00403021 '!0@.' - move       $a2, $v0
0x0000272C: 0x080007B8 '....' - j          0x00001EE0
0x00002730: 0x00000000 '....' - nop
0x00002734: 0x52A00001 '...R' - beqzl      $s5, 0x0000273C
0x00002738: 0x000001CD '....' - break      0x00007
0x0000273C: 0x00007010 '.p..' - mfhi       $t6
0x00002740: 0x55C0FDB4 '...U' - bnezl      $t6, 0x00001E14
0x00002744: 0x3404FF00 '...4' - li         $a0, 0xFF00
0x00002748: 0x8FB4015C '\...' - lw         $s4, 348($sp)
0x0000274C: 0x24040002 '...$' - li         $a0, 2
0x00002750: 0x3A8F0001 '...:' - xori       $t7, $s4, 0x0001
0x00002754: 0x01E02821 '!(..' - move       $a1, $t7
0x00002758: 0x0C001859 'Y...' - jal        0x00006164
0x0000275C: 0xAFAF015C '\...' - sw         $t7, 348($sp)
0x00002760: 0x08000785 '....' - j          0x00001E14
0x00002764: 0x3404FF00 '...4' - li         $a0, 0xFF00
0x00002768: 0x0C001865 'e...' - jal        0x00006194
0x0000276C: 0x24040005 '...$' - li         $a0, 5
0x00002770: 0x0800077A 'z...' - j          0x00001DE8
0x00002774: 0x00000000 '....' - nop
0x00002778: 0x0C001859 'Y...' - jal        0x00006164
0x0000277C: 0x24050001 '...$' - li         $a1, 1
0x00002780: 0x08000778 'x...' - j          0x00001DE0
0x00002784: 0x00000000 '....' - nop
0x00002788: 0x0C001859 'Y...' - jal        0x00006164
0x0000278C: 0x00002821 '!(..' - move       $a1, $zr
0x00002790: 0x0800073F '?...' - j          0x00001CFC
0x00002794: 0x00000000 '....' - nop
0x00002798: 0x02003021 '!0..' - move       $a2, $s0
0x0000279C: 0x24050101 '...$' - li         $a1, 257
0x000027A0: 0x03A03821 '!8..' - move       $a3, $sp
0x000027A4: 0x00004021 '!@..' - move       $t0, $zr
0x000027A8: 0x00004821 '!H..' - move       $t1, $zr
0x000027AC: 0x00005021 '!P..' - move       $t2, $zr
0x000027B0: 0x0C001847 'G...' - jal        0x0000611C
0x000027B4: 0x3404FF00 '...4' - li         $a0, 0xFF00
0x000027B8: 0x0C0017C5 '....' - jal        0x00005F14
0x000027BC: 0x02802021 '! ..' - move       $a0, $s4
0x000027C0: 0x0800090E '....' - j          0x00002438
0x000027C4: 0x02201021 '!. .' - move       $v0, $s1
0x000027C8: 0x54B5FD0E '...T' - bnel       $a1, $s5, 0x00001C04
0x000027CC: 0x3C110000 '...<' - lui        $s1, 0x0000
0x000027D0: 0xAFB50004 '....' - sw         $s5, 4($sp)
0x000027D4: 0x08000700 '....' - j          0x00001C00
0x000027D8: 0x24150028 '(..$' - li         $s5, 40
0x000027DC: 0x24100004 '...$' - li         $s0, 4
0x000027E0: 0x54B0FD08 '...T' - bnel       $a1, $s0, 0x00001C04
0x000027E4: 0x3C110000 '...<' - lui        $s1, 0x0000
0x000027E8: 0x24130002 '...$' - li         $s3, 2
0x000027EC: 0x08000700 '....' - j          0x00001C00
0x000027F0: 0xAFB50004 '....' - sw         $s5, 4($sp)
0x000027F4: 0x25AA729C '.r.%' - addiu      $t2, $t5, 29340
0x000027F8: 0x8D4C0040 '@.L.' - lw         $t4, 64($t2)
0x000027FC: 0x24040001 '...$' - li         $a0, 1
0x00002800: 0x258B0001 '...%' - addiu      $t3, $t4, 1
0x00002804: 0x0C001843 'C...' - jal        0x0000610C
0x00002808: 0xAD4B0040 '@.K.' - sw         $t3, 64($t2)
}

/**
 * Subroutine at address 0x0000280C
 */
void sub_0280C ()
{
0x0000280C: 0x27BDFFF0 '...'' - addiu      $sp, $sp, -16
0x00002810: 0x10800015 '....' - beqz       $a0, 0x00002868
0x00002814: 0xAFBF0000 '....' - sw         $ra, 0($sp)
0x00002818: 0x8C880000 '....' - lw         $t0, 0($a0)
0x0000281C: 0x3C030001 '...<' - lui        $v1, 0x0001
0x00002820: 0x2467C308 '..g$' - addiu      $a3, $v1, -15608
0x00002824: 0x00802821 '!(..' - move       $a1, $a0
0x00002828: 0x19000009 '....' - blez       $t0, 0x00002850
0x0000282C: 0x00003021 '!0..' - move       $a2, $zr
0x00002830: 0x90AA0000 '....' - lbu        $t2, 0($a1)
0x00002834: 0x24C60001 '...$' - addiu      $a2, $a2, 1
0x00002838: 0x24A50001 '...$' - addiu      $a1, $a1, 1
0x0000283C: 0xA0EA0000 '....' - sb         $t2, 0($a3)
0x00002840: 0x8C890000 '....' - lw         $t1, 0($a0)
0x00002844: 0x00C9402A '*@..' - slt        $t0, $a2, $t1
0x00002848: 0x1500FFF9 '....' - bnez       $t0, 0x00002830
0x0000284C: 0x24E70001 '...$' - addiu      $a3, $a3, 1
0x00002850: 0x3C050000 '...<' - lui        $a1, 0x0000
0x00002854: 0x24A37300 '.s.$' - addiu      $v1, $a1, 29440
0x00002858: 0xAC60501C '.P`.' - sw         $zr, 20508($v1)
0x0000285C: 0x8C820014 '....' - lw         $v0, 20($a0)
0x00002860: 0x1440003A ':.@.' - bnez       $v0, 0x0000294C
0x00002864: 0x00000000 '....' - nop
0x00002868: 0x3C040001 '...<' - lui        $a0, 0x0001
0x0000286C: 0x2487B300 '...$' - addiu      $a3, $a0, -19712
0x00002870: 0x30E20003 '...0' - andi       $v0, $a3, 0x0003
0x00002874: 0x3C09BFC0 '...<' - lui        $t1, 0xBFC0
0x00002878: 0x8D290200 '..).' - lw         $t1, 512($t1)
0x0000287C: 0x3C0ABFC0 '...<' - lui        $t2, 0xBFC0
0x00002880: 0x8D4A0204 '..J.' - lw         $t2, 516($t2)
0x00002884: 0x3C0BBFC0 '...<' - lui        $t3, 0xBFC0
0x00002888: 0x8D6B0208 '..k.' - lw         $t3, 520($t3)
0x0000288C: 0x3C0CBFC0 '...<' - lui        $t4, 0xBFC0
0x00002890: 0x8D8C020C '....' - lw         $t4, 524($t4)
0x00002894: 0x3C0DBFC0 '...<' - lui        $t5, 0xBFC0
0x00002898: 0x8DAD0210 '....' - lw         $t5, 528($t5)
0x0000289C: 0x3C0EBFC0 '...<' - lui        $t6, 0xBFC0
0x000028A0: 0x8DCE0214 '....' - lw         $t6, 532($t6)
0x000028A4: 0x3C0FBFC0 '...<' - lui        $t7, 0xBFC0
0x000028A8: 0x8DEF0218 '....' - lw         $t7, 536($t7)
0x000028AC: 0x3C18BFC0 '...<' - lui        $t8, 0xBFC0
0x000028B0: 0x8F18021C '....' - lw         $t8, 540($t8)
0x000028B4: 0x3C06BFC0 '...<' - lui        $a2, 0xBFC0
0x000028B8: 0x10400017 '..@.' - beqz       $v0, 0x00002918
0x000028BC: 0x24E81000 '...$' - addiu      $t0, $a3, 4096
0x000028C0: 0x01001021 '!...' - move       $v0, $t0
0x000028C4: 0x88E30003 '....' - lwl        $v1, 3($a3)
0x000028C8: 0x98E30000 '....' - lwr        $v1, 0($a3)
0x000028CC: 0x88E40007 '....' - lwl        $a0, 7($a3)
0x000028D0: 0x98E40004 '....' - lwr        $a0, 4($a3)
0x000028D4: 0x88E5000B '....' - lwl        $a1, 11($a3)
0x000028D8: 0x98E50008 '....' - lwr        $a1, 8($a3)
0x000028DC: 0x88E8000F '....' - lwl        $t0, 15($a3)
0x000028E0: 0x98E8000C '....' - lwr        $t0, 12($a3)
0x000028E4: 0xA8C30003 '....' - swl        $v1, 3($a2)
0x000028E8: 0xB8C30000 '....' - swr        $v1, 0($a2)
0x000028EC: 0xA8C40007 '....' - swl        $a0, 7($a2)
0x000028F0: 0xB8C40004 '....' - swr        $a0, 4($a2)
0x000028F4: 0xA8C5000B '....' - swl        $a1, 11($a2)
0x000028F8: 0xB8C50008 '....' - swr        $a1, 8($a2)
0x000028FC: 0xA8C8000F '....' - swl        $t0, 15($a2)
0x00002900: 0xB8C8000C '....' - swr        $t0, 12($a2)
0x00002904: 0x24E70010 '...$' - addiu      $a3, $a3, 16
0x00002908: 0x14E2FFEE '....' - bne        $a3, $v0, 0x000028C4
0x0000290C: 0x24C60010 '...$' - addiu      $a2, $a2, 16
0x00002910: 0x08000A57 'W...' - j          0x0000295C
0x00002914: 0x3C020000 '...<' - lui        $v0, 0x0000
0x00002918: 0x8CE30000 '....' - lw         $v1, 0($a3)
0x0000291C: 0x8CE40004 '....' - lw         $a0, 4($a3)
0x00002920: 0x8CE50008 '....' - lw         $a1, 8($a3)
0x00002924: 0x8CF9000C '....' - lw         $t9, 12($a3)
0x00002928: 0xACC30000 '....' - sw         $v1, 0($a2)
0x0000292C: 0x24E70010 '...$' - addiu      $a3, $a3, 16
0x00002930: 0x24C60010 '...$' - addiu      $a2, $a2, 16
0x00002934: 0xACC4FFF4 '....' - sw         $a0, -12($a2)
0x00002938: 0xACC5FFF8 '....' - sw         $a1, -8($a2)
0x0000293C: 0x14E8FFF6 '....' - bne        $a3, $t0, 0x00002918
0x00002940: 0xACD9FFFC '....' - sw         $t9, -4($a2)
0x00002944: 0x08000A57 'W...' - j          0x0000295C
0x00002948: 0x3C020000 '...<' - lui        $v0, 0x0000
0x0000294C: 0x0040F809 '..@.' - jalr       $v0
0x00002950: 0x8C645000 '.Pd.' - lw         $a0, 20480($v1)
0x00002954: 0x08000A1B '....' - j          0x0000286C
0x00002958: 0x3C040001 '...<' - lui        $a0, 0x0001
0x0000295C: 0x2446729C '.rF$' - addiu      $a2, $v0, 29340
0x00002960: 0x8CC80040 '@...' - lw         $t0, 64($a2)
0x00002964: 0x3C01BFC0 '...<' - lui        $at, 0xBFC0
0x00002968: 0xAC290200 '..).' - sw         $t1, 512($at)
0x0000296C: 0x24040001 '...$' - li         $a0, 1
0x00002970: 0x25070001 '...%' - addiu      $a3, $t0, 1
0x00002974: 0xACC70040 '@...' - sw         $a3, 64($a2)
0x00002978: 0x3C01BFC0 '...<' - lui        $at, 0xBFC0
0x0000297C: 0xAC2A0204 '..*.' - sw         $t2, 516($at)
0x00002980: 0x3C01BFC0 '...<' - lui        $at, 0xBFC0
0x00002984: 0xAC2B0208 '..+.' - sw         $t3, 520($at)
0x00002988: 0x3C01BFC0 '...<' - lui        $at, 0xBFC0
0x0000298C: 0xAC2C020C '..,.' - sw         $t4, 524($at)
0x00002990: 0x3C01BFC0 '...<' - lui        $at, 0xBFC0
0x00002994: 0xAC2D0210 '..-.' - sw         $t5, 528($at)
0x00002998: 0x3C01BFC0 '...<' - lui        $at, 0xBFC0
0x0000299C: 0xAC2E0214 '....' - sw         $t6, 532($at)
0x000029A0: 0x3C01BFC0 '...<' - lui        $at, 0xBFC0
0x000029A4: 0xAC2F0218 '../.' - sw         $t7, 536($at)
0x000029A8: 0x3C01BFC0 '...<' - lui        $at, 0xBFC0
0x000029AC: 0xAC38021C '..8.' - sw         $t8, 540($at)
0x000029B0: 0x0C001843 'C...' - jal        0x0000610C
0x000029B4: 0x00000000 '....' - nop
}

/**
 * Subroutine at address 0x000029B8
 */
void sub_029B8 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[2] = ra;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  sceGpio_driver_103C3EB2 (0x02000000);
  var5 = sceSyscon_driver_28F7032E ();
  if (var5 == 0x00000000)
  {
    sceGpio_driver_103C3EB2 (0x00800000);
  }
  else
  {
  }
  var7 = 0xFFFFFFFE;
  while (1) {
    var6 = var6 + 0x00000001;
    if (((var7 < 0x00000002)) == 0x00000000)
    {
      sceSysreg_driver_BB823481 (var6);
      var8 = (var6 < 0x00000006);
    }
    else
    {
      var8 = (var6 < 0x00000006);
    }
    var7 = var6 + 0xFFFFFFFE;
    if (var8 != 0x00000000)
      continue;
    break;
  }
  var9 = 0x00000000;
  while (1) {
    if (var9 != 0x00000000)
    {
      var9 = var9 + 0x00000001;
      sceSysreg_driver_A16E55F4 (var9);
      var10 = (var9 < 0x00000006);
    }
    else
    {
      var9 = var9 + 0x00000001;
      var10 = (var9 < 0x00000006);
    }
    if (var10 != 0x00000000)
      continue;
    break;
  }
  var11 = 0x00000000;
  var12 = 0xFFFFFFFD;
  while (1) {
    if (((var12 < 0x00000002)) == 0x00000000)
    {
      if (var11 == 0x00000007)
      {

      label31:
        var11 = var11 + 0x00000001;
        var13 = (var11 < 0x00000020);
      }
      else
      {
        var11 = var11 + 0x00000001;
        sceSysreg_driver_15DC34BC (var11);
        var13 = (var11 < 0x00000020);
      }
    }
    else
    goto label31;
    var12 = var11 + 0xFFFFFFFD;
    if (var13 != 0x00000000)
      continue;
    break;
  }
  ra = ((int *) sp)[2];
  var14 = ((int *) sp)[1];
  var15 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002AA4
 */
void sub_02AA4 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var1 = *((int *) 0x0000729C);
  ((int *) sp)[1] = s1;
  ((int *) sp)[2] = ra;
  ThreadManForKernel_1FB15A32 (var1, 0x80000000);
  var4 = *((int *) 0x000072A4);
  ThreadManForKernel_278C0DF5 (var4, 0x00000000);
  var9 = sceSuspendForKernel_BDE686CD (0x00000000);
  sceSyscon_driver_D76A105E (0x00000000, 0x00000000);
  sceSyscon_driver_399708EB (0x00000000, 0x00000000);
  var14 = *((int *) 0x000072A0);
  ThreadManForKernel_28B6489C (var14);
  var17 = *((int *) 0x0000729C);
  ThreadManForKernel_EF9E4C70 (var17);
  var20 = *((int *) 0x000072B8);
  if (((var20 >> 23) & 0x0000003F) == 0x00000010)
  {
    if (((0x00000035 >> ((var20 >> 29) & 0x00000007)) & 0x00000001) == 0x00000000)
    {

    label21:
      ra = ((int *) sp)[2];
    }
    else
    {
      var23 = *((int *) 0x000072BC);
      SysMemForKernel_83B5226D (var20, var23, 0x0000000F);
      ra = ((int *) sp)[2];
    }
  }
  else
  goto label21;
  var21 = ((int *) sp)[1];
  var22 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002B58
 */
void scePower_driver_73785D34 (int arg1)
{
  *((int *) 0x000072A8) = (arg1 & 0x00000003);
  return;
}

/**
 * Subroutine at address 0x00002B6C
 */
void scePower_driver_E11CDFFA ()
{
  var1 = *((int *) 0x000072A8);
  return;
}

/**
 * Subroutine at address 0x00002B78
 */
void scePower_driver_1EC2D4E4 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var1 = k1;
  ((int *) sp)[2] = ra;
  k1 = k1 << 0x0000000B;
  sub_01624 (0x00000000, 0x00000001);
  *((int *) 0x000072CC) = 0x00000001;
  k1 = var1;
  var6 = InterruptManagerForKernel_092968F4 ();
  var7 = *((int *) 0x0000729C);
  ThreadManForKernel_812346E4 (var7, 0xFFFEFFFF);
  var10 = *((int *) 0x0000729C);
  ThreadManForKernel_1FB15A32 (var10, 0x00040000);
  InterruptManagerForKernel_5F10D406 (var6);
  ra = ((int *) sp)[2];
  var15 = ((int *) sp)[1];
  var16 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002BF4
 */
void scePower_D6D016EF (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var1 = k1;
  ((int *) sp)[1] = ra;
  k1 = k1 << 0x0000000B;
  sub_01624 (arg1, 0x00000001);
  k1 = var1;
  ra = ((int *) sp)[1];
  var4 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002C24
 */
void scePower_CA3D34C1 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var1 = k1;
  ((int *) sp)[1] = ra;
  var2 = 0x80000107;
  if (!(arg1 != 0x00000000))
  {
    k1 = k1 << 0x0000000B;
    var5 = sub_02E1C (arg1, 0x00000001);
    var2 = var5;
    k1 = var1;
  }
  ra = ((int *) sp)[1];
  var6 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002C68
 */
void scePower_driver_C3024FE6 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = sub_02E1C (arg1, 0x00000000);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002C84
 */
void scePower_driver_566B8353 ()
{
  var1 = *((int *) 0x000072C4);
  var2 = *((int *) 0x000072C8);
  return;
}

/**
 * Subroutine at address 0x00002CA0
 */
void scePower_driver_DB62C9CF ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = ra;
  ((int *) sp)[0] = s0;
  var3 = InterruptManagerForKernel_092968F4 ();
  var4 = *((int *) 0x000072C4);
  *((int *) 0x000072C4) = 0x00000000;
  InterruptManagerForKernel_5F10D406 (var3);
  ra = ((int *) sp)[1];
  var7 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002CDC
 */
void scePower_driver_9B44CFD9 ()
{
  var1 = *((int *) 0x0000729C);
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var2 = k1;
  ((int *) sp)[1] = ra;
  k1 = k1 << 0x0000000B;
  ThreadManForKernel_1FB15A32 (var1, 0x00000010);
  k1 = var2;
  ra = ((int *) sp)[1];
  var5 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002D18
 */
void scePower_driver_5C1333B7 ()
{
  var1 = *((int *) 0x0000729C);
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var2 = k1;
  ((int *) sp)[1] = ra;
  k1 = k1 << 0x0000000B;
  ThreadManForKernel_1FB15A32 (var1, 0x00000020);
  k1 = var2;
  ra = ((int *) sp)[1];
  var5 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002D54
 */
void scePower_driver_D79B0122 ()
{
  return;
}

/**
 * Subroutine at address 0x00002D5C
 */
void scePower_driver_D1FFF513 ()
{
  var1 = *((int *) 0x0000729C);
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var2 = k1;
  ((int *) sp)[1] = ra;
  k1 = k1 << 0x0000000B;
  ThreadManForKernel_1FB15A32 (var1, 0x00000040);
  k1 = var2;
  ra = ((int *) sp)[1];
  var5 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002D98
 */
void scePower_driver_9DAF25A0 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  var1 = k1 << 0x0000000B;
  ((int *) sp)[0] = s0;
  var2 = k1;
  ((int *) sp)[1] = ra;
  var3 = arg1;
  k1 = var1;
  if (var1 >= 0)
  {

  label5:
    var4 = *((int *) 0x0000729C);
    *((int *) 0x000072D0) = var3;
    ThreadManForKernel_1FB15A32 (var4, 0x00000080);
    k1 = var2;
  }
  else
  {
    if (!(var3 != 0x00000000))
      goto label5;
    k1 = var2;
  }
  ra = ((int *) sp)[1];
  var7 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002DFC
 */
void scePower_driver_B45C9066 ()
{
  var1 = *((int *) 0x000072DC);
  return;
}

/**
 * Subroutine at address 0x00002E0C
 */
void scePower_driver_BA566CD0 (int arg1)
{
  *((int *) 0x000072D8) = arg1;
  return;
}

/**
 * Subroutine at address 0x00002E1C
 */
int sub_02E1C (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[2] = s2;
  var1 = 0x00000000;
  ((int *) sp)[1] = s1;
  var2 = *((int *) 0x000072CC);
  ((int *) sp)[0] = s0;
  ((int *) sp)[4] = ra;
  ((int *) sp)[3] = s3;
  if (var2 == 0x00000000)
  {
    var9 = InterruptManagerForKernel_092968F4 ();
    if (arg2 == 0x00000000)
    {
      var10 = *((int *) 0x000072B4);
      if (!(var10 <= 0))
      {
        var10 = var10 + 0xFFFFFFFF;
        *((int *) 0x000072B4) = var10;
      }
    }
    else
    {
      var10 = *((int *) 0x000072B0);
      if (!(var10 <= 0))
      {
        var10 = var10 + 0xFFFFFFFF;
        *((int *) 0x000072B0) = var10;
      }
    }
    var11 = *((int *) 0x000072B0);
    if (!(var11 != 0x00000000))
    {
      var12 = *((int *) 0x000072B4);
      var13 = *((int *) 0x0000729C);
      if (var12 == 0x00000000)
      {
        ThreadManForKernel_1FB15A32 (var13, 0x00010000);
      }
    }
    InterruptManagerForKernel_5F10D406 (var9);
    var1 = var10;
  }
  ra = ((int *) sp)[4];
  var3 = ((int *) sp)[3];
  var4 = ((int *) sp)[2];
  var5 = ((int *) sp)[1];
  var6 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return var1;
}

/**
 * Subroutine at address 0x00002EE0
 */
void sub_02EE0 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[2] = ra;
  ((int *) sp)[1] = s1;
  if (arg1 == 0x00000000)
  {
    var13 = *((int *) 0x0000729C);
    ThreadManForKernel_1FB15A32 (var13, 0x00000002);
    var16 = *((int *) 0x0000729C);
    ThreadManForKernel_812346E4 (var16, 0xFFFFFFFE);
    var7 = 0x80000000;
    var8 = 0x00000000;
  }
  else
  {
    var1 = *((int *) 0x0000729C);
    ThreadManForKernel_1FB15A32 (var1, 0x00000001);
    var4 = *((int *) 0x0000729C);
    ThreadManForKernel_812346E4 (var4, 0xFFFFFFFD);
    var7 = 0x00000000;
    var8 = 0x80000000;
  }
  sub_00BE0 (var7, var8, 0x00000000);
  ra = ((int *) sp)[2];
  var11 = ((int *) sp)[1];
  var12 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002F58
 */
void sub_02F58 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var1 = 0x40000000;
  var2 = 0x00000000;
  if (!(arg1 != 0x00000000))
  {
    var2 = 0x40000000;
    var1 = 0x00000000;
  }
  sub_00BE0 (var2, var1, 0x00000000);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00002F94
 */
void scePower_driver_0EFEE60E (int arg1)
{
  var1 = 0x0000C400;
  var2 = 0x00000000;
  while (1) {
    var2 = var2 + 0x00000001;
    if (((arg1 >> var2) & 0x00000001) != 0x00000000)
    {

    label6:
      var4 = ((int *) var1)[4];
      if (!(var4 != 0x00000000))
      {
        var5 = *((int *) 0x0000C400);
        var6 = *((int *) 0x0000C404);
        ((int *) var1)[4] = 0x00000001;
        ((int *) var1)[6] = var5;
        ((int *) var1)[7] = var6;
      }
    }
    else
    {
      if (!(arg1 != 0x00000000))
      {
        var3 = ((int *) var1)[10];
        if (!((var3 & 0x00000200) != 0x00000000))
          goto label6;
      }
    }
    var1 = var1 + 0x00000028;
    if (((var2 < 0x00000008)) != 0x00000000)
      continue;
    break;
  }
  return;
}

/**
 * Subroutine at address 0x00003008
 */
void scePower_driver_DF336CDE (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[0] = s0;
  var1 = arg1;
  var2 = k1 << 0x0000000B;
  ((int *) sp)[3] = s3;
  var3 = 0x80000102;
  var4 = arg3;
  ((int *) sp)[2] = s2;
  var5 = k1;
  ((int *) sp)[1] = s1;
  var6 = arg2;
  ((int *) sp)[4] = ra;
  if (!(((var1 < 0x00000008)) == 0x00000000))
  {
    var3 = 0x80000023;
    k1 = var2;
    if ((var2 & arg2) < 0)
    {

    label12:
      k1 = var5;
    }
    else
    {
      if (!((var2 & var4) >= 0))
        goto label12;
      var13 var14 = ThreadManForKernel_82BC5777 ();
      var15 = (((var1 << 0x00000002) + var1) << 0x00000003) + 0x0000C400;
      var16 = ((int *) var15)[6];
      var17 = ((int *) var15)[7];
      k1 = var5;
      var18 = var13 - var16;
      var19 = (var14 - var17) - ((var13 < var16));
      if (!(var6 == 0x00000000))
      {
        ((int *) var6)[0] = var18;
        ((int *) var6)[1] = var19;
      }
      if (var4 == 0x00000000)
      {
        var3 = var18;
      }
      else
      {
        var20 = ((int *) var15)[8];
        var21 = ((int *) var15)[9];
        ((int *) var4)[0] = (var20 - var18);
        ((int *) var4)[1] = ((var21 - var19) - ((var20 < var18)));
        var3 = var18;
      }
    }
  }
  ra = ((int *) sp)[4];
  var7 = ((int *) sp)[3];
  var8 = ((int *) sp)[2];
  var9 = ((int *) sp)[1];
  var10 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00003100
 */
void scePower_driver_1BA2FCAE (int arg1, int arg2, int arg3, int arg4, int arg5, int arg6)
{
  sp = sp + 0xFFFFFFD0;
  ((int *) sp)[0] = s0;
  var1 = arg1;
  ((int *) sp)[7] = s7;
  var2 = 0x80000102;
  ((int *) sp)[5] = s5;
  ((int *) sp)[4] = s4;
  var3 = arg5;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  ((int *) sp)[8] = ra;
  ((int *) sp)[6] = s6;
  ((int *) sp)[1] = s1;
  if (!(((arg1 < 0x00000008)) == 0x00000000))
  {
    var6 = InterruptManagerForKernel_092968F4 ();
    var7 = var1 << 0x00000002;
    var8 = var6;
    if (var3 == 0x00000000)
    {

    label10:
      var10 = ((var7 + var1) << 0x00000003) + 0x0000C400;
      var11 = var10 + 0x00000020;
      ((int *) var11)[2] = arg2;
      var14 var15 = ThreadManForKernel_82BC5777 ();
      ((int *) var10)[6] = var14;
      ((int *) var10)[7] = var15;
      ((int *) var11)[3] = var3;
      ((int *) var10)[5] = 0xFFFFFFFF;
      ((int *) var10)[8] = arg3;
      ((int *) var10)[9] = arg4;
      ((int *) var10)[12] = 0x00003534;
      ((int *) var10)[13] = arg6;
      ((int *) var10)[4] = 0x00000000;
      InterruptManagerForKernel_5F10D406 (var8);
      var2 = 0x00000000;
    }
    else
    {
      var9 = ((int *) (((var7 + var1) << 0x00000003) + 0x0000C400))[11];
      if (!(var9 != 0x00000000))
        goto label10;
      InterruptManagerForKernel_5F10D406 (var8);
      var2 = 0x80000020;
    }
  }
  ra = ((int *) sp)[8];
  var18 = ((int *) sp)[7];
  var19 = ((int *) sp)[6];
  var20 = ((int *) sp)[5];
  var21 = ((int *) sp)[4];
  var22 = ((int *) sp)[3];
  var23 = ((int *) sp)[2];
  var24 = ((int *) sp)[1];
  var25 = ((int *) sp)[0];
  sp = sp + 0x00000030;
  return;
}

/**
 * Subroutine at address 0x00003220
 */
void sub_03220 ()
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[7] = ra;
  ((int *) sp)[5] = s5;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  ((int *) sp)[0] = s0;
  ((int *) sp)[6] = s6;
  ((int *) sp)[4] = s4;
  ((int *) sp)[1] = s1;
  var3 var4 = ThreadManForKernel_82BC5777 ();
  var5 = var3;
  var6 = var4;
  var7 = 0x0000C400;
  *((int *) 0x0000C400) = var5;
  *((int *) 0x0000C404) = var6;
  var10 = sceSyscon_driver_A3406117 ();
  var11 = gp;
  var12 = 0x00000000;
  while (1) {
    var13 = ((int *) var7)[11];
    if (var13 == 0x00000000)
    {
      var12 = var12 + 0x00000001;
    }
    else
    {
      var14 = *((int *) 0x0000C408);
      if ((var14 & (0x00000001 << var12)) != 0x00000000)
      {
        if (var10 == 0x00000000)
        {
          var24 = ((int *) var7)[4];
        }
        else
        {
          var23 = ((int *) var7)[10];
          if ((var23 & 0x00000100) != 0x00000000)
          {
            var24 = ((int *) var7)[4];
          }
          else
          {
            ((int *) var7)[4] = 0x00000001;
            ((int *) var7)[6] = var5;
            ((int *) var7)[7] = var6;
            var24 = ((int *) var7)[4];
          }
        }
        var25 = var7 + 0x00000010;
        if (var24 == 0x00000000)
        {
          var35 = ((int *) var25)[1];
          var36 = var7 + 0x00000020;
          if (var35 == 0x00000001)
          {

          label31:
            var12 = var12 + 0x00000001;
          }
          else
          {
            var37 = ((int *) var7)[6];
            var38 = ((int *) var7)[7];
            var39 = ((int *) var36)[1];
            var40 = (var6 - var38) - ((var5 < var37));
            var41 = var5 - var37;
            if (((var40 < var39)) != 0x00000000)
              goto label31;
            if (var39 == var40)
            {
              var50 = ((int *) var7)[8];
              if (((var41 < var50)) != 0x00000000)
              {
                var12 = var12 + 0x00000001;
              }
              else
              {
                ((int *) var25)[1] = 0x00000001;

              label24:
                var42 = ((int *) var7)[12];
                var43 = gp;
                gp = var42;
                var44 = ((int *) (var7 + 0x00000030))[1];
                var45 = ((int *) var36)[3];
                var48 var49 = (*var45) (var12, var41, var44, var25, var41, var40, var36, 0x00000001);
                var12 = var12 + 0x00000001;
              }
            }
            else
            {
              ((int *) var25)[1] = 0x00000001;
              goto label24;
            }
          }
        }
        else
        {
          var26 = ((int *) var7)[5];
          ((int *) var7)[4] = 0x00000000;
          if (var26 == 0x00000000)
            goto label31;
          ((int *) var7)[5] = 0x00000000;
          var27 = ((int *) var7)[12];
          var28 = gp;
          gp = var27;
          var29 = ((int *) var7)[11];
          var30 = ((int *) var7)[13];
          var33 var34 = (*var29) (var12, 0x00000000, var30, var25, var23, var26, var29, var27);
          var12 = var12 + 0x00000001;
        }
      }
      else
      goto label31;
    }
    var7 = var7 + 0x00000028;
    if (((var12 < 0x00000008)) != 0x00000000)
      continue;
    break;
  }
  var15 = gp;
  gp = var11;
  ra = ((int *) sp)[7];
  var16 = ((int *) sp)[6];
  var17 = ((int *) sp)[5];
  var18 = ((int *) sp)[4];
  var19 = ((int *) sp)[3];
  var20 = ((int *) sp)[2];
  var21 = ((int *) sp)[1];
  var22 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x000033C4
 */
void sub_033C4 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[1] = ra;
  SysclibForKernel_10F3BB61 (0x0000C400, 0x00000000, 0x00000150);
  var5 var6 = ThreadManForKernel_82BC5777 ();
  *((int *) 0x0000C408) = 0x000000FF;
  *((int *) 0x0000C400) = var5;
  *((int *) 0x0000C404) = var6;
  InterruptManagerForKernel_FFA8B183 (0x0000001E, 0x0000001A, 0x00003220, 0x00000000);
  InterruptManagerForKernel_FB8E22EC (0x0000001E, 0x0000001A);
  ra = ((int *) sp)[1];
  var11 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00003438
 */
void sub_03438 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  InterruptManagerForKernel_D61E6961 (0x0000001E, 0x0000001A);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x0000345C
 */
void scePower_driver_1E3B1FAE (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var1 = arg1;
  var2 = 0x80000102;
  ((int *) sp)[1] = ra;
  if (!(((arg1 < 0x00000008)) == 0x00000000))
  {
    var5 = InterruptManagerForKernel_092968F4 ();
    var6 = *((int *) 0x0000C408);
    *((int *) 0x0000C408) = (var6 | (0x00000001 << var1));
    InterruptManagerForKernel_5F10D406 (var5);
    var2 = ((var6 >> var1) & 0x00000001);
  }
  ra = ((int *) sp)[1];
  var9 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000034C8
 */
void scePower_driver_961A06A5 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var1 = arg1;
  var2 = 0x80000102;
  ((int *) sp)[1] = ra;
  if (!(((arg1 < 0x00000008)) == 0x00000000))
  {
    var5 = InterruptManagerForKernel_092968F4 ();
    var6 = *((int *) 0x0000C408);
    *((int *) 0x0000C408) = (var6 & (0xFFFFFFFE << var1));
    InterruptManagerForKernel_5F10D406 (var5);
    var2 = ((var6 >> var1) & 0x00000001);
  }
  ra = ((int *) sp)[1];
  var9 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00003534
 */
void sub_03534 ()
{
  var1 = gp;
  return;
}

/**
 * Subroutine at address 0x0000353C
 */
void sub_0353C ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var1 = 0x0000C550;
  ((int *) sp)[2] = ra;
  SysclibForKernel_10F3BB61 (0x0000C550, 0x00000000, 0x00000068);
  var6 = KDebugForKernel_E892D9A1 ();
  *((int *) 0x0000C554) = var6;
  *((short *) 0x0000C5AE) = 0x00000018;
  *((short *) 0x0000C5B2) = 0x00000001;
  *((short *) 0x0000C5B4) = 0x0000014D;
  *((short *) 0x0000C5AA) = 0x00000001;
  *((short *) 0x0000C5AC) = 0x0000014D;
  *((short *) 0x0000C5B0) = 0x000000A6;
  sceSysreg_driver_A5CC6025 ();
  __asm__ ("trunc.w.s  $fpr04, $fpr00;"
           "swc1       $fpr00, 28($s0);"
    : 
    : "=r"(0x0000C550));
  __asm__ ("swc1       $fpr04, 16($s0);"
    : 
    : "=r"(0x0000C550));
  var11 = sceSysreg_driver_187F651D ();
  *((int *) 0x0000C558) = var11;
  sceSysreg_driver_73EBC752 ();
  __asm__ ("trunc.w.s  $fpr03, $fpr00;"
           "swc1       $fpr00, 32($s0);"
    : 
    : "=r"(0x0000C550));
  __asm__ ("swc1       $fpr03, 20($s0);"
    : 
    : "=r"(0x0000C550));
  sceSysreg_driver_96D74557 ();
  __asm__ ("trunc.w.s  $fpr02, $fpr00;");
  var16 = *((int *) 0x0000C558);
  *((int *) 0x0000C55C) = 0x00003F3F;
  __asm__ ("swc1       $fpr02, 24($s0);"
    : 
    : "=r"(0x0000C550));
  __asm__ ("swc1       $fpr00, 36($s0);"
    : 
    : "=r"(0x0000C550));
  if (var16 == 0x00000005)
  {
    *((int *) 0x0000C598) = 0x00000001;
    *((int *) 0x0000C588) = 0x00000001;
    *((int *) 0x0000C590) = 0x00000001;
  }
  else
  {
    if (var16 == 0x00000004)
    {
      *((int *) 0x0000C588) = 0x00000001;
      *((int *) 0x0000C598) = 0x00000000;
    }
    else
    {
      *((int *) 0x0000C598) = 0x00000000;
      *((int *) 0x0000C588) = 0x00000000;
    }
    *((int *) 0x0000C590) = 0x00000000;
  }
  *((short *) 0x0000C59E) = 0xFFFFFFFF;
  *((short *) 0x0000C594) = 0xFFFFFFFF;
  *((short *) 0x0000C596) = 0xFFFFFFFF;
  *((short *) 0x0000C59C) = 0xFFFFFFFF;
  var19 = sceSysreg_driver_E2A5D1EE ();
  if (((0x0013FFFF < var19)) != 0x00000000)
  {
    var29 = sceSysreg_driver_8F4F4E96 ();
    *((short *) 0x0000C58E) = (0x00000B00 - ((var29 & 0x00003800) >> 0x00000003));
    *((short *) 0x0000C58C) = ((!var29) & 0x00000700);
  }
  else
  {
    *((short *) 0x0000C58E) = 0x00000400;
    *((short *) 0x0000C58C) = 0x00000000;
  }
  scePower_driver_100A77A1 (0x00000001);
  var24 = ThreadManForKernel_B7D098C6 ("ScePowerClock", 0x00000001, 0x00000000, 0x00000000);
  *((int *) 0x0000C550) = var24;
  ra = ((int *) sp)[2];
  var25 = ((int *) sp)[1];
  var26 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000036BC
 */
void scePower_driver_53808CBB (int arg1)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  var1 = 0x800001FE;
  ((int *) sp)[0] = s0;
  var2 = arg1;
  ((int *) sp)[5] = ra;
  ((int *) sp)[4] = s4;
  ((int *) sp)[3] = s3;
  if (!(arg1 <= 0))
  {
    var3 = *((int *) 0x0000C560);
    var4 = k1;
    if (((var3 < arg1)) == 0x00000000)
    {
      k1 = k1 << 0x0000000B;
      var12 = InterruptManagerForKernel_092968F4 ();
      var13 = *((short *) 0x0000C5AA);
      if (((var2 < var13)) == 0x00000000)
      {
        var22 = *((short *) 0x0000C5AC);
        var14 = MIN (var2, var22);
      }
      else
      {
        var14 = var13;
      }
      __asm__ ("mtc1       $s0, $fpr1;"
        : 
        : "=r"(var14));
      var15 = 0x0000C550;
      __asm__ ("cvt.s.w    $fpr12, $fpr01;");
      sceSysreg_driver_B413B041 ();
      sceSysreg_driver_73EBC752 ();
      __asm__ ("trunc.w.s  $fpr02, $fpr00;"
               "swc1       $fpr00, 32($s1);"
        : 
        : "=r"(0x0000C550));
      __asm__ ("swc1       $fpr02, 20($s1);"
        : 
        : "=r"(0x0000C550));
      InterruptManagerForKernel_5F10D406 (var12);
      k1 = var4;
      var1 = 0x00000000;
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
 * Subroutine at address 0x00003784
 */
void scePower_driver_B71A8B2F (int arg1)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  var1 = 0x800001FE;
  var2 = arg1;
  ((int *) sp)[0] = s0;
  ((int *) sp)[5] = ra;
  ((int *) sp)[4] = s4;
  ((int *) sp)[3] = s3;
  if (!(arg1 <= 0))
  {
    var3 = *((int *) 0x0000C560);
    var4 = k1;
    if (((((var3 + (var3 >> 0x0000001F)) >> 0x00000001) < var2)) == 0x00000000)
    {
      k1 = k1 << 0x0000000B;
      var12 = InterruptManagerForKernel_092968F4 ();
      var15 = ThreadManForKernel_F6427665 ();
      var16 = *((short *) 0x0000C5AE);
      if (!(((var15 < 0x00000004)) == 0x00000000))
      {
        var17 = *((int *) 0x0000C560);
        var2 = (var17 + (var17 >> 0x0000001F)) >> 0x00000001;
      }
      if (((var2 < var16)) == 0x00000000)
      {
        var34 = *((short *) 0x0000C5B0);
        var18 = MIN (var2, var34);
      }
      else
      {
        var18 = var16;
      }
      var19 = 0x0000C550;
      var20 = *((int *) 0x0000C560);
      var21 = MAX (var18, ((var20 + ((var20 >> 0x0000001F) >> 0x0000001E)) >> 0x00000002));
      __asm__ ("mtc1       $t5, $fpr1;"
        : 
        : "=r"(var21));
      __asm__ ("cvt.s.w    $fpr12, $fpr01;");
      var24 = sceSysreg_driver_85B74FDA ();
      sceSysreg_driver_96D74557 ();
      __asm__ ("trunc.w.s  $fpr02, $fpr00;"
               "swc1       $fpr00, 36($s0);"
        : 
        : "=r"(0x0000C550));
      __asm__ ("swc1       $fpr02, 24($s0);"
        : 
        : "=r"(0x0000C550));
      var29 = scePower_driver_C520F5DC ();
      scePower_driver_100A77A1 (var29);
      InterruptManagerForKernel_5F10D406 (var12);
      k1 = var4;
      var1 = var24;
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
 * Subroutine at address 0x00003898
 */
void sub_03898 (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFB0;
  ((int *) sp)[8] = s0;
  var1 = arg1;
  ((int *) sp)[9] = s1;
  var2 = arg2;
  ((int *) sp)[10] = s2;
  var3 = arg3;
  ((int *) sp)[17] = ra;
  ((int *) sp)[16] = fp;
  ((int *) sp)[15] = s7;
  ((int *) sp)[14] = s6;
  ((int *) sp)[13] = s5;
  ((int *) sp)[12] = s4;
  ((int *) sp)[11] = s3;
  if ((((((arg1 + 0xFFFFFFED) < 0x0000013B)) ^ 0x00000001) | ((var2 < 0x00000001))) != 0x00000000)
  {

  label164:

  label165:
  }
  else
  {
    if (((((var2 < 0x0000014E)) ^ 0x00000001) | ((arg3 < 0x00000001))) != 0x00000000)
      goto label165;
    if (!(((var3 < 0x000000A8)) == 0x00000000))
    {
      if (!(((var1 < var2)) != 0x00000000))
      {
        if (!(((var1 < (var3 << 0x00000001))) == 0x00000000))
          goto label164;
        var13 = *((short *) 0x0000C5B2);
        if (((var1 < var13)) == 0x00000000)
        {
          var151 = *((short *) 0x0000C5B4);
          var14 = MIN (var1, var151);
        }
        else
        {
          var14 = var13;
        }
        var15 = *((int *) 0x0000C55C);
        var16 = 0x00006F70;
        var17 = 0xFFFFFFFF;
        var18 = 0x00000000;
        while (1) {
          var19 = ((int *) var16)[1];
          var18 = var18 + 0x00000001;
          if ((var15 & (0x00000001 << var19)) == 0x00000000)
          {

          label16:
            var16 = var16 + 0x00000008;
            if (((var18 < 0x0000000C)) != 0x00000000)
              continue;
            break;
          }
          else
          {
            var20 = ((int *) var16)[0];
            if (!(((var20 < var14)) == 0x00000000))
              goto label16;
            var14 = var20;
            var17 = var19;
          }
        }
        if (var17 < 0)
        {
          var14 = 0x0000014D;
          var17 = 0x00000005;
        }
        var21 = *((short *) 0x0000C5AA);
        if (((var2 < var21)) == 0x00000000)
        {
          var150 = *((short *) 0x0000C5AC);
          var22 = MIN (var2, var150);
        }
        else
        {
          var22 = var21;
        }
        var23 = *((short *) 0x0000C5AE);
        var24 = MIN (var22, var14);
        if (((var3 < var23)) == 0x00000000)
        {
          var149 = *((short *) 0x0000C5B0);
          var25 = MIN (var3, var149);
        }
        else
        {
          var25 = var23;
        }
        var26 = *((int *) 0x0000C550);
        var27 = k1;
        k1 = k1 << 0x0000000B;
        var28 = MIN (var25, ((var14 + (var14 >> 0x0000001F)) >> 0x00000001));
        var31 = ThreadManForKernel_B011B11F (var26, 0x00000001, 0x00000000);
        if (var31 < 0)
        {
          k1 = var27;
        }
        else
        {
          var34 = scePower_driver_CE2032CD ();
          if (var34 == 0x00000000)
          {

          label43:
            var41 = ThreadManForKernel_F6427665 ();
            if (!(((var41 < 0x00000004)) == 0x00000000))
            {
              var28 = (var14 + (var14 >> 0x0000001F)) >> 0x00000001;
            }
            scePower_driver_6CF50928 (0x00000000);
            var44 = *((int *) 0x0000C558);
            if (var44 == var17)
            {

            label145:
              if (((var14 + (var14 >> 0x0000001F)) >> 0x00000001) == var28)
              {
                sceSysreg_driver_63E1EE9C (0x000001FF, 0x000001FF);
                var103 = 0x0000C550;
                sceSysreg_driver_96D74557 ();
                __asm__ ("trunc.w.s  $fpr03, $fpr00;"
                         "swc1       $fpr00, 36($s2);"
                  : 
                  : "=r"(0x0000C550));
                __asm__ ("swc1       $fpr03, 24($s2);"
                  : 
                  : "=r"(0x0000C550));
                var108 = scePower_driver_C520F5DC ();
                scePower_driver_100A77A1 (var108);
              }
              else
              {
                scePower_driver_B71A8B2F (var28);
              }
              scePower_driver_53808CBB (var24);
              scePower_driver_C3024FE6 ();
              var98 = *((int *) 0x0000C550);
              ThreadManForKernel_6B30100F (var98, 0x00000001);
              k1 = var27;
            }
            else
            {
              var45 = sp;
              var46 = sp + 0x00000010;
              var47 = sp + 0x00000014;
              ((int *) sp)[0] = 0x00000008;
              ((int *) sp)[1] = var14;
              ((int *) sp)[5] = 0x00000000;
              ((int *) sp)[4] = 0x00000000;
              var50 = sceSysEventForKernel_36331294 (0x01000000, 0x01000000, "query", var45, var46, 0x00000001, var47);
              var38 = var50;
              if (var50 < 0)
              {
                var137 = sp;
                var140 = sceSysEventForKernel_36331294 (0x01000000, 0x01000001, "cancel", var137, 0x00000000, 0x00000000, 0x00000000);
                scePower_driver_C3024FE6 ();

              label57:
                var143 = *((int *) 0x0000C550);
                ThreadManForKernel_6B30100F (var143, 0x00000001);
                k1 = var27;
              }
              else
              {
                if (var17 == 0x00000005)
                {
                  var132 = *((int *) 0x0000C590);
                  var51 = var17 + 0xFFFFFFFC;
                  if (!(var132 != 0x00000000))
                  {
                    var133 = *((short *) 0x0000C594);
                    if (var133 < 0)
                    {
                    }
                    else
                    {
                      var134 = *((short *) 0x0000C596);
                      if (var133 == var134)
                      {
                      }
                      else
                      {
                        sceSyscon_driver_F7BCD2A6 (0x00000003);
                      }
                    }
                    *((int *) 0x0000C590) = 0x00000001;

                  label71:
                    var51 = var17 + 0xFFFFFFFC;
                  }
                }
                else
                goto label71;
                if (!(((var51 < 0x00000002)) == 0x00000000))
                {
                  var52 = *((int *) 0x0000C588);
                  if (!(var52 != 0x00000000))
                  {
                    var53 = *((short *) 0x0000C58C);
                    if (!(var53 < 0))
                    {
                      sceSyscon_driver_82D9F1BB ();
                      *((int *) 0x0000C588) = 0x00000001;
                    }
                  }
                }
                if (var17 == 0x00000005)
                {
                  var127 = *((int *) 0x0000C598);
                  if (!(var127 != 0x00000000))
                  {
                    var128 = *((short *) 0x0000C59C);
                    if (var128 < 0)
                    {

                    label87:
                    }
                    else
                    {
                      var129 = *((short *) 0x0000C59E);
                      if (var128 == var129)
                      {
                      }
                      else
                      {
                        sceDdr_driver_0BAAE4C5 ();
                        goto label87;
                      }
                    }
                    *((int *) 0x0000C598) = 0x00000001;

                  label90:
                  }
                }
                else
                {
                  goto label90;
                }
                var56 = sp;
                var59 = sceSysEventForKernel_36331294 (0x01000000, 0x01000002, "start", var56, 0x00000000, 0x00000000, 0x00000000);
                var60 = 0x0000C550;
                sceDisplay_driver_B0942511 ();
                var65 = InterruptManagerForKernel_092968F4 ();
                sceSysreg_driver_3F6F2CC7 (0x000001FF, 0x000001FF);
                sceSysreg_driver_63E1EE9C (0x000001FF, 0x000001FF);
                var70 = sp;
                var73 = sceSysEventForKernel_36331294 (0x01000000, 0x01000010, "phase0", var70, 0x00000000, 0x00000000, 0x00000000);
                var74 = *((int *) 0x0000C554);
                if (var74 != 0x00000000)
                {
                  var122 = ((int *) var74)[11];
                  var125 var126 = (*var122) (var17, 0xFFFFFFFF);
                }
                sceDdr_driver_CF07B9E2 (var17);
                *((int *) 0x0000C558) = var17;
                sceSysreg_driver_A5CC6025 ();
                __asm__ ("trunc.w.s  $fpr02, $fpr00;"
                         "swc1       $fpr00, 28($s3);"
                  : 
                  : "=r"(0x0000C550));
                __asm__ ("swc1       $fpr02, 16($s3);"
                  : 
                  : "=r"(0x0000C550));
                var79 = sp;
                var82 = sceSysEventForKernel_36331294 (0x01000000, 0x01000011, "phase1", var79, 0x00000000, 0x00000000, 0x00000000);
                InterruptManagerForKernel_5F10D406 (var65);
                var85 = sp;
                var88 = sceSysEventForKernel_36331294 (0x01000000, 0x01000020, 0x00006F2C, var85, 0x00000000, 0x00000000, 0x00000000);
                if (!(var17 == 0x00000005))
                {
                  var89 = *((int *) 0x0000C598);
                  if (var89 == 0x00000001)
                  {
                    var118 = *((short *) 0x0000C59E);
                    if (var118 < 0)
                    {
                    }
                    else
                    {
                      var119 = *((short *) 0x0000C59C);
                      if (!(var119 == var118))
                      {
                        sceDdr_driver_0BAAE4C5 ();
                      }
                    }
                    *((int *) 0x0000C598) = 0x00000000;
                  }
                }
                if (!(((var51 < 0x00000002)) != 0x00000000))
                {
                  var90 = *((int *) 0x0000C588);
                  if (var90 == 0x00000001)
                  {
                    var115 = *((short *) 0x0000C58E);
                    if (!(var115 < 0))
                    {
                      sceSyscon_driver_82D9F1BB ();
                      *((int *) 0x0000C588) = 0x00000000;

                    label134:
                    }
                  }
                  else
                  goto label134;
                }
                if (!(var17 == 0x00000005))
                {
                  var91 = *((int *) 0x0000C590);
                  if (var91 == 0x00000001)
                  {
                    var111 = *((short *) 0x0000C596);
                    if (var111 < 0)
                    {

                    label144:
                      *((int *) 0x0000C590) = 0x00000000;
                    }
                    else
                    {
                      var112 = *((short *) 0x0000C594);
                      if (var112 == var111)
                      {
                        *((int *) 0x0000C590) = 0x00000000;
                      }
                      else
                      {
                        sceSyscon_driver_F7BCD2A6 (0x00000003);
                        goto label144;
                      }
                    }
                  }
                }
                goto label145;
              }
            }
          }
          else
          {
            var37 = scePower_driver_E52B4362 (var14);
            var38 = var37;
            if (!(var37 < 0))
              goto label43;
            var148 = SysMemForKernel_B4F00CB5 ();
            if (((0x0200000F < var148)) != 0x00000000)
            {
              goto label57;
            }
            else
            {
              var14 = 0x000000DE;
              var17 = 0x00000003;
              var24 = 0x000000DE;
              var28 = 0x0000006F;
              goto label43;
            }
          }
        }
      }
    }
  }
  ra = ((int *) sp)[17];
  var4 = ((int *) sp)[16];
  var5 = ((int *) sp)[15];
  var6 = ((int *) sp)[14];
  var7 = ((int *) sp)[13];
  var8 = ((int *) sp)[12];
  var9 = ((int *) sp)[11];
  var10 = ((int *) sp)[10];
  var11 = ((int *) sp)[9];
  var12 = ((int *) sp)[8];
  sp = sp + 0x00000050;
  return;
}

/**
 * Subroutine at address 0x00003E64
 */
void scePower_driver_100A77A1 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  var1 = arg1;
  ((int *) sp)[3] = ra;
  ((int *) sp)[0] = s0;
  var4 = InterruptManagerForKernel_092968F4 ();
  if (!(var1 != 0x00000000))
  {
    var5 = *((int *) 0x0000C568);
    if (((var5 < 0x0000004B)) != 0x00000000)
    {
      if (((var5 < 0x00000032)) != 0x00000000)
      {
        if (((var5 < 0x00000019)) != 0x00000000)
        {
          var20 = (var5 * 0x00001F40) + 0xFFFFFFB5;
          var18 = var20 >> 0x0000001F;
          var19 = ((hi (var20 * 0xBFA02FE9)) + var20) >> 0x00000007;
        }
        else
        {
          var17 = (var5 * 0x00001F40) + 0xFFFFFFB5;
          var18 = var17 >> 0x0000001F;
          var19 = ((hi (var17 * 0xBFA02FE9)) + var17) >> 0x00000008;
        }
      }
      else
      {
        var16 = (var5 * 0x00001F40) + 0xFFFFFFB5;
      }
    }
    else
    {
      var6 = (var5 * 0x00001F40) + 0xFFFFFFB5;
    }
  }
  var9 = sceGe_driver_2539D845 (var1, ((var6 + ((var6 >> 0x0000001F) >> 0x00000016)) >> 0x0000000A), 0x00000001, 0x00000006);
  var10 = var9;
  InterruptManagerForKernel_5F10D406 (var4);
  if (!(var10 < 0))
  {
    *((int *) 0x0000C5A0) = var1;
  }
  ra = ((int *) sp)[3];
  var13 = ((int *) sp)[2];
  var14 = ((int *) sp)[1];
  var15 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00003FB8
 */
int scePower_driver_C520F5DC ()
{
  var1 = *((int *) 0x0000C5A0);
  return var1;
}

/**
 * Subroutine at address 0x00003FC4
 */
void sub_03FC4 ()
{
  var1 = *((int *) 0x0000C550);
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  ThreadManForKernel_F8170FBE (var1);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00003FEC
 */
void sub_03FEC ()
{
  var1 = *((int *) 0x0000C550);
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var4 = ThreadManForKernel_B011B11F (var1, 0x00000001, 0x00000000);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00004014
 */
void sub_04014 ()
{
  var1 = *((int *) 0x0000C550);
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  ThreadManForKernel_6B30100F (var1, 0x00000001);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00004038
 */
void sub_04038 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  if (arg1 == 0x00000001)
  {
    var5 = *((int *) 0x0000C550);
    ThreadManForKernel_6B30100F (var5, 0x00000001);
    ra = ((int *) sp)[0];
  }
  else
  {
    if (arg1 == 0x00000002)
    {
      var1 = *((int *) 0x0000C550);
      var4 = ThreadManForKernel_B011B11F (var1, 0x00000001, 0x00000000);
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
 * Subroutine at address 0x00004090
 */
void sub_04090 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[1] = ra;
  sceSysreg_driver_2458B6AC (0x0000C578, 0x0000C57C);
  sceSysreg_driver_7CF05E81 (0x0000C580, 0x0000C584);
  var5 = *((int *) 0x0000C5A0);
  *((int *) 0x0000C5A4) = var5;
  scePower_driver_100A77A1 (0x00000000);
  ra = ((int *) sp)[1];
  var8 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000040E4
 */
void sub_040E4 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[1] = ra;
  if (arg1 == 0x00000000)
  {
    var5 = *((int *) 0x0000C578);
    var6 = *((int *) 0x0000C57C);
    sceSysreg_driver_3F6F2CC7 (var5, var6);
    var9 = *((int *) 0x0000C584);
    var10 = *((int *) 0x0000C580);
    sceSysreg_driver_63E1EE9C (var10, var9);
    ra = ((int *) sp)[1];
  }
  else
  {
    if (arg1 == 0x00000001)
    {
      var2 = *((int *) 0x0000C5A4);
      scePower_driver_100A77A1 (var2);
      ra = ((int *) sp)[1];
    }
    else
    {
      ra = ((int *) sp)[1];
    }
  }
  var1 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x0000414C
 */
void scePower_driver_D7DD9D38 ()
{
  var1 = *((int *) 0x0000C588);
  if (var1 != 0x00000000)
  {
    var3 = *((short *) 0x0000C58C);
  }
  else
  {
    var2 = *((short *) 0x0000C58E);
  }
  return;
}

/**
 * Subroutine at address 0x00004170
 */
void scePower_driver_BADA8332 (int arg1, int arg2)
{
  if (!(arg1 == 0x00000000))
  {
    var1 = *((short *) 0x0000C58C);
    ((int *) arg1)[0] = var1;
  }
  if (!(arg2 == 0x00000000))
  {
    var2 = *((short *) 0x0000C58E);
    ((int *) arg2)[0] = var2;
  }
  return;
}

/**
 * Subroutine at address 0x00004198
 */
void scePower_driver_12F8302D (int arg1, int arg2)
{
  if (!(arg1 == 0xFFFFFFFF))
  {
    *((short *) 0x0000C58C) = arg1;
  }
  if (arg2 == 0xFFFFFFFF)
  {
  }
  else
  {
    *((short *) 0x0000C58E) = arg2;
  }
  return;
}

/**
 * Subroutine at address 0x000041BC
 */
void scePower_driver_9127E5B2 ()
{
  var1 = *((int *) 0x0000C590);
  if (var1 != 0x00000000)
  {
    var3 = *((short *) 0x0000C594);
  }
  else
  {
    var2 = *((short *) 0x0000C596);
  }
  return;
}

/**
 * Subroutine at address 0x000041E0
 */
void scePower_driver_75906F9A (int arg1, int arg2)
{
  if (!(arg1 == 0x00000000))
  {
    var1 = *((short *) 0x0000C594);
    ((int *) arg1)[0] = var1;
  }
  if (!(arg2 == 0x00000000))
  {
    var2 = *((short *) 0x0000C596);
    ((int *) arg2)[0] = var2;
  }
  return;
}

/**
 * Subroutine at address 0x00004208
 */
void scePower_driver_018AB235 (int arg1, int arg2)
{
  if (!(arg1 == 0xFFFFFFFF))
  {
    *((short *) 0x0000C594) = arg1;
  }
  if (arg2 == 0xFFFFFFFF)
  {
  }
  else
  {
    *((short *) 0x0000C596) = arg2;
  }
  return;
}

/**
 * Subroutine at address 0x0000422C
 */
void scePower_driver_0655D7C3 ()
{
  var1 = *((int *) 0x0000C598);
  if (var1 != 0x00000000)
  {
    var3 = *((short *) 0x0000C59C);
  }
  else
  {
    var2 = *((short *) 0x0000C59E);
  }
  return;
}

/**
 * Subroutine at address 0x00004250
 */
void scePower_driver_16F965C9 (int arg1, int arg2)
{
  if (!(arg1 == 0x00000000))
  {
    var1 = *((short *) 0x0000C59C);
    ((int *) arg1)[0] = var1;
  }
  if (!(arg2 == 0x00000000))
  {
    var2 = *((short *) 0x0000C59E);
    ((int *) arg2)[0] = var2;
  }
  return;
}

/**
 * Subroutine at address 0x00004278
 */
void scePower_driver_D13377F7 (int arg1, int arg2)
{
  if (!(arg1 == 0xFFFFFFFF))
  {
    *((short *) 0x0000C59C) = arg1;
  }
  if (arg2 == 0xFFFFFFFF)
  {
  }
  else
  {
    *((short *) 0x0000C59E) = arg2;
  }
  return;
}

/**
 * Subroutine at address 0x0000429C
 */
void scePower_driver_DF904CDE (int arg1, int arg2)
{
  if (!(arg1 == 0xFFFFFFFF))
  {
    *((short *) 0x0000C5AA) = arg1;
  }
  if (arg2 == 0xFFFFFFFF)
  {
  }
  else
  {
    *((short *) 0x0000C5AC) = arg2;
  }
  return;
}

/**
 * Subroutine at address 0x000042C0
 */
void scePower_driver_EEFB2ACF (int arg1, int arg2)
{
  if (!(arg1 == 0xFFFFFFFF))
  {
    *((short *) 0x0000C5AE) = arg1;
  }
  if (arg2 == 0xFFFFFFFF)
  {
  }
  else
  {
    *((short *) 0x0000C5B0) = arg2;
  }
  return;
}

/**
 * Subroutine at address 0x000042E4
 */
void scePower_driver_B7000C75 (int arg1, int arg2)
{
  if (!(arg1 == 0xFFFFFFFF))
  {
    *((short *) 0x0000C5B2) = arg1;
  }
  if (arg2 == 0xFFFFFFFF)
  {
  }
  else
  {
    *((short *) 0x0000C5B4) = arg2;
  }
  return;
}

/**
 * Subroutine at address 0x00004308
 */
void scePower_driver_13D7CCE4 (int arg1)
{
  *((int *) 0x0000C55C) = arg1;
  return;
}

/**
 * Subroutine at address 0x00004318
 */
void scePower_driver_FDB5BFE9 ()
{
  var1 = *((int *) 0x0000C564);
  return;
}

/**
 * Subroutine at address 0x00004324
 */
void scePower_driver_DC4395E2 ()
{
  __asm__ ("lwc1       $fpr00, -14992($v1);");
  return;
}

/**
 * Subroutine at address 0x00004330
 */
void scePower_driver_04711DFB ()
{
  var1 = *((int *) 0x0000C568);
  return;
}

/**
 * Subroutine at address 0x0000433C
 */
void scePower_driver_1FF8DA3B ()
{
  __asm__ ("lwc1       $fpr00, -14988($v1);");
  return;
}

/**
 * Subroutine at address 0x00004348
 */
int scePower_driver_67BD889B ()
{
  var1 = *((int *) 0x0000C560);
  return var1;
}

/**
 * Subroutine at address 0x00004354
 */
void scePower_driver_BA8CBCBF ()
{
  __asm__ ("lwc1       $fpr00, -14996($v1);");
  return;
}

/**
 * Subroutine at address 0x00004360
 */
void scePower_737486F2 (int arg1, int arg2, int arg3)
{
  var1 = *((int *) 0x0000C554);
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[2] = s2;
  var2 = arg1;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  ((int *) sp)[3] = ra;
  if (var1 != 0x00000000)
  {
    ThreadManForKernel_CEADEB47 (0x03938700);
    var3 = var2;
  }
  else
  {
    var3 = var2;
  }
  sub_03898 (var3, arg2, arg3);
  ra = ((int *) sp)[3];
  var6 = ((int *) sp)[2];
  var7 = ((int *) sp)[1];
  var8 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000043CC
 */
void scePower_A4E93389 (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sub_03898 (arg1, arg2, arg3);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000043E8
 */
void scePower_545A7F3C (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sub_03898 (arg1, arg2, arg3);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00004404
 */
void scePower_driver_EBD177D6 (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  sub_03898 (arg1, arg2, arg3);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00004420
 */
void scePower_driver_469989AD (int arg1, int arg2, int arg3)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  ((int *) sp)[3] = ra;
  var1 = arg1;
  var4 = SysMemForKernel_07C586A1 ();
  if (var4 != 0x00000000)
  {

  label8:
    scePower_driver_114B75AB (0x00000000);
    var8 = var1;
  }
  else
  {
    var7 = KDebugForKernel_86010FCB (0x0000000B);
    if (var7 == 0x00000001)
      goto label8;
    var8 = var1;
  }
  sub_03898 (var8, arg2, arg3);
  ra = ((int *) sp)[3];
  var11 = ((int *) sp)[2];
  var12 = ((int *) sp)[1];
  var13 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00004498
 */
void sub_04498 ()
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[5] = s1;
  var1 = sp;
  ((int *) sp)[4] = s0;
  ((int *) sp)[6] = ra;
  var2 = *((int *) 0x0000C5DC);
  if (var2 <= 0)
  {
    var26 = *((int *) 0x0000C5B8);
    var29 = ThreadManForKernel_30FD48F0 (var26, 0x00000200, 0x00000021, var1);
    var30 = ((int *) sp)[0];
    ((int *) sp)[0] = ((((var29 < 0x00000000))) ? 0x00000000 : var30);
  }
  else
  {
    ThreadManForKernel_7E65B999 (var2);
    ((int *) sp)[0] = 0x00000200;
    *((int *) 0x0000C5DC) = 0xFFFFFFFF;
  }
  var5 = *((int *) 0x0000C5B8);
  ThreadManForKernel_812346E4 (var5, 0xFFFFF0FF);
  var8 = *((int *) 0x0000C5B8);
  ThreadManForKernel_1FB15A32 (var8, 0x80000000);
  var11 = ((int *) sp)[0];
  if ((var11 & 0x00000200) != 0x00000000)
  {
    sceSyscon_driver_5EDEDED6 ();
    var25 = *((int *) 0x0000C5BC);
  }
  else
  {
    var12 = *((int *) 0x0000C5BC);
  }
  ThreadManForKernel_278C0DF5 (var12, 0x00000000);
  var15 = *((int *) 0x0000C5BC);
  ThreadManForKernel_9FA03CD3 (var15);
  var18 = *((int *) 0x0000C5B8);
  ThreadManForKernel_EF9E4C70 (var18);
  ra = ((int *) sp)[6];
  var21 = ((int *) sp)[5];
  var22 = ((int *) sp)[4];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00004570
 */
void sub_04570 ()
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[3] = s3;
  ((int *) sp)[0] = s0;
  ((int *) sp)[4] = ra;
  var1 = 0x40000000;
  var4 = InterruptManagerForKernel_092968F4 ();
  var5 = *((int *) 0x0000C5DC);
  if (!(var5 <= 0))
  {
    var1 = 0x40000200;
    ThreadManForKernel_7E65B999 (var5);
    *((int *) 0x0000C5DC) = 0xFFFFFFFF;
  }
  var8 = *((int *) 0x0000C5CC);
  var9 = *((int *) 0x0000C5D4);
  var10 = *((int *) 0x0000C5B8);
  var11 = (var8) ? (var1 | 0x00000200) : var1;
  if (!(var9 == 0x00000000))
  {
    *((int *) 0x0000C5D4) = 0x00000000;
    var11 = var11 | 0x00000400;
  }
  ThreadManForKernel_812346E4 (var10, 0xDFFFFFFF);
  var14 = *((int *) 0x0000C5B8);
  ThreadManForKernel_1FB15A32 (var14, var11);
  InterruptManagerForKernel_5F10D406 (var4);
  ra = ((int *) sp)[4];
  var19 = ((int *) sp)[3];
  var20 = ((int *) sp)[2];
  var21 = ((int *) sp)[1];
  var22 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x0000461C
 */
void sub_0461C (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  var1 = arg1;
  ((int *) sp)[0] = s0;
  ((int *) sp)[2] = ra;
  var2 = arg2;
  var3 = ((int *) arg1)[9];
  *((int *) 0x0000C614) = 0xFFFFFFFF;
  *((int *) 0x0000C5F4) = var3;
  *((int *) 0x0000C618) = 0xFFFFFFFF;
  *((int *) 0x0000C61C) = 0xFFFFFFFF;
  *((int *) 0x0000C620) = 0xFFFFFFFF;
  if ((var3 & 0x00000002) == 0x00000000)
  {
    *((int *) 0x0000C60C) = 0xFFFFFFFF;
    *((int *) 0x0000C5F8) = 0x00000000;
    *((int *) 0x0000C5FC) = 0x00000000;
    *((int *) 0x0000C600) = 0xFFFFFFFF;
    *((int *) 0x0000C604) = 0xFFFFFFFF;
    *((int *) 0x0000C608) = 0xFFFFFFFF;
    *((int *) 0x0000C610) = 0xFFFFFFFF;
    var18 = ((int *) arg2)[0];
    var8 = (var18 & 0xFFFFFF00) | (0x00000000 & 0x000000FF);
  }
  else
  {
    var4 = *((int *) 0x0000C5E4);
    *((int *) 0x0000C5F8) = 0x00000001;
    if (var4 == 0x00000000)
    {
      var11 = ((int *) var1)[10];
      *((int *) 0x0000C5FC) = var11;
      var12 = ((int *) var1)[11];
      *((int *) 0x0000C600) = var12;
      var13 = ((int *) var1)[11];
      *((int *) 0x0000C60C) = var13;
      var14 = ((int *) var1)[12];
      *((int *) 0x0000C610) = 0xFFFFFFFF;
      *((int *) 0x0000C608) = var14;
      var17 = sub_05130 ();
      *((int *) 0x0000C604) = var17;
    }
    var5 = ((int *) var2)[0];
    var6 = (var5 & 0xFFFFFF80) | (0x00000000 & 0x0000007F);
    ((int *) var2)[0] = var6;
    var7 = *((int *) 0x0000C604);
    var8 = (var6 | var7) | 0x00000080;
  }
  ((int *) var2)[0] = var8;
  ra = ((int *) sp)[2];
  var9 = ((int *) sp)[1];
  var10 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000046FC
 */
void sub_046FC ()
{
  sp = sp + 0xFFFFFFA0;
  ((int *) sp)[17] = s1;
  ((int *) sp)[16] = s0;
  *((int *) 0x0000C5E8) = 0x00000001;
  *((int *) 0x0000C5C8) = 0x00000000;
  *((int *) 0x0000C5EC) = 0x00000000;
  ((int *) sp)[18] = s2;
  var1 = 0x40000700;
  ((int *) sp)[21] = ra;
  ((int *) sp)[20] = s4;
  ((int *) sp)[19] = s3;
  ((int *) sp)[1] = 0x00000000;
  var4 = scePower_driver_5F5006D2 ();
  if (var4 != 0x00000000)
  {
    var231 = sceSyscon_driver_FD5C58CB ();
    if (((var231 >> 0x00000010) & 0x000000F0) == 0x00000020)
    {
      var236 = sceSyscon_driver_FD5C58CB ();
      if (!(((((var236 >> 16) & 0x000000FF) < 0x00000022)) != 0x00000000))
      {
        var239 = sceSyscon_driver_FD5C58CB ();
        if (!(((((var239 >> 16) & 0x000000FF) < 0x00000026)) == 0x00000000))
        {
          var242 = sceSyscon_driver_08234E6D (0x00000004, 0x0000C688);
        }
      }
    }
    sub_056A4 (0x00000001);
    var5 = ((int *) sp)[1];
  }
  else
  {
  case 2:

  label20:
    var5 = ((int *) sp)[1];
  }

  label21:
  while (1) {
    ((int *) sp)[0] = 0x00000000;
    if (var5 == 0x00000000)
    {
      var224 = *((int *) 0x0000C5B8);
      var225 = sp;
      var228 = ThreadManForKernel_30FD48F0 (var224, (var1 | 0x80000000), 0x00000001, var225);
      var13 = 0x00000000;

    label33:
    }
    else
    {
      if (var5 == 0xFFFFFFFF)
      {
        var222 = *((int *) 0x0000C5B8);
        var223 = sp;
      }
      else
      {
        var6 = *((int *) 0x0000C5B8);
        var7 = sp;
        var8 = sp + 0x00000004;
      }
      var11 = ThreadManForKernel_402FCF22 (var6, (var1 | 0x90000000), 0x00000001, var7, var8);
      var12 = ((int *) sp)[0];
      var13 = var11;
      if ((var12 & 0x10000000) == 0x00000000)
        goto label33;
      var14 = *((int *) 0x0000C5E8);
      if (!(var14 != 0x00000000))
      {
        *((int *) 0x0000C5E8) = 0x00000001;
        *((int *) 0x0000C5EC) = 0x00000000;
        goto label33;
      }
    }
    var15 = ((int *) sp)[0];
    if (!(((var13 >> 0x0000001F) & ((0x00000000 < (var13 ^ 0x800201A8)))) != 0x00000000))
    {
      if (!(var15 < 0))
      {
        if ((var15 & 0x00000200) != 0x00000000)
        {
          sceSyscon_driver_5EDEDED6 ();
          var212 = *((int *) 0x0000C5B8);
          ThreadManForKernel_812346E4 (var212, 0xFFFFFDFF);
          var15 = ((int *) sp)[0];
          if ((var15 & 0x40000000) != 0x00000000)
          {

          label47:
            if ((var15 & 0x40000000) != 0x00000000)
            {
              sub_056A4 (0x00000001);
              var207 = *((int *) 0x0000C5B8);
              ThreadManForKernel_812346E4 (var207, 0xBFFFFFFF);
              var1 = 0x60000100;
              *((int *) 0x0000C5C8) = 0x00000001;
              ((int *) sp)[1] = 0xFFFFFFFF;
              goto label20;
            }
            else
            {
              if ((var15 & 0x20000000) != 0x00000000)
              {
                var202 = *((int *) 0x0000C5B8);
                ThreadManForKernel_812346E4 (var202, 0xDFFFFFFF);
                var1 = 0x40000700;
                *((int *) 0x0000C5F8) = 0x00000000;
                *((int *) 0x0000C5EC) = 0x00000000;
                *((int *) 0x0000C5C8) = 0x00000000;

              label278:
                ((int *) sp)[1] = 0x00000000;
                goto label20;
              }
              else
              {
                if ((var15 & 0x00000100) != 0x00000000)
                {
                  sceSyscon_driver_27F94EE6 ();
                  var197 = *((int *) 0x0000C5B8);
                  ThreadManForKernel_812346E4 (var197, 0xFFFFFEFF);
                  ThreadManForKernel_CEADEB47 (0x0016E360);
                  var16 = *((int *) 0x0000C5C8);
                }
                else
                {
                  var16 = *((int *) 0x0000C5C8);
                }
                var5 = ((int *) sp)[1];
                if (var16 != 0x00000000)
                  continue;
                var19 = sceSyscon_driver_A3406117 ();
                var20 = ((int *) sp)[0];
                var21 = var19;
                if ((var20 & 0x00000800) == 0x00000000)
                {
                  if ((var20 & 0x00000400) != 0x00000000)
                  {
                    *((int *) 0x0000C5D8) = 0x00000000;
                    sceSyscon_driver_2BE8EBC2 (0x00000000);
                    sub_056A4 (0x00000001);
                    var194 = *((int *) 0x0000C5B8);

                  label111:
                    ThreadManForKernel_812346E4 (var23, 0xFFFFF7FF);

                  label113:
                    var26 = *((int *) 0x0000C5F8);
                  }
                  else
                  {
                    var176 = *((int *) 0x0000C624);
                    if (var176 == 0x00000002)
                    {
                      *((int *) 0x0000C624) = 0x00000000;
                      sub_056A4 (0x00000001);
                      goto label113;
                    }
                    else
                    {
                      var177 = *((int *) 0x0000C5D4);
                      if (!(var177 == 0x00000000))
                      {
                        var178 = *((int *) 0x0000C5F0);
                        if (!(var178 == var19))
                        {
                          if (var19 == 0x00000000)
                          {
                            sceSyscon_driver_2BE8EBC2 (0x00000006);
                            var187 = *((int *) 0x0000C608);
                            var181 = 0x00000000;
                            if (!(((var187 < 0x000004E3)) == 0x00000000))
                            {
                              var181 = 0x00000001;
                            }
                          }
                          else
                          {
                            sceSyscon_driver_2BE8EBC2 (0x00000004);
                            var181 = 0x00000001;
                          }
                          sub_056A4 (var181);
                        }
                      }
                      if (var21 == 0x00000000)
                        goto label113;
                      var184 = *((int *) 0x0000C5D8);
                      if (var184 != 0x00000000)
                      {
                        *((int *) 0x0000C5D8) = 0x00000000;
                        goto label113;
                      }
                      else
                      {
                        var26 = *((int *) 0x0000C5F8);
                      }
                    }
                  }
                }
                else
                {
                  if (var19 != 0x00000000)
                  {
                    sceSyscon_driver_2BE8EBC2 (0x00000004);
                    var170 = 0x00000001;

                  label107:
                    sub_056A4 (var170);
                    var173 = *((int *) 0x0000C5B8);
                  }
                  else
                  {
                    var22 = *((int *) 0x0000C624);
                    var23 = *((int *) 0x0000C5B8);
                    if (var22 == 0x00000000)
                    {
                      sceSyscon_driver_2BE8EBC2 (0x00000006);
                      var169 = *((int *) 0x0000C608);
                      if (((var169 < 0x000004E3)) != 0x00000000)
                      {
                        var170 = 0x00000001;
                      }
                      else
                      {
                        var170 = 0x00000000;
                      }
                      goto label107;
                    }
                  }
                  goto label111;
                }
                ((int *) sp)[1] = 0x004C4B40;
                if (var26 != 0x00000000)
                {
                  if (var26 == 0x00000001)
                  {
                    ((int *) sp)[1] = 0x00004E20;

                  label130:

                  label131:
                    var28 = *((int *) 0x0000C5E8);
                  }
                  else
                  {
                    if (var26 != 0x00000002)
                    {
                      goto label131;
                    }
                    else
                    {
                      var160 = *((int *) 0x0000C5E4);
                      if (var160 != 0x00000000)
                      {
                        var28 = *((int *) 0x0000C5E8);
                      }
                      else
                      {
                        var163 = sub_05130 ();
                        var164 = *((int *) 0x0000C604);
                        if (var164 == var163)
                        {
                          *((int *) 0x0000C604) = var164;
                          goto label130;
                        }
                        else
                        {
                          *((int *) 0x0000C604) = var163;
                          sub_00BE0 (0x0000007F, (var163 | 0x00000080), 0x00000000);
                        }
                        goto label131;
                      }
                    }
                  }
                }
                else
                {
                  var27 = *((int *) 0x0000C5EC);
                  if ((((var27 + 0xFFFFFFFE) < 0x0000000B)) != 0x00000000)
                  {
                    *((int *) 0x0000C5EC) = 0x00000000;
                  }
                  goto label130;
                }
                if (var28 == 0x00000000)
                {
                  var29 = *((int *) 0x0000C5EC);
                }
                else
                {
                  ((int *) sp)[1] = 0x00004E20;
                  var29 = *((int *) 0x0000C5EC);
                }
                *((int *) 0x0000C5F0) = var21;
                if (((var29 < 0x0000000C)) == 0x00000000)
                {
                  var5 = ((int *) sp)[1];
                  continue;
                }
                else
                {
                  var30 = ((int *) ((var29 << 0x00000002) + 0x00006FD0))[0];
                  switch () {
                  case 0:
                    *((int *) 0x0000C5EC) = 0x00000001;
                    goto label278;
                  case 1:
                    var31 = sp + 0x00000008;
                    var34 = sceSyscon_driver_22240B41 (var31);
                    if (!(var34 < 0))
                    {
                      var35 = ((int *) sp)[2];
                      *((int *) 0x0000C5F4) = var35;
                      if ((var35 & 0x00000002) == 0x00000000)
                      {
                        var42 = *((int *) 0x0000C5F8);
                        if (var42 != 0x00000000)
                        {
                          *((int *) 0x0000C620) = 0xFFFFFFFF;
                          *((int *) 0x0000C600) = 0xFFFFFFFF;
                          *((int *) 0x0000C604) = 0xFFFFFFFF;
                          *((int *) 0x0000C608) = 0xFFFFFFFF;
                          *((int *) 0x0000C610) = 0xFFFFFFFF;
                          *((int *) 0x0000C60C) = 0xFFFFFFFF;
                          *((int *) 0x0000C614) = 0xFFFFFFFF;
                          *((int *) 0x0000C618) = 0xFFFFFFFF;
                          *((int *) 0x0000C61C) = 0xFFFFFFFF;
                          *((int *) 0x0000C5F8) = 0x00000000;
                          *((int *) 0x0000C5E0) = 0x00000000;
                          *((int *) 0x0000C5FC) = 0x00000000;
                          sub_00BE0 (0x00000080, 0x00000000, 0x00000000);
                          var47 = InterruptManagerForKernel_092968F4 ();
                          var48 = *((int *) 0x0000C5B8);
                          ThreadManForKernel_1FB15A32 (var48, 0x10000000);
                          var51 = *((int *) 0x0000C5B8);
                          ThreadManForKernel_812346E4 (var51, 0xEFFFFFFF);
                          InterruptManagerForKernel_5F10D406 (var47);
                          *((int *) 0x0000C5E8) = 0x00000000;
                        }
                        else
                        {
                          *((int *) 0x0000C5E8) = 0x00000000;
                        }
                        *((int *) 0x0000C5EC) = 0x00000000;
                      }
                      else
                      {
                        var36 = *((int *) 0x0000C5F8);
                        if (var36 != 0x00000000)
                        {
                          var37 = *((int *) 0x0000C5D4);
                        }
                        else
                        {
                          *((int *) 0x0000C5F8) = 0x00000001;
                          ((int *) sp)[1] = 0x00004E20;
                          var37 = *((int *) 0x0000C5D4);
                        }
                        if (var37 == 0x00000000)
                        {
                          if ((var35 & 0x00000080) == 0x00000000)
                          {
                            *((int *) 0x0000C5E0) = 0x00000000;
                          }
                          else
                          {
                            *((int *) 0x0000C5E0) = 0x00000001;
                          }
                          *((int *) 0x0000C5EC) = 0x00000005;
                        }
                        else
                        {
                          *((int *) 0x0000C5EC) = 0x00000003;
                        }
                      }
                    }
                    __asm__ ("cfc0       $s3, $30;"
                      : "=r"(var38));
                    if (!(var38 != 0x00000000))
                    {
                      var39 = *((int *) 0x00000004);
                      if (!(var39 == 0x00000000))
                      {
                        ((int *) var39)[1] = 0x00000001;
                        ((int *) var39)[2] = 0x00000000;
                      }
                    }
                    __asm__ ("cfc0       $s4, $31;"
                      : "=r"(var40));
                    var5 = ((int *) sp)[1];
                    if (var40 != 0x00000000)
                      continue;
                    var41 = *((int *) 0x00000000);
                    if (var41 == 0x00000000)
                    {
                      var5 = ((int *) sp)[1];
                      continue;
                    }
                    else
                    {
                      ((int *) var41)[1] = 0x00000001;
                      ((int *) var41)[2] = 0x00000000;
                      goto label20;
                    }
                  break;
                  case 3:
                    var56 = sp + 0x0000000C;
                    var59 = sceSyscon_driver_D8471760 (0x00000002, var56);
                    var60 = ((int *) sp)[3];
                    if (var59 < 0)
                    {
                      *((int *) 0x0000C5E0) = 0xFFFFFFFF;

                    label234:

                    label239:
                      var62 = 0x00000005;

                    label241:
                      *((int *) 0x0000C5EC) = var62;
                      goto label20;
                    }
                    else
                    {
                      if ((var60 & 0x00000100) == 0x00000000)
                      {
                        *((int *) 0x0000C5E0) = 0x00000000;
                      }
                      else
                      {
                        *((int *) 0x0000C5E0) = 0x00000001;
                      }
                      if ((var60 & 0x00008000) != 0x00000000)
                        goto label239;
                      var61 = *((int *) 0x0000C5F4);
                      var62 = 0x00000005;
                      if ((var61 & 0x00000040) != 0x00000000)
                        goto label241;
                      *((int *) 0x0000C5EC) = 0x00000004;
                      ((int *) sp)[1] = 0x004C4B40;
                      goto label20;
                    }
                    goto label20;
                  case 4:
                    var63 = sp + 0x00000010;
                    var66 = sceSyscon_driver_22240B41 (var63);
                    if (var66 < 0)
                      goto label234;
                    var67 = sp + 0x00000014;
                    var70 = sceSyscon_driver_D8471760 (0x00000002, var67);
                    var71 = ((int *) sp)[5];
                    if (var70 < 0)
                      goto label234;
                    if ((var71 & 0x00008000) != 0x00000000)
                      goto label239;
                    var72 = ((int *) sp)[4];
                    var62 = 0x00000005;
                    if (!((var72 & 0x00000040) != 0x00000000))
                    {
                      *((int *) 0x0000C5D8) = 0x00000001;
                      *((int *) 0x0000C5D4) = 0x00000000;
                      sceSyscon_driver_2BE8EBC2 (0x00000000);
                      sub_056A4 (0x00000001);
                      goto label239;
                    }
                    goto label241;
                  case 5:
                    var77 = *((int *) 0x0000C5E4);
                    if (var77 != 0x00000000)
                    {
                      var102 = sp + 0x00000020;
                      var105 = sceSyscon_driver_38DA2411 (var102);
                      if (var105 < 0)
                      {
                        var111 = ((int *) sp)[8];

                      label180:
                        var112 = *((int *) 0x0000C5F8);
                        if (var112 == 0x00000000)
                        {
                          var5 = ((int *) sp)[1];
                          continue;
                        }
                        else
                        {
                          *((int *) 0x0000C620) = 0xFFFFFFFF;
                          *((int *) 0x0000C600) = 0xFFFFFFFF;
                          *((int *) 0x0000C604) = 0xFFFFFFFF;
                          *((int *) 0x0000C608) = 0xFFFFFFFF;
                          *((int *) 0x0000C610) = 0xFFFFFFFF;
                          *((int *) 0x0000C60C) = 0xFFFFFFFF;
                          *((int *) 0x0000C614) = 0xFFFFFFFF;
                          *((int *) 0x0000C618) = 0xFFFFFFFF;
                          *((int *) 0x0000C61C) = 0xFFFFFFFF;
                          *((int *) 0x0000C5F8) = 0x00000000;
                          *((int *) 0x0000C5E0) = 0x00000000;
                          *((int *) 0x0000C5FC) = 0x00000000;
                          sub_00BE0 (0x00000080, 0x00000000, 0x00000000);
                          var117 = InterruptManagerForKernel_092968F4 ();
                          var118 = *((int *) 0x0000C5B8);
                          var94 = var117;
                          ThreadManForKernel_1FB15A32 (var118, 0x10000000);
                          var121 = *((int *) 0x0000C5B8);

                        label208:
                          ThreadManForKernel_812346E4 (var97, 0xEFFFFFFF);
                          InterruptManagerForKernel_5F10D406 (var94);
                          var5 = ((int *) sp)[1];
                          continue;
                        }
                      }
                      else
                      {
                        var106 = ((int *) sp)[8];
                        var5 = ((int *) sp)[1];
                        if (var106 == 0x00000000)
                          continue;
                        *((int *) 0x0000C620) = var106;
                        var109 = sub_0524C (var106);
                        var110 = *((int *) 0x0000C5F8);
                        *((int *) 0x0000C604) = var109;
                        if (var110 == 0x00000001)
                        {
                          *((int *) 0x0000C5F8) = 0x00000002;
                        }
                        *((int *) 0x0000C5E8) = 0x00000000;
                        *((int *) 0x0000C5EC) = 0x00000000;
                        goto label20;
                      }
                    }
                    else
                    {
                      var78 = sp + 0x00000018;
                      var79 = sp + 0x0000001C;
                      var82 = sceSyscon_driver_85F5F601 (var78, var79);
                      var83 = ((int *) sp)[7];
                      if (var82 < 0)
                      {
                        var87 = *((int *) 0x0000C5F8);
                        if (var87 == 0x00000000)
                        {
                          var5 = ((int *) sp)[1];
                          continue;
                        }
                        else
                        {
                          *((int *) 0x0000C620) = 0xFFFFFFFF;
                          *((int *) 0x0000C5F8) = 0x00000000;
                          *((int *) 0x0000C5E0) = 0x00000000;
                          *((int *) 0x0000C5FC) = 0x00000000;
                          *((int *) 0x0000C600) = 0xFFFFFFFF;
                          *((int *) 0x0000C604) = 0xFFFFFFFF;
                          *((int *) 0x0000C608) = 0xFFFFFFFF;
                          *((int *) 0x0000C610) = 0xFFFFFFFF;
                          *((int *) 0x0000C60C) = 0xFFFFFFFF;
                          *((int *) 0x0000C614) = 0xFFFFFFFF;
                          *((int *) 0x0000C618) = 0xFFFFFFFF;
                          *((int *) 0x0000C61C) = 0xFFFFFFFF;

                        label201:
                          sub_00BE0 (0x00000080, 0x00000000, 0x00000000);
                          var92 = InterruptManagerForKernel_092968F4 ();
                          var93 = *((int *) 0x0000C5B8);
                          var94 = var92;
                          ThreadManForKernel_1FB15A32 (var93, 0x10000000);
                          var97 = *((int *) 0x0000C5B8);
                          goto label208;
                        }
                      }
                      else
                      {
                        var84 = *((int *) 0x0000C60C);
                        *((int *) 0x0000C600) = var83;
                        var85 = ((int *) sp)[6];
                        *((int *) 0x0000C5FC) = var85;
                        if (!(((var84 < var83)) == 0x00000000))
                        {
                          var86 = *((int *) 0x0000C5F4);
                          *((int *) 0x0000C60C) = var83;
                          if (!((var86 & 0x00000080) == 0x00000000))
                          {
                            *((int *) 0x0000C600) = (var83 + 0xFFFFFFFF);
                          }
                        }
                        var62 = 0x00000006;
                        goto label241;
                      }
                    }
                  case 6:
                    var122 = *((int *) 0x0000C608);
                    var123 = 0x00000007;
                    if (var122 < 0)
                    {
                      var124 = sp + 0x00000024;
                      var127 = sceSyscon_driver_4C871BEA (var124);
                      if (var127 < 0)
                        goto label180;
                      *((int *) 0x0000C5EC) = 0x00000007;
                      var128 = ((int *) sp)[9];
                      *((int *) 0x0000C608) = var128;
                      goto label20;
                    }
                    else
                    {

                    label174:
                      *((int *) 0x0000C5EC) = var123;
                      goto label278;
                    }
                  case 7:
                    var129 = *((int *) 0x0000C610);
                    if (var129 < 0)
                    {
                      var130 = sp + 0x00000028;
                      var133 = sceSyscon_driver_68AF19F1 (var130);
                      if (var133 < 0)
                        goto label180;
                      *((int *) 0x0000C5EC) = 0x00000008;
                      var134 = ((int *) sp)[10];
                      *((int *) 0x0000C610) = var134;
                      goto label20;
                    }
                    else
                    {
                      var123 = 0x00000008;
                      goto label174;
                    }
                  case 8:
                    var137 = sceSyscon_driver_A3406117 ();
                    if (var137 == 0x00000000)
                    {
                      var138 = sp + 0x0000002C;
                      var141 = sceSyscon_driver_4D5A19BB (var138);
                      if (var141 < 0)
                      {

                      label158:
                        var143 = *((int *) 0x0000C5F8);
                        if (var143 == 0x00000000)
                        {
                          var5 = ((int *) sp)[1];
                          continue;
                        }
                        else
                        {
                          *((int *) 0x0000C620) = 0xFFFFFFFF;
                          *((int *) 0x0000C5F8) = 0x00000000;
                          *((int *) 0x0000C5E0) = 0x00000000;
                          *((int *) 0x0000C5FC) = 0x00000000;
                          *((int *) 0x0000C600) = 0xFFFFFFFF;
                          *((int *) 0x0000C604) = 0xFFFFFFFF;
                          *((int *) 0x0000C608) = 0xFFFFFFFF;
                          *((int *) 0x0000C610) = 0xFFFFFFFF;
                          *((int *) 0x0000C60C) = 0xFFFFFFFF;
                          *((int *) 0x0000C614) = 0xFFFFFFFF;
                          *((int *) 0x0000C618) = 0xFFFFFFFF;
                          *((int *) 0x0000C61C) = 0xFFFFFFFF;
                          goto label201;
                        }
                      }
                      else
                      {
                        *((int *) 0x0000C5EC) = 0x00000009;
                        var142 = ((int *) sp)[11];
                        *((int *) 0x0000C614) = var142;
                        goto label20;
                      }
                    }
                    else
                    {
                      *((int *) 0x0000C5EC) = 0x00000009;
                      *((int *) 0x0000C614) = 0xFFFFFFFF;
                      goto label278;
                    }
                  case 9:
                    var144 = sp + 0x00000030;
                    var147 = sceSyscon_driver_CE8B6633 (var144);
                    if (var147 < 0)
                      goto label158;
                    *((int *) 0x0000C5EC) = 0x0000000A;
                    var148 = ((int *) sp)[12];
                    *((int *) 0x0000C618) = var148;
                    goto label20;
                  case 10:
                    var149 = sp + 0x00000034;
                    var152 = sceSyscon_driver_483088B0 (var149);
                    if (var152 < 0)
                      goto label158;
                    *((int *) 0x0000C5EC) = 0x0000000B;
                    var153 = ((int *) sp)[13];
                    *((int *) 0x0000C61C) = var153;
                    goto label20;
                  case 11:
                    var154 = sp + 0x00000038;
                    var157 = sceSyscon_driver_A7DB34BB (var154);
                    if (var157 < 0)
                      goto label158;
                    var158 = ((int *) sp)[14];
                    var159 = *((int *) 0x0000C5F8);
                    *((int *) 0x0000C620) = var158;
                    if (var159 == 0x00000001)
                    {
                      *((int *) 0x0000C5F8) = 0x00000002;
                    }
                    *((int *) 0x0000C5E8) = 0x00000000;
                    *((int *) 0x0000C5EC) = 0x00000000;
                    goto label20;
                  }
                }
              }
            }
          }
          else
          {
            ThreadManForKernel_CEADEB47 (0x0016E360);
            var5 = ((int *) sp)[1];
            continue;
          }
        }
        else
        goto label47;
        goto label21;
      }
    }
    ra = ((int *) sp)[21];
    var217 = ((int *) sp)[20];
    var218 = ((int *) sp)[19];
    var219 = ((int *) sp)[18];
    var220 = ((int *) sp)[17];
    var221 = ((int *) sp)[16];
    sp = sp + 0x00000060;
    return;
  }
  goto label20;
}

/**
 * Subroutine at address 0x00005130
 */
int sub_05130 ()
{
  var1 = *((int *) 0x0000C608);
  var2 = *((int *) 0x0000C60C);
  var3 = (var1 * 0x0000005A);
  var4 = ((hi (var3 * 0x51EB851F)) >> 0x00000005) - (var3 >> 0x0000001F);
  var5 = *((int *) 0x0000C600);
  if (!(((var4 < var2)) == 0x00000000))
  {
    var6 = (((var2 << 0x00000001) + var2) << 0x00000005) - var2;
    var4 = ((hi (var6 * 0x51EB851F)) >> 0x00000005) - (var6 >> 0x0000001F);
  }
  var7 = *((int *) 0x0000C5C0);
  var8 = 0x00000000;
  if (!(((var7 < var5)) == 0x00000000))
  {
    var9 = *((int *) 0x0000C5C4);
    if (((var9 < var5)) != 0x00000000)
    {
      if (var4 == 0x00000000)
      {
        __asm__ ("break      0x00007;");
      }
      var13 = ((var5 * 0x00000064) / var4);
      var12 = var13;
      if (!(((var13 < var11)) == 0x00000000))
      {
        if (var1 == 0x00000000)
        {
          __asm__ ("break      0x00007;");
        }

      label15:
        var12 = var11;
      }
    }
    else
    {
      var10 = var9 - var7;
      if (var10 == 0x00000000)
      {
        __asm__ ("break      0x00007;");
      }
      goto label15;
    }
    if (var12 < 0)
    {
      var8 = 0x00000000;
    }
    else
    {
      var8 = MIN (var12, 0x00000064);
    }
  }
  return var8;
}

/**
 * Subroutine at address 0x0000524C
 */
int sub_0524C (int arg1)
{
  var1 = 0x00000000;
  if (!(arg1 <= 0))
  {
    if (((arg1 < 0x00000C1C)) != 0x00000000)
    {
    }
    else
    {
      if (!(((arg1 < 0x00000CE4)) != 0x00000000))
      {
        if (!(((arg1 < 0x00000D48)) != 0x00000000))
        {
          var1 = 0x00000002;
          if (!(((arg1 < 0x00000DAC)) != 0x00000000))
          {
            var1 = 0x00000004;
            if (!(((arg1 < 0x00000E10)) != 0x00000000))
            {
              var1 = 0x0000000C;
              if (!(((arg1 < 0x00000E74)) != 0x00000000))
              {
                var1 = 0x0000001E;
                if (!(((arg1 < 0x00000ED8)) != 0x00000000))
                {
                  var1 = 0x0000003C;
                  if (!(((arg1 < 0x00000FA0)) != 0x00000000))
                  {
                    var1 = 0x0000005A;
                    if (!(((arg1 < 0x00000FD2)) != 0x00000000))
                    {
                      var1 = !(((arg1 < 0x00001036))) ? 0x00000064 : 0x0000005A;
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  return var1;
}

/**
 * Subroutine at address 0x000052C8
 */
int scePower_driver_5F5006D2 ()
{
  var1 = *((int *) 0x0000C5D0);
  return var1;
}

/**
 * Subroutine at address 0x000052D4
 */
void scePower_driver_10CE273F ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  ((int *) sp)[2] = s2;
  ((int *) sp)[3] = ra;
  var3 = InterruptManagerForKernel_092968F4 ();
  var4 = *((int *) 0x0000C5CC);
  if (!(var4 != 0x00000000))
  {
    var5 = *((int *) 0x0000C5DC);
    if (!(var5 <= 0))
    {
      ThreadManForKernel_7E65B999 (var5);
      *((int *) 0x0000C5DC) = 0xFFFFFFFF;
    }
    var8 = *((int *) 0x0000C5B8);
    ThreadManForKernel_812346E4 (var8, 0xFFFFFDFF);
    var11 = *((int *) 0x0000C5B8);
    ThreadManForKernel_1FB15A32 (var11, 0x00000100);
  }
  var14 = *((int *) 0x0000C5CC);
  *((int *) 0x0000C5CC) = (var14 + 0x00000001);
  var17 = InterruptManagerForKernel_092968F4 ();
  var18 = *((int *) 0x0000C5B8);
  ThreadManForKernel_1FB15A32 (var18, 0x10000000);
  var21 = *((int *) 0x0000C5B8);
  ThreadManForKernel_812346E4 (var21, 0xEFFFFFFF);
  InterruptManagerForKernel_5F10D406 (var17);
  InterruptManagerForKernel_5F10D406 (var3);
  ra = ((int *) sp)[3];
  var28 = ((int *) sp)[2];
  var29 = ((int *) sp)[1];
  var30 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00005394
 */
void scePower_driver_EF751B4A ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  ((int *) sp)[2] = s2;
  ((int *) sp)[3] = ra;
  var3 = InterruptManagerForKernel_092968F4 ();
  var4 = *((int *) 0x0000C5CC);
  var5 = var4 + 0xFFFFFFFF;
  if (!(var4 <= 0))
  {
    *((int *) 0x0000C5CC) = var5;
    if (var5 == 0x00000000)
    {
      var22 = *((int *) 0x0000C5B8);
      ThreadManForKernel_812346E4 (var22, 0xFFFFFEFF);
      var27 = ThreadManForKernel_6652B8CA (0x004C4B40, 0x00005EA4, 0x00000000);
      *((int *) 0x0000C5DC) = var27;
    }
  }
  var8 = InterruptManagerForKernel_092968F4 ();
  var9 = *((int *) 0x0000C5B8);
  ThreadManForKernel_1FB15A32 (var9, 0x10000000);
  var12 = *((int *) 0x0000C5B8);
  ThreadManForKernel_812346E4 (var12, 0xEFFFFFFF);
  InterruptManagerForKernel_5F10D406 (var8);
  InterruptManagerForKernel_5F10D406 (var3);
  ra = ((int *) sp)[3];
  var19 = ((int *) sp)[2];
  var20 = ((int *) sp)[1];
  var21 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x0000544C
 */
void sub_0544C (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  ((int *) sp)[3] = ra;
  ((int *) sp)[2] = s2;
  if (arg1 != 0x00000000)
  {
    var6 = InterruptManagerForKernel_092968F4 ();
    var7 = *((int *) 0x0000C5CC);
    if (!(var7 <= 0))
    {
      var8 = *((int *) 0x0000C5DC);
      if (!(var8 <= 0))
      {
        ThreadManForKernel_7E65B999 (var8);
        *((int *) 0x0000C5DC) = 0xFFFFFFFF;
      }
      var11 = *((int *) 0x0000C5B8);
      ThreadManForKernel_812346E4 (var11, 0xFFFFFDFF);
      var14 = *((int *) 0x0000C5B8);
      ThreadManForKernel_1FB15A32 (var14, 0x00000100);
    }
    InterruptManagerForKernel_5F10D406 (var6);
    ra = ((int *) sp)[3];
  }
  else
  {
    ra = ((int *) sp)[3];
  }
  var1 = ((int *) sp)[2];
  var2 = ((int *) sp)[1];
  var3 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000054E0
 */
void scePower_driver_72D1B53A ()
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var1 = 0x80000004;
  var2 = *((int *) 0x0000C5D0);
  ((int *) sp)[4] = ra;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  if (!(var2 == 0x00000000))
  {
    var3 = *((int *) 0x0000C5C8);
    var1 = 0x00000000;
    if (var3 == 0x00000000)
    {
      var10 = InterruptManagerForKernel_092968F4 ();
      var11 = *((int *) 0x0000C5D4);
      if (var11 == 0x00000000)
      {
        *((int *) 0x0000C5D4) = 0x00000001;
        var16 = sceSyscon_driver_A3406117 ();
        if (!(var16 != 0x00000000))
        {
          var17 = *((int *) 0x0000C5B8);
          ThreadManForKernel_1FB15A32 (var17, 0x00000800);
          var20 = *((int *) 0x0000C5B8);
          ThreadManForKernel_812346E4 (var20, 0xFFFFFBFF);
        }
      }
      InterruptManagerForKernel_5F10D406 (var10);
      var1 = var11;
    }
  }
  ra = ((int *) sp)[4];
  var4 = ((int *) sp)[3];
  var5 = ((int *) sp)[2];
  var6 = ((int *) sp)[1];
  var7 = ((int *) sp)[0];
  sp = sp + 0x00000020;
  return;
}

/**
 * Subroutine at address 0x00005590
 */
void scePower_driver_7EAA4247 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  ((int *) sp)[3] = ra;
  ((int *) sp)[2] = s2;
  var1 = *((int *) 0x0000C5D0);
  var2 = 0x80000004;
  if (!(var1 == 0x00000000))
  {
    var5 = InterruptManagerForKernel_092968F4 ();
    var6 = *((int *) 0x0000C5D4);
    if (!(var6 == 0x00000000))
    {
      var7 = *((int *) 0x0000C624);
      *((int *) 0x0000C5D4) = 0x00000000;
      var8 = 0xFFFFFFFF;
      if (var7 == 0x00000000)
      {
        *((char *) 0x0000C634) = 0x00000021;
        *((char *) 0x0000C635) = 0x00000003;
        *((char *) 0x0000C636) = 0x00000004;
        var33 = sceSyscon_driver_3AC3D2A4 (0x0000C628, 0x00000001);
        var8 = var33;
        if (var33 < 0)
        {
          var34 = *((int *) 0x0000C5B8);

        label13:
          ThreadManForKernel_1FB15A32 (var9, 0x00000400);
          var30 = *((int *) 0x0000C5B8);
        }
        else
        {
          *((int *) 0x0000C624) = 0x00000001;
          *((int *) 0x0000C5D8) = 0x00000000;

        label12:
          var9 = *((int *) 0x0000C5B8);
          if (var8 < 0)
            goto label13;
        }
      }
      else
      goto label12;
      ThreadManForKernel_812346E4 (var9, 0xFFFFF7FF);
    }
    var14 = InterruptManagerForKernel_092968F4 ();
    var15 = *((int *) 0x0000C5B8);
    ThreadManForKernel_1FB15A32 (var15, 0x10000000);
    var18 = *((int *) 0x0000C5B8);
    ThreadManForKernel_812346E4 (var18, 0xEFFFFFFF);
    InterruptManagerForKernel_5F10D406 (var14);
    InterruptManagerForKernel_5F10D406 (var5);
    var2 = 0x00000000;
  }
  ra = ((int *) sp)[3];
  var25 = ((int *) sp)[2];
  var26 = ((int *) sp)[1];
  var27 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000056A4
 */
void sub_056A4 (int arg1)
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[1] = ra;
  var3 = scePower_driver_5F5006D2 ();
  var4 = 0x00000000;
  if (var3 != 0x00000000)
  {
    var8 = sceSyscon_driver_FD5C58CB ();
    if (((var8 >> 0x00000010) & 0x000000F0) != 0x00000020)
    {
      var4 = 0x00000000;
    }
    else
    {
      var11 = sceSyscon_driver_FD5C58CB ();
      var4 = 0x00000000;
      if (!(((((var11 >> 16) & 0x000000FF) < 0x00000022)) != 0x00000000))
      {
        var14 = sceSyscon_driver_FD5C58CB ();
        var4 = 0x00000000;
        if (!(((((var14 >> 16) & 0x000000FF) < 0x00000026)) == 0x00000000))
        {
          var17 = InterruptManagerForKernel_092968F4 ();
          var18 = *((unsigned char *) 0x0000C68F);
          if (arg1 == 0x00000000)
          {
            var19 = (var18 & 0x000000F8) | 0x00000004;
          }
          else
          {
            var19 = (var18 & 0x000000F8) | 0x00000005;
          }
          *((char *) 0x0000C68F) = var19;
          InterruptManagerForKernel_5F10D406 (var17);
          var24 = sceSyscon_driver_992C22C2 (0x00000004, 0x0000C688);
          var4 = var24;
        }
      }
    }
  }
  ra = ((int *) sp)[1];
  var5 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00005774
 */
int scePower_driver_67492C52 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var1 = *((int *) 0x0000C5F8);
  ((int *) sp)[1] = s1;
  var2 = 0x802B0100;
  var3 = k1;
  ((int *) sp)[2] = ra;
  k1 = k1 << 0x0000000B;
  if (var1 == 0x00000000)
  {

  label15:
    k1 = var3;
  }
  else
  {
    var2 = 0x802B0101;
    if (var1 == 0x00000001)
      goto label15;
    var6 = sceSyscon_driver_A3406117 ();
    if (var6 == 0x00000000)
    {
      var11 = *((int *) 0x0000C5D8);
      var2 = 0x00000003;
      if (var11 != 0x00000000)
        goto label15;
      var12 = *((int *) 0x0000C5D4);
      var2 = 0x00000000;
      if (var12 == 0x00000000)
        goto label15;
      var13 = *((int *) 0x0000C5F4);
      k1 = var3;
      if (!((var13 & 0x00000040) == 0x00000000))
      {
        var14 = *((int *) 0x0000C5E0);
        var2 = 0x00000001;
        if (!(var14 != 0x00000000))
        {
          var2 = 0x00000000;
        }
      }
    }
    else
    {
      var7 = *((int *) 0x0000C5CC);
      var2 = 0x00000002;
      if (!(var7 != 0x00000000))
      {
        var8 = *((int *) 0x0000C5F4);
        var2 = (var8 >> 7) & 0x00000001;
      }
      goto label15;
    }
  }
  ra = ((int *) sp)[2];
  var9 = ((int *) sp)[1];
  var10 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return var2;
}

/**
 * Subroutine at address 0x0000582C
 */
void scePower_driver_88C79735 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  var1 = k1;
  k1 = k1 << 0x0000000B;
  ((int *) sp)[2] = s2;
  ((int *) sp)[3] = ra;
  ((int *) sp)[0] = s0;
  var4 = sceSyscon_driver_A3406117 ();
  if (var4 != 0x00000000)
  {
    s0 = 0x00000000;

  label17:
  }
  else
  {
    var5 = *((int *) 0x0000C5E4);
    if (var5 == 0x00000000)
    {
      var15 = scePower_driver_41ADFF48 ();
      if (var15 < 0)
      {
        s0 = 0x00000000;
      }
      else
      {
        var16 = *((int *) 0x0000C5C0);
        s0 = (var15 < var16);
      }
      goto label17;
    }
    else
    {
      if (!(var5 == 0x00000001))
        goto label17;
      var11 = sceSyscon_driver_204F23FF ();
      if (!((var11 & 0x00000008) != 0x00000000))
      {
        var12 = *((int *) 0x0000C620);
        s0 = !(((var12 < 0x00000000))) ? ((var12 < 0x00000D48)) : 0x00000000;
        goto label17;
      }
    }
  }
  k1 = var1;
  ra = ((int *) sp)[3];
  var6 = ((int *) sp)[2];
  var7 = ((int *) sp)[1];
  var8 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x000058DC
 */
int scePower_driver_41ADFF48 ()
{
  var1 = *((int *) 0x0000C5F8);
  var2 = 0x802B0100;
  if (!(var1 == 0x00000000))
  {
    var2 = 0x802B0101;
    if (!(var1 == 0x00000001))
    {
      var2 = *((int *) 0x0000C600);
    }
  }
  return var2;
}

/**
 * Subroutine at address 0x00005910
 */
void scePower_driver_C79F9157 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[3] = ra;
  ((int *) sp)[2] = s2;
  ((int *) sp)[1] = s1;
  ((int *) sp)[0] = s0;
  var3 = sceSyscon_driver_A3406117 ();
  var4 = 0x00000000;
  if (!(var3 != 0x00000000))
  {
    var5 = *((int *) 0x0000C5E4);
    if (var5 != 0x00000000)
    {
      var4 = s0;
    }
    else
    {
      var8 = scePower_driver_41ADFF48 ();
      var4 = var8;
      if (!(var8 < 0))
      {
        var9 = *((int *) 0x0000C5C0);
        var4 = 0x00000000;
        if (!(((var8 < var9)) != 0x00000000))
        {
          var10 = *((int *) 0x0000C5D4);
          if (var10 == 0x00000000)
          {
            var21 = *((int *) 0x0000C61C);
            if (var21 < 0)
            {

            label24:
              var15 = *((int *) 0x0000C5C0);
              var16 = *((int *) 0x0000C61C);
              var17 = var8 - var15;
              var18 = 0x00000000 - var16;
              if (var18 == 0x00000000)
              {
                __asm__ ("break      0x00007;");
              }
              var20 = *((int *) 0x0000C614);
              var4 = (MAX ((!(((var20 < 0x00000000))) ? (MIN (var19, var20)) : var19), 0x00000001));
            }
            else
            {
              var24 = InterruptManagerForKernel_092968F4 ();
              var25 = *((int *) 0x0000C5B8);
              ThreadManForKernel_1FB15A32 (var25, 0x10000000);
              var28 = *((int *) 0x0000C5B8);
              ThreadManForKernel_812346E4 (var28, 0xEFFFFFFF);
              InterruptManagerForKernel_5F10D406 (var24);
              var4 = 0x802B0101;
            }
          }
          else
          {
            var11 = *((int *) 0x0000C61C);
            if (var11 < 0)
              goto label24;
          }
        }
      }
    }
  }
  ra = ((int *) sp)[3];
  var12 = ((int *) sp)[2];
  var13 = ((int *) sp)[1];
  var14 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00005A30
 */
void scePower_driver_40870DAC ()
{
  var1 = *((int *) 0x0000C5E4);
  var2 = 0x80000004;
  if (!(var1 != 0x00000000))
  {
    var3 = *((int *) 0x0000C5F8);
    var2 = 0x802B0100;
    if (!(var3 == 0x00000000))
    {
      var2 = 0x802B0101;
      if (!(var3 == 0x00000001))
      {
        var2 = *((int *) 0x0000C618);
      }
    }
  }
  return;
}

/**
 * Subroutine at address 0x00005A74
 */
void scePower_driver_993B8C4A (int arg1)
{
  var1 = *((int *) 0x0000C5E4);
  var2 = k1 << 0x0000000B;
  var3 = 0x80000004;
  if (!(var1 != 0x00000000))
  {
    var4 = 0x80000023;
    if (!((var2 & arg1) < 0))
    {
      var5 = *((int *) 0x0000C5F8);
      var4 = 0x802B0100;
      if (!(var5 == 0x00000000))
      {
        var4 = 0x802B0101;
        if (!(var5 == 0x00000001))
        {
          var6 = *((int *) 0x0000C61C);
          var4 = 0x00000000;
          ((int *) arg1)[0] = var6;
        }
      }
    }
    var3 = var4;
  }
  return;
}

/**
 * Subroutine at address 0x00005AD8
 */
void scePower_driver_8432901E ()
{
  var1 = *((int *) 0x0000C5E4);
  var2 = 0x80000004;
  if (!(var1 != 0x00000000))
  {
    var3 = *((int *) 0x0000C5F8);
    var2 = 0x802B0100;
    if (!(var3 == 0x00000000))
    {
      var2 = 0x802B0101;
      if (!(var3 == 0x00000001))
      {
        var2 = *((int *) 0x0000C610);
      }
    }
  }
  return;
}

/**
 * Subroutine at address 0x00005B1C
 */
void sub_05B1C (int arg1, int arg2)
{
  sp = sp + 0xFFFFFFE0;
  ((int *) sp)[4] = s4;
  ((int *) sp)[0] = s0;
  ((int *) sp)[3] = s3;
  ((int *) sp)[2] = s2;
  ((int *) sp)[5] = ra;
  ((int *) sp)[1] = s1;
  SysclibForKernel_10F3BB61 (0x0000C5B8, 0x00000000, 0x000000D8);
  *((int *) 0x0000C5DC) = 0xFFFFFFFF;
  *((int *) 0x0000C5D0) = arg1;
  *((int *) 0x0000C5E4) = arg2;
  *((int *) 0x0000C5F0) = 0xFFFFFFFF;
  *((int *) 0x0000C608) = 0xFFFFFFFF;
  *((int *) 0x0000C610) = 0xFFFFFFFF;
  var5 = ThreadManForKernel_55C20A00 (0x00006F38, 0x00000001, 0x00000000, 0x00000000);
  *((int *) 0x0000C5B8) = var5;
  var8 = ThreadManForKernel_446D8DE6 (0x00006F38, 0x000046FC, 0x00000040, 0x00000800, 0x00100001, 0x00000000);
  *((int *) 0x0000C5BC) = var8;
  ThreadManForKernel_F475845D (var8, 0x00000000, 0x00000000);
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
 * Subroutine at address 0x00005BF0
 */
void sub_05BF0 (int arg1, int arg2)
{
  *((int *) 0x0000C5C4) = arg2;
  *((int *) 0x0000C5C0) = arg1;
  return;
}

/**
 * Subroutine at address 0x00005C08
 */
int sub_05C08 ()
{
  var1 = *((int *) 0x0000C5C8);
  return ((var1 < 0x00000001));
}

/**
 * Subroutine at address 0x00005C18
 */
void sub_05C18 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[1] = s1;
  ((int *) sp)[3] = ra;
  ((int *) sp)[2] = s2;
  ((int *) sp)[0] = s0;
  var3 = InterruptManagerForKernel_092968F4 ();
  var4 = *((int *) 0x0000C5CC);
  *((int *) 0x0000C5F0) = 0xFFFFFFFF;
  *((int *) 0x0000C5F8) = 0x00000000;
  *((int *) 0x0000C5C8) = 0x00000000;
  var5 = *((int *) 0x0000C5B8);
  ThreadManForKernel_812346E4 (var5, 0xFFFFF5FF);
  var8 = *((int *) 0x0000C5B8);
  ThreadManForKernel_1FB15A32 (var8, ((var4) ? 0x20000100 : 0x20000000));
  var13 = InterruptManagerForKernel_092968F4 ();
  var14 = *((int *) 0x0000C5B8);
  ThreadManForKernel_1FB15A32 (var14, 0x10000000);
  var17 = *((int *) 0x0000C5B8);
  ThreadManForKernel_812346E4 (var17, 0xEFFFFFFF);
  InterruptManagerForKernel_5F10D406 (var13);
  InterruptManagerForKernel_5F10D406 (var3);
  ra = ((int *) sp)[3];
  var24 = ((int *) sp)[2];
  var25 = ((int *) sp)[1];
  var26 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00005CCC
 */
void scePower_driver_0DA940D2 ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  ((int *) sp)[2] = ra;
  ((int *) sp)[1] = s1;
  var3 = InterruptManagerForKernel_092968F4 ();
  var4 = *((int *) 0x0000C5B8);
  ThreadManForKernel_1FB15A32 (var4, 0x10000000);
  var7 = *((int *) 0x0000C5B8);
  ThreadManForKernel_812346E4 (var7, 0xEFFFFFFF);
  InterruptManagerForKernel_5F10D406 (var3);
  ra = ((int *) sp)[2];
  var12 = ((int *) sp)[1];
  var13 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00005D24
 */
void scePower_driver_A641CF3F ()
{
  var1 = *((int *) 0x0000C5C0);
  return;
}

/**
 * Subroutine at address 0x00005D30
 */
void scePower_driver_7B908CAA ()
{
  var1 = *((int *) 0x0000C5C4);
  return;
}

/**
 * Subroutine at address 0x00005D3C
 */
int scePower_driver_872F4ECE ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var1 = k1;
  ((int *) sp)[1] = ra;
  k1 = k1 << 0x0000000B;
  var4 = sceSyscon_driver_A3406117 ();
  k1 = var1;
  ra = ((int *) sp)[1];
  var5 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return var4;
}

/**
 * Subroutine at address 0x00005D68
 */
void scePower_driver_8C873AA7 ()
{
  var1 = *((int *) 0x0000C5F8);
  return;
}

/**
 * Subroutine at address 0x00005D78
 */
void scePower_driver_7A9EA6DE ()
{
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  var3 = scePower_driver_67492C52 ();
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00005DA0
 */
void scePower_driver_FA651CE1 ()
{
  var1 = *((int *) 0x0000C5F8);
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = s0;
  var2 = 0x00000000;
  var3 = k1;
  ((int *) sp)[1] = ra;
  k1 = k1 << 0x0000000B;
  if (var1 == 0x00000002)
  {
    var7 = sceSyscon_driver_1605847F ();
    var2 = var7;
  }
  k1 = var3;
  ra = ((int *) sp)[1];
  var4 = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00005DF0
 */
int scePower_driver_071160B1 ()
{
  var1 = *((int *) 0x0000C5E4);
  return var1;
}

/**
 * Subroutine at address 0x00005DFC
 */
void scePower_driver_003B1E03 ()
{
  var1 = *((int *) 0x0000C5F8);
  var2 = 0x802B0100;
  if (!(var1 == 0x00000000))
  {
    var2 = 0x802B0101;
    if (!(var1 == 0x00000001))
    {
      var2 = *((int *) 0x0000C608);
    }
  }
  return;
}

/**
 * Subroutine at address 0x00005E30
 */
void scePower_driver_31AEA94C ()
{
  var1 = *((int *) 0x0000C5F8);
  var2 = 0x802B0100;
  if (!(var1 == 0x00000000))
  {
    var2 = 0x802B0101;
    if (!(var1 == 0x00000001))
    {
      var2 = *((int *) 0x0000C604);
    }
  }
  return;
}

/**
 * Subroutine at address 0x00005E64
 */
void scePower_driver_F7DE0E81 ()
{
  var1 = *((int *) 0x0000C5F8);
  var2 = 0x802B0100;
  if (!(var1 == 0x00000000))
  {
    var2 = 0x802B0101;
    if (!(var1 == 0x00000001))
    {
      var2 = *((int *) 0x0000C620);
    }
  }
  return;
}

/**
 * Subroutine at address 0x00005E98
 */
void scePower_driver_C730F432 ()
{
  return;
}

/**
 * Subroutine at address 0x00005EA4
 */
void sub_05EA4 ()
{
  var1 = *((int *) 0x0000C5B8);
  *((int *) 0x0000C5DC) = 0xFFFFFFFF;
  sp = sp + 0xFFFFFFF0;
  ((int *) sp)[0] = ra;
  ThreadManForKernel_1FB15A32 (var1, 0x00000200);
  ra = ((int *) sp)[0];
  sp = sp + 0x00000010;
  return;
}

/**
 * Subroutine at address 0x00005ED8
 */
void sub_05ED8 ()
{
  *((int *) 0x0000C624) = 0x00000002;
  return;
}

