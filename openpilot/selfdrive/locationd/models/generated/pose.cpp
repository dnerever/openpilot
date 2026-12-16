#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_7428439602300949078) {
   out_7428439602300949078[0] = delta_x[0] + nom_x[0];
   out_7428439602300949078[1] = delta_x[1] + nom_x[1];
   out_7428439602300949078[2] = delta_x[2] + nom_x[2];
   out_7428439602300949078[3] = delta_x[3] + nom_x[3];
   out_7428439602300949078[4] = delta_x[4] + nom_x[4];
   out_7428439602300949078[5] = delta_x[5] + nom_x[5];
   out_7428439602300949078[6] = delta_x[6] + nom_x[6];
   out_7428439602300949078[7] = delta_x[7] + nom_x[7];
   out_7428439602300949078[8] = delta_x[8] + nom_x[8];
   out_7428439602300949078[9] = delta_x[9] + nom_x[9];
   out_7428439602300949078[10] = delta_x[10] + nom_x[10];
   out_7428439602300949078[11] = delta_x[11] + nom_x[11];
   out_7428439602300949078[12] = delta_x[12] + nom_x[12];
   out_7428439602300949078[13] = delta_x[13] + nom_x[13];
   out_7428439602300949078[14] = delta_x[14] + nom_x[14];
   out_7428439602300949078[15] = delta_x[15] + nom_x[15];
   out_7428439602300949078[16] = delta_x[16] + nom_x[16];
   out_7428439602300949078[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4461939905941495598) {
   out_4461939905941495598[0] = -nom_x[0] + true_x[0];
   out_4461939905941495598[1] = -nom_x[1] + true_x[1];
   out_4461939905941495598[2] = -nom_x[2] + true_x[2];
   out_4461939905941495598[3] = -nom_x[3] + true_x[3];
   out_4461939905941495598[4] = -nom_x[4] + true_x[4];
   out_4461939905941495598[5] = -nom_x[5] + true_x[5];
   out_4461939905941495598[6] = -nom_x[6] + true_x[6];
   out_4461939905941495598[7] = -nom_x[7] + true_x[7];
   out_4461939905941495598[8] = -nom_x[8] + true_x[8];
   out_4461939905941495598[9] = -nom_x[9] + true_x[9];
   out_4461939905941495598[10] = -nom_x[10] + true_x[10];
   out_4461939905941495598[11] = -nom_x[11] + true_x[11];
   out_4461939905941495598[12] = -nom_x[12] + true_x[12];
   out_4461939905941495598[13] = -nom_x[13] + true_x[13];
   out_4461939905941495598[14] = -nom_x[14] + true_x[14];
   out_4461939905941495598[15] = -nom_x[15] + true_x[15];
   out_4461939905941495598[16] = -nom_x[16] + true_x[16];
   out_4461939905941495598[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_8901882326995867560) {
   out_8901882326995867560[0] = 1.0;
   out_8901882326995867560[1] = 0.0;
   out_8901882326995867560[2] = 0.0;
   out_8901882326995867560[3] = 0.0;
   out_8901882326995867560[4] = 0.0;
   out_8901882326995867560[5] = 0.0;
   out_8901882326995867560[6] = 0.0;
   out_8901882326995867560[7] = 0.0;
   out_8901882326995867560[8] = 0.0;
   out_8901882326995867560[9] = 0.0;
   out_8901882326995867560[10] = 0.0;
   out_8901882326995867560[11] = 0.0;
   out_8901882326995867560[12] = 0.0;
   out_8901882326995867560[13] = 0.0;
   out_8901882326995867560[14] = 0.0;
   out_8901882326995867560[15] = 0.0;
   out_8901882326995867560[16] = 0.0;
   out_8901882326995867560[17] = 0.0;
   out_8901882326995867560[18] = 0.0;
   out_8901882326995867560[19] = 1.0;
   out_8901882326995867560[20] = 0.0;
   out_8901882326995867560[21] = 0.0;
   out_8901882326995867560[22] = 0.0;
   out_8901882326995867560[23] = 0.0;
   out_8901882326995867560[24] = 0.0;
   out_8901882326995867560[25] = 0.0;
   out_8901882326995867560[26] = 0.0;
   out_8901882326995867560[27] = 0.0;
   out_8901882326995867560[28] = 0.0;
   out_8901882326995867560[29] = 0.0;
   out_8901882326995867560[30] = 0.0;
   out_8901882326995867560[31] = 0.0;
   out_8901882326995867560[32] = 0.0;
   out_8901882326995867560[33] = 0.0;
   out_8901882326995867560[34] = 0.0;
   out_8901882326995867560[35] = 0.0;
   out_8901882326995867560[36] = 0.0;
   out_8901882326995867560[37] = 0.0;
   out_8901882326995867560[38] = 1.0;
   out_8901882326995867560[39] = 0.0;
   out_8901882326995867560[40] = 0.0;
   out_8901882326995867560[41] = 0.0;
   out_8901882326995867560[42] = 0.0;
   out_8901882326995867560[43] = 0.0;
   out_8901882326995867560[44] = 0.0;
   out_8901882326995867560[45] = 0.0;
   out_8901882326995867560[46] = 0.0;
   out_8901882326995867560[47] = 0.0;
   out_8901882326995867560[48] = 0.0;
   out_8901882326995867560[49] = 0.0;
   out_8901882326995867560[50] = 0.0;
   out_8901882326995867560[51] = 0.0;
   out_8901882326995867560[52] = 0.0;
   out_8901882326995867560[53] = 0.0;
   out_8901882326995867560[54] = 0.0;
   out_8901882326995867560[55] = 0.0;
   out_8901882326995867560[56] = 0.0;
   out_8901882326995867560[57] = 1.0;
   out_8901882326995867560[58] = 0.0;
   out_8901882326995867560[59] = 0.0;
   out_8901882326995867560[60] = 0.0;
   out_8901882326995867560[61] = 0.0;
   out_8901882326995867560[62] = 0.0;
   out_8901882326995867560[63] = 0.0;
   out_8901882326995867560[64] = 0.0;
   out_8901882326995867560[65] = 0.0;
   out_8901882326995867560[66] = 0.0;
   out_8901882326995867560[67] = 0.0;
   out_8901882326995867560[68] = 0.0;
   out_8901882326995867560[69] = 0.0;
   out_8901882326995867560[70] = 0.0;
   out_8901882326995867560[71] = 0.0;
   out_8901882326995867560[72] = 0.0;
   out_8901882326995867560[73] = 0.0;
   out_8901882326995867560[74] = 0.0;
   out_8901882326995867560[75] = 0.0;
   out_8901882326995867560[76] = 1.0;
   out_8901882326995867560[77] = 0.0;
   out_8901882326995867560[78] = 0.0;
   out_8901882326995867560[79] = 0.0;
   out_8901882326995867560[80] = 0.0;
   out_8901882326995867560[81] = 0.0;
   out_8901882326995867560[82] = 0.0;
   out_8901882326995867560[83] = 0.0;
   out_8901882326995867560[84] = 0.0;
   out_8901882326995867560[85] = 0.0;
   out_8901882326995867560[86] = 0.0;
   out_8901882326995867560[87] = 0.0;
   out_8901882326995867560[88] = 0.0;
   out_8901882326995867560[89] = 0.0;
   out_8901882326995867560[90] = 0.0;
   out_8901882326995867560[91] = 0.0;
   out_8901882326995867560[92] = 0.0;
   out_8901882326995867560[93] = 0.0;
   out_8901882326995867560[94] = 0.0;
   out_8901882326995867560[95] = 1.0;
   out_8901882326995867560[96] = 0.0;
   out_8901882326995867560[97] = 0.0;
   out_8901882326995867560[98] = 0.0;
   out_8901882326995867560[99] = 0.0;
   out_8901882326995867560[100] = 0.0;
   out_8901882326995867560[101] = 0.0;
   out_8901882326995867560[102] = 0.0;
   out_8901882326995867560[103] = 0.0;
   out_8901882326995867560[104] = 0.0;
   out_8901882326995867560[105] = 0.0;
   out_8901882326995867560[106] = 0.0;
   out_8901882326995867560[107] = 0.0;
   out_8901882326995867560[108] = 0.0;
   out_8901882326995867560[109] = 0.0;
   out_8901882326995867560[110] = 0.0;
   out_8901882326995867560[111] = 0.0;
   out_8901882326995867560[112] = 0.0;
   out_8901882326995867560[113] = 0.0;
   out_8901882326995867560[114] = 1.0;
   out_8901882326995867560[115] = 0.0;
   out_8901882326995867560[116] = 0.0;
   out_8901882326995867560[117] = 0.0;
   out_8901882326995867560[118] = 0.0;
   out_8901882326995867560[119] = 0.0;
   out_8901882326995867560[120] = 0.0;
   out_8901882326995867560[121] = 0.0;
   out_8901882326995867560[122] = 0.0;
   out_8901882326995867560[123] = 0.0;
   out_8901882326995867560[124] = 0.0;
   out_8901882326995867560[125] = 0.0;
   out_8901882326995867560[126] = 0.0;
   out_8901882326995867560[127] = 0.0;
   out_8901882326995867560[128] = 0.0;
   out_8901882326995867560[129] = 0.0;
   out_8901882326995867560[130] = 0.0;
   out_8901882326995867560[131] = 0.0;
   out_8901882326995867560[132] = 0.0;
   out_8901882326995867560[133] = 1.0;
   out_8901882326995867560[134] = 0.0;
   out_8901882326995867560[135] = 0.0;
   out_8901882326995867560[136] = 0.0;
   out_8901882326995867560[137] = 0.0;
   out_8901882326995867560[138] = 0.0;
   out_8901882326995867560[139] = 0.0;
   out_8901882326995867560[140] = 0.0;
   out_8901882326995867560[141] = 0.0;
   out_8901882326995867560[142] = 0.0;
   out_8901882326995867560[143] = 0.0;
   out_8901882326995867560[144] = 0.0;
   out_8901882326995867560[145] = 0.0;
   out_8901882326995867560[146] = 0.0;
   out_8901882326995867560[147] = 0.0;
   out_8901882326995867560[148] = 0.0;
   out_8901882326995867560[149] = 0.0;
   out_8901882326995867560[150] = 0.0;
   out_8901882326995867560[151] = 0.0;
   out_8901882326995867560[152] = 1.0;
   out_8901882326995867560[153] = 0.0;
   out_8901882326995867560[154] = 0.0;
   out_8901882326995867560[155] = 0.0;
   out_8901882326995867560[156] = 0.0;
   out_8901882326995867560[157] = 0.0;
   out_8901882326995867560[158] = 0.0;
   out_8901882326995867560[159] = 0.0;
   out_8901882326995867560[160] = 0.0;
   out_8901882326995867560[161] = 0.0;
   out_8901882326995867560[162] = 0.0;
   out_8901882326995867560[163] = 0.0;
   out_8901882326995867560[164] = 0.0;
   out_8901882326995867560[165] = 0.0;
   out_8901882326995867560[166] = 0.0;
   out_8901882326995867560[167] = 0.0;
   out_8901882326995867560[168] = 0.0;
   out_8901882326995867560[169] = 0.0;
   out_8901882326995867560[170] = 0.0;
   out_8901882326995867560[171] = 1.0;
   out_8901882326995867560[172] = 0.0;
   out_8901882326995867560[173] = 0.0;
   out_8901882326995867560[174] = 0.0;
   out_8901882326995867560[175] = 0.0;
   out_8901882326995867560[176] = 0.0;
   out_8901882326995867560[177] = 0.0;
   out_8901882326995867560[178] = 0.0;
   out_8901882326995867560[179] = 0.0;
   out_8901882326995867560[180] = 0.0;
   out_8901882326995867560[181] = 0.0;
   out_8901882326995867560[182] = 0.0;
   out_8901882326995867560[183] = 0.0;
   out_8901882326995867560[184] = 0.0;
   out_8901882326995867560[185] = 0.0;
   out_8901882326995867560[186] = 0.0;
   out_8901882326995867560[187] = 0.0;
   out_8901882326995867560[188] = 0.0;
   out_8901882326995867560[189] = 0.0;
   out_8901882326995867560[190] = 1.0;
   out_8901882326995867560[191] = 0.0;
   out_8901882326995867560[192] = 0.0;
   out_8901882326995867560[193] = 0.0;
   out_8901882326995867560[194] = 0.0;
   out_8901882326995867560[195] = 0.0;
   out_8901882326995867560[196] = 0.0;
   out_8901882326995867560[197] = 0.0;
   out_8901882326995867560[198] = 0.0;
   out_8901882326995867560[199] = 0.0;
   out_8901882326995867560[200] = 0.0;
   out_8901882326995867560[201] = 0.0;
   out_8901882326995867560[202] = 0.0;
   out_8901882326995867560[203] = 0.0;
   out_8901882326995867560[204] = 0.0;
   out_8901882326995867560[205] = 0.0;
   out_8901882326995867560[206] = 0.0;
   out_8901882326995867560[207] = 0.0;
   out_8901882326995867560[208] = 0.0;
   out_8901882326995867560[209] = 1.0;
   out_8901882326995867560[210] = 0.0;
   out_8901882326995867560[211] = 0.0;
   out_8901882326995867560[212] = 0.0;
   out_8901882326995867560[213] = 0.0;
   out_8901882326995867560[214] = 0.0;
   out_8901882326995867560[215] = 0.0;
   out_8901882326995867560[216] = 0.0;
   out_8901882326995867560[217] = 0.0;
   out_8901882326995867560[218] = 0.0;
   out_8901882326995867560[219] = 0.0;
   out_8901882326995867560[220] = 0.0;
   out_8901882326995867560[221] = 0.0;
   out_8901882326995867560[222] = 0.0;
   out_8901882326995867560[223] = 0.0;
   out_8901882326995867560[224] = 0.0;
   out_8901882326995867560[225] = 0.0;
   out_8901882326995867560[226] = 0.0;
   out_8901882326995867560[227] = 0.0;
   out_8901882326995867560[228] = 1.0;
   out_8901882326995867560[229] = 0.0;
   out_8901882326995867560[230] = 0.0;
   out_8901882326995867560[231] = 0.0;
   out_8901882326995867560[232] = 0.0;
   out_8901882326995867560[233] = 0.0;
   out_8901882326995867560[234] = 0.0;
   out_8901882326995867560[235] = 0.0;
   out_8901882326995867560[236] = 0.0;
   out_8901882326995867560[237] = 0.0;
   out_8901882326995867560[238] = 0.0;
   out_8901882326995867560[239] = 0.0;
   out_8901882326995867560[240] = 0.0;
   out_8901882326995867560[241] = 0.0;
   out_8901882326995867560[242] = 0.0;
   out_8901882326995867560[243] = 0.0;
   out_8901882326995867560[244] = 0.0;
   out_8901882326995867560[245] = 0.0;
   out_8901882326995867560[246] = 0.0;
   out_8901882326995867560[247] = 1.0;
   out_8901882326995867560[248] = 0.0;
   out_8901882326995867560[249] = 0.0;
   out_8901882326995867560[250] = 0.0;
   out_8901882326995867560[251] = 0.0;
   out_8901882326995867560[252] = 0.0;
   out_8901882326995867560[253] = 0.0;
   out_8901882326995867560[254] = 0.0;
   out_8901882326995867560[255] = 0.0;
   out_8901882326995867560[256] = 0.0;
   out_8901882326995867560[257] = 0.0;
   out_8901882326995867560[258] = 0.0;
   out_8901882326995867560[259] = 0.0;
   out_8901882326995867560[260] = 0.0;
   out_8901882326995867560[261] = 0.0;
   out_8901882326995867560[262] = 0.0;
   out_8901882326995867560[263] = 0.0;
   out_8901882326995867560[264] = 0.0;
   out_8901882326995867560[265] = 0.0;
   out_8901882326995867560[266] = 1.0;
   out_8901882326995867560[267] = 0.0;
   out_8901882326995867560[268] = 0.0;
   out_8901882326995867560[269] = 0.0;
   out_8901882326995867560[270] = 0.0;
   out_8901882326995867560[271] = 0.0;
   out_8901882326995867560[272] = 0.0;
   out_8901882326995867560[273] = 0.0;
   out_8901882326995867560[274] = 0.0;
   out_8901882326995867560[275] = 0.0;
   out_8901882326995867560[276] = 0.0;
   out_8901882326995867560[277] = 0.0;
   out_8901882326995867560[278] = 0.0;
   out_8901882326995867560[279] = 0.0;
   out_8901882326995867560[280] = 0.0;
   out_8901882326995867560[281] = 0.0;
   out_8901882326995867560[282] = 0.0;
   out_8901882326995867560[283] = 0.0;
   out_8901882326995867560[284] = 0.0;
   out_8901882326995867560[285] = 1.0;
   out_8901882326995867560[286] = 0.0;
   out_8901882326995867560[287] = 0.0;
   out_8901882326995867560[288] = 0.0;
   out_8901882326995867560[289] = 0.0;
   out_8901882326995867560[290] = 0.0;
   out_8901882326995867560[291] = 0.0;
   out_8901882326995867560[292] = 0.0;
   out_8901882326995867560[293] = 0.0;
   out_8901882326995867560[294] = 0.0;
   out_8901882326995867560[295] = 0.0;
   out_8901882326995867560[296] = 0.0;
   out_8901882326995867560[297] = 0.0;
   out_8901882326995867560[298] = 0.0;
   out_8901882326995867560[299] = 0.0;
   out_8901882326995867560[300] = 0.0;
   out_8901882326995867560[301] = 0.0;
   out_8901882326995867560[302] = 0.0;
   out_8901882326995867560[303] = 0.0;
   out_8901882326995867560[304] = 1.0;
   out_8901882326995867560[305] = 0.0;
   out_8901882326995867560[306] = 0.0;
   out_8901882326995867560[307] = 0.0;
   out_8901882326995867560[308] = 0.0;
   out_8901882326995867560[309] = 0.0;
   out_8901882326995867560[310] = 0.0;
   out_8901882326995867560[311] = 0.0;
   out_8901882326995867560[312] = 0.0;
   out_8901882326995867560[313] = 0.0;
   out_8901882326995867560[314] = 0.0;
   out_8901882326995867560[315] = 0.0;
   out_8901882326995867560[316] = 0.0;
   out_8901882326995867560[317] = 0.0;
   out_8901882326995867560[318] = 0.0;
   out_8901882326995867560[319] = 0.0;
   out_8901882326995867560[320] = 0.0;
   out_8901882326995867560[321] = 0.0;
   out_8901882326995867560[322] = 0.0;
   out_8901882326995867560[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_626905901028096373) {
   out_626905901028096373[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_626905901028096373[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_626905901028096373[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_626905901028096373[3] = dt*state[12] + state[3];
   out_626905901028096373[4] = dt*state[13] + state[4];
   out_626905901028096373[5] = dt*state[14] + state[5];
   out_626905901028096373[6] = state[6];
   out_626905901028096373[7] = state[7];
   out_626905901028096373[8] = state[8];
   out_626905901028096373[9] = state[9];
   out_626905901028096373[10] = state[10];
   out_626905901028096373[11] = state[11];
   out_626905901028096373[12] = state[12];
   out_626905901028096373[13] = state[13];
   out_626905901028096373[14] = state[14];
   out_626905901028096373[15] = state[15];
   out_626905901028096373[16] = state[16];
   out_626905901028096373[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4748884254210317015) {
   out_4748884254210317015[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4748884254210317015[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4748884254210317015[2] = 0;
   out_4748884254210317015[3] = 0;
   out_4748884254210317015[4] = 0;
   out_4748884254210317015[5] = 0;
   out_4748884254210317015[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4748884254210317015[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4748884254210317015[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4748884254210317015[9] = 0;
   out_4748884254210317015[10] = 0;
   out_4748884254210317015[11] = 0;
   out_4748884254210317015[12] = 0;
   out_4748884254210317015[13] = 0;
   out_4748884254210317015[14] = 0;
   out_4748884254210317015[15] = 0;
   out_4748884254210317015[16] = 0;
   out_4748884254210317015[17] = 0;
   out_4748884254210317015[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4748884254210317015[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4748884254210317015[20] = 0;
   out_4748884254210317015[21] = 0;
   out_4748884254210317015[22] = 0;
   out_4748884254210317015[23] = 0;
   out_4748884254210317015[24] = 0;
   out_4748884254210317015[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4748884254210317015[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4748884254210317015[27] = 0;
   out_4748884254210317015[28] = 0;
   out_4748884254210317015[29] = 0;
   out_4748884254210317015[30] = 0;
   out_4748884254210317015[31] = 0;
   out_4748884254210317015[32] = 0;
   out_4748884254210317015[33] = 0;
   out_4748884254210317015[34] = 0;
   out_4748884254210317015[35] = 0;
   out_4748884254210317015[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4748884254210317015[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4748884254210317015[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4748884254210317015[39] = 0;
   out_4748884254210317015[40] = 0;
   out_4748884254210317015[41] = 0;
   out_4748884254210317015[42] = 0;
   out_4748884254210317015[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4748884254210317015[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4748884254210317015[45] = 0;
   out_4748884254210317015[46] = 0;
   out_4748884254210317015[47] = 0;
   out_4748884254210317015[48] = 0;
   out_4748884254210317015[49] = 0;
   out_4748884254210317015[50] = 0;
   out_4748884254210317015[51] = 0;
   out_4748884254210317015[52] = 0;
   out_4748884254210317015[53] = 0;
   out_4748884254210317015[54] = 0;
   out_4748884254210317015[55] = 0;
   out_4748884254210317015[56] = 0;
   out_4748884254210317015[57] = 1;
   out_4748884254210317015[58] = 0;
   out_4748884254210317015[59] = 0;
   out_4748884254210317015[60] = 0;
   out_4748884254210317015[61] = 0;
   out_4748884254210317015[62] = 0;
   out_4748884254210317015[63] = 0;
   out_4748884254210317015[64] = 0;
   out_4748884254210317015[65] = 0;
   out_4748884254210317015[66] = dt;
   out_4748884254210317015[67] = 0;
   out_4748884254210317015[68] = 0;
   out_4748884254210317015[69] = 0;
   out_4748884254210317015[70] = 0;
   out_4748884254210317015[71] = 0;
   out_4748884254210317015[72] = 0;
   out_4748884254210317015[73] = 0;
   out_4748884254210317015[74] = 0;
   out_4748884254210317015[75] = 0;
   out_4748884254210317015[76] = 1;
   out_4748884254210317015[77] = 0;
   out_4748884254210317015[78] = 0;
   out_4748884254210317015[79] = 0;
   out_4748884254210317015[80] = 0;
   out_4748884254210317015[81] = 0;
   out_4748884254210317015[82] = 0;
   out_4748884254210317015[83] = 0;
   out_4748884254210317015[84] = 0;
   out_4748884254210317015[85] = dt;
   out_4748884254210317015[86] = 0;
   out_4748884254210317015[87] = 0;
   out_4748884254210317015[88] = 0;
   out_4748884254210317015[89] = 0;
   out_4748884254210317015[90] = 0;
   out_4748884254210317015[91] = 0;
   out_4748884254210317015[92] = 0;
   out_4748884254210317015[93] = 0;
   out_4748884254210317015[94] = 0;
   out_4748884254210317015[95] = 1;
   out_4748884254210317015[96] = 0;
   out_4748884254210317015[97] = 0;
   out_4748884254210317015[98] = 0;
   out_4748884254210317015[99] = 0;
   out_4748884254210317015[100] = 0;
   out_4748884254210317015[101] = 0;
   out_4748884254210317015[102] = 0;
   out_4748884254210317015[103] = 0;
   out_4748884254210317015[104] = dt;
   out_4748884254210317015[105] = 0;
   out_4748884254210317015[106] = 0;
   out_4748884254210317015[107] = 0;
   out_4748884254210317015[108] = 0;
   out_4748884254210317015[109] = 0;
   out_4748884254210317015[110] = 0;
   out_4748884254210317015[111] = 0;
   out_4748884254210317015[112] = 0;
   out_4748884254210317015[113] = 0;
   out_4748884254210317015[114] = 1;
   out_4748884254210317015[115] = 0;
   out_4748884254210317015[116] = 0;
   out_4748884254210317015[117] = 0;
   out_4748884254210317015[118] = 0;
   out_4748884254210317015[119] = 0;
   out_4748884254210317015[120] = 0;
   out_4748884254210317015[121] = 0;
   out_4748884254210317015[122] = 0;
   out_4748884254210317015[123] = 0;
   out_4748884254210317015[124] = 0;
   out_4748884254210317015[125] = 0;
   out_4748884254210317015[126] = 0;
   out_4748884254210317015[127] = 0;
   out_4748884254210317015[128] = 0;
   out_4748884254210317015[129] = 0;
   out_4748884254210317015[130] = 0;
   out_4748884254210317015[131] = 0;
   out_4748884254210317015[132] = 0;
   out_4748884254210317015[133] = 1;
   out_4748884254210317015[134] = 0;
   out_4748884254210317015[135] = 0;
   out_4748884254210317015[136] = 0;
   out_4748884254210317015[137] = 0;
   out_4748884254210317015[138] = 0;
   out_4748884254210317015[139] = 0;
   out_4748884254210317015[140] = 0;
   out_4748884254210317015[141] = 0;
   out_4748884254210317015[142] = 0;
   out_4748884254210317015[143] = 0;
   out_4748884254210317015[144] = 0;
   out_4748884254210317015[145] = 0;
   out_4748884254210317015[146] = 0;
   out_4748884254210317015[147] = 0;
   out_4748884254210317015[148] = 0;
   out_4748884254210317015[149] = 0;
   out_4748884254210317015[150] = 0;
   out_4748884254210317015[151] = 0;
   out_4748884254210317015[152] = 1;
   out_4748884254210317015[153] = 0;
   out_4748884254210317015[154] = 0;
   out_4748884254210317015[155] = 0;
   out_4748884254210317015[156] = 0;
   out_4748884254210317015[157] = 0;
   out_4748884254210317015[158] = 0;
   out_4748884254210317015[159] = 0;
   out_4748884254210317015[160] = 0;
   out_4748884254210317015[161] = 0;
   out_4748884254210317015[162] = 0;
   out_4748884254210317015[163] = 0;
   out_4748884254210317015[164] = 0;
   out_4748884254210317015[165] = 0;
   out_4748884254210317015[166] = 0;
   out_4748884254210317015[167] = 0;
   out_4748884254210317015[168] = 0;
   out_4748884254210317015[169] = 0;
   out_4748884254210317015[170] = 0;
   out_4748884254210317015[171] = 1;
   out_4748884254210317015[172] = 0;
   out_4748884254210317015[173] = 0;
   out_4748884254210317015[174] = 0;
   out_4748884254210317015[175] = 0;
   out_4748884254210317015[176] = 0;
   out_4748884254210317015[177] = 0;
   out_4748884254210317015[178] = 0;
   out_4748884254210317015[179] = 0;
   out_4748884254210317015[180] = 0;
   out_4748884254210317015[181] = 0;
   out_4748884254210317015[182] = 0;
   out_4748884254210317015[183] = 0;
   out_4748884254210317015[184] = 0;
   out_4748884254210317015[185] = 0;
   out_4748884254210317015[186] = 0;
   out_4748884254210317015[187] = 0;
   out_4748884254210317015[188] = 0;
   out_4748884254210317015[189] = 0;
   out_4748884254210317015[190] = 1;
   out_4748884254210317015[191] = 0;
   out_4748884254210317015[192] = 0;
   out_4748884254210317015[193] = 0;
   out_4748884254210317015[194] = 0;
   out_4748884254210317015[195] = 0;
   out_4748884254210317015[196] = 0;
   out_4748884254210317015[197] = 0;
   out_4748884254210317015[198] = 0;
   out_4748884254210317015[199] = 0;
   out_4748884254210317015[200] = 0;
   out_4748884254210317015[201] = 0;
   out_4748884254210317015[202] = 0;
   out_4748884254210317015[203] = 0;
   out_4748884254210317015[204] = 0;
   out_4748884254210317015[205] = 0;
   out_4748884254210317015[206] = 0;
   out_4748884254210317015[207] = 0;
   out_4748884254210317015[208] = 0;
   out_4748884254210317015[209] = 1;
   out_4748884254210317015[210] = 0;
   out_4748884254210317015[211] = 0;
   out_4748884254210317015[212] = 0;
   out_4748884254210317015[213] = 0;
   out_4748884254210317015[214] = 0;
   out_4748884254210317015[215] = 0;
   out_4748884254210317015[216] = 0;
   out_4748884254210317015[217] = 0;
   out_4748884254210317015[218] = 0;
   out_4748884254210317015[219] = 0;
   out_4748884254210317015[220] = 0;
   out_4748884254210317015[221] = 0;
   out_4748884254210317015[222] = 0;
   out_4748884254210317015[223] = 0;
   out_4748884254210317015[224] = 0;
   out_4748884254210317015[225] = 0;
   out_4748884254210317015[226] = 0;
   out_4748884254210317015[227] = 0;
   out_4748884254210317015[228] = 1;
   out_4748884254210317015[229] = 0;
   out_4748884254210317015[230] = 0;
   out_4748884254210317015[231] = 0;
   out_4748884254210317015[232] = 0;
   out_4748884254210317015[233] = 0;
   out_4748884254210317015[234] = 0;
   out_4748884254210317015[235] = 0;
   out_4748884254210317015[236] = 0;
   out_4748884254210317015[237] = 0;
   out_4748884254210317015[238] = 0;
   out_4748884254210317015[239] = 0;
   out_4748884254210317015[240] = 0;
   out_4748884254210317015[241] = 0;
   out_4748884254210317015[242] = 0;
   out_4748884254210317015[243] = 0;
   out_4748884254210317015[244] = 0;
   out_4748884254210317015[245] = 0;
   out_4748884254210317015[246] = 0;
   out_4748884254210317015[247] = 1;
   out_4748884254210317015[248] = 0;
   out_4748884254210317015[249] = 0;
   out_4748884254210317015[250] = 0;
   out_4748884254210317015[251] = 0;
   out_4748884254210317015[252] = 0;
   out_4748884254210317015[253] = 0;
   out_4748884254210317015[254] = 0;
   out_4748884254210317015[255] = 0;
   out_4748884254210317015[256] = 0;
   out_4748884254210317015[257] = 0;
   out_4748884254210317015[258] = 0;
   out_4748884254210317015[259] = 0;
   out_4748884254210317015[260] = 0;
   out_4748884254210317015[261] = 0;
   out_4748884254210317015[262] = 0;
   out_4748884254210317015[263] = 0;
   out_4748884254210317015[264] = 0;
   out_4748884254210317015[265] = 0;
   out_4748884254210317015[266] = 1;
   out_4748884254210317015[267] = 0;
   out_4748884254210317015[268] = 0;
   out_4748884254210317015[269] = 0;
   out_4748884254210317015[270] = 0;
   out_4748884254210317015[271] = 0;
   out_4748884254210317015[272] = 0;
   out_4748884254210317015[273] = 0;
   out_4748884254210317015[274] = 0;
   out_4748884254210317015[275] = 0;
   out_4748884254210317015[276] = 0;
   out_4748884254210317015[277] = 0;
   out_4748884254210317015[278] = 0;
   out_4748884254210317015[279] = 0;
   out_4748884254210317015[280] = 0;
   out_4748884254210317015[281] = 0;
   out_4748884254210317015[282] = 0;
   out_4748884254210317015[283] = 0;
   out_4748884254210317015[284] = 0;
   out_4748884254210317015[285] = 1;
   out_4748884254210317015[286] = 0;
   out_4748884254210317015[287] = 0;
   out_4748884254210317015[288] = 0;
   out_4748884254210317015[289] = 0;
   out_4748884254210317015[290] = 0;
   out_4748884254210317015[291] = 0;
   out_4748884254210317015[292] = 0;
   out_4748884254210317015[293] = 0;
   out_4748884254210317015[294] = 0;
   out_4748884254210317015[295] = 0;
   out_4748884254210317015[296] = 0;
   out_4748884254210317015[297] = 0;
   out_4748884254210317015[298] = 0;
   out_4748884254210317015[299] = 0;
   out_4748884254210317015[300] = 0;
   out_4748884254210317015[301] = 0;
   out_4748884254210317015[302] = 0;
   out_4748884254210317015[303] = 0;
   out_4748884254210317015[304] = 1;
   out_4748884254210317015[305] = 0;
   out_4748884254210317015[306] = 0;
   out_4748884254210317015[307] = 0;
   out_4748884254210317015[308] = 0;
   out_4748884254210317015[309] = 0;
   out_4748884254210317015[310] = 0;
   out_4748884254210317015[311] = 0;
   out_4748884254210317015[312] = 0;
   out_4748884254210317015[313] = 0;
   out_4748884254210317015[314] = 0;
   out_4748884254210317015[315] = 0;
   out_4748884254210317015[316] = 0;
   out_4748884254210317015[317] = 0;
   out_4748884254210317015[318] = 0;
   out_4748884254210317015[319] = 0;
   out_4748884254210317015[320] = 0;
   out_4748884254210317015[321] = 0;
   out_4748884254210317015[322] = 0;
   out_4748884254210317015[323] = 1;
}
void h_4(double *state, double *unused, double *out_7026846399024815683) {
   out_7026846399024815683[0] = state[6] + state[9];
   out_7026846399024815683[1] = state[7] + state[10];
   out_7026846399024815683[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_3053800520243908839) {
   out_3053800520243908839[0] = 0;
   out_3053800520243908839[1] = 0;
   out_3053800520243908839[2] = 0;
   out_3053800520243908839[3] = 0;
   out_3053800520243908839[4] = 0;
   out_3053800520243908839[5] = 0;
   out_3053800520243908839[6] = 1;
   out_3053800520243908839[7] = 0;
   out_3053800520243908839[8] = 0;
   out_3053800520243908839[9] = 1;
   out_3053800520243908839[10] = 0;
   out_3053800520243908839[11] = 0;
   out_3053800520243908839[12] = 0;
   out_3053800520243908839[13] = 0;
   out_3053800520243908839[14] = 0;
   out_3053800520243908839[15] = 0;
   out_3053800520243908839[16] = 0;
   out_3053800520243908839[17] = 0;
   out_3053800520243908839[18] = 0;
   out_3053800520243908839[19] = 0;
   out_3053800520243908839[20] = 0;
   out_3053800520243908839[21] = 0;
   out_3053800520243908839[22] = 0;
   out_3053800520243908839[23] = 0;
   out_3053800520243908839[24] = 0;
   out_3053800520243908839[25] = 1;
   out_3053800520243908839[26] = 0;
   out_3053800520243908839[27] = 0;
   out_3053800520243908839[28] = 1;
   out_3053800520243908839[29] = 0;
   out_3053800520243908839[30] = 0;
   out_3053800520243908839[31] = 0;
   out_3053800520243908839[32] = 0;
   out_3053800520243908839[33] = 0;
   out_3053800520243908839[34] = 0;
   out_3053800520243908839[35] = 0;
   out_3053800520243908839[36] = 0;
   out_3053800520243908839[37] = 0;
   out_3053800520243908839[38] = 0;
   out_3053800520243908839[39] = 0;
   out_3053800520243908839[40] = 0;
   out_3053800520243908839[41] = 0;
   out_3053800520243908839[42] = 0;
   out_3053800520243908839[43] = 0;
   out_3053800520243908839[44] = 1;
   out_3053800520243908839[45] = 0;
   out_3053800520243908839[46] = 0;
   out_3053800520243908839[47] = 1;
   out_3053800520243908839[48] = 0;
   out_3053800520243908839[49] = 0;
   out_3053800520243908839[50] = 0;
   out_3053800520243908839[51] = 0;
   out_3053800520243908839[52] = 0;
   out_3053800520243908839[53] = 0;
}
void h_10(double *state, double *unused, double *out_5866578907868895190) {
   out_5866578907868895190[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_5866578907868895190[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_5866578907868895190[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_4141864240067644669) {
   out_4141864240067644669[0] = 0;
   out_4141864240067644669[1] = 9.8100000000000005*cos(state[1]);
   out_4141864240067644669[2] = 0;
   out_4141864240067644669[3] = 0;
   out_4141864240067644669[4] = -state[8];
   out_4141864240067644669[5] = state[7];
   out_4141864240067644669[6] = 0;
   out_4141864240067644669[7] = state[5];
   out_4141864240067644669[8] = -state[4];
   out_4141864240067644669[9] = 0;
   out_4141864240067644669[10] = 0;
   out_4141864240067644669[11] = 0;
   out_4141864240067644669[12] = 1;
   out_4141864240067644669[13] = 0;
   out_4141864240067644669[14] = 0;
   out_4141864240067644669[15] = 1;
   out_4141864240067644669[16] = 0;
   out_4141864240067644669[17] = 0;
   out_4141864240067644669[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_4141864240067644669[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_4141864240067644669[20] = 0;
   out_4141864240067644669[21] = state[8];
   out_4141864240067644669[22] = 0;
   out_4141864240067644669[23] = -state[6];
   out_4141864240067644669[24] = -state[5];
   out_4141864240067644669[25] = 0;
   out_4141864240067644669[26] = state[3];
   out_4141864240067644669[27] = 0;
   out_4141864240067644669[28] = 0;
   out_4141864240067644669[29] = 0;
   out_4141864240067644669[30] = 0;
   out_4141864240067644669[31] = 1;
   out_4141864240067644669[32] = 0;
   out_4141864240067644669[33] = 0;
   out_4141864240067644669[34] = 1;
   out_4141864240067644669[35] = 0;
   out_4141864240067644669[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_4141864240067644669[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_4141864240067644669[38] = 0;
   out_4141864240067644669[39] = -state[7];
   out_4141864240067644669[40] = state[6];
   out_4141864240067644669[41] = 0;
   out_4141864240067644669[42] = state[4];
   out_4141864240067644669[43] = -state[3];
   out_4141864240067644669[44] = 0;
   out_4141864240067644669[45] = 0;
   out_4141864240067644669[46] = 0;
   out_4141864240067644669[47] = 0;
   out_4141864240067644669[48] = 0;
   out_4141864240067644669[49] = 0;
   out_4141864240067644669[50] = 1;
   out_4141864240067644669[51] = 0;
   out_4141864240067644669[52] = 0;
   out_4141864240067644669[53] = 1;
}
void h_13(double *state, double *unused, double *out_4125750207028660407) {
   out_4125750207028660407[0] = state[3];
   out_4125750207028660407[1] = state[4];
   out_4125750207028660407[2] = state[5];
}
void H_13(double *state, double *unused, double *out_6266074345576241640) {
   out_6266074345576241640[0] = 0;
   out_6266074345576241640[1] = 0;
   out_6266074345576241640[2] = 0;
   out_6266074345576241640[3] = 1;
   out_6266074345576241640[4] = 0;
   out_6266074345576241640[5] = 0;
   out_6266074345576241640[6] = 0;
   out_6266074345576241640[7] = 0;
   out_6266074345576241640[8] = 0;
   out_6266074345576241640[9] = 0;
   out_6266074345576241640[10] = 0;
   out_6266074345576241640[11] = 0;
   out_6266074345576241640[12] = 0;
   out_6266074345576241640[13] = 0;
   out_6266074345576241640[14] = 0;
   out_6266074345576241640[15] = 0;
   out_6266074345576241640[16] = 0;
   out_6266074345576241640[17] = 0;
   out_6266074345576241640[18] = 0;
   out_6266074345576241640[19] = 0;
   out_6266074345576241640[20] = 0;
   out_6266074345576241640[21] = 0;
   out_6266074345576241640[22] = 1;
   out_6266074345576241640[23] = 0;
   out_6266074345576241640[24] = 0;
   out_6266074345576241640[25] = 0;
   out_6266074345576241640[26] = 0;
   out_6266074345576241640[27] = 0;
   out_6266074345576241640[28] = 0;
   out_6266074345576241640[29] = 0;
   out_6266074345576241640[30] = 0;
   out_6266074345576241640[31] = 0;
   out_6266074345576241640[32] = 0;
   out_6266074345576241640[33] = 0;
   out_6266074345576241640[34] = 0;
   out_6266074345576241640[35] = 0;
   out_6266074345576241640[36] = 0;
   out_6266074345576241640[37] = 0;
   out_6266074345576241640[38] = 0;
   out_6266074345576241640[39] = 0;
   out_6266074345576241640[40] = 0;
   out_6266074345576241640[41] = 1;
   out_6266074345576241640[42] = 0;
   out_6266074345576241640[43] = 0;
   out_6266074345576241640[44] = 0;
   out_6266074345576241640[45] = 0;
   out_6266074345576241640[46] = 0;
   out_6266074345576241640[47] = 0;
   out_6266074345576241640[48] = 0;
   out_6266074345576241640[49] = 0;
   out_6266074345576241640[50] = 0;
   out_6266074345576241640[51] = 0;
   out_6266074345576241640[52] = 0;
   out_6266074345576241640[53] = 0;
}
void h_14(double *state, double *unused, double *out_6389599779394476540) {
   out_6389599779394476540[0] = state[6];
   out_6389599779394476540[1] = state[7];
   out_6389599779394476540[2] = state[8];
}
void H_14(double *state, double *unused, double *out_7017041376583393368) {
   out_7017041376583393368[0] = 0;
   out_7017041376583393368[1] = 0;
   out_7017041376583393368[2] = 0;
   out_7017041376583393368[3] = 0;
   out_7017041376583393368[4] = 0;
   out_7017041376583393368[5] = 0;
   out_7017041376583393368[6] = 1;
   out_7017041376583393368[7] = 0;
   out_7017041376583393368[8] = 0;
   out_7017041376583393368[9] = 0;
   out_7017041376583393368[10] = 0;
   out_7017041376583393368[11] = 0;
   out_7017041376583393368[12] = 0;
   out_7017041376583393368[13] = 0;
   out_7017041376583393368[14] = 0;
   out_7017041376583393368[15] = 0;
   out_7017041376583393368[16] = 0;
   out_7017041376583393368[17] = 0;
   out_7017041376583393368[18] = 0;
   out_7017041376583393368[19] = 0;
   out_7017041376583393368[20] = 0;
   out_7017041376583393368[21] = 0;
   out_7017041376583393368[22] = 0;
   out_7017041376583393368[23] = 0;
   out_7017041376583393368[24] = 0;
   out_7017041376583393368[25] = 1;
   out_7017041376583393368[26] = 0;
   out_7017041376583393368[27] = 0;
   out_7017041376583393368[28] = 0;
   out_7017041376583393368[29] = 0;
   out_7017041376583393368[30] = 0;
   out_7017041376583393368[31] = 0;
   out_7017041376583393368[32] = 0;
   out_7017041376583393368[33] = 0;
   out_7017041376583393368[34] = 0;
   out_7017041376583393368[35] = 0;
   out_7017041376583393368[36] = 0;
   out_7017041376583393368[37] = 0;
   out_7017041376583393368[38] = 0;
   out_7017041376583393368[39] = 0;
   out_7017041376583393368[40] = 0;
   out_7017041376583393368[41] = 0;
   out_7017041376583393368[42] = 0;
   out_7017041376583393368[43] = 0;
   out_7017041376583393368[44] = 1;
   out_7017041376583393368[45] = 0;
   out_7017041376583393368[46] = 0;
   out_7017041376583393368[47] = 0;
   out_7017041376583393368[48] = 0;
   out_7017041376583393368[49] = 0;
   out_7017041376583393368[50] = 0;
   out_7017041376583393368[51] = 0;
   out_7017041376583393368[52] = 0;
   out_7017041376583393368[53] = 0;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_7428439602300949078) {
  err_fun(nom_x, delta_x, out_7428439602300949078);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4461939905941495598) {
  inv_err_fun(nom_x, true_x, out_4461939905941495598);
}
void pose_H_mod_fun(double *state, double *out_8901882326995867560) {
  H_mod_fun(state, out_8901882326995867560);
}
void pose_f_fun(double *state, double dt, double *out_626905901028096373) {
  f_fun(state,  dt, out_626905901028096373);
}
void pose_F_fun(double *state, double dt, double *out_4748884254210317015) {
  F_fun(state,  dt, out_4748884254210317015);
}
void pose_h_4(double *state, double *unused, double *out_7026846399024815683) {
  h_4(state, unused, out_7026846399024815683);
}
void pose_H_4(double *state, double *unused, double *out_3053800520243908839) {
  H_4(state, unused, out_3053800520243908839);
}
void pose_h_10(double *state, double *unused, double *out_5866578907868895190) {
  h_10(state, unused, out_5866578907868895190);
}
void pose_H_10(double *state, double *unused, double *out_4141864240067644669) {
  H_10(state, unused, out_4141864240067644669);
}
void pose_h_13(double *state, double *unused, double *out_4125750207028660407) {
  h_13(state, unused, out_4125750207028660407);
}
void pose_H_13(double *state, double *unused, double *out_6266074345576241640) {
  H_13(state, unused, out_6266074345576241640);
}
void pose_h_14(double *state, double *unused, double *out_6389599779394476540) {
  h_14(state, unused, out_6389599779394476540);
}
void pose_H_14(double *state, double *unused, double *out_7017041376583393368) {
  H_14(state, unused, out_7017041376583393368);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
