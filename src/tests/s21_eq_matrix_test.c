#include <check.h>
#include <math.h>

#include "../s21_matrix.h"

START_TEST(eq_null_A) {
  matrix_t B;
  s21_create_matrix(2, 2, &B);

  int res = s21_eq_matrix(NULL, &B);
  ck_assert_int_eq(res, FAILURE);

  s21_remove_matrix(&B);
}
END_TEST

START_TEST(eq_null_B) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);

  int res = s21_eq_matrix(&A, NULL);
  ck_assert_int_eq(res, FAILURE);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(eq_size_mismatch_rows) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(3, 2, &B);

  int res = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(res, FAILURE);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(eq_size_mismatch_columns) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 3, &B);

  int res = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(res, FAILURE);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(eq_identical_matrix) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  B.matrix[0][0] = 1;
  B.matrix[0][1] = 2;
  B.matrix[1][0] = 3;
  B.matrix[1][1] = 4;

  int res = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(res, SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(eq_different_values) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  B.matrix[0][0] = 1;
  B.matrix[0][1] = 2.1;  // differs > EPS
  B.matrix[1][0] = 3;
  B.matrix[1][1] = 4;

  int res = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(res, FAILURE);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(eq_eps_tolerance) {
  matrix_t A, B;
  s21_create_matrix(1, 2, &A);
  s21_create_matrix(1, 2, &B);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 1.0;

  B.matrix[0][0] = 1.0 + (EPS / 2.0);  // within threshold
  B.matrix[0][1] = 1.0 - (EPS / 3.0);  // within threshold

  int res = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(res, SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(eq_eps_violation) {
  matrix_t A, B;
  s21_create_matrix(1, 2, &A);
  s21_create_matrix(1, 2, &B);

  A.matrix[0][0] = 5;
  A.matrix[0][1] = 5;

  B.matrix[0][0] = 5 + EPS * 2;  // > EPS
  B.matrix[0][1] = 5;

  int res = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(res, FAILURE);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(eq_negative_values) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = -1;
  A.matrix[0][1] = -2;
  A.matrix[1][0] = -3;
  A.matrix[1][1] = -4;

  B.matrix[0][0] = -1;
  B.matrix[0][1] = -2;
  B.matrix[1][0] = -3;
  B.matrix[1][1] = -4;

  int res = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(res, SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

Suite *s21_eq_matrix_suite(void) {
  Suite *s = suite_create("s21_eq_matrix");

  TCase *tc_errors = tcase_create("errors");
  tcase_add_test(tc_errors, eq_null_A);
  tcase_add_test(tc_errors, eq_null_B);
  tcase_add_test(tc_errors, eq_size_mismatch_rows);
  tcase_add_test(tc_errors, eq_size_mismatch_columns);

  TCase *tc_ok = tcase_create("correctness");
  tcase_add_test(tc_ok, eq_identical_matrix);
  tcase_add_test(tc_ok, eq_different_values);
  tcase_add_test(tc_ok, eq_eps_tolerance);
  tcase_add_test(tc_ok, eq_eps_violation);
  tcase_add_test(tc_ok, eq_negative_values);

  suite_add_tcase(s, tc_errors);
  suite_add_tcase(s, tc_ok);

  return s;
}
