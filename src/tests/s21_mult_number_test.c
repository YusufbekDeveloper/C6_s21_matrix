#include <check.h>

#include "../s21_matrix.h"

// --- TESTS ---

START_TEST(mult_number_valid) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = -2.0;
  A.matrix[1][0] = 3.5;
  A.matrix[1][1] = 0.0;

  int code = s21_mult_number(&A, 2.0, &result);
  ck_assert_int_eq(code, 0);

  ck_assert_double_eq_tol(result.matrix[0][0], 2.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[0][1], -4.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][0], 7.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][1], 0.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(mult_number_zero) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = -2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  int code = s21_mult_number(&A, 0.0, &result);
  ck_assert_int_eq(code, 0);

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      ck_assert_double_eq_tol(result.matrix[i][j], 0.0, 1e-6);
    }
  }

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(mult_number_null_matrix) {
  matrix_t A, result;
  A.matrix = NULL;
  A.rows = 2;
  A.columns = 2;

  int code = s21_mult_number(&A, 2.0, &result);
  ck_assert_int_eq(code, 1);
}
END_TEST

START_TEST(mult_number_null_pointer) {
  matrix_t result;
  int code = s21_mult_number(NULL, 2.0, &result);
  ck_assert_int_eq(code, 1);
}
END_TEST

Suite *s21_mult_number_suite(void) {
  Suite *s = suite_create("s21_mult_number");

  TCase *tcase_mult_number = tcase_create("mult_number");
  tcase_add_test(tcase_mult_number, mult_number_valid);
  tcase_add_test(tcase_mult_number, mult_number_zero);
  tcase_add_test(tcase_mult_number, mult_number_null_matrix);
  tcase_add_test(tcase_mult_number, mult_number_null_pointer);

  suite_add_tcase(s, tcase_mult_number);
  return s;
}
