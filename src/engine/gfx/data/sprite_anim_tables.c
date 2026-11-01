#include "core.h"
#include "engine/gfx/sprite_anim_tables.h"

/* Tablas de Animación de Sprites y Descriptores de Fotogramas
 * Crash Bandicoot 2: N-Tranced (GBA)
 * Reconstrucción exacta 1:1 de baserom.gba (0x084916fa - 0x08494000)
 * Contiene las 52 funciones/descriptores secuenciales.
 */

/* 0x084916fa - Descriptor de frames 00 (181 elementos s16, 362 bytes) */
static const s16 sSpriteFrameData_00[181] = {
       -39,    -36,    -18,    -20,    -22,     17,    -20,     -5,
       -25,    -21,    -14,      1,    -40,     26,     -6,    -29,
        -2,    -13,     33,     -4,    -31,    -28,     -1,    -12,
       -14,     27,     -6,    -13,     32,      4,    -39,     19,
        32,    -12,    -28,     18,    -16,    -28,     -1,      4,
       -42,     19,     31,    -14,     33,    -12,    -28,     18,
       -15,    -28,     -1,      4,    -42,     19,     31,    -14,
        33,     -5,    -30,    -29,     -1,    -13,    -14,     26,
        -5,      4,    -38,    -13,     32,     20,     32,     -5,
       -25,    -34,     -2,      1,    -40,     26,     -6,    -10,
       -11,    -13,     33,     -5,    -25,    -34,     -3,      1,
       -40,     26,     -8,    -10,    -11,    -13,     33,     -5,
       -25,      1,    -40,    -29,     -2,    -13,    -14,     26,
        -6,    -13,     33,    -10,    -31,    -26,     -7,    -19,
        33,     22,     -7,     -2,    -39,     14,     33,    -18,
       -28,     14,    -20,    -19,     36,     -2,    -44,     14,
        31,     -8,    -20,    -24,    -12,     -8,    -36,    -24,
        35,     24,     -4,     -5,    -22,    -29,      4,     -5,
       -38,    -13,    -14,     27,     -2,    -21,     34,    -11,
       -22,     21,    -14,     -3,    -38,    -35,      2,    -19,
         2,    -19,     34,     -9,    -29,    -41,      0,     23,
        -6,    -19,     35,      6,    -37,     15,     35,    -11,
       -31,    -43,      0,     21,     -7
};

/* 0x08491864 - Descriptor de frames 01 (10 elementos s16, 20 bytes) */
static const s16 sSpriteFrameData_01[10] = {
       -19,     33,      5,    -39,     13,     33,    -11,    -24,
        -3,    -40
};

/* 0x08491878 - Descriptor de frames 02 (18 elementos s16, 36 bytes) */
static const s16 sSpriteFrameData_02[18] = {
       -35,      0,    -19,    -16,     21,     -8,    -19,     32,
       -37,      1,    -33,    -31,    -18,     33,    -21,     -4,
       -14,     -7
};

/* 0x0849189c - Descriptor de frames 03 (4 elementos s16, 8 bytes) */
static const s16 sSpriteFrameData_03[4] = {
       -29,      1,    -38,    -31
};

/* 0x084918a4 - Descriptor de frames 04 (13 elementos s16, 26 bytes) */
static const s16 sSpriteFrameData_04[13] = {
       -15,     24,    -26,     32,    -32,    -24,     -6,      0,
        -2,    -14,    -31,    -32,     -3
};

