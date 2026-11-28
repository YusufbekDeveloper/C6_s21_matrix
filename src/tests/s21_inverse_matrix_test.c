#include <check.h>
#include <math.h>
#include <stdio.h>

#include "../s21_matrix.h"

// ---------- ERROR TESTS ----------

START_TEST(inverse_1) {
  matrix_t A, B, C;
  s21_create_matrix(3, 3, &A);
  // s21_create_matrix(3, 3, &B);
  s21_create_matrix(3, 3, &C);
  C.matrix[0][0] = 44300.0 / 367429.0;
  C.matrix[0][1] = -236300.0 / 367429.0;
  C.matrix[0][2] = 200360.0 / 367429.0;
  C.matrix[1][0] = 20600.0 / 367429.0;
  C.matrix[1][1] = 56000.0 / 367429.0;
  C.matrix[1][2] = -156483.0 / 367429.0;
  C.matrix[2][0] = 30900.0 / 367429.0;
  C.matrix[2][1] = 84000.0 / 367429.0;
  C.matrix[2][2] = -51010.0 / 367429.0;
  A.matrix[0][0] = 2.8;
  A.matrix[0][1] = 1.3;
  A.matrix[0][2] = 7.01;
  A.matrix[1][0] = -1.03;
  A.matrix[1][1] = -2.3;
  A.matrix[1][2] = 3.01;
  A.matrix[2][0] = 0;
  A.matrix[2][1] = -3;
  A.matrix[2][2] = 2;
  s21_inverse_matrix(&A, &B);

  int res = s21_eq_matrix(&B, &C);
  ck_assert_int_eq(res, SUCCESS);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(inverse_2) {
  matrix_t A, C;
  s21_create_matrix(3, 3, &A);
  s21_create_matrix(3, 3, &C);
  C.matrix[0][0] = 1.0;
  C.matrix[0][1] = -1.0;
  C.matrix[0][2] = 1.0;
  C.matrix[1][0] = -38.0;
  C.matrix[1][1] = 41.0;
  C.matrix[1][2] = -34.0;
  C.matrix[2][0] = 27.0;
  C.matrix[2][1] = -29.0;
  C.matrix[2][2] = 24.0;
  A.matrix[0][0] = 2.0;
  A.matrix[0][1] = 5.0;
  A.matrix[0][2] = 7.0;
  A.matrix[1][0] = 6.0;
  A.matrix[1][1] = 3.0;
  A.matrix[1][2] = 4.0;
  A.matrix[2][0] = 5.0;
  A.matrix[2][1] = -2.0;
  A.matrix[2][2] = -3.0;
  matrix_t B;
  s21_inverse_matrix(&A, &B);
  int res = s21_eq_matrix(&B, &C);
  ck_assert_int_eq(res, SUCCESS);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(inverse_3) {
  const int size = 3;
  matrix_t m = {0};
  s21_create_matrix(size, size, &m);

  m.matrix[0][0] = 2;
  m.matrix[0][1] = 5;
  m.matrix[0][2] = 7;
  m.matrix[1][0] = 6;
  m.matrix[1][1] = 3;
  m.matrix[1][2] = 4;
  m.matrix[2][0] = 5;
  m.matrix[2][1] = -2;
  m.matrix[2][2] = -3;

  matrix_t res = {0};
  s21_inverse_matrix(&m, &res);

  matrix_t expected = {0};
  s21_create_matrix(size, size, &expected);
  expected.matrix[0][0] = 1;
  expected.matrix[0][1] = -1;
  expected.matrix[0][2] = 1;
  expected.matrix[1][0] = -38;
  expected.matrix[1][1] = 41;
  expected.matrix[1][2] = -34;
  expected.matrix[2][0] = 27;
  expected.matrix[2][1] = -29;
  expected.matrix[2][2] = 24;

  ck_assert_int_eq(s21_eq_matrix(&expected, &res), SUCCESS);

  s21_remove_matrix(&expected);
  s21_remove_matrix(&res);
  s21_remove_matrix(&m);
}
END_TEST

START_TEST(inverse_normal) {
  matrix_t m = {0};
  matrix_t expected = {0};
  int codec1, codec2;
  codec1 = s21_create_matrix(3, 3, &m);
  if (!codec1) codec2 = s21_create_matrix(3, 3, &expected);

  if (!codec1 && !codec2) {
    m.matrix[0][0] = 2;
    m.matrix[0][1] = 5;
    m.matrix[0][2] = 7;

    m.matrix[1][0] = 6;
    m.matrix[1][1] = 3;
    m.matrix[1][2] = 4;

    m.matrix[2][0] = 5;
    m.matrix[2][1] = -2;
    m.matrix[2][2] = -3;

    expected.matrix[0][0] = 1;
    expected.matrix[0][1] = -1;
    expected.matrix[0][2] = 1;

    expected.matrix[1][0] = -38;
    expected.matrix[1][1] = 41;
    expected.matrix[1][2] = -34;

    expected.matrix[2][0] = 27;
    expected.matrix[2][1] = -29;
    expected.matrix[2][2] = 24;
    matrix_t result = {0};
    int code = s21_inverse_matrix(&m, &result);

    ck_assert_int_eq(s21_eq_matrix(&result, &expected), SUCCESS);
    ck_assert_int_eq(code, OK);

    s21_remove_matrix(&m);
    s21_remove_matrix(&result);
    s21_remove_matrix(&expected);
  }
}
END_TEST

START_TEST(inverse_not_sqare) {
  matrix_t m = {0};
  matrix_t result = {0};
  int codec = s21_create_matrix(1, 4, &m);
  if (!codec) {
    int code = s21_inverse_matrix(&m, &result);
    ck_assert_int_eq(code, CALC_ERROR);
    s21_remove_matrix(&m);
  }
}
END_TEST

START_TEST(inverse_one_by_one) {
  matrix_t m = {0};
  matrix_t result = {0};
  int codec = s21_create_matrix(1, 1, &m);
  if (!codec) {
    m.matrix[0][0] = 1431.12312331;
    int code = s21_inverse_matrix(&m, &result);
    ck_assert_int_eq(result.matrix[0][0] == (1.0 / m.matrix[0][0]), 1);
    ck_assert_int_eq(code, OK);
    s21_remove_matrix(&m);
    s21_remove_matrix(&result);
  }
}
END_TEST

START_TEST(inverse_zero_det) {
  matrix_t m = {0};
  matrix_t result = {0};
  int codec = s21_create_matrix(1, 1, &m);
  if (!codec) {
    int code = s21_inverse_matrix(&m, &result);
    ck_assert_int_eq(code, CALC_ERROR);
    s21_remove_matrix(&m);
  }
}
END_TEST

START_TEST(inverse_incorrect) {
  matrix_t m = {0};
  matrix_t result = {0};
  int code = s21_inverse_matrix(&m, &result);
  ck_assert_int_eq(code, INCORRECT);
}
END_TEST

// ---------- CORNER CASE TESTS ----------

START_TEST(inverse_identity_2x2) {
  matrix_t m = {0};
  matrix_t result = {0};
  s21_create_matrix(2, 2, &m);

  // Identity matrix: [[1, 0], [0, 1]]
  m.matrix[0][0] = 1;
  m.matrix[0][1] = 0;
  m.matrix[1][0] = 0;
  m.matrix[1][1] = 1;

  int code = s21_inverse_matrix(&m, &result);
  ck_assert_int_eq(code, OK);

  // Inverse of identity should be identity
  ck_assert_double_eq(result.matrix[0][0], 1);
  ck_assert_double_eq(result.matrix[0][1], 0);
  ck_assert_double_eq(result.matrix[1][0], 0);
  ck_assert_double_eq(result.matrix[1][1], 1);

  s21_remove_matrix(&m);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(inverse_identity_3x3) {
  matrix_t m = {0};
  matrix_t result = {0};
  s21_create_matrix(3, 3, &m);

  // Identity matrix
  m.matrix[0][0] = 1;
  m.matrix[0][1] = 0;
  m.matrix[0][2] = 0;
  m.matrix[1][0] = 0;
  m.matrix[1][1] = 1;
  m.matrix[1][2] = 0;
  m.matrix[2][0] = 0;
  m.matrix[2][1] = 0;
  m.matrix[2][2] = 1;

  int code = s21_inverse_matrix(&m, &result);
  ck_assert_int_eq(code, OK);
  ck_assert_int_eq(s21_eq_matrix(&m, &result), SUCCESS);

  s21_remove_matrix(&m);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(inverse_diagonal_matrix) {
  matrix_t m = {0};
  matrix_t result = {0};
  s21_create_matrix(3, 3, &m);

  // Diagonal matrix: [[2, 0, 0], [0, 3, 0], [0, 0, 5]]
  m.matrix[0][0] = 2;
  m.matrix[0][1] = 0;
  m.matrix[0][2] = 0;
  m.matrix[1][0] = 0;
  m.matrix[1][1] = 3;
  m.matrix[1][2] = 0;
  m.matrix[2][0] = 0;
  m.matrix[2][1] = 0;
  m.matrix[2][2] = 5;

  int code = s21_inverse_matrix(&m, &result);
  ck_assert_int_eq(code, OK);

  // Inverse of diagonal should be diagonal with reciprocals
  ck_assert_double_eq(result.matrix[0][0], 0.5);
  ck_assert_double_eq(result.matrix[1][1], 1.0 / 3.0);
  ck_assert_double_eq(result.matrix[2][2], 0.2);

  s21_remove_matrix(&m);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(inverse_very_small_values) {
  matrix_t m = {0};
  matrix_t result = {0};
  s21_create_matrix(2, 2, &m);

  // Matrix with very small but non-zero values
  m.matrix[0][0] = 1e-6;
  m.matrix[0][1] = 2e-6;
  m.matrix[1][0] = 3e-6;
  m.matrix[1][1] = 4e-6;

  int code = s21_inverse_matrix(&m, &result);
  ck_assert_int_eq(code, OK);

  s21_remove_matrix(&m);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(inverse_very_large_values) {
  matrix_t m = {0};
  matrix_t result = {0};
  s21_create_matrix(2, 2, &m);

  // Matrix with very large values
  m.matrix[0][0] = 1e6;
  m.matrix[0][1] = 2e6;
  m.matrix[1][0] = 3e6;
  m.matrix[1][1] = 5e6;

  int code = s21_inverse_matrix(&m, &result);
  ck_assert_int_eq(code, OK);

  s21_remove_matrix(&m);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(inverse_negative_values) {
  matrix_t m = {0};
  matrix_t result = {0};
  s21_create_matrix(2, 2, &m);

  // Matrix with all negative values
  m.matrix[0][0] = -2;
  m.matrix[0][1] = -3;
  m.matrix[1][0] = -4;
  m.matrix[1][1] = -5;

  int code = s21_inverse_matrix(&m, &result);
  ck_assert_int_eq(code, OK);

  s21_remove_matrix(&m);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(inverse_mixed_signs) {
  matrix_t m = {0};
  matrix_t result = {0};
  s21_create_matrix(3, 3, &m);

  // Matrix with mixed positive and negative values
  m.matrix[0][0] = 1;
  m.matrix[0][1] = -2;
  m.matrix[0][2] = 3;
  m.matrix[1][0] = -4;
  m.matrix[1][1] = 5;
  m.matrix[1][2] = -6;
  m.matrix[2][0] = 7;
  m.matrix[2][1] = -8;
  m.matrix[2][2] = 9;

  int code = s21_inverse_matrix(&m, &result);
  ck_assert_int_eq(code, CALC_ERROR);

  s21_remove_matrix(&m);
  // s21_remove_matrix(&result);
}
END_TEST

START_TEST(inverse_4x4_matrix) {
  matrix_t m = {0};
  matrix_t result = {0};
  s21_create_matrix(4, 4, &m);

  // Simple 4x4 invertible matrix
  m.matrix[0][0] = 1;
  m.matrix[0][1] = 2;
  m.matrix[0][2] = 0;
  m.matrix[0][3] = 0;
  m.matrix[1][0] = 0;
  m.matrix[1][1] = 1;
  m.matrix[1][2] = 2;
  m.matrix[1][3] = 0;
  m.matrix[2][0] = 0;
  m.matrix[2][1] = 0;
  m.matrix[2][2] = 1;
  m.matrix[2][3] = 2;
  m.matrix[3][0] = 0;
  m.matrix[3][1] = 0;
  m.matrix[3][2] = 0;
  m.matrix[3][3] = 1;

  int code = s21_inverse_matrix(&m, &result);
  ck_assert_int_eq(code, OK);
  ck_assert_int_eq(result.rows, 4);
  ck_assert_int_eq(result.columns, 4);

  s21_remove_matrix(&m);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(inverse_2x2_zero_determinant) {
  matrix_t m = {0};
  matrix_t result = {0};
  s21_create_matrix(2, 2, &m);

  // Matrix with zero determinant (singular matrix)
  // [[1, 2], [2, 4]] has det = 0
  m.matrix[0][0] = 1;
  m.matrix[0][1] = 2;
  m.matrix[1][0] = 2;
  m.matrix[1][1] = 4;

  int code = s21_inverse_matrix(&m, &result);
  ck_assert_int_eq(code, CALC_ERROR);

  s21_remove_matrix(&m);
}
END_TEST

START_TEST(inverse_null_result_pointer) {
  matrix_t m = {0};
  s21_create_matrix(2, 2, &m);
  m.matrix[0][0] = 1;
  m.matrix[0][1] = 0;
  m.matrix[1][0] = 0;
  m.matrix[1][1] = 1;

  int code = s21_inverse_matrix(&m, NULL);
  ck_assert_int_eq(code, INCORRECT);

  s21_remove_matrix(&m);
}
END_TEST

START_TEST(inverse_null_matrix_pointer) {
  matrix_t result = {0};

  int code = s21_inverse_matrix(NULL, &result);
  ck_assert_int_eq(code, INCORRECT);
}
END_TEST

START_TEST(inverse_fractions_2x2) {
  matrix_t m = {0};
  matrix_t result = {0};
  s21_create_matrix(2, 2, &m);

  // Matrix with fractional values
  m.matrix[0][0] = 0.5;
  m.matrix[0][1] = 0.25;
  m.matrix[1][0] = 0.75;
  m.matrix[1][1] = 0.125;

  int code = s21_inverse_matrix(&m, &result);
  ck_assert_int_eq(code, OK);

  s21_remove_matrix(&m);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(inverse_near_singular) {
  matrix_t m = {0};
  matrix_t result = {0};
  s21_create_matrix(2, 2, &m);

  // Matrix with very small but non-zero determinant
  m.matrix[0][0] = 1;
  m.matrix[0][1] = 0.9999999999;
  m.matrix[1][0] = 0.9999999998;
  m.matrix[1][1] = 1;

  int code = s21_inverse_matrix(&m, &result);
  // Should succeed as det is non-zero
  ck_assert_int_eq(code, OK);

  s21_remove_matrix(&m);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(inverse_upper_triangular) {
  matrix_t m = {0};
  matrix_t result = {0};
  s21_create_matrix(3, 3, &m);

  // Upper triangular matrix
  m.matrix[0][0] = 1;
  m.matrix[0][1] = 2;
  m.matrix[0][2] = 3;
  m.matrix[1][0] = 0;
  m.matrix[1][1] = 2;
  m.matrix[1][2] = 4;
  m.matrix[2][0] = 0;
  m.matrix[2][1] = 0;
  m.matrix[2][2] = 3;

  int code = s21_inverse_matrix(&m, &result);
  ck_assert_int_eq(code, OK);

  s21_remove_matrix(&m);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(inverse_lower_triangular) {
  matrix_t m = {0};
  matrix_t result = {0};
  s21_create_matrix(3, 3, &m);

  // Lower triangular matrix
  m.matrix[0][0] = 2;
  m.matrix[0][1] = 0;
  m.matrix[0][2] = 0;
  m.matrix[1][0] = 3;
  m.matrix[1][1] = 1;
  m.matrix[1][2] = 0;
  m.matrix[2][0] = 4;
  m.matrix[2][1] = 5;
  m.matrix[2][2] = 2;

  int code = s21_inverse_matrix(&m, &result);
  ck_assert_int_eq(code, OK);

  s21_remove_matrix(&m);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(inverse_symmetrical_matrix) {
  matrix_t m = {0};
  matrix_t result = {0};
  s21_create_matrix(3, 3, &m);

  // Symmetrical matrix
  m.matrix[0][0] = 2;
  m.matrix[0][1] = 1;
  m.matrix[0][2] = 1;
  m.matrix[1][0] = 1;
  m.matrix[1][1] = 3;
  m.matrix[1][2] = 1;
  m.matrix[2][0] = 1;
  m.matrix[2][1] = 1;
  m.matrix[2][2] = 4;

  int code = s21_inverse_matrix(&m, &result);
  ck_assert_int_eq(code, OK);

  s21_remove_matrix(&m);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(inverse_permutation_matrix) {
  matrix_t m = {0};
  matrix_t result = {0};
  s21_create_matrix(3, 3, &m);

  // Permutation matrix (inverse is transpose)
  m.matrix[0][0] = 0;
  m.matrix[0][1] = 1;
  m.matrix[0][2] = 0;
  m.matrix[1][0] = 0;
  m.matrix[1][1] = 0;
  m.matrix[1][2] = 1;
  m.matrix[2][0] = 1;
  m.matrix[2][1] = 0;
  m.matrix[2][2] = 0;

  int code = s21_inverse_matrix(&m, &result);
  ck_assert_int_eq(code, OK);

  s21_remove_matrix(&m);
  s21_remove_matrix(&result);
}
END_TEST

Suite* s21_inverse_matrix_suite(void) {
  Suite* s = suite_create("s21_inverse_matrix");

  TCase* tc = tcase_create("inverse");
  tcase_add_test(tc, inverse_1);
  tcase_add_test(tc, inverse_2);
  tcase_add_test(tc, inverse_3);
  tcase_add_test(tc, inverse_normal);
  tcase_add_test(tc, inverse_not_sqare);
  tcase_add_test(tc, inverse_one_by_one);
  tcase_add_test(tc, inverse_zero_det);
  tcase_add_test(tc, inverse_incorrect);
  tcase_add_test(tc, inverse_identity_2x2);
  tcase_add_test(tc, inverse_identity_3x3);
  tcase_add_test(tc, inverse_diagonal_matrix);
  tcase_add_test(tc, inverse_very_small_values);
  tcase_add_test(tc, inverse_very_large_values);
  tcase_add_test(tc, inverse_negative_values);
  tcase_add_test(tc, inverse_mixed_signs);
  tcase_add_test(tc, inverse_4x4_matrix);
  tcase_add_test(tc, inverse_2x2_zero_determinant);
  tcase_add_test(tc, inverse_null_result_pointer);
  tcase_add_test(tc, inverse_null_matrix_pointer);
  tcase_add_test(tc, inverse_fractions_2x2);
  tcase_add_test(tc, inverse_near_singular);
  tcase_add_test(tc, inverse_upper_triangular);
  tcase_add_test(tc, inverse_lower_triangular);
  tcase_add_test(tc, inverse_symmetrical_matrix);
  tcase_add_test(tc, inverse_permutation_matrix);

  suite_add_tcase(s, tc);

  return s;
}
