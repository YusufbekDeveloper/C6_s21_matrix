#include "../s21_matrix.h"

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int error_code = OK;
  if (A == NULL || B == NULL || A->matrix == NULL || B->matrix == NULL) {
    error_code = INCORRECT;
  } else if (A->columns != B->rows) {
    error_code = CALC_ERROR;
  } else {
    if (s21_create_matrix(A->rows, B->columns, result) == 1) {
      error_code = 1;
    } else {
      for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < B->columns; j++) {
          double sum = 0.0;
          for (int k = 0; k < A->columns; k++) {
            sum += A->matrix[i][k] * B->matrix[k][j];
          }
          result->matrix[i][j] = sum;
        }
      }
    }
  }
  return error_code;
}