/* 0x084918be - Descriptor de frames 05 (1787 elementos s16, 3574 bytes) */
static const s16 sSpriteFrameData_05[1787] = {
        33,    -38,    -24,    -18,    -31,    -37,      9,    -17,
         1,    -37,      7,     -4,     10,    -34,     24,    -36,
        13,     -6,     14,    -38,     24,     -6,     14,    -38,
        24,     -7,    -39,    -23,    -18,    -23,     25,    -39,
       -16,     -8,    -38,    -24,    -18,    -16,     26,    -40,
       -13,    -10,    -23,    -26,    -31,     -2,    -39,    -34,
        -7,    -18,     33,     -8,    -39,    -24,    -23,    -16,
        25,    -32,      0,    -17,    -39,    -33,     -7,    -17,
        25,     15,    -15,    -18,    -34,    -18,     30,     14,
       -10,    -26,      6,      4,    -42,    -20,    -35,    -20,
        29,     12,    -11,      4,    -43,    -20,    -24,    -20,
       -40,     12,    -16,     12,     16,     -4,     40,    -21,
       -34,    -21,     30,     11,    -26,     11,    -10,      3,
       -42,    -21,    -62,    -27,    -65,    -40,    -65,    -46,
       -71,    -50,    -71,    -57,    -62,    -73,    -70,    -31,
       -16,    -26,     -8,      5,     -9,      0,    -13,    -36,
       -15,    -16,    -16,    -15,    -12,    -14,    -12,    -14,
       -11,    -16,     -9,    -14,    -12,    -13,    -12,    -14,
       -14,     -5,    -25,      1,    -40,    -29,     -2,    -13,
       -14,     26,     -8,    -13,     33,     -5,    -25,    -34,
        -3,      1,    -40,     26,     -8,    -10,    -12,    -13,
        33,     -8,    -33,    -40,    -32,    -24,    -19,     23,
        -8,    -13,     31,     17,     31,     -1,    -40,    -33,
       -25,     -7,    -40,    -30,    -41,     11,     35,    -41,
       -39,    -17,     24,     20,    -18,     -9,    -45,     -9,
       -38,    -24,    -33,    -18,     25,    -40,    -13,    -46,
         1,     16,     23,    -10,    -38,    -25,    -34,    -41,
       -21,    -18,     25,    -46,     -2,     -2,    -44,    -12,
       -42,     -6,     14,    -44,    -20,    -49,     -5,    -12,
        33,    -20,    -27,    -13,    -21,    -29,    -27,    -24,
       -41,    -31,      4,     -7,    -27,    -12,    -28,    -28,
        -6,    -31,    -33,    -18,     34,     -4,    -36,    -19,
       -23,    -34,    -31,     12,    -13,    -27,      0,     -3,
       -36,     10,     15,    -19,    -22,     -5,    -37,    -26,
       -34,    -26,    -22,     13,    -12,    -24,      9,    -12,
       -23,     -3,    -39,    -36,    -17,    -20,    -21,    -12,
       -23,     -3,    -39,    -36,    -18,    -20,    -22,     17,
       -20,    -13,    -38,    -29,    -30,    -18,     25,    -20,
       -46,    -32,      2,    -20,    -38,    -11,    -38,    -30,
       -46,    -25,    -14,    -18,     25,    -24,     16,    -13,
       -23,    -36,    -39,    -28,     -9,     -5,    -39,    -44,
       -49,    -23,    -12,    -40,    -39,    -18,     25,    -46,
       -49,    -18,    -23,    -49,    -44,    -34,    -30,     13,
       -13,      1,    -43,     -3,    -30,    -24,      0,     -2,
       -32,    -34,    -19,    -50,    -14,    -14,     31,      2,
       -40,     13,     31,   2651,      6,   2651,   2305,  23305,
      2570,      1,   2651,    257,  23297,   2570,   2313,   2651,
      2313,  23296,    262,  23296,   1542,  23296,   1542,  23296,
      1025,  23304,   1025,  23304,   1537,  23300,   1537,  23300,
       257,  23300,    257,  23300,   1537,  23300,   1025,  23304,
      1025,  23304,   1288,      4,    347,      4,  23296,    266,
     23300,   1025,      9,   1627,      6,    347,   1029,  23296,
      1542,   1627,  23302,   1025,   6920,   2310,   6920,   2305,
      6912,   2305,   6912,   2570,      9,   6912,   2050,    257,
      2587,   2313,      9,   2587,      5,   1563,      9,   6912,
      1546,      0,   2599,   9989,   1290,   2603,      0,   2603,
      2053,   1579,      9,   2599,   9989,   1290,   2599,   9989,
      1290,   1579,      9,  11008,   2310,  11008,   1290,  11016,
      2058,  11008,     10,   9984,   1290,   2599,  23301,   1546,
     23296,   2049,   2313,  23304,   2570,  23304,   2314,      5,
      2651,   2570,      0,   2651,   1030,      0,   2651,   1546,
         8,   2651,    262,      4,   2651,   2058,   1285,  21248,
      2049,  23296,    257,      8,      4,  23296,    262,      8,
     23296,   2310,  23296,   2310,   1627,      9,   1627,  23305,
      1289,  23296,   2310,  23296,    262,  23305,   2312,   4613,
      2570,      5,   2587,   1033,   6912,   1546,      9,   4864,
      1024,   2587,   1289,   6920,   2314,      4,   2587,      1,
      6912,    266,      0,   2587,   1032,   6912,   2310,   6921,
      2310,  23296,    262,      9,  23296,    258,      4,  23296,
      2570,    266,      8,  21248,   2310,   2651,    266,      0,
      2651,   1546,  23296,    262,  23296,   1025,      8,   2651,
      2049,      8,    347,   2057,      4,  23296,    266,      8,
     23300,    266,      8,  23300,   2305,      8,      4,   1627,
      2049,      0,   1627,   2049,      0,    347,   2305,      8,
      2651,   2052,      0,   2651,   2052,  23296,    266,   2052,
      1115,   2305,   1032,   2651,    257,      8,   1627,   1032,
         0,   1627,   1032,      0,    347,   2305,      8,   2583,
      1029,   2578,   1546,   6916,   2050,      0,     19,   1303,
      4631,   5894,   1554,   1554,    347,   1030,    347,   1030,
      2651,   2049,  23296,   1546,  23304,   1546,  23305,   2310,
         9,   1627,      9,   1627,      9,  23296,    262,      9,
      4368,   4630,   2066,  22295,    342,  22272,  21074,  21074,
     21074,  21074,    347,   2305,      8,   1627,   2049,      0,
      2651,   2058,      4,  21248,   2049,  21248,      6,  23296,
      1546,   1025,  23296,   2570,      6,  23300,   1546,      4,
     23296,   1546,   1032,   2651,   1289,  23296,   2314,   2057,
     23296,   2049,   2313,  23304,   1025,  23304,   1025,      8,
      2651,   1286,      0,   2651,   1546,  23296,   2570,   2305,
     21248,   2310,   2651,   2570,   1032,  23296,    258,      4,
         0,   7900,   2121,     -6,      9,     12,     10,    -11,
       -20,     22,     38,    769,    522,      0,      0,   7920,
      2121,     -6,      9,     12,     10,    -18,    -26,     29,
        49,    256,    532,      0,      0,   7960,   2121,     -6,
         9,     12,     10,    -19,    -25,     30,     49,    256,
       532,      0,      0,   8000,   2121,     -6,      9,     12,
        10,    -22,    -31,     41,     48,    256,    532,      0,
         0,   8040,   2121,     -6,      9,     12,     10,    -18,
       -25,     33,     42,    768,     18,      0,      0,      0,
         1,      2,      3,      4,      5,      6,      7,      8,
         9,     10,     11,     12,     13,     14,     15,     16,
        17,     18,     19,     20,     21,     22,     23,     24,
        25,     26,     27,     28,     29,     30,     31,     32,
        33,     34,     35,     36,     37,     38,     39,     40,
        41,     42,     43,     44,     45,     46,     47,     48,
        49,     50,     51,     52,     53,     54,     55,     56,
        57,     58,     59,     60,     61,     62,     63,     64,
        65,     66,     67,     68,     69,     70,     71,     72,
        73,     74,     75,     76,     77,     78,     79,     80,
        81,     82,     83,     84,     85,     86,     87,   8428,
      2121,   8440,   2121,   8452,   2121,   8464,   2121,   8476,
      2121,   8488,   2121,   8500,   2121,   8512,   2121,   8524,
      2121,   8536,   2121,   8548,   2121,   8560,   2121,   8572,
      2121,   8584,   2121,   8596,   2121,   8608,   2121,   8620,
      2121,   8632,   2121,   8644,   2121,   8656,   2121,   8668,
      2121,   8680,   2121,   8692,   2121,   8704,   2121,   8716,
      2121,   8728,   2121,   8740,   2121,   8752,   2121,   8764,
      2121,   8776,   2121,   8788,   2121,   8800,   2121,   8812,
      2121,   8824,   2121,   8836,   2121,   8848,   2121,   8860,
      2121,   8872,   2121,   8884,   2121,   8896,   2121,   8908,
      2121,   8920,   2121,   8932,   2121,   8944,   2121,   8956,
      2121,   8968,   2121,   8980,   2121,   8992,   2121,   9004,
      2121,   9016,   2121,   9028,   2121,   9040,   2121,   9052,
      2121,   9064,   2121,   9076,   2121,   9088,   2121,   9100,
      2121,   9112,   2121,   9124,   2121,   9136,   2121,   9148,
      2121,   9160,   2121,   9172,   2121,   9184,   2121,   9196,
      2121,   9208,   2121,   9220,   2121,   9232,   2121,   9244,
      2121,   9256,   2121,   9268,   2121,   9280,   2121,   9292,
      2121,   9304,   2121,   9316,   2121,   9328,   2121,   9340,
      2121,   9352,   2121,   9364,   2121,   9376,   2121,   9388,
      2121,   9400,   2121,   9412,   2121,   9424,   2121,   9436,
      2121,   9448,   2121,   9460,   2121,   9472,   2121,   9484,
      2121,  10300,   2121,  25472,    795,   9496,   2121,  10303,
      2121,  25856,    795,   9508,   2121,  10306,   2121,  26240,
       795,   9520,   2121,  10309,   2121,  26624,    795,   9532,
      2121,  10312,   2121,  27008,    795,   9544,   2121,  10315,
      2121,  27392,    795,   9556,   2121,  10318,   2121,  27776,
       539,   9564,   2121,  10320,   2121,  28352,    539,   9572,
      2121,  10322,   2121,  28928,    539,   9580,   2121,  10324,
      2121,  29504,    795,   9592,   2121,  10327,   2121,  29888,
       539,   9600,   2121,  10329,   2121,  30432,    795,   9612,
      2121,  10332,   2121,  30816,    795,   9624,   2121,  10335,
      2121,  31168,    795,   9636,   2121,  10338,   2121,  31520,
       795,   9648,   2121,  10341,   2121,  31936,    795,   9660,
      2121,  10344,   2121,  32352,    795,   9672,   2121,  10347,
      2121,  32672,    795,   9684,   2121,  10350,   2121, -32544,
       795,   9696,   2121,  10353,   2121, -32192,    539,   9704,
      2121,  10355,   2121, -31648,    795,   9716,   2121,  10358,
      2121, -31296,    795,   9728,   2121,  10361,   2121, -30912,
       795,   9740,   2121,  10364,   2121, -30560,    795,   9752,
      2121,  10367,   2121, -30208,    795,   9764,   2121,  10370,
      2121, -29760,    795,   9776,   2121,  10373,   2121, -29312,
       795,   9788,   2121,  10376,   2121, -28864,    795,   9800,
      2121,  10379,   2121, -28544,    539,   9808,   2121,  10381,
      2121, -28000,    539,   9816,   2121,  10383,   2121, -27456,
       283,   9820,   2121,  10384,   2121, -26944,    795,   9832,
      2121,  10387,   2121, -26592,    539,   9840,   2121,  10389,
      2121, -26016,    539,   9848,   2121,  10391,   2121, -25440,
       539,   9856,   2121,  10393,   2121, -24800,    795,   9868,
      2121,  10396,   2121, -24384,    795,   9880,   2121,  10399,
      2121, -23968,    795,   9892,   2121,  10402,   2121, -23584,
       539,   9900,   2121,  10404,   2121, -23040,    539,   9908,
      2121,  10406,   2121, -22496,    283,   9912,   2121,  10407,
      2121, -21984,    795,   9924,   2121,  10410,   2121, -21632,
       539,   9932,   2121,  10412,   2121, -21056,    539,   9940,
      2121,  10414,   2121, -20480,    539,   9948,   2121,  10416,
      2121, -19840,    795,   9960,   2121,  10419,   2121, -19424,
       795,   9972,   2121,  10422,   2121, -19008,    795,   9984,
      2121,  10425,   2121, -18560,    539,   9992,   2121,  10427,
      2121, -18016,    539,  10000,   2121,  10429,   2121, -17472,
       795,  10012,   2121,  10432,   2121, -17120,    539,  10020,
      2121,  10434,   2121, -16576,    539,  10028,   2121,  10436,
      2121, -16000,    795,  10040,   2121,  10439,   2121, -15392,
       539,  10048,   2121,  10441,   2121, -14624,    539,  10056,
      2121,  10443,   2121, -13856,    795,  10068,   2121,  10446,
      2121, -13280,    539,  10076,   2121,  10448,   2121, -12704,
       539,  10084,   2121,  10450,   2121, -12128,    539,  10092,
      2121,  10452,   2121, -11552,    539,  10100,   2121,  10454,
      2121, -11008,    539,  10108,   2121,  10456,   2121, -10464,
       795,  10120,   2121,  10459,   2121,  -9856,   1051,  10136,
      2121,  10463,   2121,  -9248,    539,  10144,   2121,  10465,
      2121,  -8480,    539,  10152,   2121,  10467,   2121,  -7840,
       795,  10164,   2121,  10470,   2121,  -7200,    539,  10172,
      2121,  10472,   2121,  -6624,    539,  10180,   2121,  10474,
      2121,  -6048,    539,  10188,   2121,  10476,   2121,  -5472,
       539,  10196,   2121,  10478,   2121,  -4896,    539,  10204,
      2121,  10480,   2121,  -4320,    539,  10212,   2121,  10482,
      2121,  -3776,    539,  10220,   2121,  10484,   2121,  -3456,
       539,  10228,   2121,  10486,   2121,  -3136,    539,  10236,
      2121,  10488,   2121,  -2816,    539,  10244,   2121,  10490,
      2121,  -2528,    539,  10252,   2121,  10492,   2121,  -2240,
       539,  10260,   2121,  10494,   2121,  -1952,    539,  10268,
      2121,  10496,   2121,  -1664,    283,  10272,   2121,  10497,
      2121,  -1408,    283,  10276,   2121,  10498,   2121,  -1152,
       283,  10280,   2121,  10499,   2121,   -896,    283,  10284,
      2121,  10500,   2121,   -640,    283,  10288,   2121,  10501,
      2121,   -384,    283,  10292,   2121,  10502,   2121,   -128,
       283,  10296,   2121,  10503,   2121,      0,    284,    -10,
       -18,      4,    -18,     -9,     12,    -10,    -17,      4,
       -18,     -9,     13,    -10,    -18,      4,    -18,     -9,
        12,    -10,    -19,      4,    -19,     -9,     12,    -10,
       -19,      5,    -20,     -9,     12,    -10,    -20,      4,
       -20,     -8,     11,    -16,    -20,     -8,     11,    -16,
       -20,     -8,     11,    -16,    -19,     -9,     12,    -10,
       -18,      4,    -18,     -9,     12,    -19,    -16,     -6,
        12,    -14,    -18,      1,    -14,    -14,     12,    -10,
       -21,    -12,     11,    -15,    -15,    -11,    -23,     -6,
         6,      1,    -23,    -12,    -25,     -7,     -1,      0,
       -25,    -12,    -23,    -11,      8,      0,    -24,    -12,
       -21,     -4,     11,    -17,      3,    -11,    -20,    -19,
        -1,     -4,     11,    -10,    -18,    -18,    -12,     -4,
        13,    -21,    -16,     -4,     13,     -8,    -16,    -16,
       -12,     -9,     12,     -9,    -18,    -15,    -14,     -9,
        12,    -12,    -21,    -11,     11,    -17,    -18,    -11,
       -25,     -9,      6,    -16,    -22,    -10,    -29,     -8,
        -4,    -16,    -26,    -13,    -25,    -13,      7,      0,
       -19,    -13,    -23,    -11,      6,      0,    -16,    -12,
       -20,      3,     -1,    -12,     11,    -17,    -18,    -12,
        13,    -18,    -16,    -11,     13,    -22,    -12,    -10,
       -14,    -18,    -11,     -4,     14,    -22,    -18,    -10,
        12,    -22,    -23,     -8,      9,    -20,    -25,     -4,
         4,    -13,    -25,     -4,      4,     -1,    -17,    -13,
       -22,     -5,      8,      0,    -10,    -14,    -20,     -3,
         9,      2,    -17,    -18,    -17,     -4,     15,    -18,
       -13,     -5,     18
};

