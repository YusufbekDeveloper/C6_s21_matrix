#include <check.h>
#include <stdlib.h>

#include "../s21_matrix.h"

START_TEST(calc_complements_valid) {
  matrix_t A, C;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  int res = s21_calc_complements(&A, &C);
  ck_assert_int_eq(res, 0);

  ck_assert_double_eq(C.matrix[0][0], 4);
  ck_assert_double_eq(C.matrix[0][1], -3);
  ck_assert_double_eq(C.matrix[1][0], -2);
  ck_assert_double_eq(C.matrix[1][1], 1);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(calc_complements_invalid_matrix) {
  matrix_t result;
  int res = s21_calc_complements(NULL, &result);
  ck_assert_int_eq(res, 1);
}
END_TEST

START_TEST(calc_complements_non_square) {
  matrix_t A, C;
  s21_create_matrix(2, 3, &A);  // not square

  int res = s21_calc_complements(&A, &C);
  ck_assert_int_eq(res, 2);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(calc_complements_1x1) {
  matrix_t A, C;
  s21_create_matrix(1, 1, &A);

  A.matrix[0][0] = 7;

  int res = s21_calc_complements(&A, &C);
  ck_assert_int_eq(res, 0);
  ck_assert_double_eq(C.matrix[0][0], 1);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
}
END_TEST

Suite* s21_calc_components_suite(void) {
  Suite* s = suite_create("s21_minor_and_complements");

  TCase* tc_complements = tcase_create("calc_complements");
  tcase_add_test(tc_complements, calc_complements_valid);
  tcase_add_test(tc_complements, calc_complements_invalid_matrix);
  tcase_add_test(tc_complements, calc_complements_non_square);
  tcase_add_test(tc_complements, calc_complements_1x1);

  suite_add_tcase(s, tc_complements);

  return s;
}
