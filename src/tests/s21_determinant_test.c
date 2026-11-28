#include <check.h>

#include "../s21_matrix.h"

START_TEST(det_null_matrix_pointer) {
  double result = 0;
  int code = s21_determinant(NULL, &result);
  ck_assert_int_eq(code, 1);
}
END_TEST

START_TEST(det_null_inner_pointer) {
  matrix_t A;
  A.matrix = NULL;
  A.rows = 3;
  A.columns = 3;

  double result = 0;
  int code = s21_determinant(&A, &result);
  ck_assert_int_eq(code, 1);
}
END_TEST

START_TEST(det_not_square) {
  matrix_t A;
  s21_create_matrix(2, 3, &A);
  double result = 0;

  int code = s21_determinant(&A, &result);
  ck_assert_int_eq(code, 2);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_1x1) {
  matrix_t A;
  s21_create_matrix(1, 1, &A);

  A.matrix[0][0] = 7.5;

  double result = 0;
  int code = s21_determinant(&A, &result);

  ck_assert_int_eq(code, 0);
  ck_assert_double_eq_tol(result, 7.5, 1e-7);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_2x2) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);

  // | 1 2 |
  // | 3 4 |
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  double result = 0;
  s21_determinant(&A, &result);

  ck_assert_double_eq_tol(result, -2.0, 1e-7);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_3x3) {
  matrix_t A;
  s21_create_matrix(3, 3, &A);

  // 6 1 1
  // 4 -2 5
  // 2 8 7
  A.matrix[0][0] = 6;
  A.matrix[0][1] = 1;
  A.matrix[0][2] = 1;
  A.matrix[1][0] = 4;
  A.matrix[1][1] = -2;
  A.matrix[1][2] = 5;
  A.matrix[2][0] = 2;
  A.matrix[2][1] = 8;
  A.matrix[2][2] = 7;

  double result = 0;
  s21_determinant(&A, &result);

  ck_assert_double_eq_tol(result, -306.0, 1e-7);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_with_row_swap) {
  matrix_t A;
  s21_create_matrix(3, 3, &A);

  // Matrix requiring a pivot swap:
  // 0 2 1
  // 1 0 3
  // 4 1 2
  A.matrix[0][0] = 0;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 1;
  A.matrix[1][0] = 1;
  A.matrix[1][1] = 0;
  A.matrix[1][2] = 3;
  A.matrix[2][0] = 4;
  A.matrix[2][1] = 1;
  A.matrix[2][2] = 2;

  double result = 0;
  s21_determinant(&A, &result);

  ck_assert_double_eq_tol(result, 21.0, 1e-7);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(det_singular_matrix) {
  matrix_t A;
  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 1;
  A.matrix[1][1] = 2;
  A.matrix[1][2] = 3;
  A.matrix[2][0] = 4;
  A.matrix[2][1] = 5;
  A.matrix[2][2] = 6;

  double result = 12345;
  s21_determinant(&A, &result);

  ck_assert_double_eq_tol(result, 0.0, 1e-7);

  s21_remove_matrix(&A);
}
END_TEST

Suite* s21_determinant_suite(void) {
  Suite* s = suite_create("s21_determinant");

  TCase* tc_errors = tcase_create("errors");
  tcase_add_test(tc_errors, det_null_matrix_pointer);
  tcase_add_test(tc_errors, det_null_inner_pointer);
  tcase_add_test(tc_errors, det_not_square);

  TCase* tc_correct = tcase_create("correctness");
  tcase_add_test(tc_correct, det_1x1);
  tcase_add_test(tc_correct, det_2x2);
  tcase_add_test(tc_correct, det_3x3);
  tcase_add_test(tc_correct, det_with_row_swap);
  tcase_add_test(tc_correct, det_singular_matrix);

  suite_add_tcase(s, tc_errors);
  suite_add_tcase(s, tc_correct);

  return s;
}