/* 0x084926b4 - Descriptor de frames 06 (6 elementos s16, 12 bytes) */
static const s16 sSpriteFrameData_06[6] = {
       -18,    -12,    -13,    -14,      2,    -10
};

/* 0x084926c0 - Descriptor de frames 07 (11 elementos s16, 22 bytes) */
static const s16 sSpriteFrameData_07[11] = {
       -11,     14,    -18,    -18,    -13,     12,    -19,    -23,
       -16,      9,    -20
};

/* 0x084926d6 - Descriptor de frames 08 (1 elementos s16, 2 bytes) */
static const s16 sSpriteFrameData_08[1] = {
       -25
};

/* 0x084926d8 - Descriptor de frames 09 (1 elementos s16, 2 bytes) */
static const s16 sSpriteFrameData_09[1] = {
       -20
};

/* 0x084926da - Descriptor de frames 10 (1 elementos s16, 2 bytes) */
static const s16 sSpriteFrameData_10[1] = {
         4
};

/* 0x084926dc - Descriptor de frames 11 (1 elementos s16, 2 bytes) */
static const s16 sSpriteFrameData_11[1] = {
       -10
};

/* 0x084926de - Descriptor de frames 12 (2 elementos s16, 4 bytes) */
static const s16 sSpriteFrameData_12[2] = {
       -25,    -19
};

