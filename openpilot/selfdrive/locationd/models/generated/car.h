#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_6647367556534977117);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4541481152887392604);
void car_H_mod_fun(double *state, double *out_6944943918574415738);
void car_f_fun(double *state, double dt, double *out_958925996163216625);
void car_F_fun(double *state, double dt, double *out_9115538401992712731);
void car_h_25(double *state, double *unused, double *out_93690580710096946);
void car_H_25(double *state, double *unused, double *out_2308611929222898641);
void car_h_24(double *state, double *unused, double *out_4910485329831098445);
void car_H_24(double *state, double *unused, double *out_6910066958417457750);
void car_h_30(double *state, double *unused, double *out_7109525376275889024);
void car_H_30(double *state, double *unused, double *out_2219084400904709557);
void car_h_26(double *state, double *unused, double *out_7712841260952366541);
void car_H_26(double *state, double *unused, double *out_1432891389651157583);
void car_h_27(double *state, double *unused, double *out_1282200002827200523);
void car_H_27(double *state, double *unused, double *out_4509670279233660);
void car_h_29(double *state, double *unused, double *out_1007005940542694634);
void car_H_29(double *state, double *unused, double *out_1708853056590317373);
void car_h_28(double *state, double *unused, double *out_3886605323635898174);
void car_H_28(double *state, double *unused, double *out_6791252073659847947);
void car_h_31(double *state, double *unused, double *out_6007423607380845319);
void car_H_31(double *state, double *unused, double *out_2339257891099859069);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}