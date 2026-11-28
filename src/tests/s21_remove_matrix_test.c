#include <check.h>
#include <stdlib.h>

#include "../s21_matrix.h"

START_TEST(remove_matrix_valid) {
  matrix_t A;
  s21_create_matrix(3, 3, &A);
  ck_assert_ptr_nonnull(A.matrix);

  s21_remove_matrix(&A);

  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
}
END_TEST

START_TEST(remove_matrix_null_matrix) {
  matrix_t A;
  A.matrix = NULL;
  A.rows = 3;
  A.columns = 3;

  s21_remove_matrix(&A);

  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 3);
  ck_assert_int_eq(A.columns, 3);
}
END_TEST

START_TEST(remove_matrix_null_pointer) { s21_remove_matrix(NULL); }
END_TEST

Suite* s21_remove_matrix_suite(void) {
  Suite* s = suite_create("s21_remove_matrix");

  TCase* tcase_remove_matrix = tcase_create("remove_matrix");
  tcase_add_test(tcase_remove_matrix, remove_matrix_valid);
  tcase_add_test(tcase_remove_matrix, remove_matrix_null_matrix);
  tcase_add_test(tcase_remove_matrix, remove_matrix_null_pointer);

  suite_add_tcase(s, tcase_remove_matrix);
  return s;
}
