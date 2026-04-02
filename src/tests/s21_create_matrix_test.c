#include <check.h>
#include <stdlib.h>

#include "../s21_matrix.h"

START_TEST(create_matrix_valid) {
  matrix_t A;
  int result = s21_create_matrix(3, 3, &A);
  ck_assert_int_eq(result, 0);
  ck_assert_ptr_nonnull(A.matrix);
  ck_assert_int_eq(A.rows, 3);
  ck_assert_int_eq(A.columns, 3);

  int all_zero = 1;
  for (int i = 0; i < A.rows; i++) {
    for (int j = 0; j < A.columns; j++) {
      if (A.matrix[i][j] != 0) {
        all_zero = 0;
        break;
      }
    }
  }
  ck_assert_int_eq(all_zero, 1);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(create_matrix_invalid_size) {
  matrix_t A;
  int result = s21_create_matrix(0, 3, &A);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(create_matrix_null_pointer) {
  int result = s21_create_matrix(3, 3, NULL);
  ck_assert_int_eq(result, 1);
}
END_TEST

Suite *s21_create_matrix_suite(void) {
  Suite *s = suite_create("s21_create_matrix");

  TCase *tcase_create_matrix = tcase_create("create_matrix");
  tcase_add_test(tcase_create_matrix, create_matrix_valid);
  tcase_add_test(tcase_create_matrix, create_matrix_invalid_size);
  tcase_add_test(tcase_create_matrix, create_matrix_null_pointer);

  suite_add_tcase(s, tcase_create_matrix);
  return s;
}
