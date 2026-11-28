#include <check.h>

#include "../s21_matrix.h"

START_TEST(test_transpose_null_matrix) {
  matrix_t A;
  A.matrix = NULL;
  matrix_t R;

  ck_assert_int_eq(s21_transpose(&A, &R), 1);
}
END_TEST

START_TEST(test_transpose_null_pointer) {
  matrix_t R;
  ck_assert_int_eq(s21_transpose(NULL, &R), 1);
}
END_TEST

START_TEST(test_transpose_1x1) {
  matrix_t A, R;
  s21_create_matrix(1, 1, &A);

  A.matrix[0][0] = 42;

  ck_assert_int_eq(s21_transpose(&A, &R), 0);

  ck_assert_double_eq(R.matrix[0][0], 42);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(test_transpose_2x3_to_3x2) {
  matrix_t A, R;
  s21_create_matrix(2, 3, &A);

  // A:
  // [1 2 3]
  // [4 5 6]
  double val = 1;
  for (int i = 0; i < 2; i++)
    for (int j = 0; j < 3; j++) A.matrix[i][j] = val++;

  ck_assert_int_eq(s21_transpose(&A, &R), 0);

  // R should be:
  // [1 4]
  // [2 5]
  // [3 6]

  ck_assert_double_eq(R.matrix[0][0], 1);
  ck_assert_double_eq(R.matrix[0][1], 4);
  ck_assert_double_eq(R.matrix[1][0], 2);
  ck_assert_double_eq(R.matrix[1][1], 5);
  ck_assert_double_eq(R.matrix[2][0], 3);
  ck_assert_double_eq(R.matrix[2][1], 6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(test_transpose_square_matrix) {
  matrix_t A, R;
  s21_create_matrix(3, 3, &A);

  int val = 1;
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++) A.matrix[i][j] = val++;

  ck_assert_int_eq(s21_transpose(&A, &R), 0);

  for (int i = 0; i < 3; i++)
    ck_assert_double_eq(R.matrix[i][i], A.matrix[i][i]);

  ck_assert_double_eq(R.matrix[0][2], A.matrix[2][0]);
  ck_assert_double_eq(R.matrix[2][0], A.matrix[0][2]);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

Suite* s21_transpose_suite(void) {
  Suite* s;
  TCase* tc;

  s = suite_create("s21_transpose");
  tc = tcase_create("core");

  tcase_add_test(tc, test_transpose_null_matrix);
  tcase_add_test(tc, test_transpose_null_pointer);
  tcase_add_test(tc, test_transpose_1x1);
  tcase_add_test(tc, test_transpose_2x3_to_3x2);
  tcase_add_test(tc, test_transpose_square_matrix);

  suite_add_tcase(s, tc);
  return s;
}