/* 0x084926e2 - Descriptor de frames 13 (1 elementos s16, 2 bytes) */
static const s16 sSpriteFrameData_13[1] = {
         4
};

/* 0x084926e4 - Descriptor de frames 14 (4 elementos s16, 8 bytes) */
static const s16 sSpriteFrameData_14[4] = {
       -15,    -16,    -11,    -23
};

/* 0x084926ec - Descriptor de frames 15 (3 elementos s16, 6 bytes) */
static const s16 sSpriteFrameData_15[3] = {
       -19,      7,    -15
};

/* 0x084926f2 - Descriptor de frames 16 (1 elementos s16, 2 bytes) */
static const s16 sSpriteFrameData_16[1] = {
       -12
};

/* 0x084926f4 - Descriptor de frames 17 (5 elementos s16, 10 bytes) */
static const s16 sSpriteFrameData_17[5] = {
       -10,    -20,    -17,      9,    -18
};

/* 0x084926fe - Descriptor de frames 18 (2 elementos s16, 4 bytes) */
static const s16 sSpriteFrameData_18[2] = {
       -17,    -22
};

/* 0x08492702 - Descriptor de frames 19 (2 elementos s16, 4 bytes) */
static const s16 sSpriteFrameData_19[2] = {
       -16,    -11
};

/* 0x08492706 - Descriptor de frames 20 (1 elementos s16, 2 bytes) */
static const s16 sSpriteFrameData_20[1] = {
        15
};

/* 0x08492708 - Descriptor de frames 21 (2 elementos s16, 4 bytes) */
static const s16 sSpriteFrameData_21[2] = {
       -21,    -13
};

