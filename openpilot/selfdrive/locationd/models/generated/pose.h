#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_7428439602300949078);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4461939905941495598);
void pose_H_mod_fun(double *state, double *out_8901882326995867560);
void pose_f_fun(double *state, double dt, double *out_626905901028096373);
void pose_F_fun(double *state, double dt, double *out_4748884254210317015);
void pose_h_4(double *state, double *unused, double *out_7026846399024815683);
void pose_H_4(double *state, double *unused, double *out_3053800520243908839);
void pose_h_10(double *state, double *unused, double *out_5866578907868895190);
void pose_H_10(double *state, double *unused, double *out_4141864240067644669);
void pose_h_13(double *state, double *unused, double *out_4125750207028660407);
void pose_H_13(double *state, double *unused, double *out_6266074345576241640);
void pose_h_14(double *state, double *unused, double *out_6389599779394476540);
void pose_H_14(double *state, double *unused, double *out_7017041376583393368);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}