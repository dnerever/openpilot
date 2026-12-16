#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_6647367556534977117) {
   out_6647367556534977117[0] = delta_x[0] + nom_x[0];
   out_6647367556534977117[1] = delta_x[1] + nom_x[1];
   out_6647367556534977117[2] = delta_x[2] + nom_x[2];
   out_6647367556534977117[3] = delta_x[3] + nom_x[3];
   out_6647367556534977117[4] = delta_x[4] + nom_x[4];
   out_6647367556534977117[5] = delta_x[5] + nom_x[5];
   out_6647367556534977117[6] = delta_x[6] + nom_x[6];
   out_6647367556534977117[7] = delta_x[7] + nom_x[7];
   out_6647367556534977117[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4541481152887392604) {
   out_4541481152887392604[0] = -nom_x[0] + true_x[0];
   out_4541481152887392604[1] = -nom_x[1] + true_x[1];
   out_4541481152887392604[2] = -nom_x[2] + true_x[2];
   out_4541481152887392604[3] = -nom_x[3] + true_x[3];
   out_4541481152887392604[4] = -nom_x[4] + true_x[4];
   out_4541481152887392604[5] = -nom_x[5] + true_x[5];
   out_4541481152887392604[6] = -nom_x[6] + true_x[6];
   out_4541481152887392604[7] = -nom_x[7] + true_x[7];
   out_4541481152887392604[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_6944943918574415738) {
   out_6944943918574415738[0] = 1.0;
   out_6944943918574415738[1] = 0.0;
   out_6944943918574415738[2] = 0.0;
   out_6944943918574415738[3] = 0.0;
   out_6944943918574415738[4] = 0.0;
   out_6944943918574415738[5] = 0.0;
   out_6944943918574415738[6] = 0.0;
   out_6944943918574415738[7] = 0.0;
   out_6944943918574415738[8] = 0.0;
   out_6944943918574415738[9] = 0.0;
   out_6944943918574415738[10] = 1.0;
   out_6944943918574415738[11] = 0.0;
   out_6944943918574415738[12] = 0.0;
   out_6944943918574415738[13] = 0.0;
   out_6944943918574415738[14] = 0.0;
   out_6944943918574415738[15] = 0.0;
   out_6944943918574415738[16] = 0.0;
   out_6944943918574415738[17] = 0.0;
   out_6944943918574415738[18] = 0.0;
   out_6944943918574415738[19] = 0.0;
   out_6944943918574415738[20] = 1.0;
   out_6944943918574415738[21] = 0.0;
   out_6944943918574415738[22] = 0.0;
   out_6944943918574415738[23] = 0.0;
   out_6944943918574415738[24] = 0.0;
   out_6944943918574415738[25] = 0.0;
   out_6944943918574415738[26] = 0.0;
   out_6944943918574415738[27] = 0.0;
   out_6944943918574415738[28] = 0.0;
   out_6944943918574415738[29] = 0.0;
   out_6944943918574415738[30] = 1.0;
   out_6944943918574415738[31] = 0.0;
   out_6944943918574415738[32] = 0.0;
   out_6944943918574415738[33] = 0.0;
   out_6944943918574415738[34] = 0.0;
   out_6944943918574415738[35] = 0.0;
   out_6944943918574415738[36] = 0.0;
   out_6944943918574415738[37] = 0.0;
   out_6944943918574415738[38] = 0.0;
   out_6944943918574415738[39] = 0.0;
   out_6944943918574415738[40] = 1.0;
   out_6944943918574415738[41] = 0.0;
   out_6944943918574415738[42] = 0.0;
   out_6944943918574415738[43] = 0.0;
   out_6944943918574415738[44] = 0.0;
   out_6944943918574415738[45] = 0.0;
   out_6944943918574415738[46] = 0.0;
   out_6944943918574415738[47] = 0.0;
   out_6944943918574415738[48] = 0.0;
   out_6944943918574415738[49] = 0.0;
   out_6944943918574415738[50] = 1.0;
   out_6944943918574415738[51] = 0.0;
   out_6944943918574415738[52] = 0.0;
   out_6944943918574415738[53] = 0.0;
   out_6944943918574415738[54] = 0.0;
   out_6944943918574415738[55] = 0.0;
   out_6944943918574415738[56] = 0.0;
   out_6944943918574415738[57] = 0.0;
   out_6944943918574415738[58] = 0.0;
   out_6944943918574415738[59] = 0.0;
   out_6944943918574415738[60] = 1.0;
   out_6944943918574415738[61] = 0.0;
   out_6944943918574415738[62] = 0.0;
   out_6944943918574415738[63] = 0.0;
   out_6944943918574415738[64] = 0.0;
   out_6944943918574415738[65] = 0.0;
   out_6944943918574415738[66] = 0.0;
   out_6944943918574415738[67] = 0.0;
   out_6944943918574415738[68] = 0.0;
   out_6944943918574415738[69] = 0.0;
   out_6944943918574415738[70] = 1.0;
   out_6944943918574415738[71] = 0.0;
   out_6944943918574415738[72] = 0.0;
   out_6944943918574415738[73] = 0.0;
   out_6944943918574415738[74] = 0.0;
   out_6944943918574415738[75] = 0.0;
   out_6944943918574415738[76] = 0.0;
   out_6944943918574415738[77] = 0.0;
   out_6944943918574415738[78] = 0.0;
   out_6944943918574415738[79] = 0.0;
   out_6944943918574415738[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_958925996163216625) {
   out_958925996163216625[0] = state[0];
   out_958925996163216625[1] = state[1];
   out_958925996163216625[2] = state[2];
   out_958925996163216625[3] = state[3];
   out_958925996163216625[4] = state[4];
   out_958925996163216625[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_958925996163216625[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_958925996163216625[7] = state[7];
   out_958925996163216625[8] = state[8];
}
void F_fun(double *state, double dt, double *out_9115538401992712731) {
   out_9115538401992712731[0] = 1;
   out_9115538401992712731[1] = 0;
   out_9115538401992712731[2] = 0;
   out_9115538401992712731[3] = 0;
   out_9115538401992712731[4] = 0;
   out_9115538401992712731[5] = 0;
   out_9115538401992712731[6] = 0;
   out_9115538401992712731[7] = 0;
   out_9115538401992712731[8] = 0;
   out_9115538401992712731[9] = 0;
   out_9115538401992712731[10] = 1;
   out_9115538401992712731[11] = 0;
   out_9115538401992712731[12] = 0;
   out_9115538401992712731[13] = 0;
   out_9115538401992712731[14] = 0;
   out_9115538401992712731[15] = 0;
   out_9115538401992712731[16] = 0;
   out_9115538401992712731[17] = 0;
   out_9115538401992712731[18] = 0;
   out_9115538401992712731[19] = 0;
   out_9115538401992712731[20] = 1;
   out_9115538401992712731[21] = 0;
   out_9115538401992712731[22] = 0;
   out_9115538401992712731[23] = 0;
   out_9115538401992712731[24] = 0;
   out_9115538401992712731[25] = 0;
   out_9115538401992712731[26] = 0;
   out_9115538401992712731[27] = 0;
   out_9115538401992712731[28] = 0;
   out_9115538401992712731[29] = 0;
   out_9115538401992712731[30] = 1;
   out_9115538401992712731[31] = 0;
   out_9115538401992712731[32] = 0;
   out_9115538401992712731[33] = 0;
   out_9115538401992712731[34] = 0;
   out_9115538401992712731[35] = 0;
   out_9115538401992712731[36] = 0;
   out_9115538401992712731[37] = 0;
   out_9115538401992712731[38] = 0;
   out_9115538401992712731[39] = 0;
   out_9115538401992712731[40] = 1;
   out_9115538401992712731[41] = 0;
   out_9115538401992712731[42] = 0;
   out_9115538401992712731[43] = 0;
   out_9115538401992712731[44] = 0;
   out_9115538401992712731[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_9115538401992712731[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_9115538401992712731[47] = -dt*stiffness_front*state[0]/state[1];
   out_9115538401992712731[48] = -dt*stiffness_front*state[0]/state[1];
   out_9115538401992712731[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_9115538401992712731[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_9115538401992712731[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_9115538401992712731[52] = dt*stiffness_front*state[0]/state[1];
   out_9115538401992712731[53] = -9.8100000000000005*dt;
   out_9115538401992712731[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_9115538401992712731[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_9115538401992712731[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_9115538401992712731[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_9115538401992712731[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_9115538401992712731[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_9115538401992712731[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_9115538401992712731[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_9115538401992712731[62] = 0;
   out_9115538401992712731[63] = 0;
   out_9115538401992712731[64] = 0;
   out_9115538401992712731[65] = 0;
   out_9115538401992712731[66] = 0;
   out_9115538401992712731[67] = 0;
   out_9115538401992712731[68] = 0;
   out_9115538401992712731[69] = 0;
   out_9115538401992712731[70] = 1;
   out_9115538401992712731[71] = 0;
   out_9115538401992712731[72] = 0;
   out_9115538401992712731[73] = 0;
   out_9115538401992712731[74] = 0;
   out_9115538401992712731[75] = 0;
   out_9115538401992712731[76] = 0;
   out_9115538401992712731[77] = 0;
   out_9115538401992712731[78] = 0;
   out_9115538401992712731[79] = 0;
   out_9115538401992712731[80] = 1;
}
void h_25(double *state, double *unused, double *out_93690580710096946) {
   out_93690580710096946[0] = state[6];
}
void H_25(double *state, double *unused, double *out_2308611929222898641) {
   out_2308611929222898641[0] = 0;
   out_2308611929222898641[1] = 0;
   out_2308611929222898641[2] = 0;
   out_2308611929222898641[3] = 0;
   out_2308611929222898641[4] = 0;
   out_2308611929222898641[5] = 0;
   out_2308611929222898641[6] = 1;
   out_2308611929222898641[7] = 0;
   out_2308611929222898641[8] = 0;
}
void h_24(double *state, double *unused, double *out_4910485329831098445) {
   out_4910485329831098445[0] = state[4];
   out_4910485329831098445[1] = state[5];
}
void H_24(double *state, double *unused, double *out_6910066958417457750) {
   out_6910066958417457750[0] = 0;
   out_6910066958417457750[1] = 0;
   out_6910066958417457750[2] = 0;
   out_6910066958417457750[3] = 0;
   out_6910066958417457750[4] = 1;
   out_6910066958417457750[5] = 0;
   out_6910066958417457750[6] = 0;
   out_6910066958417457750[7] = 0;
   out_6910066958417457750[8] = 0;
   out_6910066958417457750[9] = 0;
   out_6910066958417457750[10] = 0;
   out_6910066958417457750[11] = 0;
   out_6910066958417457750[12] = 0;
   out_6910066958417457750[13] = 0;
   out_6910066958417457750[14] = 1;
   out_6910066958417457750[15] = 0;
   out_6910066958417457750[16] = 0;
   out_6910066958417457750[17] = 0;
}
void h_30(double *state, double *unused, double *out_7109525376275889024) {
   out_7109525376275889024[0] = state[4];
}
void H_30(double *state, double *unused, double *out_2219084400904709557) {
   out_2219084400904709557[0] = 0;
   out_2219084400904709557[1] = 0;
   out_2219084400904709557[2] = 0;
   out_2219084400904709557[3] = 0;
   out_2219084400904709557[4] = 1;
   out_2219084400904709557[5] = 0;
   out_2219084400904709557[6] = 0;
   out_2219084400904709557[7] = 0;
   out_2219084400904709557[8] = 0;
}
void h_26(double *state, double *unused, double *out_7712841260952366541) {
   out_7712841260952366541[0] = state[7];
}
void H_26(double *state, double *unused, double *out_1432891389651157583) {
   out_1432891389651157583[0] = 0;
   out_1432891389651157583[1] = 0;
   out_1432891389651157583[2] = 0;
   out_1432891389651157583[3] = 0;
   out_1432891389651157583[4] = 0;
   out_1432891389651157583[5] = 0;
   out_1432891389651157583[6] = 0;
   out_1432891389651157583[7] = 1;
   out_1432891389651157583[8] = 0;
}
void h_27(double *state, double *unused, double *out_1282200002827200523) {
   out_1282200002827200523[0] = state[3];
}
void H_27(double *state, double *unused, double *out_4509670279233660) {
   out_4509670279233660[0] = 0;
   out_4509670279233660[1] = 0;
   out_4509670279233660[2] = 0;
   out_4509670279233660[3] = 1;
   out_4509670279233660[4] = 0;
   out_4509670279233660[5] = 0;
   out_4509670279233660[6] = 0;
   out_4509670279233660[7] = 0;
   out_4509670279233660[8] = 0;
}
void h_29(double *state, double *unused, double *out_1007005940542694634) {
   out_1007005940542694634[0] = state[1];
}
void H_29(double *state, double *unused, double *out_1708853056590317373) {
   out_1708853056590317373[0] = 0;
   out_1708853056590317373[1] = 1;
   out_1708853056590317373[2] = 0;
   out_1708853056590317373[3] = 0;
   out_1708853056590317373[4] = 0;
   out_1708853056590317373[5] = 0;
   out_1708853056590317373[6] = 0;
   out_1708853056590317373[7] = 0;
   out_1708853056590317373[8] = 0;
}
void h_28(double *state, double *unused, double *out_3886605323635898174) {
   out_3886605323635898174[0] = state[0];
}
void H_28(double *state, double *unused, double *out_6791252073659847947) {
   out_6791252073659847947[0] = 1;
   out_6791252073659847947[1] = 0;
   out_6791252073659847947[2] = 0;
   out_6791252073659847947[3] = 0;
   out_6791252073659847947[4] = 0;
   out_6791252073659847947[5] = 0;
   out_6791252073659847947[6] = 0;
   out_6791252073659847947[7] = 0;
   out_6791252073659847947[8] = 0;
}
void h_31(double *state, double *unused, double *out_6007423607380845319) {
   out_6007423607380845319[0] = state[8];
}
void H_31(double *state, double *unused, double *out_2339257891099859069) {
   out_2339257891099859069[0] = 0;
   out_2339257891099859069[1] = 0;
   out_2339257891099859069[2] = 0;
   out_2339257891099859069[3] = 0;
   out_2339257891099859069[4] = 0;
   out_2339257891099859069[5] = 0;
   out_2339257891099859069[6] = 0;
   out_2339257891099859069[7] = 0;
   out_2339257891099859069[8] = 1;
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

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_6647367556534977117) {
  err_fun(nom_x, delta_x, out_6647367556534977117);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4541481152887392604) {
  inv_err_fun(nom_x, true_x, out_4541481152887392604);
}
void car_H_mod_fun(double *state, double *out_6944943918574415738) {
  H_mod_fun(state, out_6944943918574415738);
}
void car_f_fun(double *state, double dt, double *out_958925996163216625) {
  f_fun(state,  dt, out_958925996163216625);
}
void car_F_fun(double *state, double dt, double *out_9115538401992712731) {
  F_fun(state,  dt, out_9115538401992712731);
}
void car_h_25(double *state, double *unused, double *out_93690580710096946) {
  h_25(state, unused, out_93690580710096946);
}
void car_H_25(double *state, double *unused, double *out_2308611929222898641) {
  H_25(state, unused, out_2308611929222898641);
}
void car_h_24(double *state, double *unused, double *out_4910485329831098445) {
  h_24(state, unused, out_4910485329831098445);
}
void car_H_24(double *state, double *unused, double *out_6910066958417457750) {
  H_24(state, unused, out_6910066958417457750);
}
void car_h_30(double *state, double *unused, double *out_7109525376275889024) {
  h_30(state, unused, out_7109525376275889024);
}
void car_H_30(double *state, double *unused, double *out_2219084400904709557) {
  H_30(state, unused, out_2219084400904709557);
}
void car_h_26(double *state, double *unused, double *out_7712841260952366541) {
  h_26(state, unused, out_7712841260952366541);
}
void car_H_26(double *state, double *unused, double *out_1432891389651157583) {
  H_26(state, unused, out_1432891389651157583);
}
void car_h_27(double *state, double *unused, double *out_1282200002827200523) {
  h_27(state, unused, out_1282200002827200523);
}
void car_H_27(double *state, double *unused, double *out_4509670279233660) {
  H_27(state, unused, out_4509670279233660);
}
void car_h_29(double *state, double *unused, double *out_1007005940542694634) {
  h_29(state, unused, out_1007005940542694634);
}
void car_H_29(double *state, double *unused, double *out_1708853056590317373) {
  H_29(state, unused, out_1708853056590317373);
}
void car_h_28(double *state, double *unused, double *out_3886605323635898174) {
  h_28(state, unused, out_3886605323635898174);
}
void car_H_28(double *state, double *unused, double *out_6791252073659847947) {
  H_28(state, unused, out_6791252073659847947);
}
void car_h_31(double *state, double *unused, double *out_6007423607380845319) {
  h_31(state, unused, out_6007423607380845319);
}
void car_H_31(double *state, double *unused, double *out_2339257891099859069) {
  H_31(state, unused, out_2339257891099859069);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
