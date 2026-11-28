#include <check.h>

#include "../s21_matrix.h"

START_TEST(sub_matrix_valid) {
  matrix_t A, B, result;

  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 5;
  A.matrix[0][1] = 7;
  A.matrix[1][0] = 9;
  A.matrix[1][1] = 11;

  B.matrix[0][0] = 1;
  B.matrix[0][1] = 2;
  B.matrix[1][0] = 3;
  B.matrix[1][1] = 4;

  int code = s21_sub_matrix(&A, &B, &result);
  ck_assert_int_eq(code, 0);

  ck_assert_double_eq(result.matrix[0][0], 4);
  ck_assert_double_eq(result.matrix[0][1], 5);
  ck_assert_double_eq(result.matrix[1][0], 6);
  ck_assert_double_eq(result.matrix[1][1], 7);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(sub_matrix_size_mismatch) {
  matrix_t A, B, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(3, 3, &B);

  int code = s21_sub_matrix(&A, &B, &result);
  ck_assert_int_eq(code, 2);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(sub_matrix_null_pointers) {
  matrix_t result;
  int code = s21_sub_matrix(NULL, NULL, &result);
  ck_assert_int_eq(code, 1);
}
END_TEST

START_TEST(sub_matrix_null_matrix_inside) {
  matrix_t A, B, result;
  A.matrix = NULL;
  B.matrix = NULL;
  A.rows = B.rows = 2;
  A.columns = B.columns = 2;

  int code = s21_sub_matrix(&A, &B, &result);
  ck_assert_int_eq(code, 1);
}
END_TEST

Suite* s21_sub_matrix_suite(void) {
  Suite* s = suite_create("s21_sub_matrix");

  TCase* tcase_sub_matrix = tcase_create("sub_matrix");
  tcase_add_test(tcase_sub_matrix, sub_matrix_valid);
  tcase_add_test(tcase_sub_matrix, sub_matrix_size_mismatch);
  tcase_add_test(tcase_sub_matrix, sub_matrix_null_pointers);
  tcase_add_test(tcase_sub_matrix, sub_matrix_null_matrix_inside);

  suite_add_tcase(s, tcase_sub_matrix);
  return s;
}