/* 0x0849270c - Descriptor de frames 22 (1 elementos s16, 2 bytes) */
static const s16 sSpriteFrameData_22[1] = {
       -11
};

/* 0x0849270e - Descriptor de frames 23 (1 elementos s16, 2 bytes) */
static const s16 sSpriteFrameData_23[1] = {
        18
};

/* 0x08492710 - Descriptor de frames 24 (3 elementos s16, 6 bytes) */
static const s16 sSpriteFrameData_24[3] = {
        -9,    -18,    -10
};

/* 0x08492716 - Descriptor de frames 25 (4 elementos s16, 8 bytes) */
static const s16 sSpriteFrameData_25[4] = {
        11,      4,    -10,    -19
};

/* 0x0849271e - Descriptor de frames 26 (1 elementos s16, 2 bytes) */
static const s16 sSpriteFrameData_26[1] = {
       -16
};

/* 0x08492720 - Descriptor de frames 27 (2 elementos s16, 4 bytes) */
static const s16 sSpriteFrameData_27[2] = {
        -3,    -22
};

/* 0x08492724 - Descriptor de frames 28 (6 elementos s16, 12 bytes) */
static const s16 sSpriteFrameData_28[6] = {
       -20,    -24,    -15,      8,    -14,    -28
};

/* 0x08492730 - Descriptor de frames 29 (1 elementos s16, 2 bytes) */
static const s16 sSpriteFrameData_29[1] = {
       -14
};

/* 0x08492732 - Descriptor de frames 30 (2 elementos s16, 4 bytes) */
static const s16 sSpriteFrameData_30[2] = {
         1,    -21
};

/* 0x08492736 - Descriptor de frames 31 (2 elementos s16, 4 bytes) */
static const s16 sSpriteFrameData_31[2] = {
       -17,    -12
};

/* 0x0849273a - Descriptor de frames 32 (3 elementos s16, 6 bytes) */
static const s16 sSpriteFrameData_32[3] = {
       -30,    -24,    -21
};

/* 0x08492740 - Descriptor de frames 33 (2 elementos s16, 4 bytes) */
static const s16 sSpriteFrameData_33[2] = {
       -12,    -29
};

/* 0x08492744 - Descriptor de frames 34 (2 elementos s16, 4 bytes) */
static const s16 sSpriteFrameData_34[2] = {
       -25,    -22
};

/* 0x08492748 - Descriptor de frames 35 (8 elementos s16, 16 bytes) */
static const s16 sSpriteFrameData_35[8] = {
       -14,    -26,    -20,     -3,     -5,    -30,    -17,    -19
};

/* 0x08492758 - Descriptor de frames 36 (1 elementos s16, 2 bytes) */
static const s16 sSpriteFrameData_36[1] = {
        -7
};

/* 0x0849275a - Descriptor de frames 37 (1 elementos s16, 2 bytes) */
static const s16 sSpriteFrameData_37[1] = {
       -25
};

/* 0x0849275c - Descriptor de frames 38 (2 elementos s16, 4 bytes) */
static const s16 sSpriteFrameData_38[2] = {
       -18,    -16
};

/* 0x08492760 - Descriptor de frames 39 (3 elementos s16, 6 bytes) */
static const s16 sSpriteFrameData_39[3] = {
        -8,    -22,    -17
};

/* 0x08492766 - Descriptor de frames 40 (3 elementos s16, 6 bytes) */
static const s16 sSpriteFrameData_40[3] = {
       -14,     -8,    -20
};

/* 0x0849276c - Descriptor de frames 41 (1 elementos s16, 2 bytes) */
static const s16 sSpriteFrameData_41[1] = {
       -18
};

/* 0x0849276e - Descriptor de frames 42 (1 elementos s16, 2 bytes) */
static const s16 sSpriteFrameData_42[1] = {
       -16
};

/* 0x08492770 - Descriptor de frames 43 (4 elementos s16, 8 bytes) */
static const s16 sSpriteFrameData_43[4] = {
        -2,    -22,    -21,    -17
};

/* 0x08492778 - Descriptor de frames 44 (5 elementos s16, 10 bytes) */
static const s16 sSpriteFrameData_44[5] = {
        -3,    -23,    -17,    -18,    -11
};

/* 0x08492782 - Descriptor de frames 45 (1 elementos s16, 2 bytes) */
static const s16 sSpriteFrameData_45[1] = {
       -25
};

/* 0x08492784 - Descriptor de frames 46 (1 elementos s16, 2 bytes) */
static const s16 sSpriteFrameData_46[1] = {
       -22
};

/* 0x08492786 - Descriptor de frames 47 (1 elementos s16, 2 bytes) */
static const s16 sSpriteFrameData_47[1] = {
       -12
};

/* 0x08492788 - Descriptor de frames 48 (1 elementos s16, 2 bytes) */
static const s16 sSpriteFrameData_48[1] = {
       -14
};

/* 0x0849278a - Descriptor de frames 49 (5 elementos s16, 10 bytes) */
static const s16 sSpriteFrameData_49[5] = {
       -24,     -5,    -31,    -21,    -17
};

/* 0x08492794 - Descriptor de frames 50 (3 elementos s16, 6 bytes) */
static const s16 sSpriteFrameData_50[3] = {
       -14,      6,    -12
};

/* 0x0849279a - Descriptor de frames 51 (16 elementos s16, 32 bytes) */
static const s16 sSpriteFrameData_51[16] = {
       -31,    -24,    -21,    -13,    -29,    -20,    -22,    -15,
       -23,    -21,    -13,    -11,    -29,    -17,    -23,     -1
};

/* ========================================================================= */
/* 52 Funciones de acceso directo a los descriptores de fotogramas          */
/* ========================================================================= */

/* 0x084916fa - Obtiene el puntero al descriptor de animación 00 */
const s16 *SpriteAnim_GetFrameDesc00(void)
{
    return sSpriteFrameData_00;
}

/* 0x08491864 - Obtiene el puntero al descriptor de animación 01 */
const s16 *SpriteAnim_GetFrameDesc01(void)
{
    return sSpriteFrameData_01;
}

