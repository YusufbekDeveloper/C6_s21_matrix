#include <check.h>

#include "../s21_matrix.h"

START_TEST(mult_null_A) {
  matrix_t R, B;
  s21_create_matrix(2, 2, &B);

  int code = s21_mult_matrix(NULL, &B, &R);
  ck_assert_int_eq(code, 1);

  s21_remove_matrix(&B);
}
END_TEST

START_TEST(mult_null_B) {
  matrix_t R, A;
  s21_create_matrix(2, 2, &A);

  int code = s21_mult_matrix(&A, NULL, &R);
  ck_assert_int_eq(code, 1);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(mult_null_matrix_pointer) {
  matrix_t A, B, R;
  A.rows = 2;
  A.columns = 2;
  A.matrix = NULL;
  B.rows = 2;
  B.columns = 2;
  B.matrix = NULL;

  int code = s21_mult_matrix(&A, &B, &R);
  ck_assert_int_eq(code, 1);
}
END_TEST

START_TEST(mult_incompatible_sizes) {
  matrix_t A, B, R;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(4, 2, &B);  // A.columns != B.rows

  int code = s21_mult_matrix(&A, &B, &R);
  ck_assert_int_eq(code, 2);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(mult_1x1) {
  matrix_t A, B, R, E;
  s21_create_matrix(1, 1, &A);
  s21_create_matrix(1, 1, &B);
  s21_create_matrix(1, 1, &E);

  A.matrix[0][0] = 4.0;
  B.matrix[0][0] = 5.0;
  E.matrix[0][0] = 20.0;

  int code = s21_mult_matrix(&A, &B, &R);
  ck_assert_int_eq(code, 0);

  ck_assert_int_eq(s21_eq_matrix(&R, &E), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
  s21_remove_matrix(&E);
}
END_TEST

START_TEST(mult_2x2) {
  matrix_t A, B, R, E;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  s21_create_matrix(2, 2, &E);

  /*
      A = [1 2]
          [3 4]

      B = [2 0]
          [1 2]

      A * B = [1*2 + 2*1   1*0 + 2*2] = [4 4]
              [3*2 + 4*1   3*0 + 4*2] = [10 8]
  */

  double a[2][2] = {{1, 2}, {3, 4}};
  double b[2][2] = {{2, 0}, {1, 2}};
  double e[2][2] = {{4, 4}, {10, 8}};

  for (int i = 0; i < 2; i++)
    for (int j = 0; j < 2; j++) {
      A.matrix[i][j] = a[i][j];
      B.matrix[i][j] = b[i][j];
      E.matrix[i][j] = e[i][j];
    }

  int code = s21_mult_matrix(&A, &B, &R);
  ck_assert_int_eq(code, 0);

  ck_assert_int_eq(s21_eq_matrix(&R, &E), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
  s21_remove_matrix(&E);
}
END_TEST

START_TEST(mult_2x3_and_3x2) {
  matrix_t A, B, R, E;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(3, 2, &B);
  s21_create_matrix(2, 2, &E);

  /*
      A = [1 2 3]
          [4 5 6]

      B = [7  8]
          [9  10]
          [11 12]

      A*B = [1*7 + 2*9 + 3*11    1*8 + 2*10 + 3*12] = [58  64]
             [4*7 + 5*9 + 6*11   4*8 + 5*10 + 6*12] = [139 154]
  */

  double a[2][3] = {{1, 2, 3}, {4, 5, 6}};
  double b[3][2] = {{7, 8}, {9, 10}, {11, 12}};
  double e[2][2] = {{58, 64}, {139, 154}};

  for (int i = 0; i < 2; i++)
    for (int j = 0; j < 3; j++) A.matrix[i][j] = a[i][j];

  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 2; j++) B.matrix[i][j] = b[i][j];

  for (int i = 0; i < 2; i++)
    for (int j = 0; j < 2; j++) E.matrix[i][j] = e[i][j];

  int code = s21_mult_matrix(&A, &B, &R);
  ck_assert_int_eq(code, 0);

  ck_assert_int_eq(s21_eq_matrix(&R, &E), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
  s21_remove_matrix(&E);
}
END_TEST

Suite* s21_mult_matrix_suite(void) {
  Suite* s = suite_create("s21_mult_matrix");

  TCase* tc_errors = tcase_create("errors");
  tcase_add_test(tc_errors, mult_null_A);
  tcase_add_test(tc_errors, mult_null_B);
  tcase_add_test(tc_errors, mult_null_matrix_pointer);
  tcase_add_test(tc_errors, mult_incompatible_sizes);

  TCase* tc_valid = tcase_create("valid");
  tcase_add_test(tc_valid, mult_1x1);
  tcase_add_test(tc_valid, mult_2x2);
  tcase_add_test(tc_valid, mult_2x3_and_3x2);

  suite_add_tcase(s, tc_errors);
  suite_add_tcase(s, tc_valid);

  return s;
}