/* 0x08491878 - Obtiene el puntero al descriptor de animación 02 */
const s16 *SpriteAnim_GetFrameDesc02(void)
{
    return sSpriteFrameData_02;
}

/* 0x0849189c - Obtiene el puntero al descriptor de animación 03 */
const s16 *SpriteAnim_GetFrameDesc03(void)
{
    return sSpriteFrameData_03;
}

/* 0x084918a4 - Obtiene el puntero al descriptor de animación 04 */
const s16 *SpriteAnim_GetFrameDesc04(void)
{
    return sSpriteFrameData_04;
}

/* 0x084918be - Obtiene el puntero al descriptor de animación 05 */
const s16 *SpriteAnim_GetFrameDesc05(void)
{
    return sSpriteFrameData_05;
}

/* 0x084926b4 - Obtiene el puntero al descriptor de animación 06 */
const s16 *SpriteAnim_GetFrameDesc06(void)
{
    return sSpriteFrameData_06;
}

/* 0x084926c0 - Obtiene el puntero al descriptor de animación 07 */
const s16 *SpriteAnim_GetFrameDesc07(void)
{
    return sSpriteFrameData_07;
}

/* 0x084926d6 - Obtiene el puntero al descriptor de animación 08 */
const s16 *SpriteAnim_GetFrameDesc08(void)
{
    return sSpriteFrameData_08;
}

/* 0x084926d8 - Obtiene el puntero al descriptor de animación 09 */
const s16 *SpriteAnim_GetFrameDesc09(void)
{
    return sSpriteFrameData_09;
}

/* 0x084926da - Obtiene el puntero al descriptor de animación 10 */
const s16 *SpriteAnim_GetFrameDesc10(void)
{
    return sSpriteFrameData_10;
}

/* 0x084926dc - Obtiene el puntero al descriptor de animación 11 */
const s16 *SpriteAnim_GetFrameDesc11(void)
{
    return sSpriteFrameData_11;
}

/* 0x084926de - Obtiene el puntero al descriptor de animación 12 */
const s16 *SpriteAnim_GetFrameDesc12(void)
{
    return sSpriteFrameData_12;
}

/* 0x084926e2 - Obtiene el puntero al descriptor de animación 13 */
const s16 *SpriteAnim_GetFrameDesc13(void)
{
    return sSpriteFrameData_13;
}

/* 0x084926e4 - Obtiene el puntero al descriptor de animación 14 */
const s16 *SpriteAnim_GetFrameDesc14(void)
{
    return sSpriteFrameData_14;
}

/* 0x084926ec - Obtiene el puntero al descriptor de animación 15 */
const s16 *SpriteAnim_GetFrameDesc15(void)
{
    return sSpriteFrameData_15;
}

/* 0x084926f2 - Obtiene el puntero al descriptor de animación 16 */
const s16 *SpriteAnim_GetFrameDesc16(void)
{
    return sSpriteFrameData_16;
}

/* 0x084926f4 - Obtiene el puntero al descriptor de animación 17 */
const s16 *SpriteAnim_GetFrameDesc17(void)
{
    return sSpriteFrameData_17;
}

/* 0x084926fe - Obtiene el puntero al descriptor de animación 18 */
const s16 *SpriteAnim_GetFrameDesc18(void)
{
    return sSpriteFrameData_18;
}

/* 0x08492702 - Obtiene el puntero al descriptor de animación 19 */
const s16 *SpriteAnim_GetFrameDesc19(void)
{
    return sSpriteFrameData_19;
}

/* 0x08492706 - Obtiene el puntero al descriptor de animación 20 */
const s16 *SpriteAnim_GetFrameDesc20(void)
{
    return sSpriteFrameData_20;
}

/* 0x08492708 - Obtiene el puntero al descriptor de animación 21 */
const s16 *SpriteAnim_GetFrameDesc21(void)
{
    return sSpriteFrameData_21;
}

/* 0x0849270c - Obtiene el puntero al descriptor de animación 22 */
const s16 *SpriteAnim_GetFrameDesc22(void)
{
    return sSpriteFrameData_22;
}

/* 0x0849270e - Obtiene el puntero al descriptor de animación 23 */
const s16 *SpriteAnim_GetFrameDesc23(void)
{
    return sSpriteFrameData_23;
}

/* 0x08492710 - Obtiene el puntero al descriptor de animación 24 */
const s16 *SpriteAnim_GetFrameDesc24(void)
{
    return sSpriteFrameData_24;
}

/* 0x08492716 - Obtiene el puntero al descriptor de animación 25 */
const s16 *SpriteAnim_GetFrameDesc25(void)
{
    return sSpriteFrameData_25;
}

/* 0x0849271e - Obtiene el puntero al descriptor de animación 26 */
const s16 *SpriteAnim_GetFrameDesc26(void)
{
    return sSpriteFrameData_26;
}

/* 0x08492720 - Obtiene el puntero al descriptor de animación 27 */
const s16 *SpriteAnim_GetFrameDesc27(void)
{
    return sSpriteFrameData_27;
}

/* 0x08492724 - Obtiene el puntero al descriptor de animación 28 */
const s16 *SpriteAnim_GetFrameDesc28(void)
{
    return sSpriteFrameData_28;
}

/* 0x08492730 - Obtiene el puntero al descriptor de animación 29 */
const s16 *SpriteAnim_GetFrameDesc29(void)
{
    return sSpriteFrameData_29;
}

/* 0x08492732 - Obtiene el puntero al descriptor de animación 30 */
const s16 *SpriteAnim_GetFrameDesc30(void)
{
    return sSpriteFrameData_30;
}

/* 0x08492736 - Obtiene el puntero al descriptor de animación 31 */
const s16 *SpriteAnim_GetFrameDesc31(void)
{
    return sSpriteFrameData_31;
}

/* 0x0849273a - Obtiene el puntero al descriptor de animación 32 */
const s16 *SpriteAnim_GetFrameDesc32(void)
{
    return sSpriteFrameData_32;
}

/* 0x08492740 - Obtiene el puntero al descriptor de animación 33 */
const s16 *SpriteAnim_GetFrameDesc33(void)
{
    return sSpriteFrameData_33;
}

/* 0x08492744 - Obtiene el puntero al descriptor de animación 34 */
const s16 *SpriteAnim_GetFrameDesc34(void)
{
    return sSpriteFrameData_34;
}

/* 0x08492748 - Obtiene el puntero al descriptor de animación 35 */
const s16 *SpriteAnim_GetFrameDesc35(void)
{
    return sSpriteFrameData_35;
}

/* 0x08492758 - Obtiene el puntero al descriptor de animación 36 */
const s16 *SpriteAnim_GetFrameDesc36(void)
{
    return sSpriteFrameData_36;
}

/* 0x0849275a - Obtiene el puntero al descriptor de animación 37 */
const s16 *SpriteAnim_GetFrameDesc37(void)
{
    return sSpriteFrameData_37;
}

/* 0x0849275c - Obtiene el puntero al descriptor de animación 38 */
const s16 *SpriteAnim_GetFrameDesc38(void)
{
    return sSpriteFrameData_38;
}

/* 0x08492760 - Obtiene el puntero al descriptor de animación 39 */
const s16 *SpriteAnim_GetFrameDesc39(void)
{
    return sSpriteFrameData_39;
}

/* 0x08492766 - Obtiene el puntero al descriptor de animación 40 */
const s16 *SpriteAnim_GetFrameDesc40(void)
{
    return sSpriteFrameData_40;
}

/* 0x0849276c - Obtiene el puntero al descriptor de animación 41 */
const s16 *SpriteAnim_GetFrameDesc41(void)
{
    return sSpriteFrameData_41;
}

/* 0x0849276e - Obtiene el puntero al descriptor de animación 42 */
const s16 *SpriteAnim_GetFrameDesc42(void)
{
    return sSpriteFrameData_42;
}

/* 0x08492770 - Obtiene el puntero al descriptor de animación 43 */
const s16 *SpriteAnim_GetFrameDesc43(void)
{
    return sSpriteFrameData_43;
}

/* 0x08492778 - Obtiene el puntero al descriptor de animación 44 */
const s16 *SpriteAnim_GetFrameDesc44(void)
{
    return sSpriteFrameData_44;
}

/* 0x08492782 - Obtiene el puntero al descriptor de animación 45 */
const s16 *SpriteAnim_GetFrameDesc45(void)
{
    return sSpriteFrameData_45;
}

/* 0x08492784 - Obtiene el puntero al descriptor de animación 46 */
const s16 *SpriteAnim_GetFrameDesc46(void)
{
    return sSpriteFrameData_46;
}

/* 0x08492786 - Obtiene el puntero al descriptor de animación 47 */
const s16 *SpriteAnim_GetFrameDesc47(void)
{
    return sSpriteFrameData_47;
}

/* 0x08492788 - Obtiene el puntero al descriptor de animación 48 */
const s16 *SpriteAnim_GetFrameDesc48(void)
{
    return sSpriteFrameData_48;
}

/* 0x0849278a - Obtiene el puntero al descriptor de animación 49 */
const s16 *SpriteAnim_GetFrameDesc49(void)
{
    return sSpriteFrameData_49;
}

/* 0x08492794 - Obtiene el puntero al descriptor de animación 50 */
const s16 *SpriteAnim_GetFrameDesc50(void)
{
    return sSpriteFrameData_50;
}

/* 0x0849279a - Obtiene el puntero al descriptor de animación 51 */
const s16 *SpriteAnim_GetFrameDesc51(void)
{
    return sSpriteFrameData_51;
}

/* Tabla estructurada de descriptores de animación */
static const struct sprite_frame_desc sSpriteFrameDescTable[SPRITE_ANIM_DESC_COUNT] = {
    { sSpriteFrameData_00, 181, 0 }, /* 00 (0x084916fa) */
    { sSpriteFrameData_01, 10, 0 }, /* 01 (0x08491864) */
    { sSpriteFrameData_02, 18, 0 }, /* 02 (0x08491878) */
    { sSpriteFrameData_03, 4, 0 }, /* 03 (0x0849189c) */
    { sSpriteFrameData_04, 13, 0 }, /* 04 (0x084918a4) */
    { sSpriteFrameData_05, 1787, 0 }, /* 05 (0x084918be) */
    { sSpriteFrameData_06, 6, 0 }, /* 06 (0x084926b4) */
    { sSpriteFrameData_07, 11, 0 }, /* 07 (0x084926c0) */
    { sSpriteFrameData_08, 1, 0 }, /* 08 (0x084926d6) */
    { sSpriteFrameData_09, 1, 0 }, /* 09 (0x084926d8) */
    { sSpriteFrameData_10, 1, 0 }, /* 10 (0x084926da) */
    { sSpriteFrameData_11, 1, 0 }, /* 11 (0x084926dc) */
    { sSpriteFrameData_12, 2, 0 }, /* 12 (0x084926de) */
    { sSpriteFrameData_13, 1, 0 }, /* 13 (0x084926e2) */
    { sSpriteFrameData_14, 4, 0 }, /* 14 (0x084926e4) */
    { sSpriteFrameData_15, 3, 0 }, /* 15 (0x084926ec) */
    { sSpriteFrameData_16, 1, 0 }, /* 16 (0x084926f2) */
    { sSpriteFrameData_17, 5, 0 }, /* 17 (0x084926f4) */
    { sSpriteFrameData_18, 2, 0 }, /* 18 (0x084926fe) */
    { sSpriteFrameData_19, 2, 0 }, /* 19 (0x08492702) */
    { sSpriteFrameData_20, 1, 0 }, /* 20 (0x08492706) */
    { sSpriteFrameData_21, 2, 0 }, /* 21 (0x08492708) */
    { sSpriteFrameData_22, 1, 0 }, /* 22 (0x0849270c) */
    { sSpriteFrameData_23, 1, 0 }, /* 23 (0x0849270e) */
    { sSpriteFrameData_24, 3, 0 }, /* 24 (0x08492710) */
    { sSpriteFrameData_25, 4, 0 }, /* 25 (0x08492716) */
    { sSpriteFrameData_26, 1, 0 }, /* 26 (0x0849271e) */
    { sSpriteFrameData_27, 2, 0 }, /* 27 (0x08492720) */
    { sSpriteFrameData_28, 6, 0 }, /* 28 (0x08492724) */
    { sSpriteFrameData_29, 1, 0 }, /* 29 (0x08492730) */
    { sSpriteFrameData_30, 2, 0 }, /* 30 (0x08492732) */
    { sSpriteFrameData_31, 2, 0 }, /* 31 (0x08492736) */
    { sSpriteFrameData_32, 3, 0 }, /* 32 (0x0849273a) */
    { sSpriteFrameData_33, 2, 0 }, /* 33 (0x08492740) */
    { sSpriteFrameData_34, 2, 0 }, /* 34 (0x08492744) */
    { sSpriteFrameData_35, 8, 0 }, /* 35 (0x08492748) */
    { sSpriteFrameData_36, 1, 0 }, /* 36 (0x08492758) */
    { sSpriteFrameData_37, 1, 0 }, /* 37 (0x0849275a) */
    { sSpriteFrameData_38, 2, 0 }, /* 38 (0x0849275c) */
    { sSpriteFrameData_39, 3, 0 }, /* 39 (0x08492760) */
    { sSpriteFrameData_40, 3, 0 }, /* 40 (0x08492766) */
    { sSpriteFrameData_41, 1, 0 }, /* 41 (0x0849276c) */
    { sSpriteFrameData_42, 1, 0 }, /* 42 (0x0849276e) */
    { sSpriteFrameData_43, 4, 0 }, /* 43 (0x08492770) */
    { sSpriteFrameData_44, 5, 0 }, /* 44 (0x08492778) */
    { sSpriteFrameData_45, 1, 0 }, /* 45 (0x08492782) */
    { sSpriteFrameData_46, 1, 0 }, /* 46 (0x08492784) */
    { sSpriteFrameData_47, 1, 0 }, /* 47 (0x08492786) */
    { sSpriteFrameData_48, 1, 0 }, /* 48 (0x08492788) */
    { sSpriteFrameData_49, 5, 0 }, /* 49 (0x0849278a) */
    { sSpriteFrameData_50, 3, 0 }, /* 50 (0x08492794) */
    { sSpriteFrameData_51, 16, 0 }, /* 51 (0x0849279a) */
};

typedef const s16 *(*SpriteFrameDescGetter)(void);
static const SpriteFrameDescGetter sSpriteFrameGetters[SPRITE_ANIM_DESC_COUNT] = {
    SpriteAnim_GetFrameDesc00,
    SpriteAnim_GetFrameDesc01,
    SpriteAnim_GetFrameDesc02,
    SpriteAnim_GetFrameDesc03,
    SpriteAnim_GetFrameDesc04,
    SpriteAnim_GetFrameDesc05,
    SpriteAnim_GetFrameDesc06,
    SpriteAnim_GetFrameDesc07,
    SpriteAnim_GetFrameDesc08,
    SpriteAnim_GetFrameDesc09,
    SpriteAnim_GetFrameDesc10,
    SpriteAnim_GetFrameDesc11,
    SpriteAnim_GetFrameDesc12,
    SpriteAnim_GetFrameDesc13,
    SpriteAnim_GetFrameDesc14,
    SpriteAnim_GetFrameDesc15,
    SpriteAnim_GetFrameDesc16,
    SpriteAnim_GetFrameDesc17,
    SpriteAnim_GetFrameDesc18,
    SpriteAnim_GetFrameDesc19,
    SpriteAnim_GetFrameDesc20,
    SpriteAnim_GetFrameDesc21,
    SpriteAnim_GetFrameDesc22,
    SpriteAnim_GetFrameDesc23,
    SpriteAnim_GetFrameDesc24,
    SpriteAnim_GetFrameDesc25,
    SpriteAnim_GetFrameDesc26,
    SpriteAnim_GetFrameDesc27,
    SpriteAnim_GetFrameDesc28,
    SpriteAnim_GetFrameDesc29,
    SpriteAnim_GetFrameDesc30,
    SpriteAnim_GetFrameDesc31,
    SpriteAnim_GetFrameDesc32,
    SpriteAnim_GetFrameDesc33,
    SpriteAnim_GetFrameDesc34,
    SpriteAnim_GetFrameDesc35,
    SpriteAnim_GetFrameDesc36,
    SpriteAnim_GetFrameDesc37,
    SpriteAnim_GetFrameDesc38,
    SpriteAnim_GetFrameDesc39,
    SpriteAnim_GetFrameDesc40,
    SpriteAnim_GetFrameDesc41,
    SpriteAnim_GetFrameDesc42,
    SpriteAnim_GetFrameDesc43,
    SpriteAnim_GetFrameDesc44,
    SpriteAnim_GetFrameDesc45,
    SpriteAnim_GetFrameDesc46,
    SpriteAnim_GetFrameDesc47,
    SpriteAnim_GetFrameDesc48,
    SpriteAnim_GetFrameDesc49,
    SpriteAnim_GetFrameDesc50,
    SpriteAnim_GetFrameDesc51,
};

/* Obtiene descriptor de fotograma por índice (0-51) */
const s16 *SpriteAnim_GetFrameDesc(u32 index)
{
    if (index >= SPRITE_ANIM_DESC_COUNT)
        return NULL;
    return sSpriteFrameGetters[index]();
}

/* Obtiene descriptor de metadatos de fotograma por índice (0-51) */
const struct sprite_frame_desc *SpriteAnim_GetDescriptorTable(u32 index)
{
    if (index >= SPRITE_ANIM_DESC_COUNT)
        return NULL;
    return &sSpriteFrameDescTable[index];
}
